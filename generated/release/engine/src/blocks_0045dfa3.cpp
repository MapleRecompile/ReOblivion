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
__attribute__((noinline)) void fn_0085dfa3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0085dfa3 MOV ECX,ESI */
    {   /* 0085dfa5 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85dfaau);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85dfa5u; recomp_jump(c, 0x85dfaau); return;
}
__attribute__((noinline)) void fn_0085dfaa(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 0085dfaa MOV ESI,dword ptr [EBP] */
    {   /* 0085dfad CMP ESI,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0085dfaf MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x85dfb3u; recomp_jump(c, 0x85dfb8u); return; }  /* 0085dfb3 JE 0x85dfb8 */
    c->eip = 0x85dfb3u; recomp_jump(c, 0x85dfb5u); return;
}
__attribute__((noinline)) void fn_0085dfb5(X86 *RECOMP_CTX c) {
    {   /* 0085dfb5 INC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    c->eip = 0x85dfb5u; recomp_jump(c, 0x85dfb8u); return;
}
__attribute__((noinline)) void fn_0085dfb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0085dfb8 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0085dfbc CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 0085dfbe MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x85dfc2u; recomp_jump(c, 0x85dfdau); return; }  /* 0085dfc2 JE 0x85dfda */
    c->eip = 0x85dfc2u; recomp_jump(c, 0x85dfc4u); return;
}
__attribute__((noinline)) void fn_0085dfc4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x5cu));  /* 0085dfc4 MOV EBP,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0085dfc7 MOV ECX,EAX */
    {   /* 0085dfc9 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 0085dfcc DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[5];  /* 0085dfcd MOV EDX,EBP */
    {   /* 0085dfcf CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0085dfd1 MOV dword ptr [EAX],EBP */
    if (!c->eflags_zf) { c->eip = 0x85dfd3u; recomp_jump(c, 0x85dfdau); return; }  /* 0085dfd3 JNE 0x85dfda */
    c->eip = 0x85dfd3u; recomp_jump(c, 0x85dfd5u); return;
}
__attribute__((noinline)) void fn_0085dfd5(X86 *RECOMP_CTX c) {
    {   /* 0085dfd5 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85dfdau);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85dfd5u; recomp_jump(c, 0x85dfdau); return;
}
__attribute__((noinline)) void fn_0085dfda(X86 *RECOMP_CTX c) {
    {   /* 0085dfda PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085dfdc PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085dfde PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085dfe0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085dfe1 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x85dfe6u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x85dfe1u; recomp_jump(c, 0x85dfe6u); return;
}
__attribute__((noinline)) void fn_0085dfe6(X86 *RECOMP_CTX c) {
    {   /* 0085dfe6 ADD ESP,0x10 */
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
    {   /* 0085dfe9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085dfea MOV ECX,ESI */
    {   /* 0085dfec CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85dff1u);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x85dfecu; recomp_jump(c, 0x85dff1u); return;
}
__attribute__((noinline)) void fn_0085dff1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x94u));  /* 0085dff1 MOV ECX,dword ptr [EDI + 0x94] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0085dff7 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0085dffa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085dffb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085dffc CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e001u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x85dffcu; recomp_jump(c, 0x85e001u); return;
}
__attribute__((noinline)) void fn_0085e001(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0085e001 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0085e005 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e006 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e00bu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x85e006u; recomp_jump(c, 0x85e00bu); return;
}
__attribute__((noinline)) void fn_0085e00b(X86 *RECOMP_CTX c) {
    {   /* 0085e00b ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0085e00e MOV EBP,EAX */
    {   /* 0085e010 CMP ESI,dword ptr [EBP] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x4u));  /* 0085e013 MOV byte ptr [ESP + 0x20],0x4 */
    if (c->eflags_zf) { c->eip = 0x85e018u; recomp_jump(c, 0x85e038u); return; }  /* 0085e018 JE 0x85e038 */
    c->eip = 0x85e018u; recomp_jump(c, 0x85e01au); return;
}
__attribute__((noinline)) void fn_0085e01a(X86 *RECOMP_CTX c) {
    {   /* 0085e01a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85e01cu; recomp_jump(c, 0x85e02au); return; }  /* 0085e01c JE 0x85e02a */
    c->eip = 0x85e01cu; recomp_jump(c, 0x85e01eu); return;
}
__attribute__((noinline)) void fn_0085e01e(X86 *RECOMP_CTX c) {
    {   /* 0085e01e DEC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x85e021u; recomp_jump(c, 0x85e02au); return; }  /* 0085e021 JNE 0x85e02a */
    c->eip = 0x85e021u; recomp_jump(c, 0x85e023u); return;
}
__attribute__((noinline)) void fn_0085e023(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0085e023 MOV ECX,ESI */
    {   /* 0085e025 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e02au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85e025u; recomp_jump(c, 0x85e02au); return;
}
__attribute__((noinline)) void fn_0085e02a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 0085e02a MOV ESI,dword ptr [EBP] */
    {   /* 0085e02d CMP ESI,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0085e02f MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x85e033u; recomp_jump(c, 0x85e038u); return; }  /* 0085e033 JE 0x85e038 */
    c->eip = 0x85e033u; recomp_jump(c, 0x85e035u); return;
}
__attribute__((noinline)) void fn_0085e035(X86 *RECOMP_CTX c) {
    {   /* 0085e035 INC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    c->eip = 0x85e035u; recomp_jump(c, 0x85e038u); return;
}
__attribute__((noinline)) void fn_0085e038(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0085e038 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0085e03c CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 0085e03e MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x85e042u; recomp_jump(c, 0x85e05au); return; }  /* 0085e042 JE 0x85e05a */
    c->eip = 0x85e042u; recomp_jump(c, 0x85e044u); return;
}
__attribute__((noinline)) void fn_0085e044(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x5cu));  /* 0085e044 MOV EBP,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0085e047 MOV ECX,EAX */
    {   /* 0085e049 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 0085e04c DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[5];  /* 0085e04d MOV EDX,EBP */
    {   /* 0085e04f CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0085e051 MOV dword ptr [EAX],EBP */
    if (!c->eflags_zf) { c->eip = 0x85e053u; recomp_jump(c, 0x85e05au); return; }  /* 0085e053 JNE 0x85e05a */
    c->eip = 0x85e053u; recomp_jump(c, 0x85e055u); return;
}
__attribute__((noinline)) void fn_0085e055(X86 *RECOMP_CTX c) {
    {   /* 0085e055 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e05au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85e055u; recomp_jump(c, 0x85e05au); return;
}
__attribute__((noinline)) void fn_0085e05a(X86 *RECOMP_CTX c) {
    {   /* 0085e05a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e05c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e05e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e060 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e061 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e066u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x85e061u; recomp_jump(c, 0x85e066u); return;
}
__attribute__((noinline)) void fn_0085e066(X86 *RECOMP_CTX c) {
    {   /* 0085e066 ADD ESP,0x10 */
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
    {   /* 0085e069 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085e06a MOV ECX,ESI */
    {   /* 0085e06c CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e071u);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x85e06cu; recomp_jump(c, 0x85e071u); return;
}
__attribute__((noinline)) void fn_0085e071(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x94u));  /* 0085e071 MOV ECX,dword ptr [EDI + 0x94] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0085e077 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0085e07a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e07b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e07c CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e081u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x85e07cu; recomp_jump(c, 0x85e081u); return;
}
__attribute__((noinline)) void fn_0085e081(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 0085e081 MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 0085e087 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x85e08au; recomp_jump(c, 0x85e094u); return; }  /* 0085e08a JNE 0x85e094 */
    c->eip = 0x85e08au; recomp_jump(c, 0x85e08cu); return;
}
__attribute__((noinline)) void fn_0085e08c(X86 *RECOMP_CTX c) {
    {   /* 0085e08c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e091u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85e08cu; recomp_jump(c, 0x85e091u); return;
}
__attribute__((noinline)) void fn_0085e091(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0085e091 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x85e091u; recomp_jump(c, 0x85e094u); return;
}
__attribute__((noinline)) void fn_0085e094(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0085e094 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0085e097 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e098 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e099 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e09b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e0a0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85e09bu; recomp_jump(c, 0x85e0a0u); return;
}
__attribute__((noinline)) void fn_0085e0a0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 0085e0a0 MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 0085e0a6 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x85e0a9u; recomp_jump(c, 0x85e0b3u); return; }  /* 0085e0a9 JNE 0x85e0b3 */
    c->eip = 0x85e0a9u; recomp_jump(c, 0x85e0abu); return;
}
__attribute__((noinline)) void fn_0085e0ab(X86 *RECOMP_CTX c) {
    {   /* 0085e0ab CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e0b0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85e0abu; recomp_jump(c, 0x85e0b0u); return;
}
__attribute__((noinline)) void fn_0085e0b0(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0085e0b0 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x85e0b0u; recomp_jump(c, 0x85e0b3u); return;
}
__attribute__((noinline)) void fn_0085e0b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0085e0b3 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0085e0b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0b7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0b8 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0ba CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e0bfu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85e0bau; recomp_jump(c, 0x85e0bfu); return;
}
__attribute__((noinline)) void fn_0085e0bf(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 0085e0bf MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 0085e0c5 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x85e0c8u; recomp_jump(c, 0x85e0d2u); return; }  /* 0085e0c8 JNE 0x85e0d2 */
    c->eip = 0x85e0c8u; recomp_jump(c, 0x85e0cau); return;
}
__attribute__((noinline)) void fn_0085e0ca(X86 *RECOMP_CTX c) {
    {   /* 0085e0ca CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e0cfu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85e0cau; recomp_jump(c, 0x85e0cfu); return;
}
__attribute__((noinline)) void fn_0085e0cf(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0085e0cf MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x85e0cfu; recomp_jump(c, 0x85e0d2u); return;
}
__attribute__((noinline)) void fn_0085e0d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0085e0d2 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0085e0d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0d7 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0d9 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e0deu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85e0d9u; recomp_jump(c, 0x85e0deu); return;
}
__attribute__((noinline)) void fn_0085e0de(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 0085e0de MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 0085e0e4 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x85e0e7u; recomp_jump(c, 0x85e0f1u); return; }  /* 0085e0e7 JNE 0x85e0f1 */
    c->eip = 0x85e0e7u; recomp_jump(c, 0x85e0e9u); return;
}
__attribute__((noinline)) void fn_0085e0e9(X86 *RECOMP_CTX c) {
    {   /* 0085e0e9 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e0eeu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85e0e9u; recomp_jump(c, 0x85e0eeu); return;
}
__attribute__((noinline)) void fn_0085e0ee(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0085e0ee MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x85e0eeu; recomp_jump(c, 0x85e0f1u); return;
}
__attribute__((noinline)) void fn_0085e0f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0085e0f1 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0085e0f4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0f6 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e0f8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e0fdu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85e0f8u; recomp_jump(c, 0x85e0fdu); return;
}
__attribute__((noinline)) void fn_0085e0fd(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x94u));  /* 0085e0fd MOV EBP,dword ptr [EDI + 0x94] */
    {   /* 0085e103 CMP dword ptr [EBP + 0x30],EBX */
        uint32_t ad_ = (c->r[5] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x85e106u; recomp_jump(c, 0x85e110u); return; }  /* 0085e106 JNE 0x85e110 */
    c->eip = 0x85e106u; recomp_jump(c, 0x85e108u); return;
}
__attribute__((noinline)) void fn_0085e108(X86 *RECOMP_CTX c) {
    {   /* 0085e108 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e10du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85e108u; recomp_jump(c, 0x85e10du); return;
}
__attribute__((noinline)) void fn_0085e10d(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0085e10d MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x85e10du; recomp_jump(c, 0x85e110u); return;
}
__attribute__((noinline)) void fn_0085e110(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0085e110 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0085e113 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e114 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e116 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e11b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e120u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85e11bu; recomp_jump(c, 0x85e120u); return;
}
__attribute__((noinline)) void fn_0085e120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085e120 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0085e122 MOV ECX,EDI */
    {   /* 0085e124 CALL dword ptr [EAX + 0xb8] */
        uint32_t t_ = rd32((c->r[0] + 0xb8u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e12au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e124u; recomp_jump(c, 0x85e12au); return;
}
__attribute__((noinline)) void fn_0085e12a(X86 *RECOMP_CTX c) {
    {   /* 0085e12a CMP ESI,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0085e12c MOV dword ptr [ESP + 0x20],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x85e134u; recomp_jump(c, 0x85e142u); return; }  /* 0085e134 JE 0x85e142 */
    c->eip = 0x85e134u; recomp_jump(c, 0x85e136u); return;
}
__attribute__((noinline)) void fn_0085e136(X86 *RECOMP_CTX c) {
    {   /* 0085e136 DEC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x85e139u; recomp_jump(c, 0x85e142u); return; }  /* 0085e139 JNE 0x85e142 */
    c->eip = 0x85e139u; recomp_jump(c, 0x85e13bu); return;
}
__attribute__((noinline)) void fn_0085e13b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0085e13b MOV ECX,ESI */
    {   /* 0085e13d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e142u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85e13du; recomp_jump(c, 0x85e142u); return;
}
__attribute__((noinline)) void fn_0085e142(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0085e142 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0085e146 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085e147 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085e148 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0085e149 MOV AL,0x1 */
    {   /* 0085e14b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085e14c MOV dword ptr FS:[0x0],ECX */
    {   /* 0085e153 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085e156 RET */
}
__attribute__((noinline)) void fn_0085e160(X86 *RECOMP_CTX c) {
    {   /* 0085e160 SUB ESP,0x18 */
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
    {   /* 0085e163 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e164 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0085e165 MOV EBX,ECX */
    c->r[1] = rd32(0xae8000u);  /* 0085e167 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32(c->r[1]);  /* 0085e16d MOV EAX,dword ptr [ECX] */
    {   /* 0085e16f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e170 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e171 CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85e174u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e171u; recomp_jump(c, 0x85e174u); return;
}
__attribute__((noinline)) void fn_0085e174(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 0085e174 MOV EDI,dword ptr [ESP + 0x30] */
    c->r[6] = c->r[0];  /* 0085e178 MOV ESI,EAX */
    c->r[0] = rd32(c->r[7]);  /* 0085e17a MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0085e17c MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0085e17f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e181u; recomp_jump(c, 0x85e18cu); return; }  /* 0085e181 JE 0x85e18c */
    c->eip = 0x85e181u; recomp_jump(c, 0x85e183u); return;
}
__attribute__((noinline)) void fn_0085e183(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0085e183 MOV EDX,dword ptr [ECX] */
    {   /* 0085e185 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85e188u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e185u; recomp_jump(c, 0x85e188u); return;
}
__attribute__((noinline)) void fn_0085e188(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0085e188 MOV EBP,EAX */
    c->eip = 0x85e18au; recomp_jump(c, 0x85e18eu); return;  /* 0085e18a JMP 0x85e18e */
}
__attribute__((noinline)) void fn_0085e18c(X86 *RECOMP_CTX c) {
    {   /* 0085e18c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85e18cu; recomp_jump(c, 0x85e18eu); return;
}
__attribute__((noinline)) void fn_0085e18e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0085e18e MOV EAX,dword ptr [ESI] */
    {   /* 0085e190 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085e192 MOV ECX,ESI */
    {   /* 0085e194 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85e197u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e194u; recomp_jump(c, 0x85e197u); return;
}
__attribute__((noinline)) void fn_0085e197(X86 *RECOMP_CTX c) {
    {   /* 0085e197 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0085e199 MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0085e19d FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85e1a1u; recomp_jump(c, 0x85e1a9u); return; }  /* 0085e1a1 JGE 0x85e1a9 */
    c->eip = 0x85e1a1u; recomp_jump(c, 0x85e1a3u); return;
}
__attribute__((noinline)) void fn_0085e1a3(X86 *RECOMP_CTX c) {
    {   /* 0085e1a3 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85e1a3u; recomp_jump(c, 0x85e1a9u); return;
}
__attribute__((noinline)) void fn_0085e1a9(X86 *RECOMP_CTX c) {
    {   /* 0085e1a9 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 0085e1ab MOV dword ptr [ESP + 0x30],EBP */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0085e1af FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85e1b3u; recomp_jump(c, 0x85e1bbu); return; }  /* 0085e1b3 JGE 0x85e1bb */
    c->eip = 0x85e1b3u; recomp_jump(c, 0x85e1b5u); return;
}
__attribute__((noinline)) void fn_0085e1b5(X86 *RECOMP_CTX c) {
    {   /* 0085e1b5 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85e1b5u; recomp_jump(c, 0x85e1bbu); return;
}
__attribute__((noinline)) void fn_0085e1bb(X86 *RECOMP_CTX c) {
    {   /* 0085e1bb FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[1] = rd32(0xae8000u);  /* 0085e1bd MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 0085e1c3 MOV EDX,dword ptr [ECX] */
    {   /* 0085e1c5 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0085e1c9 CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85e1ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e1c9u; recomp_jump(c, 0x85e1ccu); return;
}
__attribute__((noinline)) void fn_0085e1cc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0085e1cc MOV ESI,EAX */
    c->r[0] = rd32(c->r[7]);  /* 0085e1ce MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0085e1d0 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0085e1d3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e1d5u; recomp_jump(c, 0x85e1e0u); return; }  /* 0085e1d5 JE 0x85e1e0 */
    c->eip = 0x85e1d5u; recomp_jump(c, 0x85e1d7u); return;
}
__attribute__((noinline)) void fn_0085e1d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0085e1d7 MOV EAX,dword ptr [ECX] */
    {   /* 0085e1d9 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e1dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e1d9u; recomp_jump(c, 0x85e1dcu); return;
}
__attribute__((noinline)) void fn_0085e1dc(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0085e1dc MOV EBP,EAX */
    c->eip = 0x85e1deu; recomp_jump(c, 0x85e1e2u); return;  /* 0085e1de JMP 0x85e1e2 */
}
__attribute__((noinline)) void fn_0085e1e0(X86 *RECOMP_CTX c) {
    {   /* 0085e1e0 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85e1e0u; recomp_jump(c, 0x85e1e2u); return;
}
__attribute__((noinline)) void fn_0085e1e2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085e1e2 MOV EDX,dword ptr [ESI] */
    {   /* 0085e1e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085e1e6 MOV ECX,ESI */
    {   /* 0085e1e8 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e1ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e1e8u; recomp_jump(c, 0x85e1ebu); return;
}
__attribute__((noinline)) void fn_0085e1eb(X86 *RECOMP_CTX c) {
    {   /* 0085e1eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0085e1ed MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0085e1f1 FILD dword ptr [ESP + 0x14] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85e1f5u; recomp_jump(c, 0x85e1fdu); return; }  /* 0085e1f5 JGE 0x85e1fd */
    c->eip = 0x85e1f5u; recomp_jump(c, 0x85e1f7u); return;
}
__attribute__((noinline)) void fn_0085e1f7(X86 *RECOMP_CTX c) {
    {   /* 0085e1f7 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85e1f7u; recomp_jump(c, 0x85e1fdu); return;
}
__attribute__((noinline)) void fn_0085e1fd(X86 *RECOMP_CTX c) {
    {   /* 0085e1fd TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0085e1ff MOV dword ptr [ESP + 0x14],EBP */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0085e203 FILD dword ptr [ESP + 0x14] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85e207u; recomp_jump(c, 0x85e20fu); return; }  /* 0085e207 JGE 0x85e20f */
    c->eip = 0x85e207u; recomp_jump(c, 0x85e209u); return;
}
__attribute__((noinline)) void fn_0085e209(X86 *RECOMP_CTX c) {
    {   /* 0085e209 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85e209u; recomp_jump(c, 0x85e20fu); return;
}
__attribute__((noinline)) void fn_0085e20f(X86 *RECOMP_CTX c) {
    {   /* 0085e20f FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f19cu)) & 0xffu);  /* 0085e211 MOV AL,byte ptr [0xb4f19c] */
    {   /* 0085e216 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0085e218 MOV dword ptr [ESP + 0x18],0x0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f800000u));  /* 0085e220 MOV dword ptr [ESP + 0x1c],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0085e228 MOV dword ptr [ESP + 0x20],0x3f800000 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0085e230 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0085e238 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x85e23cu; recomp_jump(c, 0x85e24eu); return; }  /* 0085e23c JE 0x85e24e */
    c->eip = 0x85e23cu; recomp_jump(c, 0x85e23eu); return;
}
__attribute__((noinline)) void fn_0085e23e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0085e23e MOV dword ptr [ESP + 0x30],0x3f800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0085e246 MOV dword ptr [ESP + 0x10],0x3f800000 */
    c->eip = 0x85e246u; recomp_jump(c, 0x85e24eu); return;
}
__attribute__((noinline)) void fn_0085e24e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085e24e MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0085e250 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0085e253 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085e255 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x85e257u; recomp_jump(c, 0x85e260u); return; }  /* 0085e257 JE 0x85e260 */
    c->eip = 0x85e257u; recomp_jump(c, 0x85e259u); return;
}
__attribute__((noinline)) void fn_0085e259(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0085e259 MOV EAX,dword ptr [ECX] */
    {   /* 0085e25b CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85e25eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e25bu; recomp_jump(c, 0x85e25eu); return;
}
__attribute__((noinline)) void fn_0085e25e(X86 *RECOMP_CTX c) {
    c->eip = 0x85e25eu; recomp_jump(c, 0x85e262u); return;  /* 0085e25e JMP 0x85e262 */
}
__attribute__((noinline)) void fn_0085e260(X86 *RECOMP_CTX c) {
    {   /* 0085e260 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85e260u; recomp_jump(c, 0x85e262u); return;
}
__attribute__((noinline)) void fn_0085e262(X86 *RECOMP_CTX c) {
    {   /* 0085e262 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0085e264 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0085e268 FILD dword ptr [ESP + 0x14] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85e26cu; recomp_jump(c, 0x85e274u); return; }  /* 0085e26c JGE 0x85e274 */
    c->eip = 0x85e26cu; recomp_jump(c, 0x85e26eu); return;
}
__attribute__((noinline)) void fn_0085e26e(X86 *RECOMP_CTX c) {
    {   /* 0085e26e FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85e26eu; recomp_jump(c, 0x85e274u); return;
}
__attribute__((noinline)) void fn_0085e274(X86 *RECOMP_CTX c) {
    {   /* 0085e274 FDIVR float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[0] = rd32(c->r[7]);  /* 0085e27a MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0085e27c MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0085e27f CMP ECX,EBP */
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
    {   /* 0085e281 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x85e285u; recomp_jump(c, 0x85e28eu); return; }  /* 0085e285 JE 0x85e28e */
    c->eip = 0x85e285u; recomp_jump(c, 0x85e287u); return;
}
__attribute__((noinline)) void fn_0085e287(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0085e287 MOV EDX,dword ptr [ECX] */
    {   /* 0085e289 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e28cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e289u; recomp_jump(c, 0x85e28cu); return;
}
__attribute__((noinline)) void fn_0085e28c(X86 *RECOMP_CTX c) {
    c->eip = 0x85e28cu; recomp_jump(c, 0x85e290u); return;  /* 0085e28c JMP 0x85e290 */
}
__attribute__((noinline)) void fn_0085e28e(X86 *RECOMP_CTX c) {
    {   /* 0085e28e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85e28eu; recomp_jump(c, 0x85e290u); return;
}
__attribute__((noinline)) void fn_0085e290(X86 *RECOMP_CTX c) {
    {   /* 0085e290 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0085e292 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0085e296 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[3] + 0xa0u), (uint32_t)(c->r[1]));  /* 0085e29a MOV dword ptr [EBX + 0xa0],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0085e2a0 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0085e2a4 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0085e2a8 FILD dword ptr [ESP + 0x14] */
    wr32((c->r[3] + 0xa4u), (uint32_t)(c->r[2]));  /* 0085e2ac MOV dword ptr [EBX + 0xa4],EDX */
    wr32((c->r[3] + 0xa8u), (uint32_t)(c->r[1]));  /* 0085e2b2 MOV dword ptr [EBX + 0xa8],ECX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85e2b8u; recomp_jump(c, 0x85e2c0u); return; }  /* 0085e2b8 JGE 0x85e2c0 */
    c->eip = 0x85e2b8u; recomp_jump(c, 0x85e2bau); return;
}
__attribute__((noinline)) void fn_0085e2ba(X86 *RECOMP_CTX c) {
    {   /* 0085e2ba FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85e2bau; recomp_jump(c, 0x85e2c0u); return;
}
__attribute__((noinline)) void fn_0085e2c0(X86 *RECOMP_CTX c) {
    {   /* 0085e2c0 FDIVR float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 0085e2c6 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 0085e2ca TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x90u), (uint32_t)(c->r[5]));  /* 0085e2cc MOV dword ptr [EBX + 0x90],EBP */
    {   /* 0085e2d2 FSTP float ptr [EBX + 0xac] */
        wrf32((c->r[3] + 0xacu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x85e2d8u; recomp_jump(c, 0x85e2ecu); return; }  /* 0085e2d8 JE 0x85e2ec */
    c->eip = 0x85e2d8u; recomp_jump(c, 0x85e2dau); return;
}
__attribute__((noinline)) void fn_0085e2da(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f800000u));  /* 0085e2da MOV dword ptr [ESP + 0x1c],0x3f800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0085e2e2 MOV dword ptr [ESP + 0x20],0x3f800000 */
    c->eip = 0x85e2eau; recomp_jump(c, 0x85e2fcu); return;  /* 0085e2ea JMP 0x85e2fc */
}
__attribute__((noinline)) void fn_0085e2ec(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0085e2ec MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0085e2f0 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0085e2f4 MOV dword ptr [ESP + 0x1c],EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0085e2f8 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x85e2f8u; recomp_jump(c, 0x85e2fcu); return;
}
__attribute__((noinline)) void fn_0085e2fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0085e2fc MOV ECX,dword ptr [EDI] */
    {   /* 0085e2fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085e2ff MOV ECX,EBX */
    {   /* 0085e301 CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e306u);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x85e301u; recomp_jump(c, 0x85e306u); return;
}
__attribute__((noinline)) void fn_0085e306(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0085e306 MOV EDX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32(c->r[2]);  /* 0085e30a MOV ECX,dword ptr [EDX] */
    {   /* 0085e30c CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x85e30eu; recomp_jump(c, 0x85e317u); return; }  /* 0085e30e JE 0x85e317 */
    c->eip = 0x85e30eu; recomp_jump(c, 0x85e310u); return;
}
__attribute__((noinline)) void fn_0085e310(X86 *RECOMP_CTX c) {
    {   /* 0085e310 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e315u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x85e310u; recomp_jump(c, 0x85e315u); return;
}
__attribute__((noinline)) void fn_0085e315(X86 *RECOMP_CTX c) {
    c->eip = 0x85e315u; recomp_jump(c, 0x85e322u); return;  /* 0085e315 JMP 0x85e322 */
}
__attribute__((noinline)) void fn_0085e317(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085e317 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32(c->r[1]);  /* 0085e31d MOV EAX,dword ptr [ECX] */
    {   /* 0085e31f CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85e322u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e31fu; recomp_jump(c, 0x85e322u); return;
}
__attribute__((noinline)) void fn_0085e322(X86 *RECOMP_CTX c) {
    c->r[7] = 0x1u;  /* 0085e322 MOV EDI,0x1 */
    {   /* 0085e327 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e328 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e329 CALL 0x87b020 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e32eu);
        recomp_call(c, 0x87b020u);
    }
    c->eip = 0x85e329u; recomp_jump(c, 0x85e32eu); return;
}
__attribute__((noinline)) void fn_0085e32e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085e32e MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 0085e334 MOV EAX,dword ptr [ECX + 0x200] */
    {   /* 0085e33a ADD ESP,0x8 */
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
    {   /* 0085e33d CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85e33fu; recomp_jump(c, 0x85e349u); return; }  /* 0085e33f JE 0x85e349 */
    c->eip = 0x85e33fu; recomp_jump(c, 0x85e341u); return;
}
__attribute__((noinline)) void fn_0085e341(X86 *RECOMP_CTX c) {
    {   /* 0085e341 CMP dword ptr [ECX + 0x204],EDI */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x85e347u; recomp_jump(c, 0x85e365u); return; }  /* 0085e347 JNE 0x85e365 */
    c->eip = 0x85e347u; recomp_jump(c, 0x85e349u); return;
}
__attribute__((noinline)) void fn_0085e349(X86 *RECOMP_CTX c) {
    {   /* 0085e349 CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e350u; recomp_jump(c, 0x85e365u); return; }  /* 0085e350 JNE 0x85e365 */
    c->eip = 0x85e350u; recomp_jump(c, 0x85e352u); return;
}
__attribute__((noinline)) void fn_0085e352(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0085e352 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x18u);  /* 0085e354 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0085e358 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e359 CALL dword ptr [EDX + 0x144] */
        uint32_t t_ = rd32((c->r[2] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e35fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e359u; recomp_jump(c, 0x85e35fu); return;
}
__attribute__((noinline)) void fn_0085e35f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085e35f MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x85e35fu; recomp_jump(c, 0x85e365u); return;
}
__attribute__((noinline)) void fn_0085e365(X86 *RECOMP_CTX c) {
    {   /* 0085e365 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0085e366 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0085e36a CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e36fu);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x85e36au; recomp_jump(c, 0x85e36fu); return;
}
__attribute__((noinline)) void fn_0085e36f(X86 *RECOMP_CTX c) {
    {   /* 0085e36f CALL 0x87b080 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e374u);
        recomp_call(c, 0x87b080u);
    }
    c->eip = 0x85e36fu; recomp_jump(c, 0x85e374u); return;
}
__attribute__((noinline)) void fn_0085e374(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0xc0u));  /* 0085e374 MOV ESI,dword ptr [EBX + 0xc0] */
    {   /* 0085e37a CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e37cu; recomp_jump(c, 0x85e39du); return; }  /* 0085e37c JE 0x85e39d */
    c->eip = 0x85e37cu; recomp_jump(c, 0x85e37eu); return;
}
__attribute__((noinline)) void fn_0085e37e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0085e37e LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0085e381 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e382 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e388u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e382u; recomp_jump(c, 0x85e388u); return;
}
__attribute__((noinline)) void fn_0085e388(X86 *RECOMP_CTX c) {
    {   /* 0085e388 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e38au; recomp_jump(c, 0x85e397u); return; }  /* 0085e38a JNE 0x85e397 */
    c->eip = 0x85e38au; recomp_jump(c, 0x85e38cu); return;
}
__attribute__((noinline)) void fn_0085e38c(X86 *RECOMP_CTX c) {
    {   /* 0085e38c CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e38eu; recomp_jump(c, 0x85e397u); return; }  /* 0085e38e JE 0x85e397 */
    c->eip = 0x85e38eu; recomp_jump(c, 0x85e390u); return;
}
__attribute__((noinline)) void fn_0085e390(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085e390 MOV EDX,dword ptr [ESI] */
    {   /* 0085e392 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085e393 MOV ECX,ESI */
    {   /* 0085e395 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e397u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e395u; recomp_jump(c, 0x85e397u); return;
}
__attribute__((noinline)) void fn_0085e397(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0xc0u), (uint32_t)(c->r[5]));  /* 0085e397 MOV dword ptr [EBX + 0xc0],EBP */
    c->eip = 0x85e397u; recomp_jump(c, 0x85e39du); return;
}
__attribute__((noinline)) void fn_0085e39d(X86 *RECOMP_CTX c) {
    {   /* 0085e39d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085e39e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085e39f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0085e3a0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0085e3a1 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0085e3a4 RET 0x10 */
}
__attribute__((noinline)) void fn_0085e3b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x94u));  /* 0085e3b0 MOV EDX,dword ptr [ECX + 0x94] */
    c->r[0] = rd32(c->r[1]);  /* 0085e3b6 MOV EAX,dword ptr [ECX] */
    {   /* 0085e3b8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e3b9 CALL dword ptr [EAX + 0x94] */
        uint32_t t_ = rd32((c->r[0] + 0x94u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e3bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e3b9u; recomp_jump(c, 0x85e3bfu); return;
}
__attribute__((noinline)) void fn_0085e3bf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085e3bf RET */
}
__attribute__((noinline)) void fn_0085e3c0(X86 *RECOMP_CTX c) {
    {   /* 0085e3c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e3c2 PUSH 0x98e24e */
        uint32_t v_ = 0x98e24eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085e3c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085e3cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085e3ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0085e3d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e3d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e3d7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e3d8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085e3d9 MOV ESI,ECX */
    {   /* 0085e3db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0085e3dc MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0085e3e0 CALL 0x8bc480 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e3e5u);
        recomp_call(c, 0x8bc480u);
    }
    c->eip = 0x85e3e0u; recomp_jump(c, 0x85e3e5u); return;
}
__attribute__((noinline)) void fn_0085e3e5(X86 *RECOMP_CTX c) {
    {   /* 0085e3e5 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e3ea PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e3ef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x94u);  /* 0085e3f1 LEA EAX,dword ptr [ESI + 0x94] */
    {   /* 0085e3f7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e3f9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085e3fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 0085e3fc MOV dword ptr [ESP + 0x30],EBX */
    wr32(c->r[6], (uint32_t)(0xa58658u));  /* 0085e400 MOV dword ptr [ESI],0xa58658 */
    {   /* 0085e406 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x85e40bu);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x85e406u; recomp_jump(c, 0x85e40bu); return;
}
__attribute__((noinline)) void fn_0085e40b(X86 *RECOMP_CTX c) {
    {   /* 0085e40b PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e410 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e415 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e417 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x98u);  /* 0085e419 LEA EDI,dword ptr [ESI + 0x98] */
    {   /* 0085e41f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x1u));  /* 0085e420 MOV byte ptr [ESP + 0x30],0x1 */
    {   /* 0085e425 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x85e42au);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x85e425u; recomp_jump(c, 0x85e42au); return;
}
__attribute__((noinline)) void fn_0085e42a(X86 *RECOMP_CTX c) {
    {   /* 0085e42a PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e42f PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e434 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x9cu);  /* 0085e436 LEA EAX,dword ptr [ESI + 0x9c] */
    {   /* 0085e43c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e43e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x2u));  /* 0085e43f MOV byte ptr [ESP + 0x30],0x2 */
    {   /* 0085e444 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x85e449u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x85e444u; recomp_jump(c, 0x85e449u); return;
}
__attribute__((noinline)) void fn_0085e449(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xb0u), (uint32_t)(c->r[3]));  /* 0085e449 MOV dword ptr [ESI + 0xb0],EBX */
    wr32((c->r[6] + 0xb4u), (uint32_t)(c->r[3]));  /* 0085e44f MOV dword ptr [ESI + 0xb4],EBX */
    wr32((c->r[6] + 0xb8u), (uint32_t)(c->r[3]));  /* 0085e455 MOV dword ptr [ESI + 0xb8],EBX */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[3]));  /* 0085e45b MOV dword ptr [ESI + 0xbc],EBX */
    wr32((c->r[6] + 0xc0u), (uint32_t)(c->r[3]));  /* 0085e461 MOV dword ptr [ESI + 0xc0],EBX */
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[3]));  /* 0085e467 MOV dword ptr [ESI + 0x90],EBX */
    c->r[5] = rd32(c->r[7]);  /* 0085e46d MOV EBP,dword ptr [EDI] */
    {   /* 0085e46f CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x4u));  /* 0085e471 MOV byte ptr [ESP + 0x1c],0x4 */
    if (c->eflags_zf) { c->eip = 0x85e476u; recomp_jump(c, 0x85e495u); return; }  /* 0085e476 JE 0x85e495 */
    c->eip = 0x85e476u; recomp_jump(c, 0x85e478u); return;
}
__attribute__((noinline)) void fn_0085e478(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 0085e478 LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 0085e47b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e47c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e482u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e47cu; recomp_jump(c, 0x85e482u); return;
}
__attribute__((noinline)) void fn_0085e482(X86 *RECOMP_CTX c) {
    {   /* 0085e482 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e484u; recomp_jump(c, 0x85e493u); return; }  /* 0085e484 JNE 0x85e493 */
    c->eip = 0x85e484u; recomp_jump(c, 0x85e486u); return;
}
__attribute__((noinline)) void fn_0085e486(X86 *RECOMP_CTX c) {
    {   /* 0085e486 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e488u; recomp_jump(c, 0x85e493u); return; }  /* 0085e488 JE 0x85e493 */
    c->eip = 0x85e488u; recomp_jump(c, 0x85e48au); return;
}
__attribute__((noinline)) void fn_0085e48a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0085e48a MOV EDX,dword ptr [EBP] */
    {   /* 0085e48d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0085e48f MOV ECX,EBP */
    {   /* 0085e491 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e493u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e491u; recomp_jump(c, 0x85e493u); return;
}
__attribute__((noinline)) void fn_0085e493(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0085e493 MOV dword ptr [EDI],EBX */
    c->eip = 0x85e493u; recomp_jump(c, 0x85e495u); return;
}
__attribute__((noinline)) void fn_0085e495(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x9cu));  /* 0085e495 MOV EDI,dword ptr [ESI + 0x9c] */
    {   /* 0085e49b CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85e49du; recomp_jump(c, 0x85e4bfu); return; }  /* 0085e49d JE 0x85e4bf */
    c->eip = 0x85e49du; recomp_jump(c, 0x85e49fu); return;
}
__attribute__((noinline)) void fn_0085e49f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085e49f LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085e4a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e4a3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e4a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e4a3u; recomp_jump(c, 0x85e4a9u); return;
}
__attribute__((noinline)) void fn_0085e4a9(X86 *RECOMP_CTX c) {
    {   /* 0085e4a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e4abu; recomp_jump(c, 0x85e4b9u); return; }  /* 0085e4ab JNE 0x85e4b9 */
    c->eip = 0x85e4abu; recomp_jump(c, 0x85e4adu); return;
}
__attribute__((noinline)) void fn_0085e4ad(X86 *RECOMP_CTX c) {
    {   /* 0085e4ad CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85e4afu; recomp_jump(c, 0x85e4b9u); return; }  /* 0085e4af JE 0x85e4b9 */
    c->eip = 0x85e4afu; recomp_jump(c, 0x85e4b1u); return;
}
__attribute__((noinline)) void fn_0085e4b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085e4b1 MOV EDX,dword ptr [EDI] */
    {   /* 0085e4b3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085e4b5 MOV ECX,EDI */
    {   /* 0085e4b7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e4b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e4b7u; recomp_jump(c, 0x85e4b9u); return;
}
__attribute__((noinline)) void fn_0085e4b9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x9cu), (uint32_t)(c->r[3]));  /* 0085e4b9 MOV dword ptr [ESI + 0x9c],EBX */
    c->eip = 0x85e4b9u; recomp_jump(c, 0x85e4bfu); return;
}
__attribute__((noinline)) void fn_0085e4bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 0085e4bf MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 0085e4c5 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85e4c7u; recomp_jump(c, 0x85e4d9u); return; }  /* 0085e4c7 JE 0x85e4d9 */
    c->eip = 0x85e4c7u; recomp_jump(c, 0x85e4c9u); return;
}
__attribute__((noinline)) void fn_0085e4c9(X86 *RECOMP_CTX c) {
    {   /* 0085e4c9 DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x85e4ccu; recomp_jump(c, 0x85e4d3u); return; }  /* 0085e4cc JNE 0x85e4d3 */
    c->eip = 0x85e4ccu; recomp_jump(c, 0x85e4ceu); return;
}
__attribute__((noinline)) void fn_0085e4ce(X86 *RECOMP_CTX c) {
    {   /* 0085e4ce CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e4d3u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x85e4ceu; recomp_jump(c, 0x85e4d3u); return;
}
__attribute__((noinline)) void fn_0085e4d3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x94u), (uint32_t)(c->r[3]));  /* 0085e4d3 MOV dword ptr [ESI + 0x94],EBX */
    c->eip = 0x85e4d3u; recomp_jump(c, 0x85e4d9u); return;
}
__attribute__((noinline)) void fn_0085e4d9(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x20u), (uint8_t)(0x1u));  /* 0085e4d9 MOV byte ptr [ESI + 0x20],0x1 */
    c->r[7] = rd32((c->r[6] + 0xc0u));  /* 0085e4dd MOV EDI,dword ptr [ESI + 0xc0] */
    {   /* 0085e4e3 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85e4e5u; recomp_jump(c, 0x85e507u); return; }  /* 0085e4e5 JE 0x85e507 */
    c->eip = 0x85e4e5u; recomp_jump(c, 0x85e4e7u); return;
}
__attribute__((noinline)) void fn_0085e4e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085e4e7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085e4ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e4eb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e4f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e4ebu; recomp_jump(c, 0x85e4f1u); return;
}
__attribute__((noinline)) void fn_0085e4f1(X86 *RECOMP_CTX c) {
    {   /* 0085e4f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e4f3u; recomp_jump(c, 0x85e501u); return; }  /* 0085e4f3 JNE 0x85e501 */
    c->eip = 0x85e4f3u; recomp_jump(c, 0x85e4f5u); return;
}
__attribute__((noinline)) void fn_0085e4f5(X86 *RECOMP_CTX c) {
    {   /* 0085e4f5 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85e4f7u; recomp_jump(c, 0x85e501u); return; }  /* 0085e4f7 JE 0x85e501 */
    c->eip = 0x85e4f7u; recomp_jump(c, 0x85e4f9u); return;
}
__attribute__((noinline)) void fn_0085e4f9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085e4f9 MOV EDX,dword ptr [EDI] */
    {   /* 0085e4fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085e4fd MOV ECX,EDI */
    {   /* 0085e4ff CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e501u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e4ffu; recomp_jump(c, 0x85e501u); return;
}
__attribute__((noinline)) void fn_0085e501(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xc0u), (uint32_t)(c->r[3]));  /* 0085e501 MOV dword ptr [ESI + 0xc0],EBX */
    c->eip = 0x85e501u; recomp_jump(c, 0x85e507u); return;
}
__attribute__((noinline)) void fn_0085e507(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0085e507 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0085e50b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0085e50c MOV EAX,ESI */
    {   /* 0085e50e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085e50f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0085e510 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085e511 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085e518 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085e51b RET */
}
__attribute__((noinline)) void fn_0085e520(X86 *RECOMP_CTX c) {
    {   /* 0085e520 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085e521 MOV ESI,ECX */
    {   /* 0085e523 CALL 0x85d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e528u);
        recomp_call(c, 0x85d9f0u);
    }
    c->eip = 0x85e523u; recomp_jump(c, 0x85e528u); return;
}
__attribute__((noinline)) void fn_0085e528(X86 *RECOMP_CTX c) {
    {   /* 0085e528 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e52du; recomp_jump(c, 0x85e538u); return; }  /* 0085e52d JE 0x85e538 */
    c->eip = 0x85e52du; recomp_jump(c, 0x85e52fu); return;
}
__attribute__((noinline)) void fn_0085e52f(X86 *RECOMP_CTX c) {
    {   /* 0085e52f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e530 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e535u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x85e530u; recomp_jump(c, 0x85e535u); return;
}
__attribute__((noinline)) void fn_0085e535(X86 *RECOMP_CTX c) {
    {   /* 0085e535 ADD ESP,0x4 */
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
    c->eip = 0x85e535u; recomp_jump(c, 0x85e538u); return;
}
__attribute__((noinline)) void fn_0085e538(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0085e538 MOV EAX,ESI */
    {   /* 0085e53a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0085e53b RET 0x4 */
}
__attribute__((noinline)) void fn_0085e540(X86 *RECOMP_CTX c) {
    {   /* 0085e540 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e542 PUSH 0x98e270 */
        uint32_t v_ = 0x98e270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085e547 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085e54d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085e54e MOV dword ptr FS:[0x0],ESP */
    {   /* 0085e555 SUB ESP,0x1c */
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
    {   /* 0085e558 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e559 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0085e55a MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 0085e55c MOV EAX,dword ptr [EBX] */
    {   /* 0085e55e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e55f CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e565u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e55fu; recomp_jump(c, 0x85e565u); return;
}
__attribute__((noinline)) void fn_0085e565(X86 *RECOMP_CTX c) {
    {   /* 0085e565 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085e567 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0085e569 MOV dword ptr [ESP + 0xc],EDI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 0085e56d MOV dword ptr [ESP + 0x30],ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0085e571 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0085e575 CMP dword ptr [EBX + 0x90],ESI */
        uint32_t ad_ = (c->r[3] + 0x90u);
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
    wr8((c->r[4] + 0x30u), (uint8_t)(0x1u));  /* 0085e57b MOV byte ptr [ESP + 0x30],0x1 */
    if (!c->eflags_zf) { c->eip = 0x85e580u; recomp_jump(c, 0x85e771u); return; }  /* 0085e580 JNE 0x85e771 */
    c->eip = 0x85e580u; recomp_jump(c, 0x85e586u); return;
}
__attribute__((noinline)) void fn_0085e586(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x94u));  /* 0085e586 MOV EAX,dword ptr [EBX + 0x94] */
    {   /* 0085e58c CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x85e58eu; recomp_jump(c, 0x85e59du); return; }  /* 0085e58e JE 0x85e59d */
    c->eip = 0x85e58eu; recomp_jump(c, 0x85e590u); return;
}
__attribute__((noinline)) void fn_0085e590(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0085e590 MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0085e593 INC ECX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085e594 MOV dword ptr [ESP + 0xc],EAX */
    wr32((c->r[0] + 0x60u), (uint32_t)(c->r[1]));  /* 0085e598 MOV dword ptr [EAX + 0x60],ECX */
    c->r[7] = c->r[0];  /* 0085e59b MOV EDI,EAX */
    c->eip = 0x85e59bu; recomp_jump(c, 0x85e59du); return;
}
__attribute__((noinline)) void fn_0085e59d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0085e59d MOV ECX,dword ptr [EDI + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 0085e5a0 MOV EAX,dword ptr [ECX] */
    {   /* 0085e5a2 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x85e5a4u; recomp_jump(c, 0x85e5b3u); return; }  /* 0085e5a4 JE 0x85e5b3 */
    c->eip = 0x85e5a4u; recomp_jump(c, 0x85e5a6u); return;
}
__attribute__((noinline)) void fn_0085e5a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x5cu));  /* 0085e5a6 MOV ECX,dword ptr [EAX + 0x5c] */
    c->r[6] = c->r[0];  /* 0085e5a9 MOV ESI,EAX */
    {   /* 0085e5ab INC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0085e5ac MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 0085e5b0 MOV dword ptr [EAX + 0x5c],ECX */
    c->eip = 0x85e5b0u; recomp_jump(c, 0x85e5b3u); return;
}
__attribute__((noinline)) void fn_0085e5b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x7cu));  /* 0085e5b3 MOV ECX,dword ptr [EBX + 0x7c] */
    {   /* 0085e5b6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e5b7 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e5bcu);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x85e5b7u; recomp_jump(c, 0x85e5bcu); return;
}
__attribute__((noinline)) void fn_0085e5bc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0085e5bc MOV EDI,dword ptr [ESI + 0x4] */
    c->r[5] = c->r[0];  /* 0085e5bf MOV EBP,EAX */
    {   /* 0085e5c1 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e5c3u; recomp_jump(c, 0x85e5f4u); return; }  /* 0085e5c3 JE 0x85e5f4 */
    c->eip = 0x85e5c3u; recomp_jump(c, 0x85e5c5u); return;
}
__attribute__((noinline)) void fn_0085e5c5(X86 *RECOMP_CTX c) {
    {   /* 0085e5c5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e5c7u; recomp_jump(c, 0x85e5e3u); return; }  /* 0085e5c7 JE 0x85e5e3 */
    c->eip = 0x85e5c7u; recomp_jump(c, 0x85e5c9u); return;
}
__attribute__((noinline)) void fn_0085e5c9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0085e5c9 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0085e5cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e5cd CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e5d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e5cdu; recomp_jump(c, 0x85e5d3u); return;
}
__attribute__((noinline)) void fn_0085e5d3(X86 *RECOMP_CTX c) {
    {   /* 0085e5d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e5d5u; recomp_jump(c, 0x85e5e3u); return; }  /* 0085e5d5 JNE 0x85e5e3 */
    c->eip = 0x85e5d5u; recomp_jump(c, 0x85e5d7u); return;
}
__attribute__((noinline)) void fn_0085e5d7(X86 *RECOMP_CTX c) {
    {   /* 0085e5d7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e5d9u; recomp_jump(c, 0x85e5e3u); return; }  /* 0085e5d9 JE 0x85e5e3 */
    c->eip = 0x85e5d9u; recomp_jump(c, 0x85e5dbu); return;
}
__attribute__((noinline)) void fn_0085e5db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085e5db MOV EAX,dword ptr [EDI] */
    {   /* 0085e5dd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085e5df MOV ECX,EDI */
    {   /* 0085e5e1 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e5e3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e5e1u; recomp_jump(c, 0x85e5e3u); return;
}
__attribute__((noinline)) void fn_0085e5e3(X86 *RECOMP_CTX c) {
    {   /* 0085e5e3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[5]));  /* 0085e5e5 MOV dword ptr [ESI + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x85e5e8u; recomp_jump(c, 0x85e5f4u); return; }  /* 0085e5e8 JE 0x85e5f4 */
    c->eip = 0x85e5e8u; recomp_jump(c, 0x85e5eau); return;
}
__attribute__((noinline)) void fn_0085e5ea(X86 *RECOMP_CTX c) {
    {   /* 0085e5ea ADD EBP,0x4 */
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
    {   /* 0085e5ed PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e5ee CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85e5f4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e5eeu; recomp_jump(c, 0x85e5f4u); return;
}
__attribute__((noinline)) void fn_0085e5f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 0085e5f4 MOV EAX,dword ptr [EBX + 0x7c] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0085e5f7 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0085e5fa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e5fcu; recomp_jump(c, 0x85e607u); return; }  /* 0085e5fc JE 0x85e607 */
    c->eip = 0x85e5fcu; recomp_jump(c, 0x85e5feu); return;
}
__attribute__((noinline)) void fn_0085e5fe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0085e5fe MOV EDX,dword ptr [ECX] */
    {   /* 0085e600 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e603u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e600u; recomp_jump(c, 0x85e603u); return;
}
__attribute__((noinline)) void fn_0085e603(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0085e603 MOV EDI,EAX */
    c->eip = 0x85e605u; recomp_jump(c, 0x85e609u); return;  /* 0085e605 JMP 0x85e609 */
}
__attribute__((noinline)) void fn_0085e607(X86 *RECOMP_CTX c) {
    {   /* 0085e607 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85e607u; recomp_jump(c, 0x85e609u); return;
}
__attribute__((noinline)) void fn_0085e609(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x7cu));  /* 0085e609 MOV EAX,dword ptr [EBX + 0x7c] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0085e60c MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0085e60f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e611u; recomp_jump(c, 0x85e61au); return; }  /* 0085e611 JE 0x85e61a */
    c->eip = 0x85e611u; recomp_jump(c, 0x85e613u); return;
}
__attribute__((noinline)) void fn_0085e613(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0085e613 MOV EAX,dword ptr [ECX] */
    {   /* 0085e615 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85e618u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e615u; recomp_jump(c, 0x85e618u); return;
}
__attribute__((noinline)) void fn_0085e618(X86 *RECOMP_CTX c) {
    c->eip = 0x85e618u; recomp_jump(c, 0x85e61cu); return;  /* 0085e618 JMP 0x85e61c */
}
__attribute__((noinline)) void fn_0085e61a(X86 *RECOMP_CTX c) {
    {   /* 0085e61a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85e61au; recomp_jump(c, 0x85e61cu); return;
}
__attribute__((noinline)) void fn_0085e61c(X86 *RECOMP_CTX c) {
    {   /* 0085e61c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0085e61e MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0085e622 FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85e626u; recomp_jump(c, 0x85e62eu); return; }  /* 0085e626 JGE 0x85e62e */
    c->eip = 0x85e626u; recomp_jump(c, 0x85e628u); return;
}
__attribute__((noinline)) void fn_0085e628(X86 *RECOMP_CTX c) {
    {   /* 0085e628 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85e628u; recomp_jump(c, 0x85e62eu); return;
}
__attribute__((noinline)) void fn_0085e62e(X86 *RECOMP_CTX c) {
    {   /* 0085e62e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085e630 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0085e636 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 0085e63a FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0085e63e FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85e642u; recomp_jump(c, 0x85e64au); return; }  /* 0085e642 JGE 0x85e64a */
    c->eip = 0x85e642u; recomp_jump(c, 0x85e644u); return;
}
__attribute__((noinline)) void fn_0085e644(X86 *RECOMP_CTX c) {
    {   /* 0085e644 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85e644u; recomp_jump(c, 0x85e64au); return;
}
__attribute__((noinline)) void fn_0085e64a(X86 *RECOMP_CTX c) {
    {   /* 0085e64a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0085e650 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = (c->r[3] + 0xb0u);  /* 0085e654 LEA ECX,dword ptr [EBX + 0xb0] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0085e65a MOV dword ptr [ECX],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0085e65c MOV dword ptr [ESP + 0x24],0x0 */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0085e664 MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0085e668 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 0085e670 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0085e674 MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0085e678 MOV dword ptr [ECX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0085e67b MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0085e67f MOV dword ptr [ECX + 0x8],EDX */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0085e682 MOV dword ptr [ECX + 0xc],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0085e685 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 0085e689 MOV EDX,dword ptr [ECX + 0x24] */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0085e68c MOV EDI,dword ptr [EDX + 0x4] */
    {   /* 0085e68f CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85e691u; recomp_jump(c, 0x85e6b0u); return; }  /* 0085e691 JE 0x85e6b0 */
    c->eip = 0x85e691u; recomp_jump(c, 0x85e693u); return;
}
__attribute__((noinline)) void fn_0085e693(X86 *RECOMP_CTX c) {
    {   /* 0085e693 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e695u; recomp_jump(c, 0x85e6a3u); return; }  /* 0085e695 JE 0x85e6a3 */
    c->eip = 0x85e695u; recomp_jump(c, 0x85e697u); return;
}
__attribute__((noinline)) void fn_0085e697(X86 *RECOMP_CTX c) {
    {   /* 0085e697 DEC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x85e69au; recomp_jump(c, 0x85e6a3u); return; }  /* 0085e69a JNE 0x85e6a3 */
    c->eip = 0x85e69au; recomp_jump(c, 0x85e69cu); return;
}
__attribute__((noinline)) void fn_0085e69c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0085e69c MOV ECX,ESI */
    {   /* 0085e69e CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e6a3u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85e69eu; recomp_jump(c, 0x85e6a3u); return;
}
__attribute__((noinline)) void fn_0085e6a3(X86 *RECOMP_CTX c) {
    {   /* 0085e6a3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[7];  /* 0085e6a5 MOV ESI,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0085e6a7 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x85e6abu; recomp_jump(c, 0x85e6b0u); return; }  /* 0085e6ab JE 0x85e6b0 */
    c->eip = 0x85e6abu; recomp_jump(c, 0x85e6adu); return;
}
__attribute__((noinline)) void fn_0085e6ad(X86 *RECOMP_CTX c) {
    {   /* 0085e6ad INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x85e6adu; recomp_jump(c, 0x85e6b0u); return;
}
__attribute__((noinline)) void fn_0085e6b0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0xc0u));  /* 0085e6b0 MOV EBP,dword ptr [EBX + 0xc0] */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0085e6b6 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0085e6b9 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e6bbu; recomp_jump(c, 0x85e6ecu); return; }  /* 0085e6bb JE 0x85e6ec */
    c->eip = 0x85e6bbu; recomp_jump(c, 0x85e6bdu); return;
}
__attribute__((noinline)) void fn_0085e6bd(X86 *RECOMP_CTX c) {
    {   /* 0085e6bd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e6bfu; recomp_jump(c, 0x85e6dbu); return; }  /* 0085e6bf JE 0x85e6db */
    c->eip = 0x85e6bfu; recomp_jump(c, 0x85e6c1u); return;
}
__attribute__((noinline)) void fn_0085e6c1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085e6c1 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085e6c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e6c5 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e6cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e6c5u; recomp_jump(c, 0x85e6cbu); return;
}
__attribute__((noinline)) void fn_0085e6cb(X86 *RECOMP_CTX c) {
    {   /* 0085e6cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e6cdu; recomp_jump(c, 0x85e6dbu); return; }  /* 0085e6cd JNE 0x85e6db */
    c->eip = 0x85e6cdu; recomp_jump(c, 0x85e6cfu); return;
}
__attribute__((noinline)) void fn_0085e6cf(X86 *RECOMP_CTX c) {
    {   /* 0085e6cf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e6d1u; recomp_jump(c, 0x85e6dbu); return; }  /* 0085e6d1 JE 0x85e6db */
    c->eip = 0x85e6d1u; recomp_jump(c, 0x85e6d3u); return;
}
__attribute__((noinline)) void fn_0085e6d3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085e6d3 MOV EDX,dword ptr [EDI] */
    {   /* 0085e6d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085e6d7 MOV ECX,EDI */
    {   /* 0085e6d9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e6dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e6d9u; recomp_jump(c, 0x85e6dbu); return;
}
__attribute__((noinline)) void fn_0085e6db(X86 *RECOMP_CTX c) {
    {   /* 0085e6db TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[5]));  /* 0085e6dd MOV dword ptr [ESI + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x85e6e0u; recomp_jump(c, 0x85e6ecu); return; }  /* 0085e6e0 JE 0x85e6ec */
    c->eip = 0x85e6e0u; recomp_jump(c, 0x85e6e2u); return;
}
__attribute__((noinline)) void fn_0085e6e2(X86 *RECOMP_CTX c) {
    {   /* 0085e6e2 ADD EBP,0x4 */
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
    {   /* 0085e6e5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e6e6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85e6ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e6e6u; recomp_jump(c, 0x85e6ecu); return;
}
__attribute__((noinline)) void fn_0085e6ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0085e6ec MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 0085e6f0 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 0085e6f3 MOV EDI,dword ptr [ECX + 0x8] */
    {   /* 0085e6f6 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85e6f8u; recomp_jump(c, 0x85e717u); return; }  /* 0085e6f8 JE 0x85e717 */
    c->eip = 0x85e6f8u; recomp_jump(c, 0x85e6fau); return;
}
__attribute__((noinline)) void fn_0085e6fa(X86 *RECOMP_CTX c) {
    {   /* 0085e6fa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e6fcu; recomp_jump(c, 0x85e70au); return; }  /* 0085e6fc JE 0x85e70a */
    c->eip = 0x85e6fcu; recomp_jump(c, 0x85e6feu); return;
}
__attribute__((noinline)) void fn_0085e6fe(X86 *RECOMP_CTX c) {
    {   /* 0085e6fe DEC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x85e701u; recomp_jump(c, 0x85e70au); return; }  /* 0085e701 JNE 0x85e70a */
    c->eip = 0x85e701u; recomp_jump(c, 0x85e703u); return;
}
__attribute__((noinline)) void fn_0085e703(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0085e703 MOV ECX,ESI */
    {   /* 0085e705 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e70au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85e705u; recomp_jump(c, 0x85e70au); return;
}
__attribute__((noinline)) void fn_0085e70a(X86 *RECOMP_CTX c) {
    {   /* 0085e70a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[7];  /* 0085e70c MOV ESI,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0085e70e MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x85e712u; recomp_jump(c, 0x85e717u); return; }  /* 0085e712 JE 0x85e717 */
    c->eip = 0x85e712u; recomp_jump(c, 0x85e714u); return;
}
__attribute__((noinline)) void fn_0085e714(X86 *RECOMP_CTX c) {
    {   /* 0085e714 INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x85e714u; recomp_jump(c, 0x85e717u); return;
}
__attribute__((noinline)) void fn_0085e717(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f58cu);  /* 0085e717 MOV EAX,dword ptr [0xb4f58c] */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0085e71c MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0085e71f CMP EDI,EAX */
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
    c->r[5] = c->r[0];  /* 0085e721 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x85e723u; recomp_jump(c, 0x85e754u); return; }  /* 0085e723 JE 0x85e754 */
    c->eip = 0x85e723u; recomp_jump(c, 0x85e725u); return;
}
__attribute__((noinline)) void fn_0085e725(X86 *RECOMP_CTX c) {
    {   /* 0085e725 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e727u; recomp_jump(c, 0x85e743u); return; }  /* 0085e727 JE 0x85e743 */
    c->eip = 0x85e727u; recomp_jump(c, 0x85e729u); return;
}
__attribute__((noinline)) void fn_0085e729(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0085e729 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0085e72c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e72d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e733u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e72du; recomp_jump(c, 0x85e733u); return;
}
__attribute__((noinline)) void fn_0085e733(X86 *RECOMP_CTX c) {
    {   /* 0085e733 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e735u; recomp_jump(c, 0x85e743u); return; }  /* 0085e735 JNE 0x85e743 */
    c->eip = 0x85e735u; recomp_jump(c, 0x85e737u); return;
}
__attribute__((noinline)) void fn_0085e737(X86 *RECOMP_CTX c) {
    {   /* 0085e737 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e739u; recomp_jump(c, 0x85e743u); return; }  /* 0085e739 JE 0x85e743 */
    c->eip = 0x85e739u; recomp_jump(c, 0x85e73bu); return;
}
__attribute__((noinline)) void fn_0085e73b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085e73b MOV EAX,dword ptr [EDI] */
    {   /* 0085e73d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085e73f MOV ECX,EDI */
    {   /* 0085e741 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e743u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e741u; recomp_jump(c, 0x85e743u); return;
}
__attribute__((noinline)) void fn_0085e743(X86 *RECOMP_CTX c) {
    {   /* 0085e743 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[5]));  /* 0085e745 MOV dword ptr [ESI + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x85e748u; recomp_jump(c, 0x85e754u); return; }  /* 0085e748 JE 0x85e754 */
    c->eip = 0x85e748u; recomp_jump(c, 0x85e74au); return;
}
__attribute__((noinline)) void fn_0085e74a(X86 *RECOMP_CTX c) {
    {   /* 0085e74a ADD EBP,0x4 */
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
    {   /* 0085e74d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e74e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85e754u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e74eu; recomp_jump(c, 0x85e754u); return;
}
__attribute__((noinline)) void fn_0085e754(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x38u));  /* 0085e754 MOV EDX,dword ptr [EBX + 0x38] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0085e757 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0085e75b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e75c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 0085e75d LEA ECX,dword ptr [EBX + 0x40] */
    {   /* 0085e760 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e765u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x85e760u; recomp_jump(c, 0x85e765u); return;
}
__attribute__((noinline)) void fn_0085e765(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x38u));  /* 0085e765 MOV EAX,dword ptr [EBX + 0x38] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0085e768 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0085e76c INC EAX */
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
    wr32((c->r[3] + 0x38u), (uint32_t)(c->r[0]));  /* 0085e76d MOV dword ptr [EBX + 0x38],EAX */
    {   /* 0085e770 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x85e770u; recomp_jump(c, 0x85e771u); return;
}
__attribute__((noinline)) void fn_0085e771(X86 *RECOMP_CTX c) {
    {   /* 0085e771 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x0u));  /* 0085e773 MOV byte ptr [ESP + 0x30],0x0 */
    if (c->eflags_zf) { c->eip = 0x85e778u; recomp_jump(c, 0x85e786u); return; }  /* 0085e778 JE 0x85e786 */
    c->eip = 0x85e778u; recomp_jump(c, 0x85e77au); return;
}
__attribute__((noinline)) void fn_0085e77a(X86 *RECOMP_CTX c) {
    {   /* 0085e77a DEC dword ptr [ESI + 0x5c] */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x85e77du; recomp_jump(c, 0x85e786u); return; }  /* 0085e77d JNE 0x85e786 */
    c->eip = 0x85e77du; recomp_jump(c, 0x85e77fu); return;
}
__attribute__((noinline)) void fn_0085e77f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0085e77f MOV ECX,ESI */
    {   /* 0085e781 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e786u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85e781u; recomp_jump(c, 0x85e786u); return;
}
__attribute__((noinline)) void fn_0085e786(X86 *RECOMP_CTX c) {
    {   /* 0085e786 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 0085e788 MOV dword ptr [ESP + 0x30],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x85e790u; recomp_jump(c, 0x85e79eu); return; }  /* 0085e790 JE 0x85e79e */
    c->eip = 0x85e790u; recomp_jump(c, 0x85e792u); return;
}
__attribute__((noinline)) void fn_0085e792(X86 *RECOMP_CTX c) {
    {   /* 0085e792 DEC dword ptr [EDI + 0x60] */
        uint32_t ad_ = (c->r[7] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x85e795u; recomp_jump(c, 0x85e79eu); return; }  /* 0085e795 JNE 0x85e79e */
    c->eip = 0x85e795u; recomp_jump(c, 0x85e797u); return;
}
__attribute__((noinline)) void fn_0085e797(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0085e797 MOV ECX,EDI */
    {   /* 0085e799 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e79eu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x85e799u; recomp_jump(c, 0x85e79eu); return;
}
__attribute__((noinline)) void fn_0085e79e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0085e79e MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0085e7a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085e7a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085e7a4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085e7a6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085e7a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085e7ae ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0085e7b1 RET 0x1c */
}
__attribute__((noinline)) void fn_0085e7c0(X86 *RECOMP_CTX c) {
    {   /* 0085e7c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e7c2 PUSH 0x98e1a6 */
        uint32_t v_ = 0x98e1a6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085e7c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085e7cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085e7ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0085e7d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e7d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e7d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e7d8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e7d9 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e7db CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e7e0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85e7dbu; recomp_jump(c, 0x85e7e0u); return;
}
__attribute__((noinline)) void fn_0085e7e0(X86 *RECOMP_CTX c) {
    {   /* 0085e7e0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085e7e3 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0085e7e7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085e7e9 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0085e7eb MOV dword ptr [ESP + 0x18],EDI */
    if (c->eflags_zf) { c->eip = 0x85e7efu; recomp_jump(c, 0x85e7fau); return; }  /* 0085e7ef JE 0x85e7fa */
    c->eip = 0x85e7efu; recomp_jump(c, 0x85e7f1u); return;
}
__attribute__((noinline)) void fn_0085e7f1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0085e7f1 MOV ECX,EAX */
    {   /* 0085e7f3 CALL 0x852660 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e7f8u);
        recomp_call(c, 0x852660u);
    }
    c->eip = 0x85e7f3u; recomp_jump(c, 0x85e7f8u); return;
}
__attribute__((noinline)) void fn_0085e7f8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0085e7f8 MOV EDI,EAX */
    c->eip = 0x85e7f8u; recomp_jump(c, 0x85e7fau); return;
}
__attribute__((noinline)) void fn_0085e7fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f410u);  /* 0085e7fa MOV EAX,dword ptr [0xb4f410] */
    {   /* 0085e7ff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e801 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e803 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0085e804 MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 0085e80c CALL 0x6d5e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e811u);
        recomp_call(c, 0x6d5e10u);
    }
    c->eip = 0x85e80cu; recomp_jump(c, 0x85e811u); return;
}
__attribute__((noinline)) void fn_0085e811(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0085e811 MOV ESI,dword ptr [EDI] */
    c->r[3] = c->r[0];  /* 0085e813 MOV EBX,EAX */
    {   /* 0085e815 ADD ESP,0xc */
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
    {   /* 0085e818 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85e81au; recomp_jump(c, 0x85e84au); return; }  /* 0085e81a JE 0x85e84a */
    c->eip = 0x85e81au; recomp_jump(c, 0x85e81cu); return;
}
__attribute__((noinline)) void fn_0085e81c(X86 *RECOMP_CTX c) {
    {   /* 0085e81c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e81eu; recomp_jump(c, 0x85e83au); return; }  /* 0085e81e JE 0x85e83a */
    c->eip = 0x85e81eu; recomp_jump(c, 0x85e820u); return;
}
__attribute__((noinline)) void fn_0085e820(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0085e820 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0085e823 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e824 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e82au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e824u; recomp_jump(c, 0x85e82au); return;
}
__attribute__((noinline)) void fn_0085e82a(X86 *RECOMP_CTX c) {
    {   /* 0085e82a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e82cu; recomp_jump(c, 0x85e83au); return; }  /* 0085e82c JNE 0x85e83a */
    c->eip = 0x85e82cu; recomp_jump(c, 0x85e82eu); return;
}
__attribute__((noinline)) void fn_0085e82e(X86 *RECOMP_CTX c) {
    {   /* 0085e82e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e830u; recomp_jump(c, 0x85e83au); return; }  /* 0085e830 JE 0x85e83a */
    c->eip = 0x85e830u; recomp_jump(c, 0x85e832u); return;
}
__attribute__((noinline)) void fn_0085e832(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085e832 MOV EDX,dword ptr [ESI] */
    {   /* 0085e834 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085e836 MOV ECX,ESI */
    {   /* 0085e838 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e83au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e838u; recomp_jump(c, 0x85e83au); return;
}
__attribute__((noinline)) void fn_0085e83a(X86 *RECOMP_CTX c) {
    {   /* 0085e83a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0085e83c MOV dword ptr [EDI],EBX */
    if (c->eflags_zf) { c->eip = 0x85e83eu; recomp_jump(c, 0x85e84au); return; }  /* 0085e83e JE 0x85e84a */
    c->eip = 0x85e83eu; recomp_jump(c, 0x85e840u); return;
}
__attribute__((noinline)) void fn_0085e840(X86 *RECOMP_CTX c) {
    {   /* 0085e840 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085e843 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e844 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85e84au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e844u; recomp_jump(c, 0x85e84au); return;
}
__attribute__((noinline)) void fn_0085e84a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0085e84a MOV ECX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[1]);  /* 0085e84c MOV EAX,dword ptr [ECX] */
    {   /* 0085e84e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e850 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e852 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e854 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e856 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e858 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e85bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e858u; recomp_jump(c, 0x85e85bu); return;
}
__attribute__((noinline)) void fn_0085e85b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0085e85b MOV ECX,dword ptr [EDI] */
    c->r[2] = rd32(c->r[1]);  /* 0085e85d MOV EDX,dword ptr [ECX] */
    {   /* 0085e85f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e861 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e863 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e865 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e867 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e869 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e86cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e869u; recomp_jump(c, 0x85e86cu); return;
}
__attribute__((noinline)) void fn_0085e86c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0085e86c MOV ECX,dword ptr [EDI] */
    {   /* 0085e86e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e870u; recomp_jump(c, 0x85e88eu); return; }  /* 0085e870 JE 0x85e88e */
    c->eip = 0x85e870u; recomp_jump(c, 0x85e872u); return;
}
__attribute__((noinline)) void fn_0085e872(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0085e872 MOV EAX,dword ptr [ECX] */
    {   /* 0085e874 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e877u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e874u; recomp_jump(c, 0x85e877u); return;
}
__attribute__((noinline)) void fn_0085e877(X86 *RECOMP_CTX c) {
    {   /* 0085e877 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e879u; recomp_jump(c, 0x85e88eu); return; }  /* 0085e879 JE 0x85e88e */
    c->eip = 0x85e879u; recomp_jump(c, 0x85e87bu); return;
}
__attribute__((noinline)) void fn_0085e87b(X86 *RECOMP_CTX c) {
    c->eip = 0x85e87bu; recomp_jump(c, 0x85e880u); return;  /* 0085e87b JMP 0x85e880 */
}
__attribute__((noinline)) void fn_0085e880(X86 *RECOMP_CTX c) {
    {   /* 0085e880 CMP EAX,0xae7d38 */
        uint32_t a_ = c->r[0], b_ = 0xae7d38u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e885u; recomp_jump(c, 0x85e88eu); return; }  /* 0085e885 JE 0x85e88e */
    c->eip = 0x85e885u; recomp_jump(c, 0x85e887u); return;
}
__attribute__((noinline)) void fn_0085e887(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0085e887 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0085e88a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e88cu; recomp_jump(c, 0x85e880u); return; }  /* 0085e88c JNE 0x85e880 */
    c->eip = 0x85e88cu; recomp_jump(c, 0x85e88eu); return;
}
__attribute__((noinline)) void fn_0085e88e(X86 *RECOMP_CTX c) {
    {   /* 0085e88e PUSH 0xc4 */
        uint32_t v_ = 0xc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e893 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e898u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85e893u; recomp_jump(c, 0x85e898u); return;
}
__attribute__((noinline)) void fn_0085e898(X86 *RECOMP_CTX c) {
    {   /* 0085e898 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085e89b MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0085e89f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0085e8a1 MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x85e8a9u; recomp_jump(c, 0x85e8b6u); return; }  /* 0085e8a9 JE 0x85e8b6 */
    c->eip = 0x85e8a9u; recomp_jump(c, 0x85e8abu); return;
}
__attribute__((noinline)) void fn_0085e8ab(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0085e8ab MOV ECX,EAX */
    {   /* 0085e8ad CALL 0x85e3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85e8b2u);
        recomp_call(c, 0x85e3c0u);
    }
    c->eip = 0x85e8adu; recomp_jump(c, 0x85e8b2u); return;
}
__attribute__((noinline)) void fn_0085e8b2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0085e8b2 MOV ESI,EAX */
    c->eip = 0x85e8b4u; recomp_jump(c, 0x85e8b8u); return;  /* 0085e8b4 JMP 0x85e8b8 */
}
__attribute__((noinline)) void fn_0085e8b6(X86 *RECOMP_CTX c) {
    {   /* 0085e8b6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85e8b6u; recomp_jump(c, 0x85e8b8u); return;
}
__attribute__((noinline)) void fn_0085e8b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085e8b8 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0085e8ba MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0085e8bc MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0085e8c4 CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e8cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e8c4u; recomp_jump(c, 0x85e8cau); return;
}
__attribute__((noinline)) void fn_0085e8ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0085e8ca MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0085e8cc MOV ECX,ESI */
    {   /* 0085e8ce CALL dword ptr [EAX + 0xb0] */
        uint32_t t_ = rd32((c->r[0] + 0xb0u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e8d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e8ceu; recomp_jump(c, 0x85e8d4u); return;
}
__attribute__((noinline)) void fn_0085e8d4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085e8d4 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0085e8d6 MOV ECX,ESI */
    {   /* 0085e8d8 CALL dword ptr [EDX + 0xb4] */
        uint32_t t_ = rd32((c->r[2] + 0xb4u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e8deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e8d8u; recomp_jump(c, 0x85e8deu); return;
}
__attribute__((noinline)) void fn_0085e8de(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0085e8de MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 0085e8e1 CMP EBX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x85e8e3u; recomp_jump(c, 0x85e910u); return; }  /* 0085e8e3 JE 0x85e910 */
    c->eip = 0x85e8e3u; recomp_jump(c, 0x85e8e5u); return;
}
__attribute__((noinline)) void fn_0085e8e5(X86 *RECOMP_CTX c) {
    {   /* 0085e8e5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e8e7u; recomp_jump(c, 0x85e903u); return; }  /* 0085e8e7 JE 0x85e903 */
    c->eip = 0x85e8e7u; recomp_jump(c, 0x85e8e9u); return;
}
__attribute__((noinline)) void fn_0085e8e9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0085e8e9 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0085e8ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e8ed CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e8f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e8edu; recomp_jump(c, 0x85e8f3u); return;
}
__attribute__((noinline)) void fn_0085e8f3(X86 *RECOMP_CTX c) {
    {   /* 0085e8f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e8f5u; recomp_jump(c, 0x85e903u); return; }  /* 0085e8f5 JNE 0x85e903 */
    c->eip = 0x85e8f5u; recomp_jump(c, 0x85e8f7u); return;
}
__attribute__((noinline)) void fn_0085e8f7(X86 *RECOMP_CTX c) {
    {   /* 0085e8f7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e8f9u; recomp_jump(c, 0x85e903u); return; }  /* 0085e8f9 JE 0x85e903 */
    c->eip = 0x85e8f9u; recomp_jump(c, 0x85e8fbu); return;
}
__attribute__((noinline)) void fn_0085e8fb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0085e8fb MOV EDX,dword ptr [EBX] */
    {   /* 0085e8fd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085e8ff MOV ECX,EBX */
    {   /* 0085e901 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e903u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e901u; recomp_jump(c, 0x85e903u); return;
}
__attribute__((noinline)) void fn_0085e903(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[6]));  /* 0085e903 MOV dword ptr [EDI + 0x4],ESI */
    {   /* 0085e906 ADD ESI,0x4 */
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
    {   /* 0085e909 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e90a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85e910u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e90au; recomp_jump(c, 0x85e910u); return;
}
__attribute__((noinline)) void fn_0085e910(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0085e910 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[2] = rd32(c->r[7]);  /* 0085e913 MOV EDX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[1]);  /* 0085e915 MOV EAX,dword ptr [ECX] */
    {   /* 0085e917 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e918 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x85e91bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e918u; recomp_jump(c, 0x85e91bu); return;
}
__attribute__((noinline)) void fn_0085e91b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0085e91b MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = c->r[7];  /* 0085e91f MOV EAX,EDI */
    {   /* 0085e921 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085e922 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085e923 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085e924 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085e92b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085e92e RET */
}
__attribute__((noinline)) void fn_0085e930(X86 *RECOMP_CTX c) {
    {   /* 0085e930 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e932 PUSH 0x98e2c6 */
        uint32_t v_ = 0x98e2c6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085e937 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085e93d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085e93e MOV dword ptr FS:[0x0],ESP */
    {   /* 0085e945 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e946 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e947 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0085e948 MOV EBP,ECX */
    {   /* 0085e94a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e94b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0085e94c MOV dword ptr [ESP + 0x10],EBP */
    wr32(c->r[5], (uint32_t)(0xa58780u));  /* 0085e950 MOV dword ptr [EBP],0xa58780 */
    c->r[6] = rd32((c->r[5] + 0xe0u));  /* 0085e957 MOV ESI,dword ptr [EBP + 0xe0] */
    {   /* 0085e95d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = 0x3u;  /* 0085e95f MOV EBX,0x3 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0085e964 MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x85e968u; recomp_jump(c, 0x85e98eu); return; }  /* 0085e968 JE 0x85e98e */
    c->eip = 0x85e968u; recomp_jump(c, 0x85e96au); return;
}
__attribute__((noinline)) void fn_0085e96a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0085e96a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0085e96d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e96e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e974u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e96eu; recomp_jump(c, 0x85e974u); return;
}
__attribute__((noinline)) void fn_0085e974(X86 *RECOMP_CTX c) {
    {   /* 0085e974 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e976u; recomp_jump(c, 0x85e984u); return; }  /* 0085e976 JNE 0x85e984 */
    c->eip = 0x85e976u; recomp_jump(c, 0x85e978u); return;
}
__attribute__((noinline)) void fn_0085e978(X86 *RECOMP_CTX c) {
    {   /* 0085e978 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e97au; recomp_jump(c, 0x85e984u); return; }  /* 0085e97a JE 0x85e984 */
    c->eip = 0x85e97au; recomp_jump(c, 0x85e97cu); return;
}
__attribute__((noinline)) void fn_0085e97c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085e97c MOV EDX,dword ptr [ESI] */
    {   /* 0085e97e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085e980 MOV ECX,ESI */
    {   /* 0085e982 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e984u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e982u; recomp_jump(c, 0x85e984u); return;
}
__attribute__((noinline)) void fn_0085e984(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xe0u), (uint32_t)(0x0u));  /* 0085e984 MOV dword ptr [EBP + 0xe0],0x0 */
    c->eip = 0x85e984u; recomp_jump(c, 0x85e98eu); return;
}
__attribute__((noinline)) void fn_0085e98e(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[5] + 0xa0u);  /* 0085e98e LEA EDI,dword ptr [EBP + 0xa0] */
    c->eip = 0x85e98eu; recomp_jump(c, 0x85e994u); return;
}
__attribute__((noinline)) void fn_0085e994(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xfffffff4u));  /* 0085e994 MOV ESI,dword ptr [EDI + -0xc] */
    {   /* 0085e997 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e999u; recomp_jump(c, 0x85e9bcu); return; }  /* 0085e999 JE 0x85e9bc */
    c->eip = 0x85e999u; recomp_jump(c, 0x85e99bu); return;
}
__attribute__((noinline)) void fn_0085e99b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0085e99b LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0085e99e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e99f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e9a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e99fu; recomp_jump(c, 0x85e9a5u); return;
}
__attribute__((noinline)) void fn_0085e9a5(X86 *RECOMP_CTX c) {
    {   /* 0085e9a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e9a7u; recomp_jump(c, 0x85e9b5u); return; }  /* 0085e9a7 JNE 0x85e9b5 */
    c->eip = 0x85e9a7u; recomp_jump(c, 0x85e9a9u); return;
}
__attribute__((noinline)) void fn_0085e9a9(X86 *RECOMP_CTX c) {
    {   /* 0085e9a9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e9abu; recomp_jump(c, 0x85e9b5u); return; }  /* 0085e9ab JE 0x85e9b5 */
    c->eip = 0x85e9abu; recomp_jump(c, 0x85e9adu); return;
}
__attribute__((noinline)) void fn_0085e9ad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085e9ad MOV EDX,dword ptr [ESI] */
    {   /* 0085e9af PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085e9b1 MOV ECX,ESI */
    {   /* 0085e9b3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e9b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e9b3u; recomp_jump(c, 0x85e9b5u); return;
}
__attribute__((noinline)) void fn_0085e9b5(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xfffffff4u), (uint32_t)(0x0u));  /* 0085e9b5 MOV dword ptr [EDI + -0xc],0x0 */
    c->eip = 0x85e9b5u; recomp_jump(c, 0x85e9bcu); return;
}
__attribute__((noinline)) void fn_0085e9bc(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0085e9bc MOV ESI,dword ptr [EDI] */
    {   /* 0085e9be TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e9c0u; recomp_jump(c, 0x85e9e2u); return; }  /* 0085e9c0 JE 0x85e9e2 */
    c->eip = 0x85e9c0u; recomp_jump(c, 0x85e9c2u); return;
}
__attribute__((noinline)) void fn_0085e9c2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0085e9c2 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0085e9c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e9c6 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85e9ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e9c6u; recomp_jump(c, 0x85e9ccu); return;
}
__attribute__((noinline)) void fn_0085e9cc(X86 *RECOMP_CTX c) {
    {   /* 0085e9cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85e9ceu; recomp_jump(c, 0x85e9dcu); return; }  /* 0085e9ce JNE 0x85e9dc */
    c->eip = 0x85e9ceu; recomp_jump(c, 0x85e9d0u); return;
}
__attribute__((noinline)) void fn_0085e9d0(X86 *RECOMP_CTX c) {
    {   /* 0085e9d0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85e9d2u; recomp_jump(c, 0x85e9dcu); return; }  /* 0085e9d2 JE 0x85e9dc */
    c->eip = 0x85e9d2u; recomp_jump(c, 0x85e9d4u); return;
}
__attribute__((noinline)) void fn_0085e9d4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085e9d4 MOV EDX,dword ptr [ESI] */
    {   /* 0085e9d6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085e9d8 MOV ECX,ESI */
    {   /* 0085e9da CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85e9dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e9dau; recomp_jump(c, 0x85e9dcu); return;
}
__attribute__((noinline)) void fn_0085e9dc(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0085e9dc MOV dword ptr [EDI],0x0 */
    c->eip = 0x85e9dcu; recomp_jump(c, 0x85e9e2u); return;
}
__attribute__((noinline)) void fn_0085e9e2(X86 *RECOMP_CTX c) {
    {   /* 0085e9e2 ADD EDI,0x4 */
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
    {   /* 0085e9e5 DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x85e9e6u; recomp_jump(c, 0x85e994u); return; }  /* 0085e9e6 JNE 0x85e994 */
    c->eip = 0x85e9e6u; recomp_jump(c, 0x85e9e8u); return;
}
__attribute__((noinline)) void fn_0085e9e8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xe0u));  /* 0085e9e8 MOV ESI,dword ptr [EBP + 0xe0] */
    {   /* 0085e9ee TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x2u));  /* 0085e9f0 MOV byte ptr [ESP + 0x1c],0x2 */
    if (c->eflags_zf) { c->eip = 0x85e9f5u; recomp_jump(c, 0x85ea11u); return; }  /* 0085e9f5 JE 0x85ea11 */
    c->eip = 0x85e9f5u; recomp_jump(c, 0x85e9f7u); return;
}
__attribute__((noinline)) void fn_0085e9f7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0085e9f7 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0085e9fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085e9fb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85ea01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85e9fbu; recomp_jump(c, 0x85ea01u); return;
}
__attribute__((noinline)) void fn_0085ea01(X86 *RECOMP_CTX c) {
    {   /* 0085ea01 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85ea03u; recomp_jump(c, 0x85ea11u); return; }  /* 0085ea03 JNE 0x85ea11 */
    c->eip = 0x85ea03u; recomp_jump(c, 0x85ea05u); return;
}
__attribute__((noinline)) void fn_0085ea05(X86 *RECOMP_CTX c) {
    {   /* 0085ea05 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85ea07u; recomp_jump(c, 0x85ea11u); return; }  /* 0085ea07 JE 0x85ea11 */
    c->eip = 0x85ea07u; recomp_jump(c, 0x85ea09u); return;
}
__attribute__((noinline)) void fn_0085ea09(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085ea09 MOV EDX,dword ptr [ESI] */
    {   /* 0085ea0b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085ea0d MOV ECX,ESI */
    {   /* 0085ea0f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85ea11u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ea0fu; recomp_jump(c, 0x85ea11u); return;
}
__attribute__((noinline)) void fn_0085ea11(X86 *RECOMP_CTX c) {
    {   /* 0085ea11 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ea16 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ea18 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xa0u);  /* 0085ea1a LEA EAX,dword ptr [EBP + 0xa0] */
    {   /* 0085ea20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x1u));  /* 0085ea21 MOV byte ptr [ESP + 0x2c],0x1 */
    {   /* 0085ea26 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x85ea2bu);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x85ea26u; recomp_jump(c, 0x85ea2bu); return;
}
__attribute__((noinline)) void fn_0085ea2b(X86 *RECOMP_CTX c) {
    {   /* 0085ea2b PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ea30 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ea32 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0x94u);  /* 0085ea34 LEA EAX,dword ptr [EBP + 0x94] */
    {   /* 0085ea3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x0u));  /* 0085ea3b MOV byte ptr [ESP + 0x2c],0x0 */
    {   /* 0085ea40 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x85ea45u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x85ea40u; recomp_jump(c, 0x85ea45u); return;
}
__attribute__((noinline)) void fn_0085ea45(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0085ea45 MOV ECX,EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0085ea47 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0085ea4f CALL 0x8bc510 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ea54u);
        recomp_call(c, 0x8bc510u);
    }
    c->eip = 0x85ea4fu; recomp_jump(c, 0x85ea54u); return;
}
__attribute__((noinline)) void fn_0085ea54(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0085ea54 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0085ea58 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085ea59 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085ea5a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0085ea5b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085ea5c MOV dword ptr FS:[0x0],ECX */
    {   /* 0085ea63 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085ea66 RET */
}
__attribute__((noinline)) void fn_0085ea70(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f368u)) & 0xffu);  /* 0085ea70 MOV AL,byte ptr [0xb4f368] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085ea75 RET */
}
__attribute__((noinline)) void fn_0085ea80(X86 *RECOMP_CTX c) {
    {   /* 0085ea80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ea82 PUSH 0x98e2e6 */
        uint32_t v_ = 0x98e2e6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085ea87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085ea8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085ea8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0085ea95 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ea96 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ea97 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085ea98 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0085ea9a MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0085ea9d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085ea9f CMP EAX,EBX */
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
    {   /* 0085eaa1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x85eaa2u; recomp_jump(c, 0x85eb5bu); return; }  /* 0085eaa2 JNE 0x85eb5b */
    c->eip = 0x85eaa2u; recomp_jump(c, 0x85eaa8u); return;
}
__attribute__((noinline)) void fn_0085eaa8(X86 *RECOMP_CTX c) {
    {   /* 0085eaa8 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eaaa CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85eaafu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85eaaau; recomp_jump(c, 0x85eaafu); return;
}
__attribute__((noinline)) void fn_0085eaaf(X86 *RECOMP_CTX c) {
    {   /* 0085eaaf ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085eab2 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0085eab6 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0085eab8 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x85eabcu; recomp_jump(c, 0x85eacbu); return; }  /* 0085eabc JE 0x85eacb */
    c->eip = 0x85eabcu; recomp_jump(c, 0x85eabeu); return;
}
__attribute__((noinline)) void fn_0085eabe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0085eabe MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0085eac1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0085eac2 MOV ECX,EAX */
    {   /* 0085eac4 CALL 0x8b7b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x85eac9u);
        recomp_call(c, 0x8b7b30u);
    }
    c->eip = 0x85eac4u; recomp_jump(c, 0x85eac9u); return;
}
__attribute__((noinline)) void fn_0085eac9(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0085eac9 MOV EBX,EAX */
    c->eip = 0x85eac9u; recomp_jump(c, 0x85eacbu); return;
}
__attribute__((noinline)) void fn_0085eacb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x2cu));  /* 0085eacb MOV EDI,dword ptr [ESI + 0x2c] */
    {   /* 0085eace CMP EDI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0085ead0 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x85ead8u; recomp_jump(c, 0x85eb09u); return; }  /* 0085ead8 JE 0x85eb09 */
    c->eip = 0x85ead8u; recomp_jump(c, 0x85eadau); return;
}
__attribute__((noinline)) void fn_0085eada(X86 *RECOMP_CTX c) {
    {   /* 0085eada TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85eadcu; recomp_jump(c, 0x85eaf8u); return; }  /* 0085eadc JE 0x85eaf8 */
    c->eip = 0x85eadcu; recomp_jump(c, 0x85eadeu); return;
}
__attribute__((noinline)) void fn_0085eade(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0085eade LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0085eae1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eae2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85eae8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85eae2u; recomp_jump(c, 0x85eae8u); return;
}
__attribute__((noinline)) void fn_0085eae8(X86 *RECOMP_CTX c) {
    {   /* 0085eae8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85eaeau; recomp_jump(c, 0x85eaf8u); return; }  /* 0085eaea JNE 0x85eaf8 */
    c->eip = 0x85eaeau; recomp_jump(c, 0x85eaecu); return;
}
__attribute__((noinline)) void fn_0085eaec(X86 *RECOMP_CTX c) {
    {   /* 0085eaec TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85eaeeu; recomp_jump(c, 0x85eaf8u); return; }  /* 0085eaee JE 0x85eaf8 */
    c->eip = 0x85eaeeu; recomp_jump(c, 0x85eaf0u); return;
}
__attribute__((noinline)) void fn_0085eaf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085eaf0 MOV EAX,dword ptr [EDI] */
    {   /* 0085eaf2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085eaf4 MOV ECX,EDI */
    {   /* 0085eaf6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85eaf8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85eaf6u; recomp_jump(c, 0x85eaf8u); return;
}
__attribute__((noinline)) void fn_0085eaf8(X86 *RECOMP_CTX c) {
    {   /* 0085eaf8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 0085eafa MOV dword ptr [ESI + 0x2c],EBX */
    if (c->eflags_zf) { c->eip = 0x85eafdu; recomp_jump(c, 0x85eb09u); return; }  /* 0085eafd JE 0x85eb09 */
    c->eip = 0x85eafdu; recomp_jump(c, 0x85eaffu); return;
}
__attribute__((noinline)) void fn_0085eaff(X86 *RECOMP_CTX c) {
    {   /* 0085eaff ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085eb02 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb03 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85eb09u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85eb03u; recomp_jump(c, 0x85eb09u); return;
}
__attribute__((noinline)) void fn_0085eb09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0085eb09 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0085eb0c MOV EDX,dword ptr [ECX] */
    {   /* 0085eb0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb10 PUSH 0xad2134 */
        uint32_t v_ = 0xad2134u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb15 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb17 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb19 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb1e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb24 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb29 PUSH 0xa58878 */
        uint32_t v_ = 0xa58878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb2e CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x85eb31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85eb2eu; recomp_jump(c, 0x85eb31u); return;
}
__attribute__((noinline)) void fn_0085eb31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0085eb31 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[0] = rd32(c->r[1]);  /* 0085eb34 MOV EAX,dword ptr [ECX] */
    {   /* 0085eb36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0xd0u);  /* 0085eb38 LEA EDX,dword ptr [ESI + 0xd0] */
    {   /* 0085eb3e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb3f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb41 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb43 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb48 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb4a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb4c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb4e PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb53 PUSH 0xa5886c */
        uint32_t v_ = 0xa5886cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb58 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x85eb5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85eb58u; recomp_jump(c, 0x85eb5bu); return;
}
__attribute__((noinline)) void fn_0085eb5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0085eb5b MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0085eb5e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85eb60u; recomp_jump(c, 0x85ec73u); return; }  /* 0085eb60 JNE 0x85ec73 */
    c->eip = 0x85eb60u; recomp_jump(c, 0x85eb66u); return;
}
__attribute__((noinline)) void fn_0085eb66(X86 *RECOMP_CTX c) {
    {   /* 0085eb66 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eb68 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85eb6du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85eb68u; recomp_jump(c, 0x85eb6du); return;
}
__attribute__((noinline)) void fn_0085eb6d(X86 *RECOMP_CTX c) {
    {   /* 0085eb6d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085eb70 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0085eb74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0085eb76 MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x85eb7eu; recomp_jump(c, 0x85eb8fu); return; }  /* 0085eb7e JE 0x85eb8f */
    c->eip = 0x85eb7eu; recomp_jump(c, 0x85eb80u); return;
}
__attribute__((noinline)) void fn_0085eb80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0085eb80 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0085eb83 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0085eb84 MOV ECX,EAX */
    {   /* 0085eb86 CALL 0x8b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85eb8bu);
        recomp_call(c, 0x8b5ec0u);
    }
    c->eip = 0x85eb86u; recomp_jump(c, 0x85eb8bu); return;
}
__attribute__((noinline)) void fn_0085eb8b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0085eb8b MOV EBX,EAX */
    c->eip = 0x85eb8du; recomp_jump(c, 0x85eb91u); return;  /* 0085eb8d JMP 0x85eb91 */
}
__attribute__((noinline)) void fn_0085eb8f(X86 *RECOMP_CTX c) {
    {   /* 0085eb8f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85eb8fu; recomp_jump(c, 0x85eb91u); return;
}
__attribute__((noinline)) void fn_0085eb91(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x30u));  /* 0085eb91 MOV EDI,dword ptr [ESI + 0x30] */
    {   /* 0085eb94 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0085eb96 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x85eb9eu; recomp_jump(c, 0x85ebcfu); return; }  /* 0085eb9e JE 0x85ebcf */
    c->eip = 0x85eb9eu; recomp_jump(c, 0x85eba0u); return;
}
__attribute__((noinline)) void fn_0085eba0(X86 *RECOMP_CTX c) {
    {   /* 0085eba0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85eba2u; recomp_jump(c, 0x85ebbeu); return; }  /* 0085eba2 JE 0x85ebbe */
    c->eip = 0x85eba2u; recomp_jump(c, 0x85eba4u); return;
}
__attribute__((noinline)) void fn_0085eba4(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0085eba4 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0085eba7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eba8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85ebaeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85eba8u; recomp_jump(c, 0x85ebaeu); return;
}
__attribute__((noinline)) void fn_0085ebae(X86 *RECOMP_CTX c) {
    {   /* 0085ebae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85ebb0u; recomp_jump(c, 0x85ebbeu); return; }  /* 0085ebb0 JNE 0x85ebbe */
    c->eip = 0x85ebb0u; recomp_jump(c, 0x85ebb2u); return;
}
__attribute__((noinline)) void fn_0085ebb2(X86 *RECOMP_CTX c) {
    {   /* 0085ebb2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85ebb4u; recomp_jump(c, 0x85ebbeu); return; }  /* 0085ebb4 JE 0x85ebbe */
    c->eip = 0x85ebb4u; recomp_jump(c, 0x85ebb6u); return;
}
__attribute__((noinline)) void fn_0085ebb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085ebb6 MOV EAX,dword ptr [EDI] */
    {   /* 0085ebb8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085ebba MOV ECX,EDI */
    {   /* 0085ebbc CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85ebbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ebbcu; recomp_jump(c, 0x85ebbeu); return;
}
__attribute__((noinline)) void fn_0085ebbe(X86 *RECOMP_CTX c) {
    {   /* 0085ebbe TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[3]));  /* 0085ebc0 MOV dword ptr [ESI + 0x30],EBX */
    if (c->eflags_zf) { c->eip = 0x85ebc3u; recomp_jump(c, 0x85ebcfu); return; }  /* 0085ebc3 JE 0x85ebcf */
    c->eip = 0x85ebc3u; recomp_jump(c, 0x85ebc5u); return;
}
__attribute__((noinline)) void fn_0085ebc5(X86 *RECOMP_CTX c) {
    {   /* 0085ebc5 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085ebc8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebc9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85ebcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ebc9u; recomp_jump(c, 0x85ebcfu); return;
}
__attribute__((noinline)) void fn_0085ebcf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0085ebcf MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0085ebd2 MOV EDX,dword ptr [ECX] */
    {   /* 0085ebd4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0xb0u);  /* 0085ebd6 LEA EAX,dword ptr [ESI + 0xb0] */
    {   /* 0085ebdc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebdd PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebdf PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebe1 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebe6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebe8 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebec PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebf1 PUSH 0xa58858 */
        uint32_t v_ = 0xa58858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ebf6 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x85ebf9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ebf6u; recomp_jump(c, 0x85ebf9u); return;
}
__attribute__((noinline)) void fn_0085ebf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0085ebf9 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0085ebfc MOV EDX,dword ptr [ECX] */
    {   /* 0085ebfe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0xc0u);  /* 0085ec00 LEA EAX,dword ptr [ESI + 0xc0] */
    {   /* 0085ec06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec07 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec09 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec0b PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec12 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec14 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec16 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec1b PUSH 0xa58844 */
        uint32_t v_ = 0xa58844u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec20 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x85ec23u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ec20u; recomp_jump(c, 0x85ec23u); return;
}
__attribute__((noinline)) void fn_0085ec23(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0085ec23 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0085ec26 MOV EDX,dword ptr [ECX] */
    {   /* 0085ec28 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec2a PUSH 0xad2144 */
        uint32_t v_ = 0xad2144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec2f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec31 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec33 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec38 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec3a PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec3c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec3e PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec43 PUSH 0xa58720 */
        uint32_t v_ = 0xa58720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec48 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x85ec4bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ec48u; recomp_jump(c, 0x85ec4bu); return;
}
__attribute__((noinline)) void fn_0085ec4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0085ec4b MOV ECX,dword ptr [ESI + 0x30] */
    c->r[0] = rd32(c->r[1]);  /* 0085ec4e MOV EAX,dword ptr [ECX] */
    {   /* 0085ec50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec52 PUSH 0xad2154 */
        uint32_t v_ = 0xad2154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec57 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec59 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec5b PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec60 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec62 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec64 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec66 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec6b PUSH 0xa58838 */
        uint32_t v_ = 0xa58838u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ec70 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x85ec73u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ec70u; recomp_jump(c, 0x85ec73u); return;
}
__attribute__((noinline)) void fn_0085ec73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0085ec73 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0085ec77 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085ec78 MOV ECX,ESI */
    {   /* 0085ec7a CALL 0x6df8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ec7fu);
        recomp_call(c, 0x6df8a0u);
    }
    c->eip = 0x85ec7au; recomp_jump(c, 0x85ec7fu); return;
}
__attribute__((noinline)) void fn_0085ec7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0085ec7f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0085ec83 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085ec84 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085ec85 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085ec86 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085ec8d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0085ec90 RET 0x4 */
}
__attribute__((noinline)) void fn_0085eca0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xacu));  /* 0085eca0 MOV EAX,dword ptr [ECX + 0xac] */
    {   /* 0085eca6 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85eca9u; recomp_jump(c, 0x85ed81u); return; }  /* 0085eca9 JGE 0x85ed81 */
    c->eip = 0x85eca9u; recomp_jump(c, 0x85ecafu); return;
}
__attribute__((noinline)) void fn_0085ecaf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad2058u));  /* 0085ecaf FLD float ptr [0xad2058] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0085ecb5 SHL EAX,0x4 */
    {   /* 0085ecb8 FMUL float ptr [EAX + 0xad2060] */
        double v_ = (double)rdf32((c->r[0] + 0xad2060u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0085ecbe FSTP float ptr [ECX + 0xb0] */
        wrf32((c->r[1] + 0xb0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 0085ecc4 MOV EDX,dword ptr [ECX + 0xac] */
    fpush(c, (double)rdf32(0xad2058u));  /* 0085ecca FLD float ptr [0xad2058] */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0085ecd0 SHL EDX,0x4 */
    {   /* 0085ecd3 FMUL float ptr [EDX + 0xad20c0] */
        double v_ = (double)rdf32((c->r[2] + 0xad20c0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0085ecd9 FSTP float ptr [ECX + 0xc0] */
        wrf32((c->r[1] + 0xc0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[1] + 0xacu));  /* 0085ecdf MOV EAX,dword ptr [ECX + 0xac] */
    fpush(c, (double)rdf32(0xad2058u));  /* 0085ece5 FLD float ptr [0xad2058] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0085eceb SHL EAX,0x4 */
    {   /* 0085ecee FMUL float ptr [EAX + 0xad2064] */
        double v_ = (double)rdf32((c->r[0] + 0xad2064u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0085ecf4 FSTP float ptr [ECX + 0xb4] */
        wrf32((c->r[1] + 0xb4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 0085ecfa MOV EDX,dword ptr [ECX + 0xac] */
    fpush(c, (double)rdf32(0xad2058u));  /* 0085ed00 FLD float ptr [0xad2058] */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0085ed06 SHL EDX,0x4 */
    {   /* 0085ed09 FMUL float ptr [EDX + 0xad20c4] */
        double v_ = (double)rdf32((c->r[2] + 0xad20c4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0085ed0f FSTP float ptr [ECX + 0xc4] */
        wrf32((c->r[1] + 0xc4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[1] + 0xacu));  /* 0085ed15 MOV EAX,dword ptr [ECX + 0xac] */
    fpush(c, (double)rdf32(0xad2058u));  /* 0085ed1b FLD float ptr [0xad2058] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0085ed21 SHL EAX,0x4 */
    {   /* 0085ed24 FMUL float ptr [EAX + 0xad2068] */
        double v_ = (double)rdf32((c->r[0] + 0xad2068u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0085ed2a FSTP float ptr [ECX + 0xb8] */
        wrf32((c->r[1] + 0xb8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 0085ed30 MOV EDX,dword ptr [ECX + 0xac] */
    fpush(c, (double)rdf32(0xad2058u));  /* 0085ed36 FLD float ptr [0xad2058] */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0085ed3c SHL EDX,0x4 */
    {   /* 0085ed3f FMUL float ptr [EDX + 0xad20c8] */
        double v_ = (double)rdf32((c->r[2] + 0xad20c8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0085ed45 FSTP float ptr [ECX + 0xc8] */
        wrf32((c->r[1] + 0xc8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[1] + 0xacu));  /* 0085ed4b MOV EAX,dword ptr [ECX + 0xac] */
    fpush(c, (double)rdf32(0xad2058u));  /* 0085ed51 FLD float ptr [0xad2058] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0085ed57 SHL EAX,0x4 */
    {   /* 0085ed5a FMUL float ptr [EAX + 0xad206c] */
        double v_ = (double)rdf32((c->r[0] + 0xad206cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0085ed60 FSTP float ptr [ECX + 0xbc] */
        wrf32((c->r[1] + 0xbcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 0085ed66 MOV EDX,dword ptr [ECX + 0xac] */
    fpush(c, (double)rdf32(0xad2058u));  /* 0085ed6c FLD float ptr [0xad2058] */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0085ed72 SHL EDX,0x4 */
    {   /* 0085ed75 FMUL float ptr [EDX + 0xad20cc] */
        double v_ = (double)rdf32((c->r[2] + 0xad20ccu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0085ed7b FSTP float ptr [ECX + 0xcc] */
        wrf32((c->r[1] + 0xccu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x85ed7bu; recomp_jump(c, 0x85ed81u); return;
}
__attribute__((noinline)) void fn_0085ed81(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0085ed81 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[1] + 0x18u));  /* 0085ed85 MOV ECX,dword ptr [ECX + 0x18] */
    c->r[2] = rd32((c->r[2] + 0x28u));  /* 0085ed88 MOV EDX,dword ptr [EDX + 0x28] */
    c->r[0] = rd32(c->r[1]);  /* 0085ed8b MOV EAX,dword ptr [ECX] */
    {   /* 0085ed8d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ed8e CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x85ed91u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ed8eu; recomp_jump(c, 0x85ed91u); return;
}
__attribute__((noinline)) void fn_0085ed91(X86 *RECOMP_CTX c) {
    {   /* 0085ed91 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0085ed93 RET 0x1c */
}
__attribute__((noinline)) void fn_0085eda0(X86 *RECOMP_CTX c) {
    {   /* 0085eda0 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[0] = rd32(0xb4f410u);  /* 0085eda3 MOV EAX,dword ptr [0xb4f410] */
    {   /* 0085eda8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eda9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085edaa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085edab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085edac PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085edae MOV ESI,ECX */
    c->r[1] = rd32(0xb4f248u);  /* 0085edb0 MOV ECX,dword ptr [0xb4f248] */
    {   /* 0085edb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085edb7 CALL 0x86d150 */
        c->r[4] -= 4; wr32(c->r[4], 0x85edbcu);
        recomp_call(c, 0x86d150u);
    }
    c->eip = 0x85edb7u; recomp_jump(c, 0x85edbcu); return;
}
__attribute__((noinline)) void fn_0085edbc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f410u);  /* 0085edbc MOV ECX,dword ptr [0xb4f410] */
    {   /* 0085edc2 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 0085edc4 MOV EBP,EAX */
    {   /* 0085edc6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb4f248u);  /* 0085edc7 MOV ECX,dword ptr [0xb4f248] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 0085edcd MOV dword ptr [ESP + 0x28],EBP */
    {   /* 0085edd1 CALL 0x86d150 */
        c->r[4] -= 4; wr32(c->r[4], 0x85edd6u);
        recomp_call(c, 0x86d150u);
    }
    c->eip = 0x85edd1u; recomp_jump(c, 0x85edd6u); return;
}
__attribute__((noinline)) void fn_0085edd6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085edd6 MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 0085eddc MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0085edde MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0085ede2 CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85ede5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ede2u; recomp_jump(c, 0x85ede5u); return;
}
__attribute__((noinline)) void fn_0085ede5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x3cu));  /* 0085ede5 MOV EBX,dword ptr [ESP + 0x3c] */
    c->r[7] = c->r[0];  /* 0085ede9 MOV EDI,EAX */
    c->r[0] = rd32(c->r[3]);  /* 0085edeb MOV EAX,dword ptr [EBX] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0085eded MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0085edf0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85edf2u; recomp_jump(c, 0x85edffu); return; }  /* 0085edf2 JE 0x85edff */
    c->eip = 0x85edf2u; recomp_jump(c, 0x85edf4u); return;
}
__attribute__((noinline)) void fn_0085edf4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0085edf4 MOV EAX,dword ptr [ECX] */
    {   /* 0085edf6 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85edf9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85edf6u; recomp_jump(c, 0x85edf9u); return;
}
__attribute__((noinline)) void fn_0085edf9(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0085edf9 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x85edfdu; recomp_jump(c, 0x85ee07u); return;  /* 0085edfd JMP 0x85ee07 */
}
__attribute__((noinline)) void fn_0085edff(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0085edff MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x85edffu; recomp_jump(c, 0x85ee07u); return;
}
__attribute__((noinline)) void fn_0085ee07(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085ee07 MOV EDX,dword ptr [EDI] */
    {   /* 0085ee09 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085ee0b MOV ECX,EDI */
    {   /* 0085ee0d CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85ee10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ee0du; recomp_jump(c, 0x85ee10u); return;
}
__attribute__((noinline)) void fn_0085ee10(X86 *RECOMP_CTX c) {
    {   /* 0085ee10 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0085ee12 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0085ee16 FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85ee1au; recomp_jump(c, 0x85ee22u); return; }  /* 0085ee1a JGE 0x85ee22 */
    c->eip = 0x85ee1au; recomp_jump(c, 0x85ee1cu); return;
}
__attribute__((noinline)) void fn_0085ee1c(X86 *RECOMP_CTX c) {
    {   /* 0085ee1c FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85ee1cu; recomp_jump(c, 0x85ee22u); return;
}
__attribute__((noinline)) void fn_0085ee22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0085ee22 MOV EAX,dword ptr [ESP + 0x14] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0085ee26 FILD dword ptr [ESP + 0x14] */
    {   /* 0085ee2a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85ee2cu; recomp_jump(c, 0x85ee34u); return; }  /* 0085ee2c JGE 0x85ee34 */
    c->eip = 0x85ee2cu; recomp_jump(c, 0x85ee2eu); return;
}
__attribute__((noinline)) void fn_0085ee2e(X86 *RECOMP_CTX c) {
    {   /* 0085ee2e FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85ee2eu; recomp_jump(c, 0x85ee34u); return;
}
__attribute__((noinline)) void fn_0085ee34(X86 *RECOMP_CTX c) {
    {   /* 0085ee34 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[1] = rd32(0xae8000u);  /* 0085ee36 MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 0085ee3c MOV EDX,dword ptr [ECX] */
    {   /* 0085ee3e FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0085ee42 CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x85ee45u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ee42u; recomp_jump(c, 0x85ee45u); return;
}
__attribute__((noinline)) void fn_0085ee45(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0085ee45 MOV EDI,EAX */
    c->r[0] = rd32(c->r[3]);  /* 0085ee47 MOV EAX,dword ptr [EBX] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0085ee49 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0085ee4c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85ee4eu; recomp_jump(c, 0x85ee59u); return; }  /* 0085ee4e JE 0x85ee59 */
    c->eip = 0x85ee4eu; recomp_jump(c, 0x85ee50u); return;
}
__attribute__((noinline)) void fn_0085ee50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0085ee50 MOV EAX,dword ptr [ECX] */
    {   /* 0085ee52 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85ee55u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ee52u; recomp_jump(c, 0x85ee55u); return;
}
__attribute__((noinline)) void fn_0085ee55(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0085ee55 MOV EBX,EAX */
    c->eip = 0x85ee57u; recomp_jump(c, 0x85ee5bu); return;  /* 0085ee57 JMP 0x85ee5b */
}
__attribute__((noinline)) void fn_0085ee59(X86 *RECOMP_CTX c) {
    {   /* 0085ee59 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85ee59u; recomp_jump(c, 0x85ee5bu); return;
}
__attribute__((noinline)) void fn_0085ee5b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085ee5b MOV EDX,dword ptr [EDI] */
    {   /* 0085ee5d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085ee5f MOV ECX,EDI */
    {   /* 0085ee61 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85ee64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ee61u; recomp_jump(c, 0x85ee64u); return;
}
__attribute__((noinline)) void fn_0085ee64(X86 *RECOMP_CTX c) {
    {   /* 0085ee64 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0085ee66 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0085ee6a FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85ee6eu; recomp_jump(c, 0x85ee76u); return; }  /* 0085ee6e JGE 0x85ee76 */
    c->eip = 0x85ee6eu; recomp_jump(c, 0x85ee70u); return;
}
__attribute__((noinline)) void fn_0085ee70(X86 *RECOMP_CTX c) {
    {   /* 0085ee70 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85ee70u; recomp_jump(c, 0x85ee76u); return;
}
__attribute__((noinline)) void fn_0085ee76(X86 *RECOMP_CTX c) {
    {   /* 0085ee76 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0085ee78 MOV dword ptr [ESP + 0x1c],EBX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0085ee7c FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x85ee80u; recomp_jump(c, 0x85ee88u); return; }  /* 0085ee80 JGE 0x85ee88 */
    c->eip = 0x85ee80u; recomp_jump(c, 0x85ee82u); return;
}
__attribute__((noinline)) void fn_0085ee82(X86 *RECOMP_CTX c) {
    {   /* 0085ee82 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x85ee82u; recomp_jump(c, 0x85ee88u); return;
}
__attribute__((noinline)) void fn_0085ee88(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f36au)) & 0xffu);  /* 0085ee88 MOV AL,byte ptr [0xb4f36a] */
    {   /* 0085ee8d FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x38u));  /* 0085ee8f MOV EBX,dword ptr [ESP + 0x38] */
    {   /* 0085ee93 NEG AL */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0085ee95 MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 0085ee9d MOV dword ptr [ESP + 0x28],0x3f800000 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 0085eea5 MOV dword ptr [ESP + 0x2c],0x3f800000 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 0085eead MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 0085eeb5 SBB EAX,EAX */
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
    {   /* 0085eeb7 AND EAX,0x7 */
        uint32_t r_ = (c->r[0] & 0x7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0085eeba MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0085eebe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[0]));  /* 0085eec0 MOV dword ptr [ESI + 0xdc],EAX */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[0]));  /* 0085eec6 MOV dword ptr [ESI + 0xd8],EAX */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[0]));  /* 0085eecc MOV dword ptr [ESI + 0xd4],EAX */
    wr32((c->r[6] + 0xd0u), (uint32_t)(c->r[0]));  /* 0085eed2 MOV dword ptr [ESI + 0xd0],EAX */
    {   /* 0085eed8 CMP dword ptr [0xad2054],EAX */
        uint32_t ad_ = 0xad2054u;
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085eede FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x85eee2u; recomp_jump(c, 0x85f0fbu); return; }  /* 0085eee2 JBE 0x85f0fb */
    c->eip = 0x85eee2u; recomp_jump(c, 0x85eee8u); return;
}
__attribute__((noinline)) void fn_0085eee8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0085eee8 FLD float ptr [0x9eb4e0] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0085eeee MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0085eef2 FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0085eef6 MOV EDX,dword ptr [ESP + 0x10] */
    wr32(0xad2144u, (uint32_t)(c->r[1]));  /* 0085eefa MOV dword ptr [0xad2144],ECX */
    wr32(0xad214cu, (uint32_t)(c->r[0]));  /* 0085ef00 MOV dword ptr [0xad214c],EAX */
    {   /* 0085ef05 FSTP float ptr [0xad2150] */
        wrf32(0xad2150u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(0xad2148u, (uint32_t)(c->r[2]));  /* 0085ef0b MOV dword ptr [0xad2148],EDX */
    wr32((c->r[6] + 0xacu), (uint32_t)(c->r[0]));  /* 0085ef11 MOV dword ptr [ESI + 0xac],EAX */
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[0]));  /* 0085ef17 MOV dword ptr [ESI + 0x90],EAX */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0085ef1d MOV EAX,dword ptr [ESP + 0x3c] */
    c->r[1] = rd32(c->r[0]);  /* 0085ef21 MOV ECX,dword ptr [EAX] */
    {   /* 0085ef23 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085ef24 MOV ECX,ESI */
    {   /* 0085ef26 CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ef2bu);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x85ef26u; recomp_jump(c, 0x85ef2bu); return;
}
__attribute__((noinline)) void fn_0085ef2b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0085ef2b MOV ECX,EBP */
    {   /* 0085ef2d CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ef32u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x85ef2du; recomp_jump(c, 0x85ef32u); return;
}
__attribute__((noinline)) void fn_0085ef32(X86 *RECOMP_CTX c) {
    {   /* 0085ef32 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x1u;  /* 0085ef33 MOV EDI,0x1 */
    {   /* 0085ef38 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ef39 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ef3eu);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x85ef39u; recomp_jump(c, 0x85ef3eu); return;
}
__attribute__((noinline)) void fn_0085ef3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085ef3e MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 0085ef44 MOV EAX,dword ptr [ECX + 0x200] */
    {   /* 0085ef4a ADD ESP,0x8 */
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
    {   /* 0085ef4d CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85ef4fu; recomp_jump(c, 0x85ef59u); return; }  /* 0085ef4f JE 0x85ef59 */
    c->eip = 0x85ef4fu; recomp_jump(c, 0x85ef51u); return;
}
__attribute__((noinline)) void fn_0085ef51(X86 *RECOMP_CTX c) {
    {   /* 0085ef51 CMP dword ptr [ECX + 0x204],EDI */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x85ef57u; recomp_jump(c, 0x85ef72u); return; }  /* 0085ef57 JNE 0x85ef72 */
    c->eip = 0x85ef57u; recomp_jump(c, 0x85ef59u); return;
}
__attribute__((noinline)) void fn_0085ef59(X86 *RECOMP_CTX c) {
    {   /* 0085ef59 CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85ef60u; recomp_jump(c, 0x85ef72u); return; }  /* 0085ef60 JNE 0x85ef72 */
    c->eip = 0x85ef60u; recomp_jump(c, 0x85ef62u); return;
}
__attribute__((noinline)) void fn_0085ef62(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0085ef62 MOV EDX,dword ptr [ECX] */
    {   /* 0085ef64 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ef66 CALL dword ptr [EDX + 0x144] */
        uint32_t t_ = rd32((c->r[2] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x85ef6cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ef66u; recomp_jump(c, 0x85ef6cu); return;
}
__attribute__((noinline)) void fn_0085ef6c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085ef6c MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x85ef6cu; recomp_jump(c, 0x85ef72u); return;
}
__attribute__((noinline)) void fn_0085ef72(X86 *RECOMP_CTX c) {
    {   /* 0085ef72 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085ef73 MOV ECX,EBX */
    {   /* 0085ef75 CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ef7au);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x85ef75u; recomp_jump(c, 0x85ef7au); return;
}
__attribute__((noinline)) void fn_0085ef7a(X86 *RECOMP_CTX c) {
    {   /* 0085ef7a CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ef7fu);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x85ef7au; recomp_jump(c, 0x85ef7fu); return;
}
__attribute__((noinline)) void fn_0085ef7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad2054u);  /* 0085ef7f MOV EAX,dword ptr [0xad2054] */
    {   /* 0085ef84 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xad2144u, (uint32_t)(0x3f800000u));  /* 0085ef86 MOV dword ptr [0xad2144],0x3f800000 */
    wr32(0xad2148u, (uint32_t)(0x3f800000u));  /* 0085ef90 MOV dword ptr [0xad2148],0x3f800000 */
    wr32(0xad214cu, (uint32_t)(0x0u));  /* 0085ef9a MOV dword ptr [0xad214c],0x0 */
    wr32(0xad2150u, (uint32_t)(0x0u));  /* 0085efa4 MOV dword ptr [0xad2150],0x0 */
    wr32(0xad2154u, (uint32_t)(0x3f800000u));  /* 0085efae MOV dword ptr [0xad2154],0x3f800000 */
    wr32(0xad2158u, (uint32_t)(0x3f800000u));  /* 0085efb8 MOV dword ptr [0xad2158],0x3f800000 */
    wr32(0xad215cu, (uint32_t)(0x0u));  /* 0085efc2 MOV dword ptr [0xad215c],0x0 */
    wr32(0xad2160u, (uint32_t)(0x0u));  /* 0085efcc MOV dword ptr [0xad2160],0x0 */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0085efd6 MOV dword ptr [ESP + 0x38],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x85efdeu; recomp_jump(c, 0x85f0fbu); return; }  /* 0085efde JBE 0x85f0fb */
    c->eip = 0x85efdeu; recomp_jump(c, 0x85efe4u); return;
}
__attribute__((noinline)) void fn_0085efe4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0085efe4 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0085efe8 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x85efedu);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x85efe8u; recomp_jump(c, 0x85efedu); return;
}
__attribute__((noinline)) void fn_0085efed(X86 *RECOMP_CTX c) {
    {   /* 0085efed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0085efee MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0085eff2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085eff3 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x85eff8u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x85eff3u; recomp_jump(c, 0x85eff8u); return;
}
__attribute__((noinline)) void fn_0085eff8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085eff8 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 0085effe MOV EAX,dword ptr [ECX + 0x200] */
    {   /* 0085f004 ADD ESP,0x8 */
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
    {   /* 0085f007 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85f009u; recomp_jump(c, 0x85f013u); return; }  /* 0085f009 JE 0x85f013 */
    c->eip = 0x85f009u; recomp_jump(c, 0x85f00bu); return;
}
__attribute__((noinline)) void fn_0085f00b(X86 *RECOMP_CTX c) {
    {   /* 0085f00b CMP dword ptr [ECX + 0x204],EDI */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x85f011u; recomp_jump(c, 0x85f026u); return; }  /* 0085f011 JNE 0x85f026 */
    c->eip = 0x85f011u; recomp_jump(c, 0x85f013u); return;
}
__attribute__((noinline)) void fn_0085f013(X86 *RECOMP_CTX c) {
    {   /* 0085f013 CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f01au; recomp_jump(c, 0x85f026u); return; }  /* 0085f01a JNE 0x85f026 */
    c->eip = 0x85f01au; recomp_jump(c, 0x85f01cu); return;
}
__attribute__((noinline)) void fn_0085f01c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0085f01c MOV EDX,dword ptr [ECX] */
    {   /* 0085f01e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f020 CALL dword ptr [EDX + 0x144] */
        uint32_t t_ = rd32((c->r[2] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x85f026u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f020u; recomp_jump(c, 0x85f026u); return;
}
__attribute__((noinline)) void fn_0085f026(X86 *RECOMP_CTX c) {
    {   /* 0085f026 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085f027 MOV ECX,ESI */
    {   /* 0085f029 CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f02eu);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x85f029u; recomp_jump(c, 0x85f02eu); return;
}
__attribute__((noinline)) void fn_0085f02e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xacu), (uint32_t)(c->r[7]));  /* 0085f02e MOV dword ptr [ESI + 0xac],EDI */
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[7]));  /* 0085f034 MOV dword ptr [ESI + 0x90],EDI */
    c->r[0] = rd32(0xae8000u);  /* 0085f03a MOV EAX,dword ptr [0xae8000] */
    {   /* 0085f03f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085f040 MOV ECX,EBX */
    {   /* 0085f042 CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f047u);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x85f042u; recomp_jump(c, 0x85f047u); return;
}
__attribute__((noinline)) void fn_0085f047(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xacu), (uint32_t)(0x2u));  /* 0085f047 MOV dword ptr [ESI + 0xac],0x2 */
    c->r[1] = rd32(0xae8000u);  /* 0085f051 MOV ECX,dword ptr [0xae8000] */
    {   /* 0085f057 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085f058 MOV ECX,EBX */
    {   /* 0085f05a CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f05fu);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x85f05au; recomp_jump(c, 0x85f05fu); return;
}
__attribute__((noinline)) void fn_0085f05f(X86 *RECOMP_CTX c) {
    {   /* 0085f05f CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f064u);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x85f05fu; recomp_jump(c, 0x85f064u); return;
}
__attribute__((noinline)) void fn_0085f064(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0085f064 MOV ECX,EBP */
    {   /* 0085f066 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f06bu);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x85f066u; recomp_jump(c, 0x85f06bu); return;
}
__attribute__((noinline)) void fn_0085f06b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0085f06b MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0085f06f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f070 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f071 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f076u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x85f071u; recomp_jump(c, 0x85f076u); return;
}
__attribute__((noinline)) void fn_0085f076(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085f076 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 0085f07c MOV EAX,dword ptr [ECX + 0x200] */
    {   /* 0085f082 ADD ESP,0x8 */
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
    {   /* 0085f085 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85f087u; recomp_jump(c, 0x85f091u); return; }  /* 0085f087 JE 0x85f091 */
    c->eip = 0x85f087u; recomp_jump(c, 0x85f089u); return;
}
__attribute__((noinline)) void fn_0085f089(X86 *RECOMP_CTX c) {
    {   /* 0085f089 CMP dword ptr [ECX + 0x204],EDI */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x85f08fu; recomp_jump(c, 0x85f0a4u); return; }  /* 0085f08f JNE 0x85f0a4 */
    c->eip = 0x85f08fu; recomp_jump(c, 0x85f091u); return;
}
__attribute__((noinline)) void fn_0085f091(X86 *RECOMP_CTX c) {
    {   /* 0085f091 CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f098u; recomp_jump(c, 0x85f0a4u); return; }  /* 0085f098 JNE 0x85f0a4 */
    c->eip = 0x85f098u; recomp_jump(c, 0x85f09au); return;
}
__attribute__((noinline)) void fn_0085f09a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0085f09a MOV EAX,dword ptr [ECX] */
    {   /* 0085f09c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f09e CALL dword ptr [EAX + 0x144] */
        uint32_t t_ = rd32((c->r[0] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x85f0a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f09eu; recomp_jump(c, 0x85f0a4u); return;
}
__attribute__((noinline)) void fn_0085f0a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0085f0a4 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0085f0a8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085f0a9 MOV ECX,ESI */
    {   /* 0085f0ab CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f0b0u);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x85f0abu; recomp_jump(c, 0x85f0b0u); return;
}
__attribute__((noinline)) void fn_0085f0b0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xacu), (uint32_t)(0x3u));  /* 0085f0b0 MOV dword ptr [ESI + 0xac],0x3 */
    c->r[2] = rd32(0xae8000u);  /* 0085f0ba MOV EDX,dword ptr [0xae8000] */
    {   /* 0085f0c0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085f0c1 MOV ECX,EBX */
    {   /* 0085f0c3 CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f0c8u);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x85f0c3u; recomp_jump(c, 0x85f0c8u); return;
}
__attribute__((noinline)) void fn_0085f0c8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xacu), (uint32_t)(0x4u));  /* 0085f0c8 MOV dword ptr [ESI + 0xac],0x4 */
    c->r[0] = rd32(0xae8000u);  /* 0085f0d2 MOV EAX,dword ptr [0xae8000] */
    {   /* 0085f0d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085f0d8 MOV ECX,EBX */
    {   /* 0085f0da CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f0dfu);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x85f0dau; recomp_jump(c, 0x85f0dfu); return;
}
__attribute__((noinline)) void fn_0085f0df(X86 *RECOMP_CTX c) {
    {   /* 0085f0df CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f0e4u);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x85f0dfu; recomp_jump(c, 0x85f0e4u); return;
}
__attribute__((noinline)) void fn_0085f0e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0085f0e4 MOV EAX,dword ptr [ESP + 0x38] */
    c->r[1] = rd32(0xad2054u);  /* 0085f0e8 MOV ECX,dword ptr [0xad2054] */
    {   /* 0085f0ee INC EAX */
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
    {   /* 0085f0ef CMP EAX,ECX */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0085f0f1 MOV dword ptr [ESP + 0x38],EAX */
    if (c->eflags_cf) { c->eip = 0x85f0f5u; recomp_jump(c, 0x85efe4u); return; }  /* 0085f0f5 JB 0x85efe4 */
    c->eip = 0x85f0f5u; recomp_jump(c, 0x85f0fbu); return;
}
__attribute__((noinline)) void fn_0085f0fb(X86 *RECOMP_CTX c) {
    {   /* 0085f0fb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085f0fc MOV ECX,ESI */
    wr32((c->r[6] + 0xacu), (uint32_t)(0x0u));  /* 0085f0fe MOV dword ptr [ESI + 0xac],0x0 */
    wr32((c->r[6] + 0x90u), (uint32_t)(0x2u));  /* 0085f108 MOV dword ptr [ESI + 0x90],0x2 */
    {   /* 0085f112 CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f117u);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x85f112u; recomp_jump(c, 0x85f117u); return;
}
__attribute__((noinline)) void fn_0085f117(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0085f117 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[1] = rd32(c->r[1]);  /* 0085f11b MOV ECX,dword ptr [ECX] */
    {   /* 0085f11d CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f122u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x85f11du; recomp_jump(c, 0x85f122u); return;
}
__attribute__((noinline)) void fn_0085f122(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xe0u));  /* 0085f122 MOV EDI,dword ptr [ESI + 0xe0] */
    c->r[5] = c->r[0];  /* 0085f128 MOV EBP,EAX */
    {   /* 0085f12a CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f12cu; recomp_jump(c, 0x85f160u); return; }  /* 0085f12c JE 0x85f160 */
    c->eip = 0x85f12cu; recomp_jump(c, 0x85f12eu); return;
}
__attribute__((noinline)) void fn_0085f12e(X86 *RECOMP_CTX c) {
    {   /* 0085f12e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f130u; recomp_jump(c, 0x85f14cu); return; }  /* 0085f130 JE 0x85f14c */
    c->eip = 0x85f130u; recomp_jump(c, 0x85f132u); return;
}
__attribute__((noinline)) void fn_0085f132(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0085f132 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0085f135 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f136 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f13cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f136u; recomp_jump(c, 0x85f13cu); return;
}
__attribute__((noinline)) void fn_0085f13c(X86 *RECOMP_CTX c) {
    {   /* 0085f13c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f13eu; recomp_jump(c, 0x85f14cu); return; }  /* 0085f13e JNE 0x85f14c */
    c->eip = 0x85f13eu; recomp_jump(c, 0x85f140u); return;
}
__attribute__((noinline)) void fn_0085f140(X86 *RECOMP_CTX c) {
    {   /* 0085f140 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f142u; recomp_jump(c, 0x85f14cu); return; }  /* 0085f142 JE 0x85f14c */
    c->eip = 0x85f142u; recomp_jump(c, 0x85f144u); return;
}
__attribute__((noinline)) void fn_0085f144(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085f144 MOV EAX,dword ptr [EDI] */
    {   /* 0085f146 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085f148 MOV ECX,EDI */
    {   /* 0085f14a CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f14cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f14au; recomp_jump(c, 0x85f14cu); return;
}
__attribute__((noinline)) void fn_0085f14c(X86 *RECOMP_CTX c) {
    {   /* 0085f14c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xe0u), (uint32_t)(c->r[5]));  /* 0085f14e MOV dword ptr [ESI + 0xe0],EBP */
    if (c->eflags_zf) { c->eip = 0x85f154u; recomp_jump(c, 0x85f160u); return; }  /* 0085f154 JE 0x85f160 */
    c->eip = 0x85f154u; recomp_jump(c, 0x85f156u); return;
}
__attribute__((noinline)) void fn_0085f156(X86 *RECOMP_CTX c) {
    {   /* 0085f156 ADD EBP,0x4 */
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
    {   /* 0085f159 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f15a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85f160u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f15au; recomp_jump(c, 0x85f160u); return;
}
__attribute__((noinline)) void fn_0085f160(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0085f160 FLD float ptr [0x9eb4e0] */
    c->r[0] = rd32(0xad2050u);  /* 0085f166 MOV EAX,dword ptr [0xad2050] */
    {   /* 0085f16b SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    {   /* 0085f16e FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0085f172 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0085f176 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0085f17a FSTP float ptr [0xad2160] */
        wrf32(0xad2160u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(0xad2144u, (uint32_t)(0x3f800000u));  /* 0085f180 MOV dword ptr [0xad2144],0x3f800000 */
    wr32(0xad2148u, (uint32_t)(0x3f800000u));  /* 0085f18a MOV dword ptr [0xad2148],0x3f800000 */
    wr32(0xad214cu, (uint32_t)(0x0u));  /* 0085f194 MOV dword ptr [0xad214c],0x0 */
    wr32(0xad2150u, (uint32_t)(0x0u));  /* 0085f19e MOV dword ptr [0xad2150],0x0 */
    wr32(0xad2154u, (uint32_t)(c->r[1]));  /* 0085f1a8 MOV dword ptr [0xad2154],ECX */
    wr32(0xad2158u, (uint32_t)(c->r[2]));  /* 0085f1ae MOV dword ptr [0xad2158],EDX */
    wr32(0xad215cu, (uint32_t)(0x0u));  /* 0085f1b4 MOV dword ptr [0xad215c],0x0 */
    if (c->eflags_zf) { c->eip = 0x85f1beu; recomp_jump(c, 0x85f1d9u); return; }  /* 0085f1be JE 0x85f1d9 */
    c->eip = 0x85f1beu; recomp_jump(c, 0x85f1c0u); return;
}
__attribute__((noinline)) void fn_0085f1c0(X86 *RECOMP_CTX c) {
    {   /* 0085f1c0 DEC EAX */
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
    wr32(0xad2134u, (uint32_t)(0x3f800000u));  /* 0085f1c1 MOV dword ptr [0xad2134],0x3f800000 */
    if (!c->eflags_zf) { c->eip = 0x85f1cbu; recomp_jump(c, 0x85f1e3u); return; }  /* 0085f1cb JNE 0x85f1e3 */
    c->eip = 0x85f1cbu; recomp_jump(c, 0x85f1cdu); return;
}
__attribute__((noinline)) void fn_0085f1cd(X86 *RECOMP_CTX c) {
    wr32(0xad2138u, (uint32_t)(0x0u));  /* 0085f1cd MOV dword ptr [0xad2138],0x0 */
    c->eip = 0x85f1d7u; recomp_jump(c, 0x85f1edu); return;  /* 0085f1d7 JMP 0x85f1ed */
}
__attribute__((noinline)) void fn_0085f1d9(X86 *RECOMP_CTX c) {
    wr32(0xad2134u, (uint32_t)(0x0u));  /* 0085f1d9 MOV dword ptr [0xad2134],0x0 */
    c->eip = 0x85f1d9u; recomp_jump(c, 0x85f1e3u); return;
}
__attribute__((noinline)) void fn_0085f1e3(X86 *RECOMP_CTX c) {
    wr32(0xad2138u, (uint32_t)(0x3f800000u));  /* 0085f1e3 MOV dword ptr [0xad2138],0x3f800000 */
    c->eip = 0x85f1e3u; recomp_jump(c, 0x85f1edu); return;
}
__attribute__((noinline)) void fn_0085f1ed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x44u))) & 0xffu);  /* 0085f1ed MOV AL,byte ptr [ESP + 0x44] */
    {   /* 0085f1f1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f1f3u; recomp_jump(c, 0x85f207u); return; }  /* 0085f1f3 JE 0x85f207 */
    c->eip = 0x85f1f3u; recomp_jump(c, 0x85f1f5u); return;
}
__attribute__((noinline)) void fn_0085f1f5(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 0085f1f5 MOV dword ptr [ESP + 0x28],0x3f800000 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 0085f1fd MOV dword ptr [ESP + 0x2c],0x3f800000 */
    c->eip = 0x85f205u; recomp_jump(c, 0x85f217u); return;  /* 0085f205 JMP 0x85f217 */
}
__attribute__((noinline)) void fn_0085f207(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0085f207 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0085f20b MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0085f20f MOV dword ptr [ESP + 0x28],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0085f213 MOV dword ptr [ESP + 0x2c],ECX */
    c->eip = 0x85f213u; recomp_jump(c, 0x85f217u); return;
}
__attribute__((noinline)) void fn_0085f217(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x40u));  /* 0085f217 MOV EDI,dword ptr [ESP + 0x40] */
    c->r[1] = rd32(c->r[7]);  /* 0085f21b MOV ECX,dword ptr [EDI] */
    {   /* 0085f21d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f21fu; recomp_jump(c, 0x85f230u); return; }  /* 0085f21f JE 0x85f230 */
    c->eip = 0x85f21fu; recomp_jump(c, 0x85f221u); return;
}
__attribute__((noinline)) void fn_0085f221(X86 *RECOMP_CTX c) {
    {   /* 0085f221 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f226u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x85f221u; recomp_jump(c, 0x85f226u); return;
}
__attribute__((noinline)) void fn_0085f226(X86 *RECOMP_CTX c) {
    {   /* 0085f226 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f227 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f229 CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f22eu);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x85f229u; recomp_jump(c, 0x85f22eu); return;
}
__attribute__((noinline)) void fn_0085f22e(X86 *RECOMP_CTX c) {
    c->eip = 0x85f22eu; recomp_jump(c, 0x85f239u); return;  /* 0085f22e JMP 0x85f239 */
}
__attribute__((noinline)) void fn_0085f230(X86 *RECOMP_CTX c) {
    {   /* 0085f230 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f232 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f234 CALL 0x87b130 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f239u);
        recomp_call(c, 0x87b130u);
    }
    c->eip = 0x85f234u; recomp_jump(c, 0x85f239u); return;
}
__attribute__((noinline)) void fn_0085f239(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085f239 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 0085f23f MOV EAX,dword ptr [ECX + 0x200] */
    c->r[5] = 0x1u;  /* 0085f245 MOV EBP,0x1 */
    {   /* 0085f24a ADD ESP,0x8 */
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
    {   /* 0085f24d CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f24fu; recomp_jump(c, 0x85f259u); return; }  /* 0085f24f JE 0x85f259 */
    c->eip = 0x85f24fu; recomp_jump(c, 0x85f251u); return;
}
__attribute__((noinline)) void fn_0085f251(X86 *RECOMP_CTX c) {
    {   /* 0085f251 CMP dword ptr [ECX + 0x204],EBP */
        uint32_t ad_ = (c->r[1] + 0x204u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f257u; recomp_jump(c, 0x85f275u); return; }  /* 0085f257 JNE 0x85f275 */
    c->eip = 0x85f257u; recomp_jump(c, 0x85f259u); return;
}
__attribute__((noinline)) void fn_0085f259(X86 *RECOMP_CTX c) {
    {   /* 0085f259 CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f260u; recomp_jump(c, 0x85f275u); return; }  /* 0085f260 JNE 0x85f275 */
    c->eip = 0x85f260u; recomp_jump(c, 0x85f262u); return;
}
__attribute__((noinline)) void fn_0085f262(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0085f262 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x24u);  /* 0085f264 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0085f268 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f269 CALL dword ptr [EDX + 0x144] */
        uint32_t t_ = rd32((c->r[2] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x85f26fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f269u; recomp_jump(c, 0x85f26fu); return;
}
__attribute__((noinline)) void fn_0085f26f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0085f26f MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x85f26fu; recomp_jump(c, 0x85f275u); return;
}
__attribute__((noinline)) void fn_0085f275(X86 *RECOMP_CTX c) {
    {   /* 0085f275 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085f276 MOV ECX,EBX */
    {   /* 0085f278 CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f27du);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x85f278u; recomp_jump(c, 0x85f27du); return;
}
__attribute__((noinline)) void fn_0085f27d(X86 *RECOMP_CTX c) {
    {   /* 0085f27d CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x85f280u; recomp_jump(c, 0x85f287u); return; }  /* 0085f280 JE 0x85f287 */
    c->eip = 0x85f280u; recomp_jump(c, 0x85f282u); return;
}
__attribute__((noinline)) void fn_0085f282(X86 *RECOMP_CTX c) {
    {   /* 0085f282 CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f287u);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x85f282u; recomp_jump(c, 0x85f287u); return;
}
__attribute__((noinline)) void fn_0085f287(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xe0u));  /* 0085f287 MOV EDI,dword ptr [ESI + 0xe0] */
    {   /* 0085f28d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f28fu; recomp_jump(c, 0x85f2b4u); return; }  /* 0085f28f JE 0x85f2b4 */
    c->eip = 0x85f28fu; recomp_jump(c, 0x85f291u); return;
}
__attribute__((noinline)) void fn_0085f291(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0085f291 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0085f294 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f295 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f29bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f295u; recomp_jump(c, 0x85f29bu); return;
}
__attribute__((noinline)) void fn_0085f29b(X86 *RECOMP_CTX c) {
    {   /* 0085f29b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f29du; recomp_jump(c, 0x85f2aau); return; }  /* 0085f29d JNE 0x85f2aa */
    c->eip = 0x85f29du; recomp_jump(c, 0x85f29fu); return;
}
__attribute__((noinline)) void fn_0085f29f(X86 *RECOMP_CTX c) {
    {   /* 0085f29f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f2a1u; recomp_jump(c, 0x85f2aau); return; }  /* 0085f2a1 JE 0x85f2aa */
    c->eip = 0x85f2a1u; recomp_jump(c, 0x85f2a3u); return;
}
__attribute__((noinline)) void fn_0085f2a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085f2a3 MOV EDX,dword ptr [EDI] */
    {   /* 0085f2a5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085f2a6 MOV ECX,EDI */
    {   /* 0085f2a8 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f2aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f2a8u; recomp_jump(c, 0x85f2aau); return;
}
__attribute__((noinline)) void fn_0085f2aa(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xe0u), (uint32_t)(0x0u));  /* 0085f2aa MOV dword ptr [ESI + 0xe0],0x0 */
    c->eip = 0x85f2aau; recomp_jump(c, 0x85f2b4u); return;
}
__attribute__((noinline)) void fn_0085f2b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0085f2b4 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32(0xb4f248u);  /* 0085f2b8 MOV ECX,dword ptr [0xb4f248] */
    {   /* 0085f2be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f2bf CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f2c4u);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x85f2bfu; recomp_jump(c, 0x85f2c4u); return;
}
__attribute__((noinline)) void fn_0085f2c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0085f2c4 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0085f2c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb4f248u);  /* 0085f2c9 MOV ECX,dword ptr [0xb4f248] */
    {   /* 0085f2cf CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f2d4u);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x85f2cfu; recomp_jump(c, 0x85f2d4u); return;
}
__attribute__((noinline)) void fn_0085f2d4(X86 *RECOMP_CTX c) {
    {   /* 0085f2d4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085f2d5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085f2d6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0085f2d7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0085f2d8 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0085f2db RET 0x10 */
}
__attribute__((noinline)) void fn_0085f2e0(X86 *RECOMP_CTX c) {
    {   /* 0085f2e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0085f2e1 MOV EBP,ESP */
    {   /* 0085f2e3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085f2e6 SUB ESP,0x3f4 */
        uint32_t a_ = c->r[4], b_ = 0x3f4u;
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
    c->r[0] = rd32(0xad3404u);  /* 0085f2ec MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3f0u), (uint32_t)(c->r[0]));  /* 0085f2f1 MOV dword ptr [ESP + 0x3f0],EAX */
    {   /* 0085f2f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f2f9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f2fa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0085f2fb MOV EBX,ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0085f2fd MOV dword ptr [ESP + 0x14],EBX */
    {   /* 0085f301 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = 0xa58764u;  /* 0085f303 MOV EDX,0xa58764 */
    wr32((c->r[4] + 0x100u), (uint32_t)(c->r[2]));  /* 0085f308 MOV dword ptr [ESP + 0x100],EDX */
    {   /* 0085f30f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[6]));  /* 0085f311 MOV dword ptr [ESP + 0x104],ESI */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[6]));  /* 0085f318 MOV dword ptr [ESP + 0x108],ESI */
    wr32((c->r[4] + 0x10cu), (uint32_t)(c->r[6]));  /* 0085f31f MOV dword ptr [ESP + 0x10c],ESI */
    c->r[1] = 0xfu;  /* 0085f326 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x110u);  /* 0085f32b LEA EDI,dword ptr [ESP + 0x110] */
    rep_stosd(c);  /* 0085f332 STOSD.REP */
    wr32((c->r[4] + 0x14cu), (uint32_t)(c->r[2]));  /* 0085f334 MOV dword ptr [ESP + 0x14c],EDX */
    c->r[2] = 0x9eb416u;  /* 0085f33b MOV EDX,0x9eb416 */
    wr32((c->r[4] + 0x150u), (uint32_t)(0xa58924u));  /* 0085f340 MOV dword ptr [ESP + 0x150],0xa58924 */
    wr32((c->r[4] + 0x154u), (uint32_t)(c->r[2]));  /* 0085f34b MOV dword ptr [ESP + 0x154],EDX */
    wr32((c->r[4] + 0x158u), (uint32_t)(c->r[6]));  /* 0085f352 MOV dword ptr [ESP + 0x158],ESI */
    wr32((c->r[4] + 0x15cu), (uint32_t)(c->r[6]));  /* 0085f359 MOV dword ptr [ESP + 0x15c],ESI */
    c->r[1] = 0xeu;  /* 0085f360 MOV ECX,0xe */
    c->r[7] = (c->r[4] + 0x160u);  /* 0085f365 LEA EDI,dword ptr [ESP + 0x160] */
    rep_stosd(c);  /* 0085f36c STOSD.REP */
    c->r[1] = 0xeu;  /* 0085f36e MOV ECX,0xe */
    c->r[7] = (c->r[4] + 0x1acu);  /* 0085f373 LEA EDI,dword ptr [ESP + 0x1ac] */
    wr32((c->r[4] + 0x198u), (uint32_t)(0xa58764u));  /* 0085f37a MOV dword ptr [ESP + 0x198],0xa58764 */
    wr32((c->r[4] + 0x19cu), (uint32_t)(0xa5891cu));  /* 0085f385 MOV dword ptr [ESP + 0x19c],0xa5891c */
    wr32((c->r[4] + 0x1a0u), (uint32_t)(c->r[2]));  /* 0085f390 MOV dword ptr [ESP + 0x1a0],EDX */
    wr32((c->r[4] + 0x1a4u), (uint32_t)(c->r[6]));  /* 0085f397 MOV dword ptr [ESP + 0x1a4],ESI */
    wr32((c->r[4] + 0x1a8u), (uint32_t)(c->r[6]));  /* 0085f39e MOV dword ptr [ESP + 0x1a8],ESI */
    rep_stosd(c);  /* 0085f3a5 STOSD.REP */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xa58900u));  /* 0085f3a7 MOV dword ptr [ESP + 0x18],0xa58900 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xa588f4u));  /* 0085f3af MOV dword ptr [ESP + 0x1c],0xa588f4 */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0085f3b7 MOV dword ptr [ESP + 0x20],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 0085f3bb MOV dword ptr [ESP + 0x24],ESI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 0085f3bf MOV dword ptr [ESP + 0x28],ESI */
    c->r[1] = 0xeu;  /* 0085f3c3 MOV ECX,0xe */
    c->r[7] = (c->r[4] + 0x2cu);  /* 0085f3c8 LEA EDI,dword ptr [ESP + 0x2c] */
    rep_stosd(c);  /* 0085f3cc STOSD.REP */
    wr32((c->r[4] + 0x64u), (uint32_t)(0xa588d8u));  /* 0085f3ce MOV dword ptr [ESP + 0x64],0xa588d8 */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[6]));  /* 0085f3d6 MOV dword ptr [ESP + 0x68],ESI */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[6]));  /* 0085f3da MOV dword ptr [ESP + 0x6c],ESI */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[6]));  /* 0085f3de MOV dword ptr [ESP + 0x70],ESI */
    c->r[1] = 0xfu;  /* 0085f3e2 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x74u);  /* 0085f3e7 LEA EDI,dword ptr [ESP + 0x74] */
    rep_stosd(c);  /* 0085f3eb STOSD.REP */
    c->r[1] = 0xeu;  /* 0085f3ed MOV ECX,0xe */
    c->r[7] = (c->r[4] + 0xc4u);  /* 0085f3f2 LEA EDI,dword ptr [ESP + 0xc4] */
    wr32((c->r[4] + 0xb0u), (uint32_t)(0xa588b8u));  /* 0085f3f9 MOV dword ptr [ESP + 0xb0],0xa588b8 */
    wr32((c->r[4] + 0xb4u), (uint32_t)(0xa588a0u));  /* 0085f404 MOV dword ptr [ESP + 0xb4],0xa588a0 */
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[2]));  /* 0085f40f MOV dword ptr [ESP + 0xb8],EDX */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[6]));  /* 0085f416 MOV dword ptr [ESP + 0xbc],ESI */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[6]));  /* 0085f41d MOV dword ptr [ESP + 0xc0],ESI */
    rep_stosd(c);  /* 0085f424 STOSD.REP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0085f426 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0085f42a ADD EBX,0xa0 */
        uint32_t a_ = c->r[3], b_ = 0xa0u;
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085f430 MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x85f430u; recomp_jump(c, 0x85f434u); return;
}
__attribute__((noinline)) void fn_0085f434(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + c->r[0] + 0x100u);  /* 0085f434 LEA EDI,dword ptr [ESP + EAX*0x1 + 0x100] */
    c->r[0] = rd32(c->r[7]);  /* 0085f43b MOV EAX,dword ptr [EDI] */
    {   /* 0085f43d CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x85f43fu; recomp_jump(c, 0x85f4cbu); return; }  /* 0085f43f JE 0x85f4cb */
    c->eip = 0x85f43fu; recomp_jump(c, 0x85f445u); return;
}
__attribute__((noinline)) void fn_0085f445(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2f0u);  /* 0085f445 LEA ECX,dword ptr [ESP + 0x2f0] */
    {   /* 0085f44c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f44d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f44e CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f453u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x85f44eu; recomp_jump(c, 0x85f453u); return;
}
__attribute__((noinline)) void fn_0085f453(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0085f453 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0085f457 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1f4u);  /* 0085f458 LEA EAX,dword ptr [ESP + 0x1f4] */
    {   /* 0085f45f PUSH 0xa58890 */
        uint32_t v_ = 0xa58890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f464 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f465 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f46au);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x85f465u; recomp_jump(c, 0x85f46au); return;
}
__attribute__((noinline)) void fn_0085f46a(X86 *RECOMP_CTX c) {
    {   /* 0085f46a ADD ESP,0x14 */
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
    {   /* 0085f46d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f46e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1f0u);  /* 0085f46f LEA ECX,dword ptr [ESP + 0x1f0] */
    {   /* 0085f476 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0085f477 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0085f47b PUSH 0xa55de0 */
        uint32_t v_ = 0xa55de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f480 ADD EDI,0x4 */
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
    {   /* 0085f483 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x304u);  /* 0085f484 LEA EDX,dword ptr [ESP + 0x304] */
    {   /* 0085f48b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f48c CALL 0x8b09f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f491u);
        recomp_call(c, 0x8b09f0u);
    }
    c->eip = 0x85f48cu; recomp_jump(c, 0x85f491u); return;
}
__attribute__((noinline)) void fn_0085f491(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0xfffffff4u));  /* 0085f491 MOV ESI,dword ptr [EBX + -0xc] */
    c->r[7] = c->r[0];  /* 0085f494 MOV EDI,EAX */
    {   /* 0085f496 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85f498u; recomp_jump(c, 0x85f4c9u); return; }  /* 0085f498 JE 0x85f4c9 */
    c->eip = 0x85f498u; recomp_jump(c, 0x85f49au); return;
}
__attribute__((noinline)) void fn_0085f49a(X86 *RECOMP_CTX c) {
    {   /* 0085f49a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f49cu; recomp_jump(c, 0x85f4b8u); return; }  /* 0085f49c JE 0x85f4b8 */
    c->eip = 0x85f49cu; recomp_jump(c, 0x85f49eu); return;
}
__attribute__((noinline)) void fn_0085f49e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0085f49e LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0085f4a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f4a2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f4a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f4a2u; recomp_jump(c, 0x85f4a8u); return;
}
__attribute__((noinline)) void fn_0085f4a8(X86 *RECOMP_CTX c) {
    {   /* 0085f4a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f4aau; recomp_jump(c, 0x85f4b8u); return; }  /* 0085f4aa JNE 0x85f4b8 */
    c->eip = 0x85f4aau; recomp_jump(c, 0x85f4acu); return;
}
__attribute__((noinline)) void fn_0085f4ac(X86 *RECOMP_CTX c) {
    {   /* 0085f4ac TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f4aeu; recomp_jump(c, 0x85f4b8u); return; }  /* 0085f4ae JE 0x85f4b8 */
    c->eip = 0x85f4aeu; recomp_jump(c, 0x85f4b0u); return;
}
__attribute__((noinline)) void fn_0085f4b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085f4b0 MOV EDX,dword ptr [ESI] */
    {   /* 0085f4b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085f4b4 MOV ECX,ESI */
    {   /* 0085f4b6 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f4b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f4b6u; recomp_jump(c, 0x85f4b8u); return;
}
__attribute__((noinline)) void fn_0085f4b8(X86 *RECOMP_CTX c) {
    {   /* 0085f4b8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0xfffffff4u), (uint32_t)(c->r[7]));  /* 0085f4ba MOV dword ptr [EBX + -0xc],EDI */
    if (c->eflags_zf) { c->eip = 0x85f4bdu; recomp_jump(c, 0x85f4c9u); return; }  /* 0085f4bd JE 0x85f4c9 */
    c->eip = 0x85f4bdu; recomp_jump(c, 0x85f4bfu); return;
}
__attribute__((noinline)) void fn_0085f4bf(X86 *RECOMP_CTX c) {
    {   /* 0085f4bf ADD EDI,0x4 */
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
    {   /* 0085f4c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f4c3 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85f4c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f4c3u; recomp_jump(c, 0x85f4c9u); return;
}
__attribute__((noinline)) void fn_0085f4c9(X86 *RECOMP_CTX c) {
    {   /* 0085f4c9 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85f4c9u; recomp_jump(c, 0x85f4cbu); return;
}
__attribute__((noinline)) void fn_0085f4cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0085f4cb MOV EAX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[4] + c->r[0] + 0x18u));  /* 0085f4cf MOV EAX,dword ptr [ESP + EAX*0x1 + 0x18] */
    {   /* 0085f4d3 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x85f4d5u; recomp_jump(c, 0x85f564u); return; }  /* 0085f4d5 JE 0x85f564 */
    c->eip = 0x85f4d5u; recomp_jump(c, 0x85f4dbu); return;
}
__attribute__((noinline)) void fn_0085f4db(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2f0u);  /* 0085f4db LEA ECX,dword ptr [ESP + 0x2f0] */
    {   /* 0085f4e2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f4e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f4e4 CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f4e9u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x85f4e4u; recomp_jump(c, 0x85f4e9u); return;
}
__attribute__((noinline)) void fn_0085f4e9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0085f4e9 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0085f4ed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1f4u);  /* 0085f4ee LEA EAX,dword ptr [ESP + 0x1f4] */
    {   /* 0085f4f5 PUSH 0xa58880 */
        uint32_t v_ = 0xa58880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f4fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f4fb CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f500u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x85f4fbu; recomp_jump(c, 0x85f500u); return;
}
__attribute__((noinline)) void fn_0085f500(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0085f500 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0085f504 ADD ESP,0x14 */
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
    {   /* 0085f507 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f508 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1f0u);  /* 0085f509 LEA ECX,dword ptr [ESP + 0x1f0] */
    {   /* 0085f510 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f511 PUSH 0xa55dc8 */
        uint32_t v_ = 0xa55dc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + c->r[2] + 0x2cu);  /* 0085f516 LEA EAX,dword ptr [ESP + EDX*0x1 + 0x2c] */
    {   /* 0085f51a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x304u);  /* 0085f51b LEA ECX,dword ptr [ESP + 0x304] */
    {   /* 0085f522 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0085f523 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0085f527 CALL 0x8b1180 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f52cu);
        recomp_call(c, 0x8b1180u);
    }
    c->eip = 0x85f527u; recomp_jump(c, 0x85f52cu); return;
}
__attribute__((noinline)) void fn_0085f52c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0085f52c MOV ESI,dword ptr [EBX] */
    c->r[7] = c->r[0];  /* 0085f52e MOV EDI,EAX */
    {   /* 0085f530 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85f532u; recomp_jump(c, 0x85f562u); return; }  /* 0085f532 JE 0x85f562 */
    c->eip = 0x85f532u; recomp_jump(c, 0x85f534u); return;
}
__attribute__((noinline)) void fn_0085f534(X86 *RECOMP_CTX c) {
    {   /* 0085f534 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f536u; recomp_jump(c, 0x85f552u); return; }  /* 0085f536 JE 0x85f552 */
    c->eip = 0x85f536u; recomp_jump(c, 0x85f538u); return;
}
__attribute__((noinline)) void fn_0085f538(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0085f538 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0085f53b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f53c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f542u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f53cu; recomp_jump(c, 0x85f542u); return;
}
__attribute__((noinline)) void fn_0085f542(X86 *RECOMP_CTX c) {
    {   /* 0085f542 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f544u; recomp_jump(c, 0x85f552u); return; }  /* 0085f544 JNE 0x85f552 */
    c->eip = 0x85f544u; recomp_jump(c, 0x85f546u); return;
}
__attribute__((noinline)) void fn_0085f546(X86 *RECOMP_CTX c) {
    {   /* 0085f546 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f548u; recomp_jump(c, 0x85f552u); return; }  /* 0085f548 JE 0x85f552 */
    c->eip = 0x85f548u; recomp_jump(c, 0x85f54au); return;
}
__attribute__((noinline)) void fn_0085f54a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0085f54a MOV EAX,dword ptr [ESI] */
    {   /* 0085f54c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085f54e MOV ECX,ESI */
    {   /* 0085f550 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f552u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f550u; recomp_jump(c, 0x85f552u); return;
}
__attribute__((noinline)) void fn_0085f552(X86 *RECOMP_CTX c) {
    {   /* 0085f552 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 0085f554 MOV dword ptr [EBX],EDI */
    if (c->eflags_zf) { c->eip = 0x85f556u; recomp_jump(c, 0x85f562u); return; }  /* 0085f556 JE 0x85f562 */
    c->eip = 0x85f556u; recomp_jump(c, 0x85f558u); return;
}
__attribute__((noinline)) void fn_0085f558(X86 *RECOMP_CTX c) {
    {   /* 0085f558 ADD EDI,0x4 */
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
    {   /* 0085f55b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f55c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85f562u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f55cu; recomp_jump(c, 0x85f562u); return;
}
__attribute__((noinline)) void fn_0085f562(X86 *RECOMP_CTX c) {
    {   /* 0085f562 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85f562u; recomp_jump(c, 0x85f564u); return;
}
__attribute__((noinline)) void fn_0085f564(X86 *RECOMP_CTX c) {
    {   /* 0085f564 INC dword ptr [ESP + 0x10] */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0085f568 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0085f56c ADD EAX,0x4c */
        uint32_t a_ = c->r[0], b_ = 0x4cu;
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
    {   /* 0085f56f ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085f572 CMP EAX,0xe4 */
        uint32_t a_ = c->r[0], b_ = 0xe4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085f577 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x85f57bu; recomp_jump(c, 0x85f434u); return; }  /* 0085f57b JL 0x85f434 */
    c->eip = 0x85f57bu; recomp_jump(c, 0x85f581u); return;
}
__attribute__((noinline)) void fn_0085f581(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3fcu));  /* 0085f581 MOV ECX,dword ptr [ESP + 0x3fc] */
    {   /* 0085f588 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x85f58du);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x85f588u; recomp_jump(c, 0x85f58du); return;
}
__attribute__((noinline)) void fn_0085f58d(X86 *RECOMP_CTX c) {
    {   /* 0085f58d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085f58e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085f58f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0085f590 MOV ESP,EBP */
    {   /* 0085f592 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085f593 RET */
}
__attribute__((noinline)) void fn_0085f5a0(X86 *RECOMP_CTX c) {
    {   /* 0085f5a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f5a2 PUSH 0x98e300 */
        uint32_t v_ = 0x98e300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085f5a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085f5ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085f5ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0085f5b5 SUB ESP,0x8 */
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
    {   /* 0085f5b8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 0085f5b9 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0085f5bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f5be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085f5bf MOV ESI,ECX */
    {   /* 0085f5c1 CALL 0x6c4f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f5c6u);
        recomp_call(c, 0x6c4f50u);
    }
    c->eip = 0x85f5c1u; recomp_jump(c, 0x85f5c6u); return;
}
__attribute__((noinline)) void fn_0085f5c6(X86 *RECOMP_CTX c) {
    {   /* 0085f5c6 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 0085f5c9 MOV EDI,EAX */
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 0085f5cb MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 0085f5ce CMP ECX,dword ptr [EDI] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0085f5d0 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x85f5d8u; recomp_jump(c, 0x85f5f4u); return; }  /* 0085f5d8 JE 0x85f5f4 */
    c->eip = 0x85f5d8u; recomp_jump(c, 0x85f5dau); return;
}
__attribute__((noinline)) void fn_0085f5da(X86 *RECOMP_CTX c) {
    {   /* 0085f5da TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f5dcu; recomp_jump(c, 0x85f5e8u); return; }  /* 0085f5dc JE 0x85f5e8 */
    c->eip = 0x85f5dcu; recomp_jump(c, 0x85f5deu); return;
}
__attribute__((noinline)) void fn_0085f5de(X86 *RECOMP_CTX c) {
    {   /* 0085f5de DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x85f5e1u; recomp_jump(c, 0x85f5e8u); return; }  /* 0085f5e1 JNE 0x85f5e8 */
    c->eip = 0x85f5e1u; recomp_jump(c, 0x85f5e3u); return;
}
__attribute__((noinline)) void fn_0085f5e3(X86 *RECOMP_CTX c) {
    {   /* 0085f5e3 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f5e8u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x85f5e3u; recomp_jump(c, 0x85f5e8u); return;
}
__attribute__((noinline)) void fn_0085f5e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085f5e8 MOV EAX,dword ptr [EDI] */
    {   /* 0085f5ea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[0]));  /* 0085f5ec MOV dword ptr [ESI + 0x70],EAX */
    if (c->eflags_zf) { c->eip = 0x85f5efu; recomp_jump(c, 0x85f5f4u); return; }  /* 0085f5ef JE 0x85f5f4 */
    c->eip = 0x85f5efu; recomp_jump(c, 0x85f5f1u); return;
}
__attribute__((noinline)) void fn_0085f5f1(X86 *RECOMP_CTX c) {
    {   /* 0085f5f1 INC dword ptr [EAX + 0x60] */
        uint32_t ad_ = (c->r[0] + 0x60u);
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
    c->eip = 0x85f5f1u; recomp_jump(c, 0x85f5f4u); return;
}
__attribute__((noinline)) void fn_0085f5f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0085f5f4 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0085f5f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f5f9 OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085f5fc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085f5fe PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0085f5ff MOV dword ptr [ESP + 0x20],EBX */
    if (c->eflags_zf) { c->eip = 0x85f603u; recomp_jump(c, 0x85f61bu); return; }  /* 0085f603 JE 0x85f61b */
    c->eip = 0x85f603u; recomp_jump(c, 0x85f605u); return;
}
__attribute__((noinline)) void fn_0085f605(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x60u));  /* 0085f605 MOV EDI,dword ptr [EAX + 0x60] */
    c->r[1] = c->r[0];  /* 0085f608 MOV ECX,EAX */
    {   /* 0085f60a ADD EAX,0x60 */
        uint32_t a_ = c->r[0], b_ = 0x60u;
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
    {   /* 0085f60d DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[7];  /* 0085f60e MOV EDX,EDI */
    {   /* 0085f610 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0085f612 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x85f614u; recomp_jump(c, 0x85f61bu); return; }  /* 0085f614 JNE 0x85f61b */
    c->eip = 0x85f614u; recomp_jump(c, 0x85f616u); return;
}
__attribute__((noinline)) void fn_0085f616(X86 *RECOMP_CTX c) {
    {   /* 0085f616 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f61bu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x85f616u; recomp_jump(c, 0x85f61bu); return;
}
__attribute__((noinline)) void fn_0085f61b(X86 *RECOMP_CTX c) {
    {   /* 0085f61b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[1];  /* 0085f61d LEA ECX,dword ptr [ECX] */
    c->eip = 0x85f61du; recomp_jump(c, 0x85f620u); return;
}
__attribute__((noinline)) void fn_0085f620(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0085f620 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0085f624 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f625 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f62au);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x85f625u; recomp_jump(c, 0x85f62au); return;
}
__attribute__((noinline)) void fn_0085f62a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0085f62a MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0085f62e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f630 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f632 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f633 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x1u));  /* 0085f634 MOV dword ptr [ESP + 0x34],0x1 */
    {   /* 0085f63c CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f641u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x85f63cu; recomp_jump(c, 0x85f641u); return;
}
__attribute__((noinline)) void fn_0085f641(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 0085f641 MOV ECX,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0085f644 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0085f648 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0085f64b ADD ESP,0x14 */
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
    {   /* 0085f64e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f64f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f650 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f655u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x85f650u; recomp_jump(c, 0x85f655u); return;
}
__attribute__((noinline)) void fn_0085f655(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0085f655 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0085f659 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0085f65b MOV dword ptr [ESP + 0x20],EBX */
    if (c->eflags_zf) { c->eip = 0x85f65fu; recomp_jump(c, 0x85f677u); return; }  /* 0085f65f JE 0x85f677 */
    c->eip = 0x85f65fu; recomp_jump(c, 0x85f661u); return;
}
__attribute__((noinline)) void fn_0085f661(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x5cu));  /* 0085f661 MOV EBP,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0085f664 MOV ECX,EAX */
    {   /* 0085f666 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 0085f669 DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[5];  /* 0085f66a MOV EDX,EBP */
    {   /* 0085f66c TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0085f66e MOV dword ptr [EAX],EBP */
    if (!c->eflags_zf) { c->eip = 0x85f670u; recomp_jump(c, 0x85f677u); return; }  /* 0085f670 JNE 0x85f677 */
    c->eip = 0x85f670u; recomp_jump(c, 0x85f672u); return;
}
__attribute__((noinline)) void fn_0085f672(X86 *RECOMP_CTX c) {
    {   /* 0085f672 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f677u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85f672u; recomp_jump(c, 0x85f677u); return;
}
__attribute__((noinline)) void fn_0085f677(X86 *RECOMP_CTX c) {
    {   /* 0085f677 INC EDI */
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
    {   /* 0085f678 CMP EDI,0x4 */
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
    if (c->eflags_cf) { c->eip = 0x85f67bu; recomp_jump(c, 0x85f620u); return; }  /* 0085f67b JB 0x85f620 */
    c->eip = 0x85f67bu; recomp_jump(c, 0x85f67du); return;
}
__attribute__((noinline)) void fn_0085f67d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085f67d MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 0085f680 MOV EAX,dword ptr [ESI + 0x90] */
    c->r[3] = rd32((c->r[6] + c->r[0] * 4u + 0x94u));  /* 0085f686 MOV EBX,dword ptr [ESI + EAX*0x4 + 0x94] */
    c->r[5] = rd32((c->r[7] + 0x58u));  /* 0085f68d MOV EBP,dword ptr [EDI + 0x58] */
    {   /* 0085f690 ADD EDI,0x58 */
        uint32_t a_ = c->r[7], b_ = 0x58u;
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
    {   /* 0085f693 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f695u; recomp_jump(c, 0x85f6c6u); return; }  /* 0085f695 JE 0x85f6c6 */
    c->eip = 0x85f695u; recomp_jump(c, 0x85f697u); return;
}
__attribute__((noinline)) void fn_0085f697(X86 *RECOMP_CTX c) {
    {   /* 0085f697 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f699u; recomp_jump(c, 0x85f6b6u); return; }  /* 0085f699 JE 0x85f6b6 */
    c->eip = 0x85f699u; recomp_jump(c, 0x85f69bu); return;
}
__attribute__((noinline)) void fn_0085f69b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 0085f69b LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 0085f69e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f69f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f6a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f69fu; recomp_jump(c, 0x85f6a5u); return;
}
__attribute__((noinline)) void fn_0085f6a5(X86 *RECOMP_CTX c) {
    {   /* 0085f6a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f6a7u; recomp_jump(c, 0x85f6b6u); return; }  /* 0085f6a7 JNE 0x85f6b6 */
    c->eip = 0x85f6a7u; recomp_jump(c, 0x85f6a9u); return;
}
__attribute__((noinline)) void fn_0085f6a9(X86 *RECOMP_CTX c) {
    {   /* 0085f6a9 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f6abu; recomp_jump(c, 0x85f6b6u); return; }  /* 0085f6ab JE 0x85f6b6 */
    c->eip = 0x85f6abu; recomp_jump(c, 0x85f6adu); return;
}
__attribute__((noinline)) void fn_0085f6ad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0085f6ad MOV EDX,dword ptr [EBP] */
    {   /* 0085f6b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0085f6b2 MOV ECX,EBP */
    {   /* 0085f6b4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f6b6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f6b4u; recomp_jump(c, 0x85f6b6u); return;
}
__attribute__((noinline)) void fn_0085f6b6(X86 *RECOMP_CTX c) {
    {   /* 0085f6b6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0085f6b8 MOV dword ptr [EDI],EBX */
    if (c->eflags_zf) { c->eip = 0x85f6bau; recomp_jump(c, 0x85f6c6u); return; }  /* 0085f6ba JE 0x85f6c6 */
    c->eip = 0x85f6bau; recomp_jump(c, 0x85f6bcu); return;
}
__attribute__((noinline)) void fn_0085f6bc(X86 *RECOMP_CTX c) {
    {   /* 0085f6bc ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085f6bf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f6c0 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85f6c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f6c0u; recomp_jump(c, 0x85f6c6u); return;
}
__attribute__((noinline)) void fn_0085f6c6(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x70u));  /* 0085f6c6 MOV EBX,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 0085f6c9 MOV EAX,dword ptr [ESI + 0x90] */
    c->r[5] = rd32((c->r[6] + c->r[0] * 4u + 0xa0u));  /* 0085f6cf MOV EBP,dword ptr [ESI + EAX*0x4 + 0xa0] */
    c->r[7] = rd32((c->r[3] + 0x44u));  /* 0085f6d6 MOV EDI,dword ptr [EBX + 0x44] */
    {   /* 0085f6d9 ADD EBX,0x44 */
        uint32_t a_ = c->r[3], b_ = 0x44u;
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
    {   /* 0085f6dc CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f6deu; recomp_jump(c, 0x85f70eu); return; }  /* 0085f6de JE 0x85f70e */
    c->eip = 0x85f6deu; recomp_jump(c, 0x85f6e0u); return;
}
__attribute__((noinline)) void fn_0085f6e0(X86 *RECOMP_CTX c) {
    {   /* 0085f6e0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f6e2u; recomp_jump(c, 0x85f6feu); return; }  /* 0085f6e2 JE 0x85f6fe */
    c->eip = 0x85f6e2u; recomp_jump(c, 0x85f6e4u); return;
}
__attribute__((noinline)) void fn_0085f6e4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0085f6e4 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0085f6e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f6e8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f6eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f6e8u; recomp_jump(c, 0x85f6eeu); return;
}
__attribute__((noinline)) void fn_0085f6ee(X86 *RECOMP_CTX c) {
    {   /* 0085f6ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f6f0u; recomp_jump(c, 0x85f6feu); return; }  /* 0085f6f0 JNE 0x85f6fe */
    c->eip = 0x85f6f0u; recomp_jump(c, 0x85f6f2u); return;
}
__attribute__((noinline)) void fn_0085f6f2(X86 *RECOMP_CTX c) {
    {   /* 0085f6f2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f6f4u; recomp_jump(c, 0x85f6feu); return; }  /* 0085f6f4 JE 0x85f6fe */
    c->eip = 0x85f6f4u; recomp_jump(c, 0x85f6f6u); return;
}
__attribute__((noinline)) void fn_0085f6f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085f6f6 MOV EDX,dword ptr [EDI] */
    {   /* 0085f6f8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085f6fa MOV ECX,EDI */
    {   /* 0085f6fc CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f6feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f6fcu; recomp_jump(c, 0x85f6feu); return;
}
__attribute__((noinline)) void fn_0085f6fe(X86 *RECOMP_CTX c) {
    {   /* 0085f6fe TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0085f700 MOV dword ptr [EBX],EBP */
    if (c->eflags_zf) { c->eip = 0x85f702u; recomp_jump(c, 0x85f70eu); return; }  /* 0085f702 JE 0x85f70e */
    c->eip = 0x85f702u; recomp_jump(c, 0x85f704u); return;
}
__attribute__((noinline)) void fn_0085f704(X86 *RECOMP_CTX c) {
    {   /* 0085f704 ADD EBP,0x4 */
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
    {   /* 0085f707 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f708 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85f70eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f708u; recomp_jump(c, 0x85f70eu); return;
}
__attribute__((noinline)) void fn_0085f70e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085f70e MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0085f711 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0085f714 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085f716 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0085f717 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x85f718u; recomp_jump(c, 0x85f722u); return; }  /* 0085f718 JNE 0x85f722 */
    c->eip = 0x85f718u; recomp_jump(c, 0x85f71au); return;
}
__attribute__((noinline)) void fn_0085f71a(X86 *RECOMP_CTX c) {
    {   /* 0085f71a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f71fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85f71au; recomp_jump(c, 0x85f71fu); return;
}
__attribute__((noinline)) void fn_0085f71f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0085f71f MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x85f71fu; recomp_jump(c, 0x85f722u); return;
}
__attribute__((noinline)) void fn_0085f722(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0085f722 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0085f725 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f727 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f729 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f72b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f730u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85f72bu; recomp_jump(c, 0x85f730u); return;
}
__attribute__((noinline)) void fn_0085f730(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085f730 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0085f733 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0085f736 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f738u; recomp_jump(c, 0x85f742u); return; }  /* 0085f738 JNE 0x85f742 */
    c->eip = 0x85f738u; recomp_jump(c, 0x85f73au); return;
}
__attribute__((noinline)) void fn_0085f73a(X86 *RECOMP_CTX c) {
    {   /* 0085f73a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f73fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85f73au; recomp_jump(c, 0x85f73fu); return;
}
__attribute__((noinline)) void fn_0085f73f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0085f73f MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x85f73fu; recomp_jump(c, 0x85f742u); return;
}
__attribute__((noinline)) void fn_0085f742(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0085f742 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0085f745 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f747 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f749 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f74b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f750u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85f74bu; recomp_jump(c, 0x85f750u); return;
}
__attribute__((noinline)) void fn_0085f750(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085f750 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0085f753 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0085f756 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f758u; recomp_jump(c, 0x85f762u); return; }  /* 0085f758 JNE 0x85f762 */
    c->eip = 0x85f758u; recomp_jump(c, 0x85f75au); return;
}
__attribute__((noinline)) void fn_0085f75a(X86 *RECOMP_CTX c) {
    {   /* 0085f75a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f75fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85f75au; recomp_jump(c, 0x85f75fu); return;
}
__attribute__((noinline)) void fn_0085f75f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0085f75f MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x85f75fu; recomp_jump(c, 0x85f762u); return;
}
__attribute__((noinline)) void fn_0085f762(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0085f762 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0085f765 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f767 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f769 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f76b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f770u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85f76bu; recomp_jump(c, 0x85f770u); return;
}
__attribute__((noinline)) void fn_0085f770(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085f770 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0085f773 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0085f776 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f778u; recomp_jump(c, 0x85f782u); return; }  /* 0085f778 JNE 0x85f782 */
    c->eip = 0x85f778u; recomp_jump(c, 0x85f77au); return;
}
__attribute__((noinline)) void fn_0085f77a(X86 *RECOMP_CTX c) {
    {   /* 0085f77a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f77fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85f77au; recomp_jump(c, 0x85f77fu); return;
}
__attribute__((noinline)) void fn_0085f77f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0085f77f MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x85f77fu; recomp_jump(c, 0x85f782u); return;
}
__attribute__((noinline)) void fn_0085f782(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0085f782 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0085f785 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f787 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f789 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f78b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f790u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85f78bu; recomp_jump(c, 0x85f790u); return;
}
__attribute__((noinline)) void fn_0085f790(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x70u));  /* 0085f790 MOV ESI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0085f793 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0085f796 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f798u; recomp_jump(c, 0x85f7a2u); return; }  /* 0085f798 JNE 0x85f7a2 */
    c->eip = 0x85f798u; recomp_jump(c, 0x85f79au); return;
}
__attribute__((noinline)) void fn_0085f79a(X86 *RECOMP_CTX c) {
    {   /* 0085f79a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f79fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85f79au; recomp_jump(c, 0x85f79fu); return;
}
__attribute__((noinline)) void fn_0085f79f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0085f79f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x85f79fu; recomp_jump(c, 0x85f7a2u); return;
}
__attribute__((noinline)) void fn_0085f7a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0085f7a2 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0085f7a5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f7a7 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f7a9 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f7ae CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f7b3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85f7aeu; recomp_jump(c, 0x85f7b3u); return;
}
__attribute__((noinline)) void fn_0085f7b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0085f7b3 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0085f7b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0085f7b8 MOV AL,0x1 */
    {   /* 0085f7ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085f7bb MOV dword ptr FS:[0x0],ECX */
    {   /* 0085f7c2 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085f7c5 RET */
}
__attribute__((noinline)) void fn_0085f7d0(X86 *RECOMP_CTX c) {
    {   /* 0085f7d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f7d2 PUSH 0x98e2c6 */
        uint32_t v_ = 0x98e2c6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085f7d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085f7dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085f7de MOV dword ptr FS:[0x0],ESP */
    {   /* 0085f7e5 SUB ESP,0x8 */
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
    {   /* 0085f7e8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f7e9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f7ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085f7eb MOV ESI,ECX */
    {   /* 0085f7ed PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0085f7ee MOV dword ptr [ESP + 0x14],ESI */
    {   /* 0085f7f2 CALL 0x8bc480 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f7f7u);
        recomp_call(c, 0x8bc480u);
    }
    c->eip = 0x85f7f2u; recomp_jump(c, 0x85f7f7u); return;
}
__attribute__((noinline)) void fn_0085f7f7(X86 *RECOMP_CTX c) {
    {   /* 0085f7f7 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f7fc PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f801 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f803 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x94u);  /* 0085f805 LEA EAX,dword ptr [ESI + 0x94] */
    {   /* 0085f80b XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085f80d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[5]));  /* 0085f80e MOV dword ptr [ESP + 0x34],EBP */
    wr32(c->r[6], (uint32_t)(0xa58780u));  /* 0085f812 MOV dword ptr [ESI],0xa58780 */
    {   /* 0085f818 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x85f81du);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x85f818u; recomp_jump(c, 0x85f81du); return;
}
__attribute__((noinline)) void fn_0085f81d(X86 *RECOMP_CTX c) {
    {   /* 0085f81d PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f822 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f827 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f829 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0xa0u);  /* 0085f82b LEA EBX,dword ptr [ESI + 0xa0] */
    {   /* 0085f831 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x34u), (uint8_t)(0x1u));  /* 0085f832 MOV byte ptr [ESP + 0x34],0x1 */
    {   /* 0085f837 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x85f83cu);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x85f837u; recomp_jump(c, 0x85f83cu); return;
}
__attribute__((noinline)) void fn_0085f83c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xe0u), (uint32_t)(c->r[5]));  /* 0085f83c MOV dword ptr [ESI + 0xe0],EBP */
    wr32((c->r[6] + 0xacu), (uint32_t)(c->r[5]));  /* 0085f842 MOV dword ptr [ESI + 0xac],EBP */
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[5]));  /* 0085f848 MOV dword ptr [ESI + 0x90],EBP */
    c->r[7] = rd32((c->r[6] + 0xe0u));  /* 0085f84e MOV EDI,dword ptr [ESI + 0xe0] */
    {   /* 0085f854 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x3u));  /* 0085f856 MOV byte ptr [ESP + 0x20],0x3 */
    if (c->eflags_zf) { c->eip = 0x85f85bu; recomp_jump(c, 0x85f87du); return; }  /* 0085f85b JE 0x85f87d */
    c->eip = 0x85f85bu; recomp_jump(c, 0x85f85du); return;
}
__attribute__((noinline)) void fn_0085f85d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0085f85d LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0085f860 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f861 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f867u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f861u; recomp_jump(c, 0x85f867u); return;
}
__attribute__((noinline)) void fn_0085f867(X86 *RECOMP_CTX c) {
    {   /* 0085f867 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f869u; recomp_jump(c, 0x85f877u); return; }  /* 0085f869 JNE 0x85f877 */
    c->eip = 0x85f869u; recomp_jump(c, 0x85f86bu); return;
}
__attribute__((noinline)) void fn_0085f86b(X86 *RECOMP_CTX c) {
    {   /* 0085f86b CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f86du; recomp_jump(c, 0x85f877u); return; }  /* 0085f86d JE 0x85f877 */
    c->eip = 0x85f86du; recomp_jump(c, 0x85f86fu); return;
}
__attribute__((noinline)) void fn_0085f86f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085f86f MOV EDX,dword ptr [EDI] */
    {   /* 0085f871 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085f873 MOV ECX,EDI */
    {   /* 0085f875 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f877u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f875u; recomp_jump(c, 0x85f877u); return;
}
__attribute__((noinline)) void fn_0085f877(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xe0u), (uint32_t)(c->r[5]));  /* 0085f877 MOV dword ptr [ESI + 0xe0],EBP */
    c->eip = 0x85f877u; recomp_jump(c, 0x85f87du); return;
}
__attribute__((noinline)) void fn_0085f87d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3u));  /* 0085f87d MOV dword ptr [ESP + 0x10],0x3 */
    c->eip = 0x85f87du; recomp_jump(c, 0x85f885u); return;
}
__attribute__((noinline)) void fn_0085f885(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0xfffffff4u));  /* 0085f885 MOV EDI,dword ptr [EBX + -0xc] */
    {   /* 0085f888 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f88au; recomp_jump(c, 0x85f8a9u); return; }  /* 0085f88a JE 0x85f8a9 */
    c->eip = 0x85f88au; recomp_jump(c, 0x85f88cu); return;
}
__attribute__((noinline)) void fn_0085f88c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085f88c LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085f88f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f890 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f896u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f890u; recomp_jump(c, 0x85f896u); return;
}
__attribute__((noinline)) void fn_0085f896(X86 *RECOMP_CTX c) {
    {   /* 0085f896 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f898u; recomp_jump(c, 0x85f8a6u); return; }  /* 0085f898 JNE 0x85f8a6 */
    c->eip = 0x85f898u; recomp_jump(c, 0x85f89au); return;
}
__attribute__((noinline)) void fn_0085f89a(X86 *RECOMP_CTX c) {
    {   /* 0085f89a CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f89cu; recomp_jump(c, 0x85f8a6u); return; }  /* 0085f89c JE 0x85f8a6 */
    c->eip = 0x85f89cu; recomp_jump(c, 0x85f89eu); return;
}
__attribute__((noinline)) void fn_0085f89e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085f89e MOV EDX,dword ptr [EDI] */
    {   /* 0085f8a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085f8a2 MOV ECX,EDI */
    {   /* 0085f8a4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f8a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f8a4u; recomp_jump(c, 0x85f8a6u); return;
}
__attribute__((noinline)) void fn_0085f8a6(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0xfffffff4u), (uint32_t)(c->r[5]));  /* 0085f8a6 MOV dword ptr [EBX + -0xc],EBP */
    c->eip = 0x85f8a6u; recomp_jump(c, 0x85f8a9u); return;
}
__attribute__((noinline)) void fn_0085f8a9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 0085f8a9 MOV EDI,dword ptr [EBX] */
    {   /* 0085f8ab CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f8adu; recomp_jump(c, 0x85f8cbu); return; }  /* 0085f8ad JE 0x85f8cb */
    c->eip = 0x85f8adu; recomp_jump(c, 0x85f8afu); return;
}
__attribute__((noinline)) void fn_0085f8af(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085f8af LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085f8b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f8b3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85f8b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f8b3u; recomp_jump(c, 0x85f8b9u); return;
}
__attribute__((noinline)) void fn_0085f8b9(X86 *RECOMP_CTX c) {
    {   /* 0085f8b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85f8bbu; recomp_jump(c, 0x85f8c9u); return; }  /* 0085f8bb JNE 0x85f8c9 */
    c->eip = 0x85f8bbu; recomp_jump(c, 0x85f8bdu); return;
}
__attribute__((noinline)) void fn_0085f8bd(X86 *RECOMP_CTX c) {
    {   /* 0085f8bd CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f8bfu; recomp_jump(c, 0x85f8c9u); return; }  /* 0085f8bf JE 0x85f8c9 */
    c->eip = 0x85f8bfu; recomp_jump(c, 0x85f8c1u); return;
}
__attribute__((noinline)) void fn_0085f8c1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085f8c1 MOV EDX,dword ptr [EDI] */
    {   /* 0085f8c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085f8c5 MOV ECX,EDI */
    {   /* 0085f8c7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85f8c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f8c7u; recomp_jump(c, 0x85f8c9u); return;
}
__attribute__((noinline)) void fn_0085f8c9(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0085f8c9 MOV dword ptr [EBX],EBP */
    c->eip = 0x85f8c9u; recomp_jump(c, 0x85f8cbu); return;
}
__attribute__((noinline)) void fn_0085f8cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0085f8cb MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0085f8cf ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085f8d2 DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0085f8d3 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x85f8d7u; recomp_jump(c, 0x85f885u); return; }  /* 0085f8d7 JNE 0x85f885 */
    c->eip = 0x85f8d7u; recomp_jump(c, 0x85f8d9u); return;
}
__attribute__((noinline)) void fn_0085f8d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0085f8d9 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0085f8dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0085f8de MOV EAX,ESI */
    {   /* 0085f8e0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085f8e1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0085f8e2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085f8e3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085f8ea ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085f8ed RET */
}
__attribute__((noinline)) void fn_0085f8f0(X86 *RECOMP_CTX c) {
    {   /* 0085f8f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085f8f1 MOV ESI,ECX */
    {   /* 0085f8f3 CALL 0x85e930 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f8f8u);
        recomp_call(c, 0x85e930u);
    }
    c->eip = 0x85f8f3u; recomp_jump(c, 0x85f8f8u); return;
}
__attribute__((noinline)) void fn_0085f8f8(X86 *RECOMP_CTX c) {
    {   /* 0085f8f8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f8fdu; recomp_jump(c, 0x85f908u); return; }  /* 0085f8fd JE 0x85f908 */
    c->eip = 0x85f8fdu; recomp_jump(c, 0x85f8ffu); return;
}
__attribute__((noinline)) void fn_0085f8ff(X86 *RECOMP_CTX c) {
    {   /* 0085f8ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f900 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f905u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x85f900u; recomp_jump(c, 0x85f905u); return;
}
__attribute__((noinline)) void fn_0085f905(X86 *RECOMP_CTX c) {
    {   /* 0085f905 ADD ESP,0x4 */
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
    c->eip = 0x85f905u; recomp_jump(c, 0x85f908u); return;
}
__attribute__((noinline)) void fn_0085f908(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0085f908 MOV EAX,ESI */
    {   /* 0085f90a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0085f90b RET 0x4 */
}
__attribute__((noinline)) void fn_0085f910(X86 *RECOMP_CTX c) {
    {   /* 0085f910 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f912 PUSH 0x98e318 */
        uint32_t v_ = 0x98e318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085f917 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085f91d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085f91e MOV dword ptr FS:[0x0],ESP */
    {   /* 0085f925 SUB ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    {   /* 0085f928 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f929 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085f92a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085f92b MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0085f92d MOV EAX,dword ptr [ESI] */
    {   /* 0085f92f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085f931 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0085f932 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0085f936 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x85f93cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85f936u; recomp_jump(c, 0x85f93cu); return;
}
__attribute__((noinline)) void fn_0085f93c(X86 *RECOMP_CTX c) {
    {   /* 0085f93c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0085f93e MOV dword ptr [ESP + 0x14],EBP */
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 0085f942 MOV EAX,dword ptr [ESI + 0x90] */
    {   /* 0085f948 SUB EAX,EBX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0085f94a MOV dword ptr [ESP + 0x28],EBX */
    if (c->eflags_zf) { c->eip = 0x85f94eu; recomp_jump(c, 0x85fabau); return; }  /* 0085f94e JE 0x85faba */
    c->eip = 0x85f94eu; recomp_jump(c, 0x85f954u); return;
}
__attribute__((noinline)) void fn_0085f954(X86 *RECOMP_CTX c) {
    {   /* 0085f954 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x85f955u; recomp_jump(c, 0x85f9deu); return; }  /* 0085f955 JE 0x85f9de */
    c->eip = 0x85f955u; recomp_jump(c, 0x85f95bu); return;
}
__attribute__((noinline)) void fn_0085f95b(X86 *RECOMP_CTX c) {
    {   /* 0085f95b DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x85f95cu; recomp_jump(c, 0x85faecu); return; }  /* 0085f95c JNE 0x85faec */
    c->eip = 0x85f95cu; recomp_jump(c, 0x85f962u); return;
}
__attribute__((noinline)) void fn_0085f962(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0085f962 MOV EAX,dword ptr [ESI + 0x70] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 0085f965 MOV ECX,dword ptr [EAX + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 0085f968 MOV EAX,dword ptr [ECX] */
    {   /* 0085f96a CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85f96cu; recomp_jump(c, 0x85f97bu); return; }  /* 0085f96c JE 0x85f97b */
    c->eip = 0x85f96cu; recomp_jump(c, 0x85f96eu); return;
}
__attribute__((noinline)) void fn_0085f96e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x5cu));  /* 0085f96e MOV ECX,dword ptr [EAX + 0x5c] */
    c->r[5] = c->r[0];  /* 0085f971 MOV EBP,EAX */
    {   /* 0085f973 INC ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0085f974 MOV dword ptr [ESP + 0x14],EBP */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 0085f978 MOV dword ptr [EAX + 0x5c],ECX */
    c->eip = 0x85f978u; recomp_jump(c, 0x85f97bu); return;
}
__attribute__((noinline)) void fn_0085f97b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 0085f97b MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 0085f97e CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f983u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x85f97eu; recomp_jump(c, 0x85f983u); return;
}
__attribute__((noinline)) void fn_0085f983(X86 *RECOMP_CTX c) {
    {   /* 0085f983 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0085f984 MOV ECX,EBP */
    {   /* 0085f986 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f98bu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x85f986u; recomp_jump(c, 0x85f98bu); return;
}
__attribute__((noinline)) void fn_0085f98b(X86 *RECOMP_CTX c) {
    {   /* 0085f98b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0085f98d MOV ECX,EBP */
    {   /* 0085f98f CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f994u);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x85f98fu; recomp_jump(c, 0x85f994u); return;
}
__attribute__((noinline)) void fn_0085f994(X86 *RECOMP_CTX c) {
    {   /* 0085f994 CMP dword ptr [ESI + 0xe0],EBX */
        uint32_t ad_ = (c->r[6] + 0xe0u);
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
    if (c->eflags_zf) { c->eip = 0x85f99au; recomp_jump(c, 0x85faecu); return; }  /* 0085f99a JE 0x85faec */
    c->eip = 0x85f99au; recomp_jump(c, 0x85f9a0u); return;
}
__attribute__((noinline)) void fn_0085f9a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0085f9a0 MOV EAX,dword ptr [ESI + 0x70] */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 0085f9a3 MOV EDX,dword ptr [EAX + 0x24] */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0085f9a6 MOV EDI,dword ptr [EDX + 0x4] */
    {   /* 0085f9a9 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85f9abu; recomp_jump(c, 0x85f9cau); return; }  /* 0085f9ab JE 0x85f9ca */
    c->eip = 0x85f9abu; recomp_jump(c, 0x85f9adu); return;
}
__attribute__((noinline)) void fn_0085f9ad(X86 *RECOMP_CTX c) {
    {   /* 0085f9ad CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f9afu; recomp_jump(c, 0x85f9bdu); return; }  /* 0085f9af JE 0x85f9bd */
    c->eip = 0x85f9afu; recomp_jump(c, 0x85f9b1u); return;
}
__attribute__((noinline)) void fn_0085f9b1(X86 *RECOMP_CTX c) {
    {   /* 0085f9b1 DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x85f9b4u; recomp_jump(c, 0x85f9bdu); return; }  /* 0085f9b4 JNE 0x85f9bd */
    c->eip = 0x85f9b4u; recomp_jump(c, 0x85f9b6u); return;
}
__attribute__((noinline)) void fn_0085f9b6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0085f9b6 MOV ECX,EBP */
    {   /* 0085f9b8 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f9bdu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85f9b8u; recomp_jump(c, 0x85f9bdu); return;
}
__attribute__((noinline)) void fn_0085f9bd(X86 *RECOMP_CTX c) {
    {   /* 0085f9bd CMP EDI,EBX */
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
    c->r[5] = c->r[7];  /* 0085f9bf MOV EBP,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0085f9c1 MOV dword ptr [ESP + 0x14],EBP */
    if (c->eflags_zf) { c->eip = 0x85f9c5u; recomp_jump(c, 0x85f9cau); return; }  /* 0085f9c5 JE 0x85f9ca */
    c->eip = 0x85f9c5u; recomp_jump(c, 0x85f9c7u); return;
}
__attribute__((noinline)) void fn_0085f9c7(X86 *RECOMP_CTX c) {
    {   /* 0085f9c7 INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x85f9c7u; recomp_jump(c, 0x85f9cau); return;
}
__attribute__((noinline)) void fn_0085f9ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xe0u));  /* 0085f9ca MOV EAX,dword ptr [ESI + 0xe0] */
    {   /* 0085f9d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0085f9d1 MOV ECX,EBP */
    {   /* 0085f9d3 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85f9d8u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x85f9d3u; recomp_jump(c, 0x85f9d8u); return;
}
__attribute__((noinline)) void fn_0085f9d8(X86 *RECOMP_CTX c) {
    {   /* 0085f9d8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x85f9d9u; recomp_jump(c, 0x85fae5u); return;  /* 0085f9d9 JMP 0x85fae5 */
}
__attribute__((noinline)) void fn_0085f9de(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0085f9de MOV dword ptr [ESP + 0x1c],EBX */
    c->eip = 0x85f9deu; recomp_jump(c, 0x85f9e2u); return;
}
__attribute__((noinline)) void fn_0085f9e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0085f9e2 MOV EAX,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 0085f9e5 MOV EAX,dword ptr [EAX + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0085f9e8 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[7] = rd32((c->r[1] + c->r[0]));  /* 0085f9ec MOV EDI,dword ptr [ECX + EAX*0x1] */
    {   /* 0085f9ef CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x85f9f1u; recomp_jump(c, 0x85fa10u); return; }  /* 0085f9f1 JE 0x85fa10 */
    c->eip = 0x85f9f1u; recomp_jump(c, 0x85f9f3u); return;
}
__attribute__((noinline)) void fn_0085f9f3(X86 *RECOMP_CTX c) {
    {   /* 0085f9f3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85f9f5u; recomp_jump(c, 0x85fa03u); return; }  /* 0085f9f5 JE 0x85fa03 */
    c->eip = 0x85f9f5u; recomp_jump(c, 0x85f9f7u); return;
}
__attribute__((noinline)) void fn_0085f9f7(X86 *RECOMP_CTX c) {
    {   /* 0085f9f7 DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x85f9fau; recomp_jump(c, 0x85fa03u); return; }  /* 0085f9fa JNE 0x85fa03 */
    c->eip = 0x85f9fau; recomp_jump(c, 0x85f9fcu); return;
}
__attribute__((noinline)) void fn_0085f9fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0085f9fc MOV ECX,EBP */
    {   /* 0085f9fe CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fa03u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85f9feu; recomp_jump(c, 0x85fa03u); return;
}
__attribute__((noinline)) void fn_0085fa03(X86 *RECOMP_CTX c) {
    {   /* 0085fa03 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[7];  /* 0085fa05 MOV EBP,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0085fa07 MOV dword ptr [ESP + 0x14],EBP */
    if (c->eflags_zf) { c->eip = 0x85fa0bu; recomp_jump(c, 0x85fa10u); return; }  /* 0085fa0b JE 0x85fa10 */
    c->eip = 0x85fa0bu; recomp_jump(c, 0x85fa0du); return;
}
__attribute__((noinline)) void fn_0085fa0d(X86 *RECOMP_CTX c) {
    {   /* 0085fa0d INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x85fa0du; recomp_jump(c, 0x85fa10u); return;
}
__attribute__((noinline)) void fn_0085fa10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 0085fa10 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 0085fa13 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fa15u; recomp_jump(c, 0x85fa20u); return; }  /* 0085fa15 JE 0x85fa20 */
    c->eip = 0x85fa15u; recomp_jump(c, 0x85fa17u); return;
}
__attribute__((noinline)) void fn_0085fa17(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0085fa17 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0085fa1b ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x85fa1eu; recomp_jump(c, 0x85fa35u); return;  /* 0085fa1e JMP 0x85fa35 */
}
__attribute__((noinline)) void fn_0085fa20(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0085fa20 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0085fa24 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085fa26 OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0085fa29 MOV dword ptr [ESP + 0x18],ECX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0085fa2d LEA EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0085fa31 MOV dword ptr [ESP + 0x10],EDX */
    c->eip = 0x85fa31u; recomp_jump(c, 0x85fa35u); return;
}
__attribute__((noinline)) void fn_0085fa35(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[0]);  /* 0085fa35 MOV EBX,dword ptr [EAX] */
    {   /* 0085fa37 TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fa3cu; recomp_jump(c, 0x85fa65u); return; }  /* 0085fa3c JE 0x85fa65 */
    c->eip = 0x85fa3cu; recomp_jump(c, 0x85fa3eu); return;
}
__attribute__((noinline)) void fn_0085fa3e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0085fa3e MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0085fa42 AND EDX,0xfffffffe */
        uint32_t r_ = (c->r[2] & 0xfffffffeu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085fa45 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0085fa47 MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_zf) { c->eip = 0x85fa4bu; recomp_jump(c, 0x85fa65u); return; }  /* 0085fa4b JE 0x85fa65 */
    c->eip = 0x85fa4bu; recomp_jump(c, 0x85fa4du); return;
}
__attribute__((noinline)) void fn_0085fa4d(X86 *RECOMP_CTX c) {
    {   /* 0085fa4d ADD ECX,0x4 */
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
    {   /* 0085fa50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fa51 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fa57u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fa51u; recomp_jump(c, 0x85fa57u); return;
}
__attribute__((noinline)) void fn_0085fa57(X86 *RECOMP_CTX c) {
    {   /* 0085fa57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fa59u; recomp_jump(c, 0x85fa65u); return; }  /* 0085fa59 JNE 0x85fa65 */
    c->eip = 0x85fa59u; recomp_jump(c, 0x85fa5bu); return;
}
__attribute__((noinline)) void fn_0085fa5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0085fa5b MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[1]);  /* 0085fa5f MOV EDX,dword ptr [ECX] */
    {   /* 0085fa61 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fa63 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fa65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fa63u; recomp_jump(c, 0x85fa65u); return;
}
__attribute__((noinline)) void fn_0085fa65(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 0085fa65 MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 0085fa68 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85fa6au; recomp_jump(c, 0x85fa9bu); return; }  /* 0085fa6a JE 0x85fa9b */
    c->eip = 0x85fa6au; recomp_jump(c, 0x85fa6cu); return;
}
__attribute__((noinline)) void fn_0085fa6c(X86 *RECOMP_CTX c) {
    {   /* 0085fa6c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fa6eu; recomp_jump(c, 0x85fa8au); return; }  /* 0085fa6e JE 0x85fa8a */
    c->eip = 0x85fa6eu; recomp_jump(c, 0x85fa70u); return;
}
__attribute__((noinline)) void fn_0085fa70(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085fa70 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085fa73 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fa74 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fa7au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fa74u; recomp_jump(c, 0x85fa7au); return;
}
__attribute__((noinline)) void fn_0085fa7a(X86 *RECOMP_CTX c) {
    {   /* 0085fa7a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fa7cu; recomp_jump(c, 0x85fa8au); return; }  /* 0085fa7c JNE 0x85fa8a */
    c->eip = 0x85fa7cu; recomp_jump(c, 0x85fa7eu); return;
}
__attribute__((noinline)) void fn_0085fa7e(X86 *RECOMP_CTX c) {
    {   /* 0085fa7e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fa80u; recomp_jump(c, 0x85fa8au); return; }  /* 0085fa80 JE 0x85fa8a */
    c->eip = 0x85fa80u; recomp_jump(c, 0x85fa82u); return;
}
__attribute__((noinline)) void fn_0085fa82(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085fa82 MOV EDX,dword ptr [EDI] */
    {   /* 0085fa84 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085fa86 MOV ECX,EDI */
    {   /* 0085fa88 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fa8au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fa88u; recomp_jump(c, 0x85fa8au); return;
}
__attribute__((noinline)) void fn_0085fa8a(X86 *RECOMP_CTX c) {
    {   /* 0085fa8a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 0085fa8c MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x85fa8fu; recomp_jump(c, 0x85fa9bu); return; }  /* 0085fa8f JE 0x85fa9b */
    c->eip = 0x85fa8fu; recomp_jump(c, 0x85fa91u); return;
}
__attribute__((noinline)) void fn_0085fa91(X86 *RECOMP_CTX c) {
    {   /* 0085fa91 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085fa94 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fa95 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85fa9bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fa95u; recomp_jump(c, 0x85fa9bu); return;
}
__attribute__((noinline)) void fn_0085fa9b(X86 *RECOMP_CTX c) {
    {   /* 0085fa9b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0085fa9d MOV ECX,EBP */
    {   /* 0085fa9f CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85faa4u);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x85fa9fu; recomp_jump(c, 0x85faa4u); return;
}
__attribute__((noinline)) void fn_0085faa4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0085faa4 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0085faa8 ADD EAX,0x4 */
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
    {   /* 0085faab CMP EAX,0x10 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0085faae MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x85fab2u; recomp_jump(c, 0x85f9e2u); return; }  /* 0085fab2 JL 0x85f9e2 */
    c->eip = 0x85fab2u; recomp_jump(c, 0x85fab8u); return;
}
__attribute__((noinline)) void fn_0085fab8(X86 *RECOMP_CTX c) {
    c->eip = 0x85fab8u; recomp_jump(c, 0x85faecu); return;  /* 0085fab8 JMP 0x85faec */
}
__attribute__((noinline)) void fn_0085faba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0085faba MOV EAX,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 0085fabd MOV EAX,dword ptr [EAX + 0x24] */
    c->r[0] = rd32(c->r[0]);  /* 0085fac0 MOV EAX,dword ptr [EAX] */
    {   /* 0085fac2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85fac4u; recomp_jump(c, 0x85fad3u); return; }  /* 0085fac4 JE 0x85fad3 */
    c->eip = 0x85fac4u; recomp_jump(c, 0x85fac6u); return;
}
__attribute__((noinline)) void fn_0085fac6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x5cu));  /* 0085fac6 MOV ECX,dword ptr [EAX + 0x5c] */
    c->r[5] = c->r[0];  /* 0085fac9 MOV EBP,EAX */
    {   /* 0085facb INC ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0085facc MOV dword ptr [ESP + 0x14],EBP */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 0085fad0 MOV dword ptr [EAX + 0x5c],ECX */
    c->eip = 0x85fad0u; recomp_jump(c, 0x85fad3u); return;
}
__attribute__((noinline)) void fn_0085fad3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 0085fad3 MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 0085fad6 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fadbu);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x85fad6u; recomp_jump(c, 0x85fadbu); return;
}
__attribute__((noinline)) void fn_0085fadb(X86 *RECOMP_CTX c) {
    {   /* 0085fadb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0085fadc MOV ECX,EBP */
    {   /* 0085fade CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fae3u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x85fadeu; recomp_jump(c, 0x85fae3u); return;
}
__attribute__((noinline)) void fn_0085fae3(X86 *RECOMP_CTX c) {
    {   /* 0085fae3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x85fae3u; recomp_jump(c, 0x85fae5u); return;
}
__attribute__((noinline)) void fn_0085fae5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0085fae5 MOV ECX,EBP */
    {   /* 0085fae7 CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85faecu);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x85fae7u; recomp_jump(c, 0x85faecu); return;
}
__attribute__((noinline)) void fn_0085faec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0085faec MOV EAX,dword ptr [ESI + 0x70] */
    c->r[1] = rd32((c->r[6] + 0x90u));  /* 0085faef MOV ECX,dword ptr [ESI + 0x90] */
    c->r[3] = rd32((c->r[6] + c->r[1] * 4u + 0x94u));  /* 0085faf5 MOV EBX,dword ptr [ESI + ECX*0x4 + 0x94] */
    c->r[7] = rd32((c->r[0] + 0x58u));  /* 0085fafc MOV EDI,dword ptr [EAX + 0x58] */
    {   /* 0085faff CMP EDI,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0085fb01 MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x85fb05u; recomp_jump(c, 0x85fb3au); return; }  /* 0085fb05 JE 0x85fb3a */
    c->eip = 0x85fb05u; recomp_jump(c, 0x85fb07u); return;
}
__attribute__((noinline)) void fn_0085fb07(X86 *RECOMP_CTX c) {
    {   /* 0085fb07 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fb09u; recomp_jump(c, 0x85fb25u); return; }  /* 0085fb09 JE 0x85fb25 */
    c->eip = 0x85fb09u; recomp_jump(c, 0x85fb0bu); return;
}
__attribute__((noinline)) void fn_0085fb0b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0085fb0b LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0085fb0e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fb0f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fb15u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fb0fu; recomp_jump(c, 0x85fb15u); return;
}
__attribute__((noinline)) void fn_0085fb15(X86 *RECOMP_CTX c) {
    {   /* 0085fb15 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fb17u; recomp_jump(c, 0x85fb25u); return; }  /* 0085fb17 JNE 0x85fb25 */
    c->eip = 0x85fb17u; recomp_jump(c, 0x85fb19u); return;
}
__attribute__((noinline)) void fn_0085fb19(X86 *RECOMP_CTX c) {
    {   /* 0085fb19 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fb1bu; recomp_jump(c, 0x85fb25u); return; }  /* 0085fb1b JE 0x85fb25 */
    c->eip = 0x85fb1bu; recomp_jump(c, 0x85fb1du); return;
}
__attribute__((noinline)) void fn_0085fb1d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085fb1d MOV EAX,dword ptr [EDI] */
    {   /* 0085fb1f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085fb21 MOV ECX,EDI */
    {   /* 0085fb23 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fb25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fb23u; recomp_jump(c, 0x85fb25u); return;
}
__attribute__((noinline)) void fn_0085fb25(X86 *RECOMP_CTX c) {
    {   /* 0085fb25 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0085fb27 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x58u), (uint32_t)(c->r[3]));  /* 0085fb2b MOV dword ptr [ECX + 0x58],EBX */
    if (c->eflags_zf) { c->eip = 0x85fb2eu; recomp_jump(c, 0x85fb3au); return; }  /* 0085fb2e JE 0x85fb3a */
    c->eip = 0x85fb2eu; recomp_jump(c, 0x85fb30u); return;
}
__attribute__((noinline)) void fn_0085fb30(X86 *RECOMP_CTX c) {
    {   /* 0085fb30 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085fb33 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fb34 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85fb3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fb34u; recomp_jump(c, 0x85fb3au); return;
}
__attribute__((noinline)) void fn_0085fb3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0085fb3a MOV EAX,dword ptr [ESI + 0x70] */
    c->r[2] = rd32((c->r[6] + 0x90u));  /* 0085fb3d MOV EDX,dword ptr [ESI + 0x90] */
    c->r[3] = rd32((c->r[6] + c->r[2] * 4u + 0xa0u));  /* 0085fb43 MOV EBX,dword ptr [ESI + EDX*0x4 + 0xa0] */
    c->r[7] = rd32((c->r[0] + 0x44u));  /* 0085fb4a MOV EDI,dword ptr [EAX + 0x44] */
    {   /* 0085fb4d CMP EDI,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0085fb4f MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x85fb53u; recomp_jump(c, 0x85fb88u); return; }  /* 0085fb53 JE 0x85fb88 */
    c->eip = 0x85fb53u; recomp_jump(c, 0x85fb55u); return;
}
__attribute__((noinline)) void fn_0085fb55(X86 *RECOMP_CTX c) {
    {   /* 0085fb55 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fb57u; recomp_jump(c, 0x85fb73u); return; }  /* 0085fb57 JE 0x85fb73 */
    c->eip = 0x85fb57u; recomp_jump(c, 0x85fb59u); return;
}
__attribute__((noinline)) void fn_0085fb59(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085fb59 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085fb5c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fb5d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fb63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fb5du; recomp_jump(c, 0x85fb63u); return;
}
__attribute__((noinline)) void fn_0085fb63(X86 *RECOMP_CTX c) {
    {   /* 0085fb63 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fb65u; recomp_jump(c, 0x85fb73u); return; }  /* 0085fb65 JNE 0x85fb73 */
    c->eip = 0x85fb65u; recomp_jump(c, 0x85fb67u); return;
}
__attribute__((noinline)) void fn_0085fb67(X86 *RECOMP_CTX c) {
    {   /* 0085fb67 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fb69u; recomp_jump(c, 0x85fb73u); return; }  /* 0085fb69 JE 0x85fb73 */
    c->eip = 0x85fb69u; recomp_jump(c, 0x85fb6bu); return;
}
__attribute__((noinline)) void fn_0085fb6b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085fb6b MOV EDX,dword ptr [EDI] */
    {   /* 0085fb6d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085fb6f MOV ECX,EDI */
    {   /* 0085fb71 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fb73u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fb71u; recomp_jump(c, 0x85fb73u); return;
}
__attribute__((noinline)) void fn_0085fb73(X86 *RECOMP_CTX c) {
    {   /* 0085fb73 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0085fb75 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[0] + 0x44u), (uint32_t)(c->r[3]));  /* 0085fb79 MOV dword ptr [EAX + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x85fb7cu; recomp_jump(c, 0x85fb88u); return; }  /* 0085fb7c JE 0x85fb88 */
    c->eip = 0x85fb7cu; recomp_jump(c, 0x85fb7eu); return;
}
__attribute__((noinline)) void fn_0085fb7e(X86 *RECOMP_CTX c) {
    {   /* 0085fb7e ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085fb81 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fb82 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85fb88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fb82u; recomp_jump(c, 0x85fb88u); return;
}
__attribute__((noinline)) void fn_0085fb88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xacu));  /* 0085fb88 MOV EAX,dword ptr [ESI + 0xac] */
    {   /* 0085fb8e CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fb91u; recomp_jump(c, 0x85fbb7u); return; }  /* 0085fb91 JE 0x85fbb7 */
    c->eip = 0x85fb91u; recomp_jump(c, 0x85fb93u); return;
}
__attribute__((noinline)) void fn_0085fb93(X86 *RECOMP_CTX c) {
    {   /* 0085fb93 CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x85fb96u; recomp_jump(c, 0x85fbb7u); return; }  /* 0085fb96 JE 0x85fbb7 */
    c->eip = 0x85fb96u; recomp_jump(c, 0x85fb98u); return;
}
__attribute__((noinline)) void fn_0085fb98(X86 *RECOMP_CTX c) {
    {   /* 0085fb98 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x85fb9bu; recomp_jump(c, 0x85fbb7u); return; }  /* 0085fb9b JE 0x85fbb7 */
    c->eip = 0x85fb9bu; recomp_jump(c, 0x85fb9du); return;
}
__attribute__((noinline)) void fn_0085fb9d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085fb9d MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0085fba0 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0085fba3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fba5u; recomp_jump(c, 0x85fbafu); return; }  /* 0085fba5 JNE 0x85fbaf */
    c->eip = 0x85fba5u; recomp_jump(c, 0x85fba7u); return;
}
__attribute__((noinline)) void fn_0085fba7(X86 *RECOMP_CTX c) {
    {   /* 0085fba7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fbacu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85fba7u; recomp_jump(c, 0x85fbacu); return;
}
__attribute__((noinline)) void fn_0085fbac(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0085fbac MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x85fbacu; recomp_jump(c, 0x85fbafu); return;
}
__attribute__((noinline)) void fn_0085fbaf(X86 *RECOMP_CTX c) {
    {   /* 0085fbaf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fbb1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fbb3 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x85fbb5u; recomp_jump(c, 0x85fc0fu); return;  /* 0085fbb5 JMP 0x85fc0f */
}
__attribute__((noinline)) void fn_0085fbb7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085fbb7 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0085fbba MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0085fbbd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fbbfu; recomp_jump(c, 0x85fbc9u); return; }  /* 0085fbbf JNE 0x85fbc9 */
    c->eip = 0x85fbbfu; recomp_jump(c, 0x85fbc1u); return;
}
__attribute__((noinline)) void fn_0085fbc1(X86 *RECOMP_CTX c) {
    {   /* 0085fbc1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fbc6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85fbc1u; recomp_jump(c, 0x85fbc6u); return;
}
__attribute__((noinline)) void fn_0085fbc6(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0085fbc6 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x85fbc6u; recomp_jump(c, 0x85fbc9u); return;
}
__attribute__((noinline)) void fn_0085fbc9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0085fbc9 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0085fbcc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fbce PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fbd0 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fbd2 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fbd7u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85fbd2u; recomp_jump(c, 0x85fbd7u); return;
}
__attribute__((noinline)) void fn_0085fbd7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085fbd7 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0085fbda MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0085fbdd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fbdfu; recomp_jump(c, 0x85fbe9u); return; }  /* 0085fbdf JNE 0x85fbe9 */
    c->eip = 0x85fbdfu; recomp_jump(c, 0x85fbe1u); return;
}
__attribute__((noinline)) void fn_0085fbe1(X86 *RECOMP_CTX c) {
    {   /* 0085fbe1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fbe6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85fbe1u; recomp_jump(c, 0x85fbe6u); return;
}
__attribute__((noinline)) void fn_0085fbe6(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0085fbe6 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x85fbe6u; recomp_jump(c, 0x85fbe9u); return;
}
__attribute__((noinline)) void fn_0085fbe9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0085fbe9 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0085fbec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fbee PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fbf0 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fbf2 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fbf7u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85fbf2u; recomp_jump(c, 0x85fbf7u); return;
}
__attribute__((noinline)) void fn_0085fbf7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x70u));  /* 0085fbf7 MOV EDI,dword ptr [ESI + 0x70] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0085fbfa MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0085fbfd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fbffu; recomp_jump(c, 0x85fc09u); return; }  /* 0085fbff JNE 0x85fc09 */
    c->eip = 0x85fbffu; recomp_jump(c, 0x85fc01u); return;
}
__attribute__((noinline)) void fn_0085fc01(X86 *RECOMP_CTX c) {
    {   /* 0085fc01 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fc06u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x85fc01u; recomp_jump(c, 0x85fc06u); return;
}
__attribute__((noinline)) void fn_0085fc06(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0085fc06 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x85fc06u; recomp_jump(c, 0x85fc09u); return;
}
__attribute__((noinline)) void fn_0085fc09(X86 *RECOMP_CTX c) {
    {   /* 0085fc09 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc0b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc0d PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x85fc0du; recomp_jump(c, 0x85fc0fu); return;
}
__attribute__((noinline)) void fn_0085fc0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0085fc0f MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0085fc12 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fc17u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x85fc12u; recomp_jump(c, 0x85fc17u); return;
}
__attribute__((noinline)) void fn_0085fc17(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0085fc17 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[6] + 0x70u);  /* 0085fc1a LEA EAX,dword ptr [ESI + 0x70] */
    {   /* 0085fc1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc1e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0085fc1f LEA ECX,dword ptr [ESI + 0x40] */
    {   /* 0085fc22 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fc27u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x85fc22u; recomp_jump(c, 0x85fc27u); return;
}
__attribute__((noinline)) void fn_0085fc27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0085fc27 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0085fc2a INC ECX */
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
    {   /* 0085fc2b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[1]));  /* 0085fc2d MOV dword ptr [ESI + 0x38],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0085fc30 MOV dword ptr [ESP + 0x28],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x85fc38u; recomp_jump(c, 0x85fc46u); return; }  /* 0085fc38 JE 0x85fc46 */
    c->eip = 0x85fc38u; recomp_jump(c, 0x85fc3au); return;
}
__attribute__((noinline)) void fn_0085fc3a(X86 *RECOMP_CTX c) {
    {   /* 0085fc3a DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x85fc3du; recomp_jump(c, 0x85fc46u); return; }  /* 0085fc3d JNE 0x85fc46 */
    c->eip = 0x85fc3du; recomp_jump(c, 0x85fc3fu); return;
}
__attribute__((noinline)) void fn_0085fc3f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0085fc3f MOV ECX,EBP */
    {   /* 0085fc41 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fc46u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x85fc41u; recomp_jump(c, 0x85fc46u); return;
}
__attribute__((noinline)) void fn_0085fc46(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0085fc46 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0085fc4a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085fc4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085fc4c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0085fc4d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085fc4f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085fc50 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085fc57 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0085fc5a RET 0x1c */
}
__attribute__((noinline)) void fn_0085fc60(X86 *RECOMP_CTX c) {
    {   /* 0085fc60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc62 PUSH 0x98e2e6 */
        uint32_t v_ = 0x98e2e6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085fc67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085fc6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085fc6e MOV dword ptr FS:[0x0],ESP */
    {   /* 0085fc75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc76 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc77 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc78 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc79 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fc7b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fc80u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85fc7bu; recomp_jump(c, 0x85fc80u); return;
}
__attribute__((noinline)) void fn_0085fc80(X86 *RECOMP_CTX c) {
    {   /* 0085fc80 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085fc83 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0085fc87 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085fc89 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0085fc8b MOV dword ptr [ESP + 0x18],EDI */
    if (c->eflags_zf) { c->eip = 0x85fc8fu; recomp_jump(c, 0x85fc9au); return; }  /* 0085fc8f JE 0x85fc9a */
    c->eip = 0x85fc8fu; recomp_jump(c, 0x85fc91u); return;
}
__attribute__((noinline)) void fn_0085fc91(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0085fc91 MOV ECX,EAX */
    {   /* 0085fc93 CALL 0x852660 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fc98u);
        recomp_call(c, 0x852660u);
    }
    c->eip = 0x85fc93u; recomp_jump(c, 0x85fc98u); return;
}
__attribute__((noinline)) void fn_0085fc98(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0085fc98 MOV EDI,EAX */
    c->eip = 0x85fc98u; recomp_jump(c, 0x85fc9au); return;
}
__attribute__((noinline)) void fn_0085fc9a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f410u);  /* 0085fc9a MOV EAX,dword ptr [0xb4f410] */
    {   /* 0085fc9f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fca1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fca3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0085fca4 MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 0085fcac CALL 0x6d5e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fcb1u);
        recomp_call(c, 0x6d5e10u);
    }
    c->eip = 0x85fcacu; recomp_jump(c, 0x85fcb1u); return;
}
__attribute__((noinline)) void fn_0085fcb1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0085fcb1 MOV ESI,dword ptr [EDI] */
    c->r[3] = c->r[0];  /* 0085fcb3 MOV EBX,EAX */
    {   /* 0085fcb5 ADD ESP,0xc */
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
    {   /* 0085fcb8 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85fcbau; recomp_jump(c, 0x85fceau); return; }  /* 0085fcba JE 0x85fcea */
    c->eip = 0x85fcbau; recomp_jump(c, 0x85fcbcu); return;
}
__attribute__((noinline)) void fn_0085fcbc(X86 *RECOMP_CTX c) {
    {   /* 0085fcbc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fcbeu; recomp_jump(c, 0x85fcdau); return; }  /* 0085fcbe JE 0x85fcda */
    c->eip = 0x85fcbeu; recomp_jump(c, 0x85fcc0u); return;
}
__attribute__((noinline)) void fn_0085fcc0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0085fcc0 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0085fcc3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fcc4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fccau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fcc4u; recomp_jump(c, 0x85fccau); return;
}
__attribute__((noinline)) void fn_0085fcca(X86 *RECOMP_CTX c) {
    {   /* 0085fcca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fcccu; recomp_jump(c, 0x85fcdau); return; }  /* 0085fccc JNE 0x85fcda */
    c->eip = 0x85fcccu; recomp_jump(c, 0x85fcceu); return;
}
__attribute__((noinline)) void fn_0085fcce(X86 *RECOMP_CTX c) {
    {   /* 0085fcce TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fcd0u; recomp_jump(c, 0x85fcdau); return; }  /* 0085fcd0 JE 0x85fcda */
    c->eip = 0x85fcd0u; recomp_jump(c, 0x85fcd2u); return;
}
__attribute__((noinline)) void fn_0085fcd2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085fcd2 MOV EDX,dword ptr [ESI] */
    {   /* 0085fcd4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085fcd6 MOV ECX,ESI */
    {   /* 0085fcd8 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fcdau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fcd8u; recomp_jump(c, 0x85fcdau); return;
}
__attribute__((noinline)) void fn_0085fcda(X86 *RECOMP_CTX c) {
    {   /* 0085fcda TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0085fcdc MOV dword ptr [EDI],EBX */
    if (c->eflags_zf) { c->eip = 0x85fcdeu; recomp_jump(c, 0x85fceau); return; }  /* 0085fcde JE 0x85fcea */
    c->eip = 0x85fcdeu; recomp_jump(c, 0x85fce0u); return;
}
__attribute__((noinline)) void fn_0085fce0(X86 *RECOMP_CTX c) {
    {   /* 0085fce0 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085fce3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fce4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85fceau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fce4u; recomp_jump(c, 0x85fceau); return;
}
__attribute__((noinline)) void fn_0085fcea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0085fcea MOV ECX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[1]);  /* 0085fcec MOV EAX,dword ptr [ECX] */
    {   /* 0085fcee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fcf0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fcf2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fcf4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fcf6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fcf8 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85fcfbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fcf8u; recomp_jump(c, 0x85fcfbu); return;
}
__attribute__((noinline)) void fn_0085fcfb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0085fcfb MOV ECX,dword ptr [EDI] */
    c->r[2] = rd32(c->r[1]);  /* 0085fcfd MOV EDX,dword ptr [ECX] */
    {   /* 0085fcff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fd01 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fd03 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fd05 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fd07 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fd09 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x85fd0cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fd09u; recomp_jump(c, 0x85fd0cu); return;
}
__attribute__((noinline)) void fn_0085fd0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0085fd0c MOV ECX,dword ptr [EDI] */
    {   /* 0085fd0e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fd10u; recomp_jump(c, 0x85fd2eu); return; }  /* 0085fd10 JE 0x85fd2e */
    c->eip = 0x85fd10u; recomp_jump(c, 0x85fd12u); return;
}
__attribute__((noinline)) void fn_0085fd12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0085fd12 MOV EAX,dword ptr [ECX] */
    {   /* 0085fd14 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x85fd17u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fd14u; recomp_jump(c, 0x85fd17u); return;
}
__attribute__((noinline)) void fn_0085fd17(X86 *RECOMP_CTX c) {
    {   /* 0085fd17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fd19u; recomp_jump(c, 0x85fd2eu); return; }  /* 0085fd19 JE 0x85fd2e */
    c->eip = 0x85fd19u; recomp_jump(c, 0x85fd1bu); return;
}
__attribute__((noinline)) void fn_0085fd1b(X86 *RECOMP_CTX c) {
    c->eip = 0x85fd1bu; recomp_jump(c, 0x85fd20u); return;  /* 0085fd1b JMP 0x85fd20 */
}
__attribute__((noinline)) void fn_0085fd20(X86 *RECOMP_CTX c) {
    {   /* 0085fd20 CMP EAX,0xae7d38 */
        uint32_t a_ = c->r[0], b_ = 0xae7d38u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fd25u; recomp_jump(c, 0x85fd2eu); return; }  /* 0085fd25 JE 0x85fd2e */
    c->eip = 0x85fd25u; recomp_jump(c, 0x85fd27u); return;
}
__attribute__((noinline)) void fn_0085fd27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0085fd27 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0085fd2a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fd2cu; recomp_jump(c, 0x85fd20u); return; }  /* 0085fd2c JNE 0x85fd20 */
    c->eip = 0x85fd2cu; recomp_jump(c, 0x85fd2eu); return;
}
__attribute__((noinline)) void fn_0085fd2e(X86 *RECOMP_CTX c) {
    {   /* 0085fd2e PUSH 0xe4 */
        uint32_t v_ = 0xe4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fd33 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fd38u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85fd33u; recomp_jump(c, 0x85fd38u); return;
}
__attribute__((noinline)) void fn_0085fd38(X86 *RECOMP_CTX c) {
    {   /* 0085fd38 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085fd3b MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0085fd3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0085fd41 MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x85fd49u; recomp_jump(c, 0x85fd56u); return; }  /* 0085fd49 JE 0x85fd56 */
    c->eip = 0x85fd49u; recomp_jump(c, 0x85fd4bu); return;
}
__attribute__((noinline)) void fn_0085fd4b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0085fd4b MOV ECX,EAX */
    {   /* 0085fd4d CALL 0x85f7d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fd52u);
        recomp_call(c, 0x85f7d0u);
    }
    c->eip = 0x85fd4du; recomp_jump(c, 0x85fd52u); return;
}
__attribute__((noinline)) void fn_0085fd52(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0085fd52 MOV ESI,EAX */
    c->eip = 0x85fd54u; recomp_jump(c, 0x85fd58u); return;  /* 0085fd54 JMP 0x85fd58 */
}
__attribute__((noinline)) void fn_0085fd56(X86 *RECOMP_CTX c) {
    {   /* 0085fd56 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85fd56u; recomp_jump(c, 0x85fd58u); return;
}
__attribute__((noinline)) void fn_0085fd58(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085fd58 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0085fd5a MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0085fd5c MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0085fd64 CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x85fd6au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fd64u; recomp_jump(c, 0x85fd6au); return;
}
__attribute__((noinline)) void fn_0085fd6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0085fd6a MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0085fd6c MOV ECX,ESI */
    {   /* 0085fd6e CALL dword ptr [EAX + 0xb0] */
        uint32_t t_ = rd32((c->r[0] + 0xb0u));
        c->r[4] -= 4; wr32(c->r[4], 0x85fd74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fd6eu; recomp_jump(c, 0x85fd74u); return;
}
__attribute__((noinline)) void fn_0085fd74(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0085fd74 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0085fd76 MOV ECX,ESI */
    {   /* 0085fd78 CALL dword ptr [EDX + 0xb4] */
        uint32_t t_ = rd32((c->r[2] + 0xb4u));
        c->r[4] -= 4; wr32(c->r[4], 0x85fd7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fd78u; recomp_jump(c, 0x85fd7eu); return;
}
__attribute__((noinline)) void fn_0085fd7e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0085fd7e MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 0085fd81 CMP EBX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x85fd83u; recomp_jump(c, 0x85fdb0u); return; }  /* 0085fd83 JE 0x85fdb0 */
    c->eip = 0x85fd83u; recomp_jump(c, 0x85fd85u); return;
}
__attribute__((noinline)) void fn_0085fd85(X86 *RECOMP_CTX c) {
    {   /* 0085fd85 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fd87u; recomp_jump(c, 0x85fda3u); return; }  /* 0085fd87 JE 0x85fda3 */
    c->eip = 0x85fd87u; recomp_jump(c, 0x85fd89u); return;
}
__attribute__((noinline)) void fn_0085fd89(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0085fd89 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0085fd8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fd8d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fd93u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fd8du; recomp_jump(c, 0x85fd93u); return;
}
__attribute__((noinline)) void fn_0085fd93(X86 *RECOMP_CTX c) {
    {   /* 0085fd93 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fd95u; recomp_jump(c, 0x85fda3u); return; }  /* 0085fd95 JNE 0x85fda3 */
    c->eip = 0x85fd95u; recomp_jump(c, 0x85fd97u); return;
}
__attribute__((noinline)) void fn_0085fd97(X86 *RECOMP_CTX c) {
    {   /* 0085fd97 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fd99u; recomp_jump(c, 0x85fda3u); return; }  /* 0085fd99 JE 0x85fda3 */
    c->eip = 0x85fd99u; recomp_jump(c, 0x85fd9bu); return;
}
__attribute__((noinline)) void fn_0085fd9b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0085fd9b MOV EDX,dword ptr [EBX] */
    {   /* 0085fd9d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085fd9f MOV ECX,EBX */
    {   /* 0085fda1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fda3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fda1u; recomp_jump(c, 0x85fda3u); return;
}
__attribute__((noinline)) void fn_0085fda3(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[6]));  /* 0085fda3 MOV dword ptr [EDI + 0x4],ESI */
    {   /* 0085fda6 ADD ESI,0x4 */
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
    {   /* 0085fda9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fdaa CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85fdb0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fdaau; recomp_jump(c, 0x85fdb0u); return;
}
__attribute__((noinline)) void fn_0085fdb0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0085fdb0 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[2] = rd32(c->r[7]);  /* 0085fdb3 MOV EDX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[1]);  /* 0085fdb5 MOV EAX,dword ptr [ECX] */
    {   /* 0085fdb7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fdb8 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x85fdbbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fdb8u; recomp_jump(c, 0x85fdbbu); return;
}
__attribute__((noinline)) void fn_0085fdbb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0085fdbb MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = c->r[7];  /* 0085fdbf MOV EAX,EDI */
    {   /* 0085fdc1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085fdc2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085fdc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085fdc4 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085fdcb ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085fdce RET */
}
__attribute__((noinline)) void fn_0085fdd0(X86 *RECOMP_CTX c) {
    {   /* 0085fdd0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fdd2 PUSH 0x98e3fe */
        uint32_t v_ = 0x98e3feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085fdd7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085fddd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085fdde MOV dword ptr FS:[0x0],ESP */
    {   /* 0085fde5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fde6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fde7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fde8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085fde9 MOV ESI,ECX */
    {   /* 0085fdeb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0085fdec MOV dword ptr [ESP + 0x10],ESI */
    wr32(c->r[6], (uint32_t)(0xa58930u));  /* 0085fdf0 MOV dword ptr [ESI],0xa58930 */
    c->r[7] = rd32((c->r[6] + 0x98u));  /* 0085fdf6 MOV EDI,dword ptr [ESI + 0x98] */
    {   /* 0085fdfc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 0085fdfe MOV dword ptr [ESP + 0x1c],0x4 */
    if (c->eflags_zf) { c->eip = 0x85fe06u; recomp_jump(c, 0x85fe2cu); return; }  /* 0085fe06 JE 0x85fe2c */
    c->eip = 0x85fe06u; recomp_jump(c, 0x85fe08u); return;
}
__attribute__((noinline)) void fn_0085fe08(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085fe08 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085fe0b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fe0c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fe12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fe0cu; recomp_jump(c, 0x85fe12u); return;
}
__attribute__((noinline)) void fn_0085fe12(X86 *RECOMP_CTX c) {
    {   /* 0085fe12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fe14u; recomp_jump(c, 0x85fe22u); return; }  /* 0085fe14 JNE 0x85fe22 */
    c->eip = 0x85fe14u; recomp_jump(c, 0x85fe16u); return;
}
__attribute__((noinline)) void fn_0085fe16(X86 *RECOMP_CTX c) {
    {   /* 0085fe16 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fe18u; recomp_jump(c, 0x85fe22u); return; }  /* 0085fe18 JE 0x85fe22 */
    c->eip = 0x85fe18u; recomp_jump(c, 0x85fe1au); return;
}
__attribute__((noinline)) void fn_0085fe1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085fe1a MOV EDX,dword ptr [EDI] */
    {   /* 0085fe1c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085fe1e MOV ECX,EDI */
    {   /* 0085fe20 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fe22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fe20u; recomp_jump(c, 0x85fe22u); return;
}
__attribute__((noinline)) void fn_0085fe22(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x98u), (uint32_t)(0x0u));  /* 0085fe22 MOV dword ptr [ESI + 0x98],0x0 */
    c->eip = 0x85fe22u; recomp_jump(c, 0x85fe2cu); return;
}
__attribute__((noinline)) void fn_0085fe2c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x9cu));  /* 0085fe2c MOV EDI,dword ptr [ESI + 0x9c] */
    {   /* 0085fe32 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[6] + 0x9cu);  /* 0085fe34 LEA EBX,dword ptr [ESI + 0x9c] */
    if (c->eflags_zf) { c->eip = 0x85fe3au; recomp_jump(c, 0x85fe5cu); return; }  /* 0085fe3a JE 0x85fe5c */
    c->eip = 0x85fe3au; recomp_jump(c, 0x85fe3cu); return;
}
__attribute__((noinline)) void fn_0085fe3c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085fe3c LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085fe3f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fe40 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fe46u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fe40u; recomp_jump(c, 0x85fe46u); return;
}
__attribute__((noinline)) void fn_0085fe46(X86 *RECOMP_CTX c) {
    {   /* 0085fe46 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fe48u; recomp_jump(c, 0x85fe56u); return; }  /* 0085fe48 JNE 0x85fe56 */
    c->eip = 0x85fe48u; recomp_jump(c, 0x85fe4au); return;
}
__attribute__((noinline)) void fn_0085fe4a(X86 *RECOMP_CTX c) {
    {   /* 0085fe4a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fe4cu; recomp_jump(c, 0x85fe56u); return; }  /* 0085fe4c JE 0x85fe56 */
    c->eip = 0x85fe4cu; recomp_jump(c, 0x85fe4eu); return;
}
__attribute__((noinline)) void fn_0085fe4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085fe4e MOV EDX,dword ptr [EDI] */
    {   /* 0085fe50 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085fe52 MOV ECX,EDI */
    {   /* 0085fe54 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fe56u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fe54u; recomp_jump(c, 0x85fe56u); return;
}
__attribute__((noinline)) void fn_0085fe56(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(0x0u));  /* 0085fe56 MOV dword ptr [EBX],0x0 */
    c->eip = 0x85fe56u; recomp_jump(c, 0x85fe5cu); return;
}
__attribute__((noinline)) void fn_0085fe5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 0085fe5c MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 0085fe62 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[6] + 0x94u);  /* 0085fe64 LEA EBP,dword ptr [ESI + 0x94] */
    if (c->eflags_zf) { c->eip = 0x85fe6au; recomp_jump(c, 0x85fe7du); return; }  /* 0085fe6a JE 0x85fe7d */
    c->eip = 0x85fe6au; recomp_jump(c, 0x85fe6cu); return;
}
__attribute__((noinline)) void fn_0085fe6c(X86 *RECOMP_CTX c) {
    {   /* 0085fe6c DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x85fe6fu; recomp_jump(c, 0x85fe76u); return; }  /* 0085fe6f JNE 0x85fe76 */
    c->eip = 0x85fe6fu; recomp_jump(c, 0x85fe71u); return;
}
__attribute__((noinline)) void fn_0085fe71(X86 *RECOMP_CTX c) {
    {   /* 0085fe71 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x85fe76u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x85fe71u; recomp_jump(c, 0x85fe76u); return;
}
__attribute__((noinline)) void fn_0085fe76(X86 *RECOMP_CTX c) {
    wr32(c->r[5], (uint32_t)(0x0u));  /* 0085fe76 MOV dword ptr [EBP],0x0 */
    c->eip = 0x85fe76u; recomp_jump(c, 0x85fe7du); return;
}
__attribute__((noinline)) void fn_0085fe7d(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x78u), (uint8_t)(0x0u));  /* 0085fe7d MOV byte ptr [ESI + 0x78],0x0 */
    wr32((c->r[6] + 0x90u), (uint32_t)(0x0u));  /* 0085fe81 MOV dword ptr [ESI + 0x90],0x0 */
    wr8((c->r[6] + 0xb0u), (uint8_t)(0x0u));  /* 0085fe8b MOV byte ptr [ESI + 0xb0],0x0 */
    c->r[7] = rd32((c->r[6] + 0xb4u));  /* 0085fe92 MOV EDI,dword ptr [ESI + 0xb4] */
    {   /* 0085fe98 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fe9au; recomp_jump(c, 0x85fec0u); return; }  /* 0085fe9a JE 0x85fec0 */
    c->eip = 0x85fe9au; recomp_jump(c, 0x85fe9cu); return;
}
__attribute__((noinline)) void fn_0085fe9c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085fe9c LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085fe9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fea0 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fea6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fea0u; recomp_jump(c, 0x85fea6u); return;
}
__attribute__((noinline)) void fn_0085fea6(X86 *RECOMP_CTX c) {
    {   /* 0085fea6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fea8u; recomp_jump(c, 0x85feb6u); return; }  /* 0085fea8 JNE 0x85feb6 */
    c->eip = 0x85fea8u; recomp_jump(c, 0x85feaau); return;
}
__attribute__((noinline)) void fn_0085feaa(X86 *RECOMP_CTX c) {
    {   /* 0085feaa TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85feacu; recomp_jump(c, 0x85feb6u); return; }  /* 0085feac JE 0x85feb6 */
    c->eip = 0x85feacu; recomp_jump(c, 0x85feaeu); return;
}
__attribute__((noinline)) void fn_0085feae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085feae MOV EDX,dword ptr [EDI] */
    {   /* 0085feb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085feb2 MOV ECX,EDI */
    {   /* 0085feb4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85feb6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85feb4u; recomp_jump(c, 0x85feb6u); return;
}
__attribute__((noinline)) void fn_0085feb6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xb4u), (uint32_t)(0x0u));  /* 0085feb6 MOV dword ptr [ESI + 0xb4],0x0 */
    c->eip = 0x85feb6u; recomp_jump(c, 0x85fec0u); return;
}
__attribute__((noinline)) void fn_0085fec0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xb4u));  /* 0085fec0 MOV EDI,dword ptr [ESI + 0xb4] */
    {   /* 0085fec6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x3u));  /* 0085fec8 MOV byte ptr [ESP + 0x1c],0x3 */
    if (c->eflags_zf) { c->eip = 0x85fecdu; recomp_jump(c, 0x85fee9u); return; }  /* 0085fecd JE 0x85fee9 */
    c->eip = 0x85fecdu; recomp_jump(c, 0x85fecfu); return;
}
__attribute__((noinline)) void fn_0085fecf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0085fecf LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085fed2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fed3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85fed9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fed3u; recomp_jump(c, 0x85fed9u); return;
}
__attribute__((noinline)) void fn_0085fed9(X86 *RECOMP_CTX c) {
    {   /* 0085fed9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85fedbu; recomp_jump(c, 0x85fee9u); return; }  /* 0085fedb JNE 0x85fee9 */
    c->eip = 0x85fedbu; recomp_jump(c, 0x85feddu); return;
}
__attribute__((noinline)) void fn_0085fedd(X86 *RECOMP_CTX c) {
    {   /* 0085fedd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85fedfu; recomp_jump(c, 0x85fee9u); return; }  /* 0085fedf JE 0x85fee9 */
    c->eip = 0x85fedfu; recomp_jump(c, 0x85fee1u); return;
}
__attribute__((noinline)) void fn_0085fee1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085fee1 MOV EDX,dword ptr [EDI] */
    {   /* 0085fee3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085fee5 MOV ECX,EDI */
    {   /* 0085fee7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85fee9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85fee7u; recomp_jump(c, 0x85fee9u); return;
}
__attribute__((noinline)) void fn_0085fee9(X86 *RECOMP_CTX c) {
    {   /* 0085fee9 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085feee PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fef0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fef2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x2u));  /* 0085fef3 MOV byte ptr [ESP + 0x2c],0x2 */
    {   /* 0085fef8 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x85fefdu);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x85fef8u; recomp_jump(c, 0x85fefdu); return;
}
__attribute__((noinline)) void fn_0085fefd(X86 *RECOMP_CTX c) {
    {   /* 0085fefd PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff02 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff04 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x98u);  /* 0085ff06 LEA EAX,dword ptr [ESI + 0x98] */
    {   /* 0085ff0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x1u));  /* 0085ff0d MOV byte ptr [ESP + 0x2c],0x1 */
    {   /* 0085ff12 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x85ff17u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x85ff12u; recomp_jump(c, 0x85ff17u); return;
}
__attribute__((noinline)) void fn_0085ff17(X86 *RECOMP_CTX c) {
    {   /* 0085ff17 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff1c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff1e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff20 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x0u));  /* 0085ff21 MOV byte ptr [ESP + 0x2c],0x0 */
    {   /* 0085ff26 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x85ff2bu);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x85ff26u; recomp_jump(c, 0x85ff2bu); return;
}
__attribute__((noinline)) void fn_0085ff2b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0085ff2b MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0085ff2d MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0085ff35 CALL 0x8bc510 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ff3au);
        recomp_call(c, 0x8bc510u);
    }
    c->eip = 0x85ff35u; recomp_jump(c, 0x85ff3au); return;
}
__attribute__((noinline)) void fn_0085ff3a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0085ff3a MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0085ff3e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085ff3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085ff40 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0085ff41 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085ff42 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085ff49 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085ff4c RET */
}
__attribute__((noinline)) void fn_0085ff50(X86 *RECOMP_CTX c) {
    {   /* 0085ff50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff52 PUSH 0x98e346 */
        uint32_t v_ = 0x98e346u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0085ff57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085ff5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085ff5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0085ff65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff66 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0085ff68 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0085ff6a MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0085ff6d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085ff6f CMP EAX,EBX */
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
    {   /* 0085ff71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x85ff72u; recomp_jump(c, 0x860003u); return; }  /* 0085ff72 JNE 0x860003 */
    c->eip = 0x85ff72u; recomp_jump(c, 0x85ff78u); return;
}
__attribute__((noinline)) void fn_0085ff78(X86 *RECOMP_CTX c) {
    {   /* 0085ff78 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ff7a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ff7fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85ff7au; recomp_jump(c, 0x85ff7fu); return;
}
__attribute__((noinline)) void fn_0085ff7f(X86 *RECOMP_CTX c) {
    {   /* 0085ff7f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0085ff82 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0085ff86 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0085ff88 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x85ff8cu; recomp_jump(c, 0x85ff9bu); return; }  /* 0085ff8c JE 0x85ff9b */
    c->eip = 0x85ff8cu; recomp_jump(c, 0x85ff8eu); return;
}
__attribute__((noinline)) void fn_0085ff8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0085ff8e MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0085ff91 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0085ff92 MOV ECX,EAX */
    {   /* 0085ff94 CALL 0x8b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85ff99u);
        recomp_call(c, 0x8b5ec0u);
    }
    c->eip = 0x85ff94u; recomp_jump(c, 0x85ff99u); return;
}
__attribute__((noinline)) void fn_0085ff99(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0085ff99 MOV EBX,EAX */
    c->eip = 0x85ff99u; recomp_jump(c, 0x85ff9bu); return;
}
__attribute__((noinline)) void fn_0085ff9b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x30u));  /* 0085ff9b MOV EDI,dword ptr [ESI + 0x30] */
    {   /* 0085ff9e CMP EDI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0085ffa0 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x85ffa8u; recomp_jump(c, 0x85ffd9u); return; }  /* 0085ffa8 JE 0x85ffd9 */
    c->eip = 0x85ffa8u; recomp_jump(c, 0x85ffaau); return;
}
__attribute__((noinline)) void fn_0085ffaa(X86 *RECOMP_CTX c) {
    {   /* 0085ffaa TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85ffacu; recomp_jump(c, 0x85ffc8u); return; }  /* 0085ffac JE 0x85ffc8 */
    c->eip = 0x85ffacu; recomp_jump(c, 0x85ffaeu); return;
}
__attribute__((noinline)) void fn_0085ffae(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0085ffae LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0085ffb1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ffb2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85ffb8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ffb2u; recomp_jump(c, 0x85ffb8u); return;
}
__attribute__((noinline)) void fn_0085ffb8(X86 *RECOMP_CTX c) {
    {   /* 0085ffb8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85ffbau; recomp_jump(c, 0x85ffc8u); return; }  /* 0085ffba JNE 0x85ffc8 */
    c->eip = 0x85ffbau; recomp_jump(c, 0x85ffbcu); return;
}
__attribute__((noinline)) void fn_0085ffbc(X86 *RECOMP_CTX c) {
    {   /* 0085ffbc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85ffbeu; recomp_jump(c, 0x85ffc8u); return; }  /* 0085ffbe JE 0x85ffc8 */
    c->eip = 0x85ffbeu; recomp_jump(c, 0x85ffc0u); return;
}
__attribute__((noinline)) void fn_0085ffc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0085ffc0 MOV EAX,dword ptr [EDI] */
    {   /* 0085ffc2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085ffc4 MOV ECX,EDI */
    {   /* 0085ffc6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85ffc8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ffc6u; recomp_jump(c, 0x85ffc8u); return;
}
__attribute__((noinline)) void fn_0085ffc8(X86 *RECOMP_CTX c) {
    {   /* 0085ffc8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[3]));  /* 0085ffca MOV dword ptr [ESI + 0x30],EBX */
    if (c->eflags_zf) { c->eip = 0x85ffcdu; recomp_jump(c, 0x85ffd9u); return; }  /* 0085ffcd JE 0x85ffd9 */
    c->eip = 0x85ffcdu; recomp_jump(c, 0x85ffcfu); return;
}
__attribute__((noinline)) void fn_0085ffcf(X86 *RECOMP_CTX c) {
    {   /* 0085ffcf ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0085ffd2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ffd3 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85ffd9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85ffd3u; recomp_jump(c, 0x85ffd9u); return;
}
__attribute__((noinline)) void fn_0085ffd9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0085ffd9 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0085ffdc MOV EDX,dword ptr [ECX] */
    {   /* 0085ffde PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0xa0u);  /* 0085ffe0 LEA EAX,dword ptr [ESI + 0xa0] */
    {   /* 0085ffe6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ffe7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ffe9 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085ffeb PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fff0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fff2 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fff4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fff6 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085fffb PUSH 0xa58720 */
        uint32_t v_ = 0xa58720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00860000 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x860003u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x860000u; recomp_jump(c, 0x860003u); return;
}
bool unit_0085dfa3(X86* c, uint32_t va) {
    switch (va) {
    case 0x85dfa3: fn_0085dfa3(c); return true;
    case 0x85dfaa: fn_0085dfaa(c); return true;
    case 0x85dfb5: fn_0085dfb5(c); return true;
    case 0x85dfb8: fn_0085dfb8(c); return true;
    case 0x85dfc4: fn_0085dfc4(c); return true;
    case 0x85dfd5: fn_0085dfd5(c); return true;
    case 0x85dfda: fn_0085dfda(c); return true;
    case 0x85dfe6: fn_0085dfe6(c); return true;
    case 0x85dff1: fn_0085dff1(c); return true;
    case 0x85e001: fn_0085e001(c); return true;
    case 0x85e00b: fn_0085e00b(c); return true;
    case 0x85e01a: fn_0085e01a(c); return true;
    case 0x85e01e: fn_0085e01e(c); return true;
    case 0x85e023: fn_0085e023(c); return true;
    case 0x85e02a: fn_0085e02a(c); return true;
    case 0x85e035: fn_0085e035(c); return true;
    case 0x85e038: fn_0085e038(c); return true;
    case 0x85e044: fn_0085e044(c); return true;
    case 0x85e055: fn_0085e055(c); return true;
    case 0x85e05a: fn_0085e05a(c); return true;
    case 0x85e066: fn_0085e066(c); return true;
    case 0x85e071: fn_0085e071(c); return true;
    case 0x85e081: fn_0085e081(c); return true;
    case 0x85e08c: fn_0085e08c(c); return true;
    case 0x85e091: fn_0085e091(c); return true;
    case 0x85e094: fn_0085e094(c); return true;
    case 0x85e0a0: fn_0085e0a0(c); return true;
    case 0x85e0ab: fn_0085e0ab(c); return true;
    case 0x85e0b0: fn_0085e0b0(c); return true;
    case 0x85e0b3: fn_0085e0b3(c); return true;
    case 0x85e0bf: fn_0085e0bf(c); return true;
    case 0x85e0ca: fn_0085e0ca(c); return true;
    case 0x85e0cf: fn_0085e0cf(c); return true;
    case 0x85e0d2: fn_0085e0d2(c); return true;
    case 0x85e0de: fn_0085e0de(c); return true;
    case 0x85e0e9: fn_0085e0e9(c); return true;
    case 0x85e0ee: fn_0085e0ee(c); return true;
    case 0x85e0f1: fn_0085e0f1(c); return true;
    case 0x85e0fd: fn_0085e0fd(c); return true;
    case 0x85e108: fn_0085e108(c); return true;
    case 0x85e10d: fn_0085e10d(c); return true;
    case 0x85e110: fn_0085e110(c); return true;
    case 0x85e120: fn_0085e120(c); return true;
    case 0x85e12a: fn_0085e12a(c); return true;
    case 0x85e136: fn_0085e136(c); return true;
    case 0x85e13b: fn_0085e13b(c); return true;
    case 0x85e142: fn_0085e142(c); return true;
    case 0x85e160: fn_0085e160(c); return true;
    case 0x85e174: fn_0085e174(c); return true;
    case 0x85e183: fn_0085e183(c); return true;
    case 0x85e188: fn_0085e188(c); return true;
    case 0x85e18c: fn_0085e18c(c); return true;
    case 0x85e18e: fn_0085e18e(c); return true;
    case 0x85e197: fn_0085e197(c); return true;
    case 0x85e1a3: fn_0085e1a3(c); return true;
    case 0x85e1a9: fn_0085e1a9(c); return true;
    case 0x85e1b5: fn_0085e1b5(c); return true;
    case 0x85e1bb: fn_0085e1bb(c); return true;
    case 0x85e1cc: fn_0085e1cc(c); return true;
    case 0x85e1d7: fn_0085e1d7(c); return true;
    case 0x85e1dc: fn_0085e1dc(c); return true;
    case 0x85e1e0: fn_0085e1e0(c); return true;
    case 0x85e1e2: fn_0085e1e2(c); return true;
    case 0x85e1eb: fn_0085e1eb(c); return true;
    case 0x85e1f7: fn_0085e1f7(c); return true;
    case 0x85e1fd: fn_0085e1fd(c); return true;
    case 0x85e209: fn_0085e209(c); return true;
    case 0x85e20f: fn_0085e20f(c); return true;
    case 0x85e23e: fn_0085e23e(c); return true;
    case 0x85e24e: fn_0085e24e(c); return true;
    case 0x85e259: fn_0085e259(c); return true;
    case 0x85e25e: fn_0085e25e(c); return true;
    case 0x85e260: fn_0085e260(c); return true;
    case 0x85e262: fn_0085e262(c); return true;
    case 0x85e26e: fn_0085e26e(c); return true;
    case 0x85e274: fn_0085e274(c); return true;
    case 0x85e287: fn_0085e287(c); return true;
    case 0x85e28c: fn_0085e28c(c); return true;
    case 0x85e28e: fn_0085e28e(c); return true;
    case 0x85e290: fn_0085e290(c); return true;
    case 0x85e2ba: fn_0085e2ba(c); return true;
    case 0x85e2c0: fn_0085e2c0(c); return true;
    case 0x85e2da: fn_0085e2da(c); return true;
    case 0x85e2ec: fn_0085e2ec(c); return true;
    case 0x85e2fc: fn_0085e2fc(c); return true;
    case 0x85e306: fn_0085e306(c); return true;
    case 0x85e310: fn_0085e310(c); return true;
    case 0x85e315: fn_0085e315(c); return true;
    case 0x85e317: fn_0085e317(c); return true;
    case 0x85e322: fn_0085e322(c); return true;
    case 0x85e32e: fn_0085e32e(c); return true;
    case 0x85e341: fn_0085e341(c); return true;
    case 0x85e349: fn_0085e349(c); return true;
    case 0x85e352: fn_0085e352(c); return true;
    case 0x85e35f: fn_0085e35f(c); return true;
    case 0x85e365: fn_0085e365(c); return true;
    case 0x85e36f: fn_0085e36f(c); return true;
    case 0x85e374: fn_0085e374(c); return true;
    case 0x85e37e: fn_0085e37e(c); return true;
    case 0x85e388: fn_0085e388(c); return true;
    case 0x85e38c: fn_0085e38c(c); return true;
    case 0x85e390: fn_0085e390(c); return true;
    case 0x85e397: fn_0085e397(c); return true;
    case 0x85e39d: fn_0085e39d(c); return true;
    case 0x85e3b0: fn_0085e3b0(c); return true;
    case 0x85e3bf: fn_0085e3bf(c); return true;
    case 0x85e3c0: fn_0085e3c0(c); return true;
    case 0x85e3e5: fn_0085e3e5(c); return true;
    case 0x85e40b: fn_0085e40b(c); return true;
    case 0x85e42a: fn_0085e42a(c); return true;
    case 0x85e449: fn_0085e449(c); return true;
    case 0x85e478: fn_0085e478(c); return true;
    case 0x85e482: fn_0085e482(c); return true;
    case 0x85e486: fn_0085e486(c); return true;
    case 0x85e48a: fn_0085e48a(c); return true;
    case 0x85e493: fn_0085e493(c); return true;
    case 0x85e495: fn_0085e495(c); return true;
    case 0x85e49f: fn_0085e49f(c); return true;
    case 0x85e4a9: fn_0085e4a9(c); return true;
    case 0x85e4ad: fn_0085e4ad(c); return true;
    case 0x85e4b1: fn_0085e4b1(c); return true;
    case 0x85e4b9: fn_0085e4b9(c); return true;
    case 0x85e4bf: fn_0085e4bf(c); return true;
    case 0x85e4c9: fn_0085e4c9(c); return true;
    case 0x85e4ce: fn_0085e4ce(c); return true;
    case 0x85e4d3: fn_0085e4d3(c); return true;
    case 0x85e4d9: fn_0085e4d9(c); return true;
    case 0x85e4e7: fn_0085e4e7(c); return true;
    case 0x85e4f1: fn_0085e4f1(c); return true;
    case 0x85e4f5: fn_0085e4f5(c); return true;
    case 0x85e4f9: fn_0085e4f9(c); return true;
    case 0x85e501: fn_0085e501(c); return true;
    case 0x85e507: fn_0085e507(c); return true;
    case 0x85e520: fn_0085e520(c); return true;
    case 0x85e528: fn_0085e528(c); return true;
    case 0x85e52f: fn_0085e52f(c); return true;
    case 0x85e535: fn_0085e535(c); return true;
    case 0x85e538: fn_0085e538(c); return true;
    case 0x85e540: fn_0085e540(c); return true;
    case 0x85e565: fn_0085e565(c); return true;
    case 0x85e586: fn_0085e586(c); return true;
    case 0x85e590: fn_0085e590(c); return true;
    case 0x85e59d: fn_0085e59d(c); return true;
    case 0x85e5a6: fn_0085e5a6(c); return true;
    case 0x85e5b3: fn_0085e5b3(c); return true;
    case 0x85e5bc: fn_0085e5bc(c); return true;
    case 0x85e5c5: fn_0085e5c5(c); return true;
    case 0x85e5c9: fn_0085e5c9(c); return true;
    case 0x85e5d3: fn_0085e5d3(c); return true;
    case 0x85e5d7: fn_0085e5d7(c); return true;
    case 0x85e5db: fn_0085e5db(c); return true;
    case 0x85e5e3: fn_0085e5e3(c); return true;
    case 0x85e5ea: fn_0085e5ea(c); return true;
    case 0x85e5f4: fn_0085e5f4(c); return true;
    case 0x85e5fe: fn_0085e5fe(c); return true;
    case 0x85e603: fn_0085e603(c); return true;
    case 0x85e607: fn_0085e607(c); return true;
    case 0x85e609: fn_0085e609(c); return true;
    case 0x85e613: fn_0085e613(c); return true;
    case 0x85e618: fn_0085e618(c); return true;
    case 0x85e61a: fn_0085e61a(c); return true;
    case 0x85e61c: fn_0085e61c(c); return true;
    case 0x85e628: fn_0085e628(c); return true;
    case 0x85e62e: fn_0085e62e(c); return true;
    case 0x85e644: fn_0085e644(c); return true;
    case 0x85e64a: fn_0085e64a(c); return true;
    case 0x85e693: fn_0085e693(c); return true;
    case 0x85e697: fn_0085e697(c); return true;
    case 0x85e69c: fn_0085e69c(c); return true;
    case 0x85e6a3: fn_0085e6a3(c); return true;
    case 0x85e6ad: fn_0085e6ad(c); return true;
    case 0x85e6b0: fn_0085e6b0(c); return true;
    case 0x85e6bd: fn_0085e6bd(c); return true;
    case 0x85e6c1: fn_0085e6c1(c); return true;
    case 0x85e6cb: fn_0085e6cb(c); return true;
    case 0x85e6cf: fn_0085e6cf(c); return true;
    case 0x85e6d3: fn_0085e6d3(c); return true;
    case 0x85e6db: fn_0085e6db(c); return true;
    case 0x85e6e2: fn_0085e6e2(c); return true;
    case 0x85e6ec: fn_0085e6ec(c); return true;
    case 0x85e6fa: fn_0085e6fa(c); return true;
    case 0x85e6fe: fn_0085e6fe(c); return true;
    case 0x85e703: fn_0085e703(c); return true;
    case 0x85e70a: fn_0085e70a(c); return true;
    case 0x85e714: fn_0085e714(c); return true;
    case 0x85e717: fn_0085e717(c); return true;
    case 0x85e725: fn_0085e725(c); return true;
    case 0x85e729: fn_0085e729(c); return true;
    case 0x85e733: fn_0085e733(c); return true;
    case 0x85e737: fn_0085e737(c); return true;
    case 0x85e73b: fn_0085e73b(c); return true;
    case 0x85e743: fn_0085e743(c); return true;
    case 0x85e74a: fn_0085e74a(c); return true;
    case 0x85e754: fn_0085e754(c); return true;
    case 0x85e765: fn_0085e765(c); return true;
    case 0x85e771: fn_0085e771(c); return true;
    case 0x85e77a: fn_0085e77a(c); return true;
    case 0x85e77f: fn_0085e77f(c); return true;
    case 0x85e786: fn_0085e786(c); return true;
    case 0x85e792: fn_0085e792(c); return true;
    case 0x85e797: fn_0085e797(c); return true;
    case 0x85e79e: fn_0085e79e(c); return true;
    case 0x85e7c0: fn_0085e7c0(c); return true;
    case 0x85e7e0: fn_0085e7e0(c); return true;
    case 0x85e7f1: fn_0085e7f1(c); return true;
    case 0x85e7f8: fn_0085e7f8(c); return true;
    case 0x85e7fa: fn_0085e7fa(c); return true;
    case 0x85e811: fn_0085e811(c); return true;
    case 0x85e81c: fn_0085e81c(c); return true;
    case 0x85e820: fn_0085e820(c); return true;
    case 0x85e82a: fn_0085e82a(c); return true;
    case 0x85e82e: fn_0085e82e(c); return true;
    case 0x85e832: fn_0085e832(c); return true;
    case 0x85e83a: fn_0085e83a(c); return true;
    case 0x85e840: fn_0085e840(c); return true;
    case 0x85e84a: fn_0085e84a(c); return true;
    case 0x85e85b: fn_0085e85b(c); return true;
    case 0x85e86c: fn_0085e86c(c); return true;
    case 0x85e872: fn_0085e872(c); return true;
    case 0x85e877: fn_0085e877(c); return true;
    case 0x85e87b: fn_0085e87b(c); return true;
    case 0x85e880: fn_0085e880(c); return true;
    case 0x85e887: fn_0085e887(c); return true;
    case 0x85e88e: fn_0085e88e(c); return true;
    case 0x85e898: fn_0085e898(c); return true;
    case 0x85e8ab: fn_0085e8ab(c); return true;
    case 0x85e8b2: fn_0085e8b2(c); return true;
    case 0x85e8b6: fn_0085e8b6(c); return true;
    case 0x85e8b8: fn_0085e8b8(c); return true;
    case 0x85e8ca: fn_0085e8ca(c); return true;
    case 0x85e8d4: fn_0085e8d4(c); return true;
    case 0x85e8de: fn_0085e8de(c); return true;
    case 0x85e8e5: fn_0085e8e5(c); return true;
    case 0x85e8e9: fn_0085e8e9(c); return true;
    case 0x85e8f3: fn_0085e8f3(c); return true;
    case 0x85e8f7: fn_0085e8f7(c); return true;
    case 0x85e8fb: fn_0085e8fb(c); return true;
    case 0x85e903: fn_0085e903(c); return true;
    case 0x85e910: fn_0085e910(c); return true;
    case 0x85e91b: fn_0085e91b(c); return true;
    case 0x85e930: fn_0085e930(c); return true;
    case 0x85e96a: fn_0085e96a(c); return true;
    case 0x85e974: fn_0085e974(c); return true;
    case 0x85e978: fn_0085e978(c); return true;
    case 0x85e97c: fn_0085e97c(c); return true;
    case 0x85e984: fn_0085e984(c); return true;
    case 0x85e98e: fn_0085e98e(c); return true;
    case 0x85e994: fn_0085e994(c); return true;
    case 0x85e99b: fn_0085e99b(c); return true;
    case 0x85e9a5: fn_0085e9a5(c); return true;
    case 0x85e9a9: fn_0085e9a9(c); return true;
    case 0x85e9ad: fn_0085e9ad(c); return true;
    case 0x85e9b5: fn_0085e9b5(c); return true;
    case 0x85e9bc: fn_0085e9bc(c); return true;
    case 0x85e9c2: fn_0085e9c2(c); return true;
    case 0x85e9cc: fn_0085e9cc(c); return true;
    case 0x85e9d0: fn_0085e9d0(c); return true;
    case 0x85e9d4: fn_0085e9d4(c); return true;
    case 0x85e9dc: fn_0085e9dc(c); return true;
    case 0x85e9e2: fn_0085e9e2(c); return true;
    case 0x85e9e8: fn_0085e9e8(c); return true;
    case 0x85e9f7: fn_0085e9f7(c); return true;
    case 0x85ea01: fn_0085ea01(c); return true;
    case 0x85ea05: fn_0085ea05(c); return true;
    case 0x85ea09: fn_0085ea09(c); return true;
    case 0x85ea11: fn_0085ea11(c); return true;
    case 0x85ea2b: fn_0085ea2b(c); return true;
    case 0x85ea45: fn_0085ea45(c); return true;
    case 0x85ea54: fn_0085ea54(c); return true;
    case 0x85ea70: fn_0085ea70(c); return true;
    case 0x85ea80: fn_0085ea80(c); return true;
    case 0x85eaa8: fn_0085eaa8(c); return true;
    case 0x85eaaf: fn_0085eaaf(c); return true;
    case 0x85eabe: fn_0085eabe(c); return true;
    case 0x85eac9: fn_0085eac9(c); return true;
    case 0x85eacb: fn_0085eacb(c); return true;
    case 0x85eada: fn_0085eada(c); return true;
    case 0x85eade: fn_0085eade(c); return true;
    case 0x85eae8: fn_0085eae8(c); return true;
    case 0x85eaec: fn_0085eaec(c); return true;
    case 0x85eaf0: fn_0085eaf0(c); return true;
    case 0x85eaf8: fn_0085eaf8(c); return true;
    case 0x85eaff: fn_0085eaff(c); return true;
    case 0x85eb09: fn_0085eb09(c); return true;
    case 0x85eb31: fn_0085eb31(c); return true;
    case 0x85eb5b: fn_0085eb5b(c); return true;
    case 0x85eb66: fn_0085eb66(c); return true;
    case 0x85eb6d: fn_0085eb6d(c); return true;
    case 0x85eb80: fn_0085eb80(c); return true;
    case 0x85eb8b: fn_0085eb8b(c); return true;
    case 0x85eb8f: fn_0085eb8f(c); return true;
    case 0x85eb91: fn_0085eb91(c); return true;
    case 0x85eba0: fn_0085eba0(c); return true;
    case 0x85eba4: fn_0085eba4(c); return true;
    case 0x85ebae: fn_0085ebae(c); return true;
    case 0x85ebb2: fn_0085ebb2(c); return true;
    case 0x85ebb6: fn_0085ebb6(c); return true;
    case 0x85ebbe: fn_0085ebbe(c); return true;
    case 0x85ebc5: fn_0085ebc5(c); return true;
    case 0x85ebcf: fn_0085ebcf(c); return true;
    case 0x85ebf9: fn_0085ebf9(c); return true;
    case 0x85ec23: fn_0085ec23(c); return true;
    case 0x85ec4b: fn_0085ec4b(c); return true;
    case 0x85ec73: fn_0085ec73(c); return true;
    case 0x85ec7f: fn_0085ec7f(c); return true;
    case 0x85eca0: fn_0085eca0(c); return true;
    case 0x85ecaf: fn_0085ecaf(c); return true;
    case 0x85ed81: fn_0085ed81(c); return true;
    case 0x85ed91: fn_0085ed91(c); return true;
    case 0x85eda0: fn_0085eda0(c); return true;
    case 0x85edbc: fn_0085edbc(c); return true;
    case 0x85edd6: fn_0085edd6(c); return true;
    case 0x85ede5: fn_0085ede5(c); return true;
    case 0x85edf4: fn_0085edf4(c); return true;
    case 0x85edf9: fn_0085edf9(c); return true;
    case 0x85edff: fn_0085edff(c); return true;
    case 0x85ee07: fn_0085ee07(c); return true;
    case 0x85ee10: fn_0085ee10(c); return true;
    case 0x85ee1c: fn_0085ee1c(c); return true;
    case 0x85ee22: fn_0085ee22(c); return true;
    case 0x85ee2e: fn_0085ee2e(c); return true;
    case 0x85ee34: fn_0085ee34(c); return true;
    case 0x85ee45: fn_0085ee45(c); return true;
    case 0x85ee50: fn_0085ee50(c); return true;
    case 0x85ee55: fn_0085ee55(c); return true;
    case 0x85ee59: fn_0085ee59(c); return true;
    case 0x85ee5b: fn_0085ee5b(c); return true;
    case 0x85ee64: fn_0085ee64(c); return true;
    case 0x85ee70: fn_0085ee70(c); return true;
    case 0x85ee76: fn_0085ee76(c); return true;
    case 0x85ee82: fn_0085ee82(c); return true;
    case 0x85ee88: fn_0085ee88(c); return true;
    case 0x85eee8: fn_0085eee8(c); return true;
    case 0x85ef2b: fn_0085ef2b(c); return true;
    case 0x85ef32: fn_0085ef32(c); return true;
    case 0x85ef3e: fn_0085ef3e(c); return true;
    case 0x85ef51: fn_0085ef51(c); return true;
    case 0x85ef59: fn_0085ef59(c); return true;
    case 0x85ef62: fn_0085ef62(c); return true;
    case 0x85ef6c: fn_0085ef6c(c); return true;
    case 0x85ef72: fn_0085ef72(c); return true;
    case 0x85ef7a: fn_0085ef7a(c); return true;
    case 0x85ef7f: fn_0085ef7f(c); return true;
    case 0x85efe4: fn_0085efe4(c); return true;
    case 0x85efed: fn_0085efed(c); return true;
    case 0x85eff8: fn_0085eff8(c); return true;
    case 0x85f00b: fn_0085f00b(c); return true;
    case 0x85f013: fn_0085f013(c); return true;
    case 0x85f01c: fn_0085f01c(c); return true;
    case 0x85f026: fn_0085f026(c); return true;
    case 0x85f02e: fn_0085f02e(c); return true;
    case 0x85f047: fn_0085f047(c); return true;
    case 0x85f05f: fn_0085f05f(c); return true;
    case 0x85f064: fn_0085f064(c); return true;
    case 0x85f06b: fn_0085f06b(c); return true;
    case 0x85f076: fn_0085f076(c); return true;
    case 0x85f089: fn_0085f089(c); return true;
    case 0x85f091: fn_0085f091(c); return true;
    case 0x85f09a: fn_0085f09a(c); return true;
    case 0x85f0a4: fn_0085f0a4(c); return true;
    case 0x85f0b0: fn_0085f0b0(c); return true;
    case 0x85f0c8: fn_0085f0c8(c); return true;
    case 0x85f0df: fn_0085f0df(c); return true;
    case 0x85f0e4: fn_0085f0e4(c); return true;
    case 0x85f0fb: fn_0085f0fb(c); return true;
    case 0x85f117: fn_0085f117(c); return true;
    case 0x85f122: fn_0085f122(c); return true;
    case 0x85f12e: fn_0085f12e(c); return true;
    case 0x85f132: fn_0085f132(c); return true;
    case 0x85f13c: fn_0085f13c(c); return true;
    case 0x85f140: fn_0085f140(c); return true;
    case 0x85f144: fn_0085f144(c); return true;
    case 0x85f14c: fn_0085f14c(c); return true;
    case 0x85f156: fn_0085f156(c); return true;
    case 0x85f160: fn_0085f160(c); return true;
    case 0x85f1c0: fn_0085f1c0(c); return true;
    case 0x85f1cd: fn_0085f1cd(c); return true;
    case 0x85f1d9: fn_0085f1d9(c); return true;
    case 0x85f1e3: fn_0085f1e3(c); return true;
    case 0x85f1ed: fn_0085f1ed(c); return true;
    case 0x85f1f5: fn_0085f1f5(c); return true;
    case 0x85f207: fn_0085f207(c); return true;
    case 0x85f217: fn_0085f217(c); return true;
    case 0x85f221: fn_0085f221(c); return true;
    case 0x85f226: fn_0085f226(c); return true;
    case 0x85f22e: fn_0085f22e(c); return true;
    case 0x85f230: fn_0085f230(c); return true;
    case 0x85f239: fn_0085f239(c); return true;
    case 0x85f251: fn_0085f251(c); return true;
    case 0x85f259: fn_0085f259(c); return true;
    case 0x85f262: fn_0085f262(c); return true;
    case 0x85f26f: fn_0085f26f(c); return true;
    case 0x85f275: fn_0085f275(c); return true;
    case 0x85f27d: fn_0085f27d(c); return true;
    case 0x85f282: fn_0085f282(c); return true;
    case 0x85f287: fn_0085f287(c); return true;
    case 0x85f291: fn_0085f291(c); return true;
    case 0x85f29b: fn_0085f29b(c); return true;
    case 0x85f29f: fn_0085f29f(c); return true;
    case 0x85f2a3: fn_0085f2a3(c); return true;
    case 0x85f2aa: fn_0085f2aa(c); return true;
    case 0x85f2b4: fn_0085f2b4(c); return true;
    case 0x85f2c4: fn_0085f2c4(c); return true;
    case 0x85f2d4: fn_0085f2d4(c); return true;
    case 0x85f2e0: fn_0085f2e0(c); return true;
    case 0x85f434: fn_0085f434(c); return true;
    case 0x85f445: fn_0085f445(c); return true;
    case 0x85f453: fn_0085f453(c); return true;
    case 0x85f46a: fn_0085f46a(c); return true;
    case 0x85f491: fn_0085f491(c); return true;
    case 0x85f49a: fn_0085f49a(c); return true;
    case 0x85f49e: fn_0085f49e(c); return true;
    case 0x85f4a8: fn_0085f4a8(c); return true;
    case 0x85f4ac: fn_0085f4ac(c); return true;
    case 0x85f4b0: fn_0085f4b0(c); return true;
    case 0x85f4b8: fn_0085f4b8(c); return true;
    case 0x85f4bf: fn_0085f4bf(c); return true;
    case 0x85f4c9: fn_0085f4c9(c); return true;
    case 0x85f4cb: fn_0085f4cb(c); return true;
    case 0x85f4db: fn_0085f4db(c); return true;
    case 0x85f4e9: fn_0085f4e9(c); return true;
    case 0x85f500: fn_0085f500(c); return true;
    case 0x85f52c: fn_0085f52c(c); return true;
    case 0x85f534: fn_0085f534(c); return true;
    case 0x85f538: fn_0085f538(c); return true;
    case 0x85f542: fn_0085f542(c); return true;
    case 0x85f546: fn_0085f546(c); return true;
    case 0x85f54a: fn_0085f54a(c); return true;
    case 0x85f552: fn_0085f552(c); return true;
    case 0x85f558: fn_0085f558(c); return true;
    case 0x85f562: fn_0085f562(c); return true;
    case 0x85f564: fn_0085f564(c); return true;
    case 0x85f581: fn_0085f581(c); return true;
    case 0x85f58d: fn_0085f58d(c); return true;
    case 0x85f5a0: fn_0085f5a0(c); return true;
    case 0x85f5c6: fn_0085f5c6(c); return true;
    case 0x85f5da: fn_0085f5da(c); return true;
    case 0x85f5de: fn_0085f5de(c); return true;
    case 0x85f5e3: fn_0085f5e3(c); return true;
    case 0x85f5e8: fn_0085f5e8(c); return true;
    case 0x85f5f1: fn_0085f5f1(c); return true;
    case 0x85f5f4: fn_0085f5f4(c); return true;
    case 0x85f605: fn_0085f605(c); return true;
    case 0x85f616: fn_0085f616(c); return true;
    case 0x85f61b: fn_0085f61b(c); return true;
    case 0x85f620: fn_0085f620(c); return true;
    case 0x85f62a: fn_0085f62a(c); return true;
    case 0x85f641: fn_0085f641(c); return true;
    case 0x85f655: fn_0085f655(c); return true;
    case 0x85f661: fn_0085f661(c); return true;
    case 0x85f672: fn_0085f672(c); return true;
    case 0x85f677: fn_0085f677(c); return true;
    case 0x85f67d: fn_0085f67d(c); return true;
    case 0x85f697: fn_0085f697(c); return true;
    case 0x85f69b: fn_0085f69b(c); return true;
    case 0x85f6a5: fn_0085f6a5(c); return true;
    case 0x85f6a9: fn_0085f6a9(c); return true;
    case 0x85f6ad: fn_0085f6ad(c); return true;
    case 0x85f6b6: fn_0085f6b6(c); return true;
    case 0x85f6bc: fn_0085f6bc(c); return true;
    case 0x85f6c6: fn_0085f6c6(c); return true;
    case 0x85f6e0: fn_0085f6e0(c); return true;
    case 0x85f6e4: fn_0085f6e4(c); return true;
    case 0x85f6ee: fn_0085f6ee(c); return true;
    case 0x85f6f2: fn_0085f6f2(c); return true;
    case 0x85f6f6: fn_0085f6f6(c); return true;
    case 0x85f6fe: fn_0085f6fe(c); return true;
    case 0x85f704: fn_0085f704(c); return true;
    case 0x85f70e: fn_0085f70e(c); return true;
    case 0x85f71a: fn_0085f71a(c); return true;
    case 0x85f71f: fn_0085f71f(c); return true;
    case 0x85f722: fn_0085f722(c); return true;
    case 0x85f730: fn_0085f730(c); return true;
    case 0x85f73a: fn_0085f73a(c); return true;
    case 0x85f73f: fn_0085f73f(c); return true;
    case 0x85f742: fn_0085f742(c); return true;
    case 0x85f750: fn_0085f750(c); return true;
    case 0x85f75a: fn_0085f75a(c); return true;
    case 0x85f75f: fn_0085f75f(c); return true;
    case 0x85f762: fn_0085f762(c); return true;
    case 0x85f770: fn_0085f770(c); return true;
    case 0x85f77a: fn_0085f77a(c); return true;
    case 0x85f77f: fn_0085f77f(c); return true;
    case 0x85f782: fn_0085f782(c); return true;
    case 0x85f790: fn_0085f790(c); return true;
    case 0x85f79a: fn_0085f79a(c); return true;
    case 0x85f79f: fn_0085f79f(c); return true;
    case 0x85f7a2: fn_0085f7a2(c); return true;
    case 0x85f7b3: fn_0085f7b3(c); return true;
    case 0x85f7d0: fn_0085f7d0(c); return true;
    case 0x85f7f7: fn_0085f7f7(c); return true;
    case 0x85f81d: fn_0085f81d(c); return true;
    case 0x85f83c: fn_0085f83c(c); return true;
    case 0x85f85d: fn_0085f85d(c); return true;
    case 0x85f867: fn_0085f867(c); return true;
    case 0x85f86b: fn_0085f86b(c); return true;
    case 0x85f86f: fn_0085f86f(c); return true;
    case 0x85f877: fn_0085f877(c); return true;
    case 0x85f87d: fn_0085f87d(c); return true;
    case 0x85f885: fn_0085f885(c); return true;
    case 0x85f88c: fn_0085f88c(c); return true;
    case 0x85f896: fn_0085f896(c); return true;
    case 0x85f89a: fn_0085f89a(c); return true;
    case 0x85f89e: fn_0085f89e(c); return true;
    case 0x85f8a6: fn_0085f8a6(c); return true;
    case 0x85f8a9: fn_0085f8a9(c); return true;
    case 0x85f8af: fn_0085f8af(c); return true;
    case 0x85f8b9: fn_0085f8b9(c); return true;
    case 0x85f8bd: fn_0085f8bd(c); return true;
    case 0x85f8c1: fn_0085f8c1(c); return true;
    case 0x85f8c9: fn_0085f8c9(c); return true;
    case 0x85f8cb: fn_0085f8cb(c); return true;
    case 0x85f8d9: fn_0085f8d9(c); return true;
    case 0x85f8f0: fn_0085f8f0(c); return true;
    case 0x85f8f8: fn_0085f8f8(c); return true;
    case 0x85f8ff: fn_0085f8ff(c); return true;
    case 0x85f905: fn_0085f905(c); return true;
    case 0x85f908: fn_0085f908(c); return true;
    case 0x85f910: fn_0085f910(c); return true;
    case 0x85f93c: fn_0085f93c(c); return true;
    case 0x85f954: fn_0085f954(c); return true;
    case 0x85f95b: fn_0085f95b(c); return true;
    case 0x85f962: fn_0085f962(c); return true;
    case 0x85f96e: fn_0085f96e(c); return true;
    case 0x85f97b: fn_0085f97b(c); return true;
    case 0x85f983: fn_0085f983(c); return true;
    case 0x85f98b: fn_0085f98b(c); return true;
    case 0x85f994: fn_0085f994(c); return true;
    case 0x85f9a0: fn_0085f9a0(c); return true;
    case 0x85f9ad: fn_0085f9ad(c); return true;
    case 0x85f9b1: fn_0085f9b1(c); return true;
    case 0x85f9b6: fn_0085f9b6(c); return true;
    case 0x85f9bd: fn_0085f9bd(c); return true;
    case 0x85f9c7: fn_0085f9c7(c); return true;
    case 0x85f9ca: fn_0085f9ca(c); return true;
    case 0x85f9d8: fn_0085f9d8(c); return true;
    case 0x85f9de: fn_0085f9de(c); return true;
    case 0x85f9e2: fn_0085f9e2(c); return true;
    case 0x85f9f3: fn_0085f9f3(c); return true;
    case 0x85f9f7: fn_0085f9f7(c); return true;
    case 0x85f9fc: fn_0085f9fc(c); return true;
    case 0x85fa03: fn_0085fa03(c); return true;
    case 0x85fa0d: fn_0085fa0d(c); return true;
    case 0x85fa10: fn_0085fa10(c); return true;
    case 0x85fa17: fn_0085fa17(c); return true;
    case 0x85fa20: fn_0085fa20(c); return true;
    case 0x85fa35: fn_0085fa35(c); return true;
    case 0x85fa3e: fn_0085fa3e(c); return true;
    case 0x85fa4d: fn_0085fa4d(c); return true;
    case 0x85fa57: fn_0085fa57(c); return true;
    case 0x85fa5b: fn_0085fa5b(c); return true;
    case 0x85fa65: fn_0085fa65(c); return true;
    case 0x85fa6c: fn_0085fa6c(c); return true;
    case 0x85fa70: fn_0085fa70(c); return true;
    case 0x85fa7a: fn_0085fa7a(c); return true;
    case 0x85fa7e: fn_0085fa7e(c); return true;
    case 0x85fa82: fn_0085fa82(c); return true;
    case 0x85fa8a: fn_0085fa8a(c); return true;
    case 0x85fa91: fn_0085fa91(c); return true;
    case 0x85fa9b: fn_0085fa9b(c); return true;
    case 0x85faa4: fn_0085faa4(c); return true;
    case 0x85fab8: fn_0085fab8(c); return true;
    case 0x85faba: fn_0085faba(c); return true;
    case 0x85fac6: fn_0085fac6(c); return true;
    case 0x85fad3: fn_0085fad3(c); return true;
    case 0x85fadb: fn_0085fadb(c); return true;
    case 0x85fae3: fn_0085fae3(c); return true;
    case 0x85fae5: fn_0085fae5(c); return true;
    case 0x85faec: fn_0085faec(c); return true;
    case 0x85fb07: fn_0085fb07(c); return true;
    case 0x85fb0b: fn_0085fb0b(c); return true;
    case 0x85fb15: fn_0085fb15(c); return true;
    case 0x85fb19: fn_0085fb19(c); return true;
    case 0x85fb1d: fn_0085fb1d(c); return true;
    case 0x85fb25: fn_0085fb25(c); return true;
    case 0x85fb30: fn_0085fb30(c); return true;
    case 0x85fb3a: fn_0085fb3a(c); return true;
    case 0x85fb55: fn_0085fb55(c); return true;
    case 0x85fb59: fn_0085fb59(c); return true;
    case 0x85fb63: fn_0085fb63(c); return true;
    case 0x85fb67: fn_0085fb67(c); return true;
    case 0x85fb6b: fn_0085fb6b(c); return true;
    case 0x85fb73: fn_0085fb73(c); return true;
    case 0x85fb7e: fn_0085fb7e(c); return true;
    case 0x85fb88: fn_0085fb88(c); return true;
    case 0x85fb93: fn_0085fb93(c); return true;
    case 0x85fb98: fn_0085fb98(c); return true;
    case 0x85fb9d: fn_0085fb9d(c); return true;
    case 0x85fba7: fn_0085fba7(c); return true;
    case 0x85fbac: fn_0085fbac(c); return true;
    case 0x85fbaf: fn_0085fbaf(c); return true;
    case 0x85fbb7: fn_0085fbb7(c); return true;
    case 0x85fbc1: fn_0085fbc1(c); return true;
    case 0x85fbc6: fn_0085fbc6(c); return true;
    case 0x85fbc9: fn_0085fbc9(c); return true;
    case 0x85fbd7: fn_0085fbd7(c); return true;
    case 0x85fbe1: fn_0085fbe1(c); return true;
    case 0x85fbe6: fn_0085fbe6(c); return true;
    case 0x85fbe9: fn_0085fbe9(c); return true;
    case 0x85fbf7: fn_0085fbf7(c); return true;
    case 0x85fc01: fn_0085fc01(c); return true;
    case 0x85fc06: fn_0085fc06(c); return true;
    case 0x85fc09: fn_0085fc09(c); return true;
    case 0x85fc0f: fn_0085fc0f(c); return true;
    case 0x85fc17: fn_0085fc17(c); return true;
    case 0x85fc27: fn_0085fc27(c); return true;
    case 0x85fc3a: fn_0085fc3a(c); return true;
    case 0x85fc3f: fn_0085fc3f(c); return true;
    case 0x85fc46: fn_0085fc46(c); return true;
    case 0x85fc60: fn_0085fc60(c); return true;
    case 0x85fc80: fn_0085fc80(c); return true;
    case 0x85fc91: fn_0085fc91(c); return true;
    case 0x85fc98: fn_0085fc98(c); return true;
    case 0x85fc9a: fn_0085fc9a(c); return true;
    case 0x85fcb1: fn_0085fcb1(c); return true;
    case 0x85fcbc: fn_0085fcbc(c); return true;
    case 0x85fcc0: fn_0085fcc0(c); return true;
    case 0x85fcca: fn_0085fcca(c); return true;
    case 0x85fcce: fn_0085fcce(c); return true;
    case 0x85fcd2: fn_0085fcd2(c); return true;
    case 0x85fcda: fn_0085fcda(c); return true;
    case 0x85fce0: fn_0085fce0(c); return true;
    case 0x85fcea: fn_0085fcea(c); return true;
    case 0x85fcfb: fn_0085fcfb(c); return true;
    case 0x85fd0c: fn_0085fd0c(c); return true;
    case 0x85fd12: fn_0085fd12(c); return true;
    case 0x85fd17: fn_0085fd17(c); return true;
    case 0x85fd1b: fn_0085fd1b(c); return true;
    case 0x85fd20: fn_0085fd20(c); return true;
    case 0x85fd27: fn_0085fd27(c); return true;
    case 0x85fd2e: fn_0085fd2e(c); return true;
    case 0x85fd38: fn_0085fd38(c); return true;
    case 0x85fd4b: fn_0085fd4b(c); return true;
    case 0x85fd52: fn_0085fd52(c); return true;
    case 0x85fd56: fn_0085fd56(c); return true;
    case 0x85fd58: fn_0085fd58(c); return true;
    case 0x85fd6a: fn_0085fd6a(c); return true;
    case 0x85fd74: fn_0085fd74(c); return true;
    case 0x85fd7e: fn_0085fd7e(c); return true;
    case 0x85fd85: fn_0085fd85(c); return true;
    case 0x85fd89: fn_0085fd89(c); return true;
    case 0x85fd93: fn_0085fd93(c); return true;
    case 0x85fd97: fn_0085fd97(c); return true;
    case 0x85fd9b: fn_0085fd9b(c); return true;
    case 0x85fda3: fn_0085fda3(c); return true;
    case 0x85fdb0: fn_0085fdb0(c); return true;
    case 0x85fdbb: fn_0085fdbb(c); return true;
    case 0x85fdd0: fn_0085fdd0(c); return true;
    case 0x85fe08: fn_0085fe08(c); return true;
    case 0x85fe12: fn_0085fe12(c); return true;
    case 0x85fe16: fn_0085fe16(c); return true;
    case 0x85fe1a: fn_0085fe1a(c); return true;
    case 0x85fe22: fn_0085fe22(c); return true;
    case 0x85fe2c: fn_0085fe2c(c); return true;
    case 0x85fe3c: fn_0085fe3c(c); return true;
    case 0x85fe46: fn_0085fe46(c); return true;
    case 0x85fe4a: fn_0085fe4a(c); return true;
    case 0x85fe4e: fn_0085fe4e(c); return true;
    case 0x85fe56: fn_0085fe56(c); return true;
    case 0x85fe5c: fn_0085fe5c(c); return true;
    case 0x85fe6c: fn_0085fe6c(c); return true;
    case 0x85fe71: fn_0085fe71(c); return true;
    case 0x85fe76: fn_0085fe76(c); return true;
    case 0x85fe7d: fn_0085fe7d(c); return true;
    case 0x85fe9c: fn_0085fe9c(c); return true;
    case 0x85fea6: fn_0085fea6(c); return true;
    case 0x85feaa: fn_0085feaa(c); return true;
    case 0x85feae: fn_0085feae(c); return true;
    case 0x85feb6: fn_0085feb6(c); return true;
    case 0x85fec0: fn_0085fec0(c); return true;
    case 0x85fecf: fn_0085fecf(c); return true;
    case 0x85fed9: fn_0085fed9(c); return true;
    case 0x85fedd: fn_0085fedd(c); return true;
    case 0x85fee1: fn_0085fee1(c); return true;
    case 0x85fee9: fn_0085fee9(c); return true;
    case 0x85fefd: fn_0085fefd(c); return true;
    case 0x85ff17: fn_0085ff17(c); return true;
    case 0x85ff2b: fn_0085ff2b(c); return true;
    case 0x85ff3a: fn_0085ff3a(c); return true;
    case 0x85ff50: fn_0085ff50(c); return true;
    case 0x85ff78: fn_0085ff78(c); return true;
    case 0x85ff7f: fn_0085ff7f(c); return true;
    case 0x85ff8e: fn_0085ff8e(c); return true;
    case 0x85ff99: fn_0085ff99(c); return true;
    case 0x85ff9b: fn_0085ff9b(c); return true;
    case 0x85ffaa: fn_0085ffaa(c); return true;
    case 0x85ffae: fn_0085ffae(c); return true;
    case 0x85ffb8: fn_0085ffb8(c); return true;
    case 0x85ffbc: fn_0085ffbc(c); return true;
    case 0x85ffc0: fn_0085ffc0(c); return true;
    case 0x85ffc8: fn_0085ffc8(c); return true;
    case 0x85ffcf: fn_0085ffcf(c); return true;
    case 0x85ffd9: fn_0085ffd9(c); return true;
    default: return false;
    }
}
