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
__attribute__((noinline)) void fn_0094ce38(X86 *RECOMP_CTX c) {
    {   /* 0094ce38 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94ce3au; recomp_jump(c, 0x94ce44u); return;  /* 0094ce3a JMP 0x94ce44 */
}
__attribute__((noinline)) void fn_0094ce3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ce3c MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094ce3f SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094ce41 SAR EAX,0x4 */
    c->eip = 0x94ce41u; recomp_jump(c, 0x94ce44u); return;
}
__attribute__((noinline)) void fn_0094ce44(X86 *RECOMP_CTX c) {
    {   /* 0094ce44 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0094ce46 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94ce48u; recomp_jump(c, 0x94ce65u); return; }  /* 0094ce48 JE 0x94ce65 */
    c->eip = 0x94ce48u; recomp_jump(c, 0x94ce4au); return;
}
__attribute__((noinline)) void fn_0094ce4a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094ce4a MOV EDX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ce4d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094ce50 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce51 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce53 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce54 CALL 0x94a4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ce59u);
        recomp_call(c, 0x94a4a0u);
    }
    c->eip = 0x94ce54u; recomp_jump(c, 0x94ce59u); return;
}
__attribute__((noinline)) void fn_0094ce59(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0094ce59 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0094ce5c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce5d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ce62u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94ce5du; recomp_jump(c, 0x94ce62u); return;
}
__attribute__((noinline)) void fn_0094ce62(X86 *RECOMP_CTX c) {
    {   /* 0094ce62 ADD ESP,0x14 */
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
    c->eip = 0x94ce62u; recomp_jump(c, 0x94ce65u); return;
}
__attribute__((noinline)) void fn_0094ce65(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0094ce65 MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0094ce68 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[7] = shl32_f(c, c->r[7], 0x4u);  /* 0094ce6a SHL EDI,0x4 */
    {   /* 0094ce6d ADD EDI,EBX */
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0094ce6f MOV dword ptr [ESI + 0xc],EDX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094ce72 MOV dword ptr [ESI + 0x8],EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0094ce75 MOV dword ptr [ESI + 0x4],EBX */
    c->eip = 0x94ce78u; recomp_jump(c, 0x94cf75u); return;  /* 0094ce78 JMP 0x94cf75 */
}
__attribute__((noinline)) void fn_0094ce9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ce9f MOV EAX,dword ptr [ESI + 0x8] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0094cea2 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[1] = c->r[0];  /* 0094cea5 MOV ECX,EAX */
    {   /* 0094cea7 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[1] = sar32_f(c, c->r[1], 0x4u);  /* 0094cea9 SAR ECX,0x4 */
    {   /* 0094ceac CMP ECX,EDI */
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
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[0]));  /* 0094ceae MOV dword ptr [EBP + -0x18],EAX */
    if (!c->eflags_cf) { c->eip = 0x94ceb1u; recomp_jump(c, 0x94cf37u); return; }  /* 0094ceb1 JAE 0x94cf37 */
    c->eip = 0x94ceb1u; recomp_jump(c, 0x94ceb7u); return;
}
__attribute__((noinline)) void fn_0094ceb7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094ceb7 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094ceba PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094cebb MOV ECX,EDI */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0094cebd SHL ECX,0x4 */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0094cec0 MOV dword ptr [EBP + 0x10],ECX */
    {   /* 0094cec3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cec4 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 0094cec6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cec7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cec8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cec9 CALL 0x94a920 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ceceu);
        recomp_call(c, 0x94a920u);
    }
    c->eip = 0x94cec9u; recomp_jump(c, 0x94ceceu); return;
}
__attribute__((noinline)) void fn_0094cece(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094cece MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = c->r[0];  /* 0094ced1 MOV EDX,EAX */
    {   /* 0094ced3 ADD ESP,0x14 */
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
    {   /* 0094ced6 SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0094ced8 LEA ECX,dword ptr [EBP + -0x28] */
    {   /* 0094cedb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0094cedc SAR EDX,0x4 */
    {   /* 0094cedf SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094cee1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cee2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094cee3 MOV ECX,ESI */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x3u));  /* 0094cee5 MOV byte ptr [EBP + -0x4],0x3 */
    {   /* 0094cee9 CALL 0x94ccd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ceeeu);
        recomp_call(c, 0x94ccd0u);
    }
    c->eip = 0x94cee9u; recomp_jump(c, 0x94ceeeu); return;
}
__attribute__((noinline)) void fn_0094ceee(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0094ceee MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0094cef1 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0094cef4 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094cef6 MOV dword ptr [ESI + 0x8],EDI */
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0094cef9 LEA ECX,dword ptr [EBP + -0x28] */
    c->r[6] = c->r[7];  /* 0094cefc MOV ESI,EDI */
    {   /* 0094cefe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ceff SUB ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094cf01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf02 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0094cf03 MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0094cf0a CALL 0x94a770 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cf0fu);
        recomp_call(c, 0x94a770u);
    }
    c->eip = 0x94cf0au; recomp_jump(c, 0x94cf0fu); return;
}
__attribute__((noinline)) void fn_0094cf0f(X86 *RECOMP_CTX c) {
    {   /* 0094cf0f ADD ESP,0xc */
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
    c->eip = 0x94cf12u; recomp_jump(c, 0x94cf75u); return;  /* 0094cf12 JMP 0x94cf75 */
}
__attribute__((noinline)) void fn_0094cf37(X86 *RECOMP_CTX c) {
    c->r[7] = shl32_f(c, c->r[7], 0x4u);  /* 0094cf37 SHL EDI,0x4 */
    c->r[1] = c->r[7];  /* 0094cf3a MOV ECX,EDI */
    c->r[7] = c->r[0];  /* 0094cf3c MOV EDI,EAX */
    {   /* 0094cf3e SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0094cf40 MOV dword ptr [EBP + 0x10],ECX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0094cf43 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0094cf46 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf47 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf48 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf4a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf4b CALL 0x94a920 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cf50u);
        recomp_call(c, 0x94a920u);
    }
    c->eip = 0x94cf4bu; recomp_jump(c, 0x94cf50u); return;
}
__attribute__((noinline)) void fn_0094cf50(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094cf50 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094cf53 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0094cf54 MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffe8u));  /* 0094cf57 MOV EAX,dword ptr [EBP + -0x18] */
    {   /* 0094cf5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf5b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf5c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf5d CALL 0x94a4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cf62u);
        recomp_call(c, 0x94a4e0u);
    }
    c->eip = 0x94cf5du; recomp_jump(c, 0x94cf62u); return;
}
__attribute__((noinline)) void fn_0094cf62(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0094cf62 MOV EDX,dword ptr [EBP + 0x10] */
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0094cf65 LEA ECX,dword ptr [EBP + -0x28] */
    {   /* 0094cf68 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf69 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 0094cf6b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf6c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf6d CALL 0x94a770 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cf72u);
        recomp_call(c, 0x94a770u);
    }
    c->eip = 0x94cf6du; recomp_jump(c, 0x94cf72u); return;
}
__attribute__((noinline)) void fn_0094cf72(X86 *RECOMP_CTX c) {
    {   /* 0094cf72 ADD ESP,0x30 */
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
    c->eip = 0x94cf72u; recomp_jump(c, 0x94cf75u); return;
}
__attribute__((noinline)) void fn_0094cf75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 0094cf75 MOV EAX,dword ptr [EBP + -0x24] */
    {   /* 0094cf78 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94cf7au; recomp_jump(c, 0x94cf85u); return; }  /* 0094cf7a JE 0x94cf85 */
    c->eip = 0x94cf7au; recomp_jump(c, 0x94cf7cu); return;
}
__attribute__((noinline)) void fn_0094cf7c(X86 *RECOMP_CTX c) {
    {   /* 0094cf7c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cf7d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cf82u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94cf7du; recomp_jump(c, 0x94cf82u); return;
}
__attribute__((noinline)) void fn_0094cf82(X86 *RECOMP_CTX c) {
    {   /* 0094cf82 ADD ESP,0x4 */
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
    c->eip = 0x94cf82u; recomp_jump(c, 0x94cf85u); return;
}
__attribute__((noinline)) void fn_0094cf85(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0094cf85 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0094cf88 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094cf89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094cf8a MOV dword ptr FS:[0x0],ECX */
    {   /* 0094cf91 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0094cf92 MOV ESP,EBP */
    {   /* 0094cf94 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0094cf95 RET 0xc */
}
__attribute__((noinline)) void fn_0094cfa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0094cfa0 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0094cfa4 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0094cfa8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0094cfa9 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0094cfad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0094cfae MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0094cfb2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cfb3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cfb4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cfb5 CALL 0x94b090 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cfbau);
        recomp_call(c, 0x94b090u);
    }
    c->eip = 0x94cfb5u; recomp_jump(c, 0x94cfbau); return;
}
__attribute__((noinline)) void fn_0094cfba(X86 *RECOMP_CTX c) {
    {   /* 0094cfba ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0094cfbd RET 0xc */
}
__attribute__((noinline)) void fn_0094cfc0(X86 *RECOMP_CTX c) {
    {   /* 0094cfc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cfc1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0094cfc2 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0094cfc6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cfc7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cfc8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0094cfc9 MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[1] = c->r[3];  /* 0094cfcd MOV ECX,EBX */
    {   /* 0094cfcf SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094cfd1 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094cfd6 IMUL ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0094cfd8 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094cfdc SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094cfdf MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094cfe1 SHR EAX,0x1f */
    {   /* 0094cfe4 ADD EAX,EDX */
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
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0094cfe6 CDQ */
    {   /* 0094cfe7 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0094cfe9 SAR EAX,0x1 */
    c->r[6] = (c->r[0] + c->r[0] * 2u);  /* 0094cfeb LEA ESI,dword ptr [EAX + EAX*0x2] */
    {   /* 0094cfee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0xffffffd0u);  /* 0094cfef LEA EAX,dword ptr [EBX + -0x30] */
    c->r[6] = shl32_f(c, c->r[6], 0x4u);  /* 0094cff2 SHL ESI,0x4 */
    {   /* 0094cff5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cff6 ADD ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    {   /* 0094cff8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cff9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cffa CALL 0x94caa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cfffu);
        recomp_call(c, 0x94caa0u);
    }
    c->eip = 0x94cffau; recomp_jump(c, 0x94cfffu); return;
}
__attribute__((noinline)) void fn_0094cfff(X86 *RECOMP_CTX c) {
    {   /* 0094cfff ADD ESP,0x10 */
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
    {   /* 0094d002 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[6] + 0x30u);  /* 0094d004 LEA EBP,dword ptr [ESI + 0x30] */
    if (!c->eflags_cf) { c->eip = 0x94d007u; recomp_jump(c, 0x94d031u); return; }  /* 0094d007 JAE 0x94d031 */
    c->eip = 0x94d007u; recomp_jump(c, 0x94d009u); return;
}
__attribute__((noinline)) void fn_0094d009(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0094d009 LEA ESP,dword ptr [ESP] */
    c->eip = 0x94d009u; recomp_jump(c, 0x94d010u); return;
}
__attribute__((noinline)) void fn_0094d010(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xfffffff4u)));  /* 0094d010 FLD float ptr [ESI + -0xc] */
    {   /* 0094d013 FCOMP float ptr [ESI + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d016 FNSTSW AX */
    {   /* 0094d018 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d01bu; recomp_jump(c, 0x94d031u); return; }  /* 0094d01b JE 0x94d031 */
    c->eip = 0x94d01bu; recomp_jump(c, 0x94d01du); return;
}
__attribute__((noinline)) void fn_0094d01d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x24u)));  /* 0094d01d FLD float ptr [ESI + 0x24] */
    {   /* 0094d020 FCOMP float ptr [ESI + -0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xfffffff4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d023 FNSTSW AX */
    {   /* 0094d025 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d028u; recomp_jump(c, 0x94d031u); return; }  /* 0094d028 JE 0x94d031 */
    c->eip = 0x94d028u; recomp_jump(c, 0x94d02au); return;
}
__attribute__((noinline)) void fn_0094d02a(X86 *RECOMP_CTX c) {
    {   /* 0094d02a SUB ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094d02d CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x94d02fu; recomp_jump(c, 0x94d010u); return; }  /* 0094d02f JB 0x94d010 */
    c->eip = 0x94d02fu; recomp_jump(c, 0x94d031u); return;
}
__attribute__((noinline)) void fn_0094d031(X86 *RECOMP_CTX c) {
    {   /* 0094d031 CMP EBP,EBX */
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
    if (!c->eflags_cf) { c->eip = 0x94d033u; recomp_jump(c, 0x94d056u); return; }  /* 0094d033 JAE 0x94d056 */
    c->eip = 0x94d033u; recomp_jump(c, 0x94d035u); return;
}
__attribute__((noinline)) void fn_0094d035(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x24u)));  /* 0094d035 FLD float ptr [EBP + 0x24] */
    {   /* 0094d038 FCOMP float ptr [ESI + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d03b FNSTSW AX */
    {   /* 0094d03d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d040u; recomp_jump(c, 0x94d056u); return; }  /* 0094d040 JE 0x94d056 */
    c->eip = 0x94d040u; recomp_jump(c, 0x94d042u); return;
}
__attribute__((noinline)) void fn_0094d042(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x24u)));  /* 0094d042 FLD float ptr [ESI + 0x24] */
    {   /* 0094d045 FCOMP float ptr [EBP + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[5] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d048 FNSTSW AX */
    {   /* 0094d04a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d04du; recomp_jump(c, 0x94d056u); return; }  /* 0094d04d JE 0x94d056 */
    c->eip = 0x94d04du; recomp_jump(c, 0x94d04fu); return;
}
__attribute__((noinline)) void fn_0094d04f(X86 *RECOMP_CTX c) {
    {   /* 0094d04f ADD EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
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
    {   /* 0094d052 CMP EBP,EBX */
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
    if (c->eflags_cf) { c->eip = 0x94d054u; recomp_jump(c, 0x94d035u); return; }  /* 0094d054 JB 0x94d035 */
    c->eip = 0x94d054u; recomp_jump(c, 0x94d056u); return;
}
__attribute__((noinline)) void fn_0094d056(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d056 MOV ECX,ESI */
    c->r[7] = c->r[5];  /* 0094d058 MOV EDI,EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094d05a MOV dword ptr [ESP + 0x10],ECX */
    c->r[7] = c->r[7];  /* 0094d05e MOV EDI,EDI */
    c->eip = 0x94d05eu; recomp_jump(c, 0x94d060u); return;
}
__attribute__((noinline)) void fn_0094d060(X86 *RECOMP_CTX c) {
    {   /* 0094d060 CMP EDI,EBX */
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
    if (!c->eflags_cf) { c->eip = 0x94d062u; recomp_jump(c, 0x94d098u); return; }  /* 0094d062 JAE 0x94d098 */
    c->eip = 0x94d062u; recomp_jump(c, 0x94d064u); return;
}
__attribute__((noinline)) void fn_0094d064(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x24u)));  /* 0094d064 FLD float ptr [ESI + 0x24] */
    {   /* 0094d067 FCOMP float ptr [EDI + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[7] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d06a FNSTSW AX */
    {   /* 0094d06c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d06fu; recomp_jump(c, 0x94d091u); return; }  /* 0094d06f JE 0x94d091 */
    c->eip = 0x94d06fu; recomp_jump(c, 0x94d071u); return;
}
__attribute__((noinline)) void fn_0094d071(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x24u)));  /* 0094d071 FLD float ptr [EDI + 0x24] */
    {   /* 0094d074 FCOMP float ptr [ESI + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d077 FNSTSW AX */
    {   /* 0094d079 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d07cu; recomp_jump(c, 0x94d098u); return; }  /* 0094d07c JE 0x94d098 */
    c->eip = 0x94d07cu; recomp_jump(c, 0x94d07eu); return;
}
__attribute__((noinline)) void fn_0094d07e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 0094d07e MOV EAX,EBP */
    {   /* 0094d080 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d081 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d082 ADD EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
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
    {   /* 0094d085 CALL 0x94aa30 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d08au);
        recomp_call(c, 0x94aa30u);
    }
    c->eip = 0x94d085u; recomp_jump(c, 0x94d08au); return;
}
__attribute__((noinline)) void fn_0094d08a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0094d08a MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0094d08e ADD ESP,0x8 */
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
    c->eip = 0x94d08eu; recomp_jump(c, 0x94d091u); return;
}
__attribute__((noinline)) void fn_0094d091(X86 *RECOMP_CTX c) {
    {   /* 0094d091 ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    {   /* 0094d094 CMP EDI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x94d096u; recomp_jump(c, 0x94d064u); return; }  /* 0094d096 JB 0x94d064 */
    c->eip = 0x94d096u; recomp_jump(c, 0x94d098u); return;
}
__attribute__((noinline)) void fn_0094d098(X86 *RECOMP_CTX c) {
    {   /* 0094d098 CMP ECX,dword ptr [ESP + 0x1c] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[4] + 0x1cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x94d09cu; recomp_jump(c, 0x94d0e9u); return; }  /* 0094d09c JBE 0x94d0e9 */
    c->eip = 0x94d09cu; recomp_jump(c, 0x94d09eu); return;
}
__attribute__((noinline)) void fn_0094d09e(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[1] + 0xfffffff4u);  /* 0094d09e LEA EBX,dword ptr [ECX + -0xc] */
    c->eip = 0x94d09eu; recomp_jump(c, 0x94d0a1u); return;
}
__attribute__((noinline)) void fn_0094d0a1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[3]));  /* 0094d0a1 FLD float ptr [EBX] */
    {   /* 0094d0a3 FCOMP float ptr [ESI + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d0a6 FNSTSW AX */
    {   /* 0094d0a8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d0abu; recomp_jump(c, 0x94d0cdu); return; }  /* 0094d0ab JE 0x94d0cd */
    c->eip = 0x94d0abu; recomp_jump(c, 0x94d0adu); return;
}
__attribute__((noinline)) void fn_0094d0ad(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x24u)));  /* 0094d0ad FLD float ptr [ESI + 0x24] */
    {   /* 0094d0b0 FCOMP float ptr [EBX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[3]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d0b2 FNSTSW AX */
    {   /* 0094d0b4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d0b7u; recomp_jump(c, 0x94d0dfu); return; }  /* 0094d0b7 JE 0x94d0df */
    c->eip = 0x94d0b7u; recomp_jump(c, 0x94d0b9u); return;
}
__attribute__((noinline)) void fn_0094d0b9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0xffffffdcu);  /* 0094d0b9 LEA EDX,dword ptr [EBX + -0x24] */
    {   /* 0094d0bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d0bd SUB ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094d0c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d0c1 CALL 0x94aa30 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d0c6u);
        recomp_call(c, 0x94aa30u);
    }
    c->eip = 0x94d0c1u; recomp_jump(c, 0x94d0c6u); return;
}
__attribute__((noinline)) void fn_0094d0c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0094d0c6 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0094d0ca ADD ESP,0x8 */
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
    c->eip = 0x94d0cau; recomp_jump(c, 0x94d0cdu); return;
}
__attribute__((noinline)) void fn_0094d0cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0094d0cd MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0094d0d1 SUB ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0094d0d4 SUB EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094d0d7 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094d0d9 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_cf) { c->eip = 0x94d0ddu; recomp_jump(c, 0x94d0a1u); return; }  /* 0094d0dd JB 0x94d0a1 */
    c->eip = 0x94d0ddu; recomp_jump(c, 0x94d0dfu); return;
}
__attribute__((noinline)) void fn_0094d0df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0094d0df MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 0094d0e3 MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 0094d0e7 CMP ECX,EAX */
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
    c->eip = 0x94d0e7u; recomp_jump(c, 0x94d0e9u); return;
}
__attribute__((noinline)) void fn_0094d0e9(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x94d0e9u; recomp_jump(c, 0x94d11du); return; }  /* 0094d0e9 JNE 0x94d11d */
    c->eip = 0x94d0e9u; recomp_jump(c, 0x94d0ebu); return;
}
__attribute__((noinline)) void fn_0094d0eb(X86 *RECOMP_CTX c) {
    {   /* 0094d0eb CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x94d0edu; recomp_jump(c, 0x94d167u); return; }  /* 0094d0ed JE 0x94d167 */
    c->eip = 0x94d0edu; recomp_jump(c, 0x94d0efu); return;
}
__attribute__((noinline)) void fn_0094d0ef(X86 *RECOMP_CTX c) {
    {   /* 0094d0ef CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x94d0f1u; recomp_jump(c, 0x94d0fdu); return; }  /* 0094d0f1 JE 0x94d0fd */
    c->eip = 0x94d0f1u; recomp_jump(c, 0x94d0f3u); return;
}
__attribute__((noinline)) void fn_0094d0f3(X86 *RECOMP_CTX c) {
    {   /* 0094d0f3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d0f4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d0f5 CALL 0x94aa30 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d0fau);
        recomp_call(c, 0x94aa30u);
    }
    c->eip = 0x94d0f5u; recomp_jump(c, 0x94d0fau); return;
}
__attribute__((noinline)) void fn_0094d0fa(X86 *RECOMP_CTX c) {
    {   /* 0094d0fa ADD ESP,0x8 */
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
    c->eip = 0x94d0fau; recomp_jump(c, 0x94d0fdu); return;
}
__attribute__((noinline)) void fn_0094d0fd(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0094d0fd MOV EAX,EDI */
    c->r[1] = c->r[6];  /* 0094d0ff MOV ECX,ESI */
    {   /* 0094d101 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d102 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d103 ADD EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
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
    {   /* 0094d106 ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    {   /* 0094d109 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0094d10c CALL 0x94aa30 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d111u);
        recomp_call(c, 0x94aa30u);
    }
    c->eip = 0x94d10cu; recomp_jump(c, 0x94d111u); return;
}
__attribute__((noinline)) void fn_0094d111(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0094d111 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0094d115 ADD ESP,0x8 */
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
    c->eip = 0x94d118u; recomp_jump(c, 0x94d060u); return;  /* 0094d118 JMP 0x94d060 */
}
__attribute__((noinline)) void fn_0094d11d(X86 *RECOMP_CTX c) {
    {   /* 0094d11d SUB ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0094d120 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094d122 MOV dword ptr [ESP + 0x10],ECX */
    if (!c->eflags_zf) { c->eip = 0x94d126u; recomp_jump(c, 0x94d14fu); return; }  /* 0094d126 JNE 0x94d14f */
    c->eip = 0x94d126u; recomp_jump(c, 0x94d128u); return;
}
__attribute__((noinline)) void fn_0094d128(X86 *RECOMP_CTX c) {
    {   /* 0094d128 SUB ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094d12b CMP ECX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x94d12du; recomp_jump(c, 0x94d139u); return; }  /* 0094d12d JE 0x94d139 */
    c->eip = 0x94d12du; recomp_jump(c, 0x94d12fu); return;
}
__attribute__((noinline)) void fn_0094d12f(X86 *RECOMP_CTX c) {
    {   /* 0094d12f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d130 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d131 CALL 0x94aa30 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d136u);
        recomp_call(c, 0x94aa30u);
    }
    c->eip = 0x94d131u; recomp_jump(c, 0x94d136u); return;
}
__attribute__((noinline)) void fn_0094d136(X86 *RECOMP_CTX c) {
    {   /* 0094d136 ADD ESP,0x8 */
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
    c->eip = 0x94d136u; recomp_jump(c, 0x94d139u); return;
}
__attribute__((noinline)) void fn_0094d139(X86 *RECOMP_CTX c) {
    {   /* 0094d139 SUB EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094d13c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d13d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d13e CALL 0x94aa30 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d143u);
        recomp_call(c, 0x94aa30u);
    }
    c->eip = 0x94d13eu; recomp_jump(c, 0x94d143u); return;
}
__attribute__((noinline)) void fn_0094d143(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0094d143 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0094d147 ADD ESP,0x8 */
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
    c->eip = 0x94d14au; recomp_jump(c, 0x94d060u); return;  /* 0094d14a JMP 0x94d060 */
}
__attribute__((noinline)) void fn_0094d14f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0094d14f MOV EAX,EDI */
    {   /* 0094d151 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d152 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d153 ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    {   /* 0094d156 CALL 0x94aa30 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d15bu);
        recomp_call(c, 0x94aa30u);
    }
    c->eip = 0x94d156u; recomp_jump(c, 0x94d15bu); return;
}
__attribute__((noinline)) void fn_0094d15b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0094d15b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0094d15f ADD ESP,0x8 */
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
    c->eip = 0x94d162u; recomp_jump(c, 0x94d060u); return;  /* 0094d162 JMP 0x94d060 */
}
__attribute__((noinline)) void fn_0094d167(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0094d167 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0094d16b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0094d16c MOV dword ptr [EAX],ESI */
    {   /* 0094d16e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0094d16f MOV dword ptr [EAX + 0x4],EBP */
    {   /* 0094d172 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0094d173 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0094d174 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094d175 RET */
}
__attribute__((noinline)) void fn_0094d180(X86 *RECOMP_CTX c) {
    {   /* 0094d180 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0094d181 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0094d185 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0094d186 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0094d18a CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x94d18cu; recomp_jump(c, 0x94d1f6u); return; }  /* 0094d18c JE 0x94d1f6 */
    c->eip = 0x94d18cu; recomp_jump(c, 0x94d18eu); return;
}
__attribute__((noinline)) void fn_0094d18e(X86 *RECOMP_CTX c) {
    {   /* 0094d18e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0x30u);  /* 0094d18f LEA ESI,dword ptr [EDI + 0x30] */
    {   /* 0094d192 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x94d194u; recomp_jump(c, 0x94d1f5u); return; }  /* 0094d194 JE 0x94d1f5 */
    c->eip = 0x94d194u; recomp_jump(c, 0x94d196u); return;
}
__attribute__((noinline)) void fn_0094d196(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x24u)));  /* 0094d196 FLD float ptr [ESI + 0x24] */
    {   /* 0094d199 FCOMP float ptr [EDI + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[7] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d19c FNSTSW AX */
    {   /* 0094d19e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d1a1u; recomp_jump(c, 0x94d1b7u); return; }  /* 0094d1a1 JNE 0x94d1b7 */
    c->eip = 0x94d1a1u; recomp_jump(c, 0x94d1a3u); return;
}
__attribute__((noinline)) void fn_0094d1a3(X86 *RECOMP_CTX c) {
    {   /* 0094d1a3 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x30u);  /* 0094d1a5 LEA EAX,dword ptr [ESI + 0x30] */
    if (c->eflags_zf) { c->eip = 0x94d1a8u; recomp_jump(c, 0x94d1eeu); return; }  /* 0094d1a8 JE 0x94d1ee */
    c->eip = 0x94d1a8u; recomp_jump(c, 0x94d1aau); return;
}
__attribute__((noinline)) void fn_0094d1aa(X86 *RECOMP_CTX c) {
    {   /* 0094d1aa CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d1acu; recomp_jump(c, 0x94d1eeu); return; }  /* 0094d1ac JE 0x94d1ee */
    c->eip = 0x94d1acu; recomp_jump(c, 0x94d1aeu); return;
}
__attribute__((noinline)) void fn_0094d1ae(X86 *RECOMP_CTX c) {
    {   /* 0094d1ae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d1b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d1b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d1b3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d1b4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x94d1b5u; recomp_jump(c, 0x94d1e6u); return;  /* 0094d1b5 JMP 0x94d1e6 */
}
__attribute__((noinline)) void fn_0094d1b7(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[6];  /* 0094d1b7 MOV EDX,ESI */
    c->r[1] = c->r[6];  /* 0094d1b9 MOV ECX,ESI */
    c->eip = 0x94d1bbu; recomp_jump(c, 0x94d1c0u); return;  /* 0094d1bb JMP 0x94d1c0 */
}
__attribute__((noinline)) void fn_0094d1c0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x24u)));  /* 0094d1c0 FLD float ptr [ESI + 0x24] */
    {   /* 0094d1c3 SUB ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0094d1c6 FCOMP float ptr [ECX + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094d1c9 FNSTSW AX */
    {   /* 0094d1cb TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d1ceu; recomp_jump(c, 0x94d1d4u); return; }  /* 0094d1ce JNE 0x94d1d4 */
    c->eip = 0x94d1ceu; recomp_jump(c, 0x94d1d0u); return;
}
__attribute__((noinline)) void fn_0094d1d0(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[1];  /* 0094d1d0 MOV EDX,ECX */
    c->eip = 0x94d1d2u; recomp_jump(c, 0x94d1c0u); return;  /* 0094d1d2 JMP 0x94d1c0 */
}
__attribute__((noinline)) void fn_0094d1d4(X86 *RECOMP_CTX c) {
    {   /* 0094d1d4 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d1d6u; recomp_jump(c, 0x94d1eeu); return; }  /* 0094d1d6 JE 0x94d1ee */
    c->eip = 0x94d1d6u; recomp_jump(c, 0x94d1d8u); return;
}
__attribute__((noinline)) void fn_0094d1d8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x30u);  /* 0094d1d8 LEA EAX,dword ptr [ESI + 0x30] */
    {   /* 0094d1db CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d1ddu; recomp_jump(c, 0x94d1eeu); return; }  /* 0094d1dd JE 0x94d1ee */
    c->eip = 0x94d1ddu; recomp_jump(c, 0x94d1dfu); return;
}
__attribute__((noinline)) void fn_0094d1df(X86 *RECOMP_CTX c) {
    {   /* 0094d1df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d1e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d1e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d1e4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d1e5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x94d1e5u; recomp_jump(c, 0x94d1e6u); return;
}
__attribute__((noinline)) void fn_0094d1e6(X86 *RECOMP_CTX c) {
    {   /* 0094d1e6 CALL 0x94ac60 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d1ebu);
        recomp_call(c, 0x94ac60u);
    }
    c->eip = 0x94d1e6u; recomp_jump(c, 0x94d1ebu); return;
}
__attribute__((noinline)) void fn_0094d1eb(X86 *RECOMP_CTX c) {
    {   /* 0094d1eb ADD ESP,0x14 */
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
    c->eip = 0x94d1ebu; recomp_jump(c, 0x94d1eeu); return;
}
__attribute__((noinline)) void fn_0094d1ee(X86 *RECOMP_CTX c) {
    {   /* 0094d1ee ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0094d1f1 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x94d1f3u; recomp_jump(c, 0x94d196u); return; }  /* 0094d1f3 JNE 0x94d196 */
    c->eip = 0x94d1f3u; recomp_jump(c, 0x94d1f5u); return;
}
__attribute__((noinline)) void fn_0094d1f5(X86 *RECOMP_CTX c) {
    {   /* 0094d1f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x94d1f5u; recomp_jump(c, 0x94d1f6u); return;
}
__attribute__((noinline)) void fn_0094d1f6(X86 *RECOMP_CTX c) {
    {   /* 0094d1f6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094d1f7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094d1f8 RET */
}
__attribute__((noinline)) void fn_0094d200(X86 *RECOMP_CTX c) {
    {   /* 0094d200 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094d201 MOV ESI,ECX */
    {   /* 0094d203 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0094d204 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0094d207 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d209u; recomp_jump(c, 0x94d20fu); return; }  /* 0094d209 JNE 0x94d20f */
    c->eip = 0x94d209u; recomp_jump(c, 0x94d20bu); return;
}
__attribute__((noinline)) void fn_0094d20b(X86 *RECOMP_CTX c) {
    {   /* 0094d20b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94d20du; recomp_jump(c, 0x94d225u); return;  /* 0094d20d JMP 0x94d225 */
}
__attribute__((noinline)) void fn_0094d20f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094d20f MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094d212 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = 0x2e8ba2e9u;  /* 0094d214 MOV EAX,0x2e8ba2e9 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094d219 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d21b SAR EDX,0x3 */
    c->r[1] = c->r[2];  /* 0094d21e MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0094d220 SHR ECX,0x1f */
    {   /* 0094d223 ADD ECX,EDX */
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
    c->eip = 0x94d223u; recomp_jump(c, 0x94d225u); return;
}
__attribute__((noinline)) void fn_0094d225(X86 *RECOMP_CTX c) {
    {   /* 0094d225 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d227u; recomp_jump(c, 0x94d267u); return; }  /* 0094d227 JE 0x94d267 */
    c->eip = 0x94d227u; recomp_jump(c, 0x94d229u); return;
}
__attribute__((noinline)) void fn_0094d229(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0094d229 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0094d22c SUB EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    c->r[0] = 0x2e8ba2e9u;  /* 0094d22e MOV EAX,0x2e8ba2e9 */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094d233 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d235 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094d238 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094d23a SHR EAX,0x1f */
    {   /* 0094d23d ADD EAX,EDX */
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
    {   /* 0094d23f CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94d241u; recomp_jump(c, 0x94d267u); return; }  /* 0094d241 JAE 0x94d267 */
    c->eip = 0x94d241u; recomp_jump(c, 0x94d243u); return;
}
__attribute__((noinline)) void fn_0094d243(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0094d243 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0094d247 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0094d24b MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0094d24e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d24f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d250 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d251 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d253 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d254 CALL 0x94a880 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d259u);
        recomp_call(c, 0x94a880u);
    }
    c->eip = 0x94d254u; recomp_jump(c, 0x94d259u); return;
}
__attribute__((noinline)) void fn_0094d259(X86 *RECOMP_CTX c) {
    {   /* 0094d259 ADD ESP,0x14 */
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
    {   /* 0094d25c ADD EDI,0x2c */
        uint32_t a_ = c->r[7], b_ = 0x2cu;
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094d25f MOV dword ptr [ESI + 0x8],EDI */
    {   /* 0094d262 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094d263 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094d264 RET 0x4 */
}
__attribute__((noinline)) void fn_0094d267(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0094d267 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094d26b MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094d26e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d26f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0094d270 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0094d274 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094d275 MOV ECX,ESI */
    {   /* 0094d277 CALL 0x94cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d27cu);
        recomp_call(c, 0x94cc60u);
    }
    c->eip = 0x94d277u; recomp_jump(c, 0x94d27cu); return;
}
__attribute__((noinline)) void fn_0094d27c(X86 *RECOMP_CTX c) {
    {   /* 0094d27c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094d27d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094d27e RET 0x4 */
}
__attribute__((noinline)) void fn_0094d290(X86 *RECOMP_CTX c) {
    {   /* 0094d290 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0094d291 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0094d295 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0094d296 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0094d29a CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x94d29cu; recomp_jump(c, 0x94d2aeu); return; }  /* 0094d29c JE 0x94d2ae */
    c->eip = 0x94d29cu; recomp_jump(c, 0x94d29eu); return;
}
__attribute__((noinline)) void fn_0094d29e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0094d29e MOV EDI,EDI */
    c->eip = 0x94d29eu; recomp_jump(c, 0x94d2a0u); return;
}
__attribute__((noinline)) void fn_0094d2a0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d2a0 MOV ECX,ESI */
    {   /* 0094d2a2 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d2a7u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x94d2a2u; recomp_jump(c, 0x94d2a7u); return;
}
__attribute__((noinline)) void fn_0094d2a7(X86 *RECOMP_CTX c) {
    {   /* 0094d2a7 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0094d2aa CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x94d2acu; recomp_jump(c, 0x94d2a0u); return; }  /* 0094d2ac JNE 0x94d2a0 */
    c->eip = 0x94d2acu; recomp_jump(c, 0x94d2aeu); return;
}
__attribute__((noinline)) void fn_0094d2ae(X86 *RECOMP_CTX c) {
    {   /* 0094d2ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094d2af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0094d2b0 RET 0x8 */
}
__attribute__((noinline)) void fn_0094d2c0(X86 *RECOMP_CTX c) {
    {   /* 0094d2c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0094d2c1 MOV EBX,ECX */
    {   /* 0094d2c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0094d2c4 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0094d2c7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d2c9u; recomp_jump(c, 0x94d2eeu); return; }  /* 0094d2c9 JE 0x94d2ee */
    c->eip = 0x94d2c9u; recomp_jump(c, 0x94d2cbu); return;
}
__attribute__((noinline)) void fn_0094d2cb(X86 *RECOMP_CTX c) {
    {   /* 0094d2cb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0094d2cc MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0094d2cf CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x94d2d1u; recomp_jump(c, 0x94d2e1u); return; }  /* 0094d2d1 JE 0x94d2e1 */
    c->eip = 0x94d2d1u; recomp_jump(c, 0x94d2d3u); return;
}
__attribute__((noinline)) void fn_0094d2d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d2d3 MOV ECX,ESI */
    {   /* 0094d2d5 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d2dau);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x94d2d5u; recomp_jump(c, 0x94d2dau); return;
}
__attribute__((noinline)) void fn_0094d2da(X86 *RECOMP_CTX c) {
    {   /* 0094d2da ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0094d2dd CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x94d2dfu; recomp_jump(c, 0x94d2d3u); return; }  /* 0094d2df JNE 0x94d2d3 */
    c->eip = 0x94d2dfu; recomp_jump(c, 0x94d2e1u); return;
}
__attribute__((noinline)) void fn_0094d2e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0094d2e1 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0094d2e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d2e5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d2eau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94d2e5u; recomp_jump(c, 0x94d2eau); return;
}
__attribute__((noinline)) void fn_0094d2ea(X86 *RECOMP_CTX c) {
    {   /* 0094d2ea ADD ESP,0x4 */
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
    {   /* 0094d2ed POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x94d2edu; recomp_jump(c, 0x94d2eeu); return;
}
__attribute__((noinline)) void fn_0094d2ee(X86 *RECOMP_CTX c) {
    {   /* 0094d2ee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(0x0u));  /* 0094d2ef MOV dword ptr [EBX + 0x4],0x0 */
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0094d2f6 MOV dword ptr [EBX + 0x8],0x0 */
    wr32((c->r[3] + 0xcu), (uint32_t)(0x0u));  /* 0094d2fd MOV dword ptr [EBX + 0xc],0x0 */
    {   /* 0094d304 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094d305 RET */
}
__attribute__((noinline)) void fn_0094d310(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0094d310 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0094d314 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0094d315 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0094d319 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0094d31a MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0094d31e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d31f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0094d320 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0094d324 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d325 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d326 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d327 CALL 0x94ca10 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d32cu);
        recomp_call(c, 0x94ca10u);
    }
    c->eip = 0x94d327u; recomp_jump(c, 0x94d32cu); return;
}
__attribute__((noinline)) void fn_0094d32c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + c->r[6] * 2u);  /* 0094d32c LEA EAX,dword ptr [ESI + ESI*0x2] */
    {   /* 0094d32f ADD ESP,0x14 */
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
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0094d332 SHL EAX,0x4 */
    {   /* 0094d335 ADD EAX,EDI */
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
    {   /* 0094d337 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094d338 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0094d339 RET 0xc */
}
__attribute__((noinline)) void fn_0094d340(X86 *RECOMP_CTX c) {
    {   /* 0094d340 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0094d341 MOV EBP,ESP */
    {   /* 0094d343 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d345 PUSH 0x997170 */
        uint32_t v_ = 0x997170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094d34a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094d350 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094d351 MOV dword ptr FS:[0x0],ESP */
    {   /* 0094d358 SUB ESP,0x8 */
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
    {   /* 0094d35b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0094d35c MOV EBX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0094d35f MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0094d362 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d363 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d364 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094d366 CMP EAX,EDI */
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
    c->r[6] = c->r[1];  /* 0094d368 MOV ESI,ECX */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0094d36a MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0094d36d MOV dword ptr [EBP + -0x14],ESI */
    if (!c->eflags_zf) { c->eip = 0x94d370u; recomp_jump(c, 0x94d376u); return; }  /* 0094d370 JNE 0x94d376 */
    c->eip = 0x94d370u; recomp_jump(c, 0x94d372u); return;
}
__attribute__((noinline)) void fn_0094d372(X86 *RECOMP_CTX c) {
    {   /* 0094d372 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94d374u; recomp_jump(c, 0x94d38cu); return;  /* 0094d374 JMP 0x94d38c */
}
__attribute__((noinline)) void fn_0094d376(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0094d376 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0094d379 SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094d37b MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094d380 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d382 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094d385 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094d387 SHR EAX,0x1f */
    {   /* 0094d38a ADD EAX,EDX */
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
    c->eip = 0x94d38au; recomp_jump(c, 0x94d38cu); return;
}
__attribute__((noinline)) void fn_0094d38c(X86 *RECOMP_CTX c) {
    {   /* 0094d38c CMP EAX,EDI */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0094d38e MOV dword ptr [ESI + 0x4],EDI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094d391 MOV dword ptr [ESI + 0x8],EDI */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 0094d394 MOV dword ptr [ESI + 0xc],EDI */
    if (c->eflags_zf) { c->eip = 0x94d397u; recomp_jump(c, 0x94d3deu); return; }  /* 0094d397 JE 0x94d3de */
    c->eip = 0x94d397u; recomp_jump(c, 0x94d399u); return;
}
__attribute__((noinline)) void fn_0094d399(X86 *RECOMP_CTX c) {
    {   /* 0094d399 CMP EAX,0x5555555 */
        uint32_t a_ = c->r[0], b_ = 0x5555555u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x94d39eu; recomp_jump(c, 0x94d3a7u); return; }  /* 0094d39e JBE 0x94d3a7 */
    c->eip = 0x94d39eu; recomp_jump(c, 0x94d3a0u); return;
}
__attribute__((noinline)) void fn_0094d3a0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d3a0 MOV ECX,ESI */
    {   /* 0094d3a2 CALL 0x9498b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d3a7u);
        recomp_call(c, 0x9498b0u);
    }
    c->eip = 0x94d3a2u; recomp_jump(c, 0x94d3a7u); return;
}
__attribute__((noinline)) void fn_0094d3a7(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[0] + c->r[0] * 2u);  /* 0094d3a7 LEA EDI,dword ptr [EAX + EAX*0x2] */
    c->r[7] = shl32_f(c, c->r[7], 0x4u);  /* 0094d3aa SHL EDI,0x4 */
    {   /* 0094d3ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d3ae CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d3b3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x94d3aeu; recomp_jump(c, 0x94d3b3u); return;
}
__attribute__((noinline)) void fn_0094d3b3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094d3b3 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094d3b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d3b7 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0094d3b9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0094d3ba MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0094d3bd MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 0094d3c0 MOV dword ptr [ESI + 0xc],EDI */
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0094d3c3 MOV ECX,dword ptr [EBX + 0x8] */
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0094d3c6 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0094d3c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d3ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d3cb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0094d3cc MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0094d3d3 CALL 0x94b090 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d3d8u);
        recomp_call(c, 0x94b090u);
    }
    c->eip = 0x94d3d3u; recomp_jump(c, 0x94d3d8u); return;
}
__attribute__((noinline)) void fn_0094d3d8(X86 *RECOMP_CTX c) {
    {   /* 0094d3d8 ADD ESP,0x18 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0094d3db MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x94d3dbu; recomp_jump(c, 0x94d3deu); return;
}
__attribute__((noinline)) void fn_0094d3de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0094d3de MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0094d3e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0094d3e2 MOV EAX,ESI */
    {   /* 0094d3e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094d3e5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0094d3ec POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0094d3ed MOV ESP,EBP */
    {   /* 0094d3ef POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094d3f0 RET 0x4 */
}
__attribute__((noinline)) void fn_0094d410(X86 *RECOMP_CTX c) {
    {   /* 0094d410 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0094d411 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0094d415 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0094d416 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[1] = c->r[6];  /* 0094d41a MOV ECX,ESI */
    {   /* 0094d41c SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094d41e MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094d423 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d425 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094d428 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094d42a SHR EAX,0x1f */
    {   /* 0094d42d ADD EAX,EDX */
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
    {   /* 0094d42f CMP EAX,0x1 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94d432u; recomp_jump(c, 0x94d464u); return; }  /* 0094d432 JLE 0x94d464 */
    c->eip = 0x94d432u; recomp_jump(c, 0x94d434u); return;
}
__attribute__((noinline)) void fn_0094d434(X86 *RECOMP_CTX c) {
    {   /* 0094d434 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0094d435 MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x94d435u; recomp_jump(c, 0x94d439u); return;
}
__attribute__((noinline)) void fn_0094d439(X86 *RECOMP_CTX c) {
    {   /* 0094d439 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d43b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d43c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d43d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d43e CALL 0x94cbf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d443u);
        recomp_call(c, 0x94cbf0u);
    }
    c->eip = 0x94d43eu; recomp_jump(c, 0x94d443u); return;
}
__attribute__((noinline)) void fn_0094d443(X86 *RECOMP_CTX c) {
    {   /* 0094d443 SUB ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0094d446 MOV ECX,ESI */
    {   /* 0094d448 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094d44a MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094d44f IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d451 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094d454 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094d456 SHR EAX,0x1f */
    {   /* 0094d459 ADD EAX,EDX */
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
    {   /* 0094d45b ADD ESP,0x10 */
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
    {   /* 0094d45e CMP EAX,0x1 */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x94d461u; recomp_jump(c, 0x94d439u); return; }  /* 0094d461 JG 0x94d439 */
    c->eip = 0x94d461u; recomp_jump(c, 0x94d463u); return;
}
__attribute__((noinline)) void fn_0094d463(X86 *RECOMP_CTX c) {
    {   /* 0094d463 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x94d463u; recomp_jump(c, 0x94d464u); return;
}
__attribute__((noinline)) void fn_0094d464(X86 *RECOMP_CTX c) {
    {   /* 0094d464 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094d465 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094d466 RET */
}
__attribute__((noinline)) void fn_0094d470(X86 *RECOMP_CTX c) {
    {   /* 0094d470 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d472 PUSH 0x9971ae */
        uint32_t v_ = 0x9971aeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094d477 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094d47d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094d47e MOV dword ptr FS:[0x0],ESP */
    {   /* 0094d485 SUB ESP,0xf8 */
        uint32_t a_ = c->r[4], b_ = 0xf8u;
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
    c->r[0] = rd32(0xad3404u);  /* 0094d48b MOV EAX,dword ptr [0xad3404] */
    {   /* 0094d490 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d491 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d492 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x114u));  /* 0094d493 MOV ESI,dword ptr [ESP + 0x114] */
    {   /* 0094d49a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0094d49b MOV EDI,ECX */
    c->r[1] = c->r[6];  /* 0094d49d MOV ECX,ESI */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[0]));  /* 0094d49f MOV dword ptr [ESP + 0x104],EAX */
    {   /* 0094d4a6 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d4abu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d4a6u; recomp_jump(c, 0x94d4abu); return;
}
__attribute__((noinline)) void fn_0094d4ab(X86 *RECOMP_CTX c) {
    {   /* 0094d4ab XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[1];  /* 0094d4ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x94d4adu; recomp_jump(c, 0x94d4b0u); return;
}
__attribute__((noinline)) void fn_0094d4b0(X86 *RECOMP_CTX c) {
    {   /* 0094d4b0 CMP EAX,0x36b7 */
        uint32_t a_ = c->r[0], b_ = 0x36b7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x94d4b5u; recomp_jump(c, 0x94d796u); return; }  /* 0094d4b5 JG 0x94d796 */
    c->eip = 0x94d4b5u; recomp_jump(c, 0x94d4bbu); return;
}
__attribute__((noinline)) void fn_0094d4bb(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x94d4bbu; recomp_jump(c, 0x94d78au); return; }  /* 0094d4bb JE 0x94d78a */
    c->eip = 0x94d4bbu; recomp_jump(c, 0x94d4c1u); return;
}
__attribute__((noinline)) void fn_0094d4c1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0xffffcd36u);  /* 0094d4c1 LEA ECX,dword ptr [EAX + -0x32ca] */
    {   /* 0094d4c7 CMP ECX,0xb */
        uint32_t a_ = c->r[1], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x94d4cau; recomp_jump(c, 0x94d81au); return; }  /* 0094d4ca JA 0x94d81a */
    c->eip = 0x94d4cau; recomp_jump(c, 0x94d4d0u); return;
}
__attribute__((noinline)) void fn_0094d4d0(X86 *RECOMP_CTX c) {
    {   /* 0094d4d0 JMP dword ptr [ECX*0x4 + 0x94d854] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x94d854u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0094d4d7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d4d7 MOV ECX,ESI */
    {   /* 0094d4d9 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d4deu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d4d9u; recomp_jump(c, 0x94d4deu); return;
}
__attribute__((noinline)) void fn_0094d4de(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[0]));  /* 0094d4de MOV dword ptr [EDI + 0x38],EAX */
    c->eip = 0x94d4e1u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d4e1 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d4e6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d4e6 MOV ECX,ESI */
    {   /* 0094d4e8 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d4edu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d4e8u; recomp_jump(c, 0x94d4edu); return;
}
__attribute__((noinline)) void fn_0094d4ed(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x28u), (uint32_t)(c->r[0]));  /* 0094d4ed MOV dword ptr [EDI + 0x28],EAX */
    c->eip = 0x94d4f0u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d4f0 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d4f5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d4f5 MOV ECX,ESI */
    {   /* 0094d4f7 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d4fcu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d4f7u; recomp_jump(c, 0x94d4fcu); return;
}
__attribute__((noinline)) void fn_0094d4fc(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x2cu), (uint32_t)(c->r[0]));  /* 0094d4fc MOV dword ptr [EDI + 0x2c],EAX */
    c->eip = 0x94d4ffu; recomp_jump(c, 0x94d7a7u); return;  /* 0094d4ff JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d504(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d504 MOV ECX,ESI */
    {   /* 0094d506 CALL 0x9400f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d50bu);
        recomp_call(c, 0x9400f0u);
    }
    c->eip = 0x94d506u; recomp_jump(c, 0x94d50bu); return;
}
__attribute__((noinline)) void fn_0094d50b(X86 *RECOMP_CTX c) {
    {   /* 0094d50b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094d50c MOV ECX,EDI */
    {   /* 0094d50e CALL 0x948fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d513u);
        recomp_call(c, 0x948fa0u);
    }
    c->eip = 0x94d50eu; recomp_jump(c, 0x94d513u); return;
}
__attribute__((noinline)) void fn_0094d513(X86 *RECOMP_CTX c) {
    c->eip = 0x94d513u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d513 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d518(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d518 MOV ECX,ESI */
    {   /* 0094d51a CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d51fu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d51au; recomp_jump(c, 0x94d51fu); return;
}
__attribute__((noinline)) void fn_0094d51f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x34u), (uint32_t)(c->r[0]));  /* 0094d51f MOV dword ptr [EDI + 0x34],EAX */
    c->eip = 0x94d522u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d522 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d527(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0094d527 MOV ECX,dword ptr [ESI] */
    c->r[0] = (c->r[1] + 0x1u);  /* 0094d529 LEA EAX,dword ptr [ECX + 0x1] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0094d52c MOV dword ptr [ESI],EAX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094d52e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094d531 ADD EAX,ECX */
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
    {   /* 0094d533 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0094d535 SETNE CL */
    wr8((c->r[7] + 0x3cu), (uint8_t)((uint8_t)c->r[1]));  /* 0094d538 MOV byte ptr [EDI + 0x3c],CL */
    c->eip = 0x94d53bu; recomp_jump(c, 0x94d7a7u); return;  /* 0094d53b JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d540(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d540 MOV ECX,ESI */
    {   /* 0094d542 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d547u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d542u; recomp_jump(c, 0x94d547u); return;
}
__attribute__((noinline)) void fn_0094d547(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x50u), (uint32_t)(c->r[0]));  /* 0094d547 MOV dword ptr [EDI + 0x50],EAX */
    c->eip = 0x94d54au; recomp_jump(c, 0x94d7a7u); return;  /* 0094d54a JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d54f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d54f MOV ECX,ESI */
    {   /* 0094d551 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d556u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94d551u; recomp_jump(c, 0x94d556u); return;
}
__attribute__((noinline)) void fn_0094d556(X86 *RECOMP_CTX c) {
    {   /* 0094d556 FSTP float ptr [EDI + 0x54] */
        wrf32((c->r[7] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94d559u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d559 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d55e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d55e MOV ECX,ESI */
    {   /* 0094d560 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d565u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94d560u; recomp_jump(c, 0x94d565u); return;
}
__attribute__((noinline)) void fn_0094d565(X86 *RECOMP_CTX c) {
    {   /* 0094d565 FSTP float ptr [EDI + 0x58] */
        wrf32((c->r[7] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94d568u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d568 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d56d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d56d MOV ECX,ESI */
    {   /* 0094d56f CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d574u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94d56fu; recomp_jump(c, 0x94d574u); return;
}
__attribute__((noinline)) void fn_0094d574(X86 *RECOMP_CTX c) {
    {   /* 0094d574 FSTP float ptr [EDI + 0x5c] */
        wrf32((c->r[7] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94d577u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d577 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d57c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d57c MOV ECX,ESI */
    {   /* 0094d57e CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d583u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94d57eu; recomp_jump(c, 0x94d583u); return;
}
__attribute__((noinline)) void fn_0094d583(X86 *RECOMP_CTX c) {
    {   /* 0094d583 FSTP float ptr [EDI + 0x60] */
        wrf32((c->r[7] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94d586u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d586 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d58b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x40u);  /* 0094d58b LEA ECX,dword ptr [EDI + 0x40] */
    {   /* 0094d58e CALL 0x94a660 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d593u);
        recomp_call(c, 0x94a660u);
    }
    c->eip = 0x94d58eu; recomp_jump(c, 0x94d593u); return;
}
__attribute__((noinline)) void fn_0094d593(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d593 MOV ECX,ESI */
    {   /* 0094d595 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d59au);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d595u; recomp_jump(c, 0x94d59au); return;
}
__attribute__((noinline)) void fn_0094d59a(X86 *RECOMP_CTX c) {
    {   /* 0094d59a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094d59c CMP EAX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0094d59e MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94d5a2u; recomp_jump(c, 0x94d7a7u); return; }  /* 0094d5a2 JLE 0x94d7a7 */
    c->eip = 0x94d5a2u; recomp_jump(c, 0x94d5a8u); return;
}
__attribute__((noinline)) void fn_0094d5a8(X86 *RECOMP_CTX c) {
    c->eip = 0x94d5a8u; recomp_jump(c, 0x94d5b0u); return;  /* 0094d5a8 JMP 0x94d5b0 */
}
__attribute__((noinline)) void fn_0094d5b0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xf0u), (uint32_t)(0xfu));  /* 0094d5b0 MOV dword ptr [ESP + 0xf0],0xf */
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[3]));  /* 0094d5bb MOV dword ptr [ESP + 0xec],EBX */
    wr8((c->r[4] + 0xdcu), (uint8_t)((uint8_t)c->r[3]));  /* 0094d5c2 MOV byte ptr [ESP + 0xdc],BL */
    wr32((c->r[4] + 0xf4u), (uint32_t)(0x3f000000u));  /* 0094d5c9 MOV dword ptr [ESP + 0xf4],0x3f000000 */
    wr32((c->r[4] + 0xf8u), (uint32_t)(0x3f800000u));  /* 0094d5d4 MOV dword ptr [ESP + 0xf8],0x3f800000 */
    wr32((c->r[4] + 0xfcu), (uint32_t)(0x0u));  /* 0094d5df MOV dword ptr [ESP + 0xfc],0x0 */
    wr32((c->r[4] + 0x100u), (uint32_t)(0x0u));  /* 0094d5ea MOV dword ptr [ESP + 0x100],0x0 */
    c->r[1] = c->r[6];  /* 0094d5f5 MOV ECX,ESI */
    wr32((c->r[4] + 0x110u), (uint32_t)(c->r[3]));  /* 0094d5f7 MOV dword ptr [ESP + 0x110],EBX */
    {   /* 0094d5fe CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d603u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d5feu; recomp_jump(c, 0x94d603u); return;
}
__attribute__((noinline)) void fn_0094d603(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d603 MOV ECX,ESI */
    {   /* 0094d605 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d60au);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d605u; recomp_jump(c, 0x94d60au); return;
}
__attribute__((noinline)) void fn_0094d60a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0094d60a LEA EBX,dword ptr [EBX] */
    c->eip = 0x94d60au; recomp_jump(c, 0x94d610u); return;
}
__attribute__((noinline)) void fn_0094d610(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0xffffc94eu);  /* 0094d610 LEA ECX,dword ptr [EAX + -0x36b2] */
    {   /* 0094d616 CMP ECX,0x4 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x94d619u; recomp_jump(c, 0x94d7e0u); return; }  /* 0094d619 JA 0x94d7e0 */
    c->eip = 0x94d619u; recomp_jump(c, 0x94d61fu); return;
}
__attribute__((noinline)) void fn_0094d61f(X86 *RECOMP_CTX c) {
    {   /* 0094d61f JMP dword ptr [ECX*0x4 + 0x94d884] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x94d884u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0094d626(X86 *RECOMP_CTX c) {
    {   /* 0094d626 SUB ESP,0x1c */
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
    c->r[2] = c->r[4];  /* 0094d629 MOV EDX,ESP */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[4]));  /* 0094d62b MOV dword ptr [ESP + 0x4c],ESP */
    {   /* 0094d62f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094d630 MOV ECX,ESI */
    {   /* 0094d632 CALL 0x93f130 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d637u);
        recomp_call(c, 0x93f130u);
    }
    c->eip = 0x94d632u; recomp_jump(c, 0x94d637u); return;
}
__attribute__((noinline)) void fn_0094d637(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 0094d637 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0094d63b CALL 0x939650 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d640u);
        recomp_call(c, 0x939650u);
    }
    c->eip = 0x94d63bu; recomp_jump(c, 0x94d640u); return;
}
__attribute__((noinline)) void fn_0094d640(X86 *RECOMP_CTX c) {
    {   /* 0094d640 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d642 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0094d643 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0094d647 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xe4u);  /* 0094d648 LEA ECX,dword ptr [ESP + 0xe4] */
    wr8((c->r[4] + 0x11cu), (uint8_t)(0x1u));  /* 0094d64f MOV byte ptr [ESP + 0x11c],0x1 */
    {   /* 0094d657 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d65cu);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x94d657u; recomp_jump(c, 0x94d65cu); return;
}
__attribute__((noinline)) void fn_0094d65c(X86 *RECOMP_CTX c) {
    {   /* 0094d65c CMP dword ptr [ESP + 0x2c],0x10 */
        uint32_t ad_ = (c->r[4] + 0x2cu);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x110u), (uint8_t)((uint8_t)c->r[3]));  /* 0094d661 MOV byte ptr [ESP + 0x110],BL */
    if (c->eflags_cf) { c->eip = 0x94d668u; recomp_jump(c, 0x94d677u); return; }  /* 0094d668 JB 0x94d677 */
    c->eip = 0x94d668u; recomp_jump(c, 0x94d66au); return;
}
__attribute__((noinline)) void fn_0094d66a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0094d66a MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0094d66e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d66f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d674u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94d66fu; recomp_jump(c, 0x94d674u); return;
}
__attribute__((noinline)) void fn_0094d674(X86 *RECOMP_CTX c) {
    {   /* 0094d674 ADD ESP,0x4 */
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
    c->eip = 0x94d674u; recomp_jump(c, 0x94d677u); return;
}
__attribute__((noinline)) void fn_0094d677(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x34u);  /* 0094d677 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 0094d67b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xdcu);  /* 0094d67c LEA ECX,dword ptr [ESP + 0xdc] */
    wr32((c->r[4] + 0x30u), (uint32_t)(0xfu));  /* 0094d683 MOV dword ptr [ESP + 0x30],0xf */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0094d68b MOV dword ptr [ESP + 0x2c],EBX */
    wr8((c->r[4] + 0x1cu), (uint8_t)((uint8_t)c->r[3]));  /* 0094d68f MOV byte ptr [ESP + 0x1c],BL */
    {   /* 0094d693 CALL 0x9399e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d698u);
        recomp_call(c, 0x9399e0u);
    }
    c->eip = 0x94d693u; recomp_jump(c, 0x94d698u); return;
}
__attribute__((noinline)) void fn_0094d698(X86 *RECOMP_CTX c) {
    {   /* 0094d698 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d69a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d69b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xe4u);  /* 0094d69c LEA ECX,dword ptr [ESP + 0xe4] */
    wr8((c->r[4] + 0x11cu), (uint8_t)(0x2u));  /* 0094d6a3 MOV byte ptr [ESP + 0x11c],0x2 */
    {   /* 0094d6ab CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d6b0u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x94d6abu; recomp_jump(c, 0x94d6b0u); return;
}
__attribute__((noinline)) void fn_0094d6b0(X86 *RECOMP_CTX c) {
    {   /* 0094d6b0 CMP dword ptr [ESP + 0x4c],0x10 */
        uint32_t ad_ = (c->r[4] + 0x4cu);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x110u), (uint8_t)((uint8_t)c->r[3]));  /* 0094d6b5 MOV byte ptr [ESP + 0x110],BL */
    if (c->eflags_cf) { c->eip = 0x94d6bcu; recomp_jump(c, 0x94d6cbu); return; }  /* 0094d6bc JB 0x94d6cb */
    c->eip = 0x94d6bcu; recomp_jump(c, 0x94d6beu); return;
}
__attribute__((noinline)) void fn_0094d6be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0094d6be MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0094d6c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d6c3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d6c8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94d6c3u; recomp_jump(c, 0x94d6c8u); return;
}
__attribute__((noinline)) void fn_0094d6c8(X86 *RECOMP_CTX c) {
    {   /* 0094d6c8 ADD ESP,0x4 */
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
    c->eip = 0x94d6c8u; recomp_jump(c, 0x94d6cbu); return;
}
__attribute__((noinline)) void fn_0094d6cb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xfu));  /* 0094d6cb MOV dword ptr [ESP + 0x4c],0xf */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0094d6d3 MOV dword ptr [ESP + 0x48],EBX */
    wr8((c->r[4] + 0x38u), (uint8_t)((uint8_t)c->r[3]));  /* 0094d6d7 MOV byte ptr [ESP + 0x38],BL */
    c->eip = 0x94d6dbu; recomp_jump(c, 0x94d71bu); return;  /* 0094d6db JMP 0x94d71b */
}
__attribute__((noinline)) void fn_0094d6dd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d6dd MOV ECX,ESI */
    {   /* 0094d6df CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d6e4u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94d6dfu; recomp_jump(c, 0x94d6e4u); return;
}
__attribute__((noinline)) void fn_0094d6e4(X86 *RECOMP_CTX c) {
    {   /* 0094d6e4 FSTP float ptr [ESP + 0xf4] */
        wrf32((c->r[4] + 0xf4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94d6ebu; recomp_jump(c, 0x94d71bu); return;  /* 0094d6eb JMP 0x94d71b */
}
__attribute__((noinline)) void fn_0094d6ed(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d6ed MOV ECX,ESI */
    {   /* 0094d6ef CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d6f4u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94d6efu; recomp_jump(c, 0x94d6f4u); return;
}
__attribute__((noinline)) void fn_0094d6f4(X86 *RECOMP_CTX c) {
    {   /* 0094d6f4 FSTP float ptr [ESP + 0xf8] */
        wrf32((c->r[4] + 0xf8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94d6fbu; recomp_jump(c, 0x94d71bu); return;  /* 0094d6fb JMP 0x94d71b */
}
__attribute__((noinline)) void fn_0094d6fd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d6fd MOV ECX,ESI */
    {   /* 0094d6ff CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d704u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94d6ffu; recomp_jump(c, 0x94d704u); return;
}
__attribute__((noinline)) void fn_0094d704(X86 *RECOMP_CTX c) {
    {   /* 0094d704 FSTP float ptr [ESP + 0xfc] */
        wrf32((c->r[4] + 0xfcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94d70bu; recomp_jump(c, 0x94d71bu); return;  /* 0094d70b JMP 0x94d71b */
}
__attribute__((noinline)) void fn_0094d70d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d70d MOV ECX,ESI */
    {   /* 0094d70f CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d714u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94d70fu; recomp_jump(c, 0x94d714u); return;
}
__attribute__((noinline)) void fn_0094d714(X86 *RECOMP_CTX c) {
    {   /* 0094d714 FSTP float ptr [ESP + 0x100] */
        wrf32((c->r[4] + 0x100u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94d714u; recomp_jump(c, 0x94d71bu); return;
}
__attribute__((noinline)) void fn_0094d71b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d71b MOV ECX,ESI */
    {   /* 0094d71d CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d722u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d71du; recomp_jump(c, 0x94d722u); return;
}
__attribute__((noinline)) void fn_0094d722(X86 *RECOMP_CTX c) {
    {   /* 0094d722 CMP EAX,0x36b1 */
        uint32_t a_ = c->r[0], b_ = 0x36b1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d727u; recomp_jump(c, 0x94d610u); return; }  /* 0094d727 JNE 0x94d610 */
    c->eip = 0x94d727u; recomp_jump(c, 0x94d72du); return;
}
__attribute__((noinline)) void fn_0094d72d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xd8u);  /* 0094d72d LEA ECX,dword ptr [ESP + 0xd8] */
    {   /* 0094d734 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 0094d735 LEA ECX,dword ptr [EDI + 0x40] */
    {   /* 0094d738 CALL 0x94d200 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d73du);
        recomp_call(c, 0x94d200u);
    }
    c->eip = 0x94d738u; recomp_jump(c, 0x94d73du); return;
}
__attribute__((noinline)) void fn_0094d73d(X86 *RECOMP_CTX c) {
    {   /* 0094d73d CMP dword ptr [ESP + 0xf0],0x10 */
        uint32_t ad_ = (c->r[4] + 0xf0u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x110u), (uint32_t)(0xffffffffu));  /* 0094d745 MOV dword ptr [ESP + 0x110],0xffffffff */
    if (c->eflags_cf) { c->eip = 0x94d750u; recomp_jump(c, 0x94d762u); return; }  /* 0094d750 JB 0x94d762 */
    c->eip = 0x94d750u; recomp_jump(c, 0x94d752u); return;
}
__attribute__((noinline)) void fn_0094d752(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xdcu));  /* 0094d752 MOV EDX,dword ptr [ESP + 0xdc] */
    {   /* 0094d759 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d75a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d75fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94d75au; recomp_jump(c, 0x94d75fu); return;
}
__attribute__((noinline)) void fn_0094d75f(X86 *RECOMP_CTX c) {
    {   /* 0094d75f ADD ESP,0x4 */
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
    c->eip = 0x94d75fu; recomp_jump(c, 0x94d762u); return;
}
__attribute__((noinline)) void fn_0094d762(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0094d762 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0094d766 INC EBP */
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
    {   /* 0094d767 CMP EBP,EAX */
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
    wr32((c->r[4] + 0xf0u), (uint32_t)(0xfu));  /* 0094d769 MOV dword ptr [ESP + 0xf0],0xf */
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[3]));  /* 0094d774 MOV dword ptr [ESP + 0xec],EBX */
    wr8((c->r[4] + 0xdcu), (uint8_t)((uint8_t)c->r[3]));  /* 0094d77b MOV byte ptr [ESP + 0xdc],BL */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x94d782u; recomp_jump(c, 0x94d5b0u); return; }  /* 0094d782 JL 0x94d5b0 */
    c->eip = 0x94d782u; recomp_jump(c, 0x94d788u); return;
}
__attribute__((noinline)) void fn_0094d788(X86 *RECOMP_CTX c) {
    c->eip = 0x94d788u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d788 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d78a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d78a MOV ECX,ESI */
    {   /* 0094d78c CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d791u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d78cu; recomp_jump(c, 0x94d791u); return;
}
__attribute__((noinline)) void fn_0094d791(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x64u), (uint32_t)(c->r[0]));  /* 0094d791 MOV dword ptr [EDI + 0x64],EAX */
    c->eip = 0x94d794u; recomp_jump(c, 0x94d7a7u); return;  /* 0094d794 JMP 0x94d7a7 */
}
__attribute__((noinline)) void fn_0094d796(X86 *RECOMP_CTX c) {
    {   /* 0094d796 CMP EAX,0x36b8 */
        uint32_t a_ = c->r[0], b_ = 0x36b8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d79bu; recomp_jump(c, 0x94d81au); return; }  /* 0094d79b JNE 0x94d81a */
    c->eip = 0x94d79bu; recomp_jump(c, 0x94d79du); return;
}
__attribute__((noinline)) void fn_0094d79d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d79d MOV ECX,ESI */
    {   /* 0094d79f CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d7a4u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d79fu; recomp_jump(c, 0x94d7a4u); return;
}
__attribute__((noinline)) void fn_0094d7a4(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x68u), (uint32_t)(c->r[0]));  /* 0094d7a4 MOV dword ptr [EDI + 0x68],EAX */
    c->eip = 0x94d7a4u; recomp_jump(c, 0x94d7a7u); return;
}
__attribute__((noinline)) void fn_0094d7a7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d7a7 MOV ECX,ESI */
    {   /* 0094d7a9 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d7aeu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94d7a9u; recomp_jump(c, 0x94d7aeu); return;
}
__attribute__((noinline)) void fn_0094d7ae(X86 *RECOMP_CTX c) {
    {   /* 0094d7ae CMP EAX,0x32c9 */
        uint32_t a_ = c->r[0], b_ = 0x32c9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d7b3u; recomp_jump(c, 0x94d4b0u); return; }  /* 0094d7b3 JNE 0x94d4b0 */
    c->eip = 0x94d7b3u; recomp_jump(c, 0x94d7b9u); return;
}
__attribute__((noinline)) void fn_0094d7b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x108u));  /* 0094d7b9 MOV ECX,dword ptr [ESP + 0x108] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094d7c0 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x104u));  /* 0094d7c7 MOV ECX,dword ptr [ESP + 0x104] */
    {   /* 0094d7ce CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x94d7d3u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x94d7ceu; recomp_jump(c, 0x94d7d3u); return;
}
__attribute__((noinline)) void fn_0094d7d3(X86 *RECOMP_CTX c) {
    {   /* 0094d7d3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094d7d4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094d7d5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0094d7d6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0094d7d7 ADD ESP,0x104 */
        uint32_t a_ = c->r[4], b_ = 0x104u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094d7dd RET 0x4 */
}
__attribute__((noinline)) void fn_0094d7e0(X86 *RECOMP_CTX c) {
    {   /* 0094d7e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d7e1 PUSH 0xa602f4 */
        uint32_t v_ = 0xa602f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[4] + 0xa8u);  /* 0094d7e6 LEA ESI,dword ptr [ESP + 0xa8] */
    {   /* 0094d7ed CALL 0x9525f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d7f2u);
        recomp_call(c, 0x9525f0u);
    }
    c->eip = 0x94d7edu; recomp_jump(c, 0x94d7f2u); return;
}
__attribute__((noinline)) void fn_0094d7f2(X86 *RECOMP_CTX c) {
    {   /* 0094d7f2 ADD ESP,0x8 */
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
    {   /* 0094d7f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d7f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x80u);  /* 0094d7f7 LEA ECX,dword ptr [ESP + 0x80] */
    wr8((c->r[4] + 0x118u), (uint8_t)(0x3u));  /* 0094d7fe MOV byte ptr [ESP + 0x118],0x3 */
    {   /* 0094d806 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d80bu);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x94d806u; recomp_jump(c, 0x94d80bu); return;
}
__attribute__((noinline)) void fn_0094d80b(X86 *RECOMP_CTX c) {
    {   /* 0094d80b PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x7cu);  /* 0094d810 LEA EAX,dword ptr [ESP + 0x7c] */
    {   /* 0094d814 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d815 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x94d81au);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x94d815u; recomp_jump(c, 0x94d81au); return;
}
__attribute__((noinline)) void fn_0094d81a(X86 *RECOMP_CTX c) {
    {   /* 0094d81a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d81b PUSH 0xa602d4 */
        uint32_t v_ = 0xa602d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[4] + 0xc4u);  /* 0094d820 LEA ESI,dword ptr [ESP + 0xc4] */
    {   /* 0094d827 CALL 0x9525f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d82cu);
        recomp_call(c, 0x9525f0u);
    }
    c->eip = 0x94d827u; recomp_jump(c, 0x94d82cu); return;
}
__attribute__((noinline)) void fn_0094d82c(X86 *RECOMP_CTX c) {
    {   /* 0094d82c ADD ESP,0x8 */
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
    {   /* 0094d82f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d830 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 0094d831 LEA ECX,dword ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x118u), (uint32_t)(0x4u));  /* 0094d835 MOV dword ptr [ESP + 0x118],0x4 */
    {   /* 0094d840 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d845u);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x94d840u; recomp_jump(c, 0x94d845u); return;
}
__attribute__((noinline)) void fn_0094d845(X86 *RECOMP_CTX c) {
    {   /* 0094d845 PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0094d84a LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0094d84e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d84f CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x94d854u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x94d84fu; recomp_jump(c, 0x94d854u); return;
}
__attribute__((noinline)) void fn_0094d8b0(X86 *RECOMP_CTX c) {
    {   /* 0094d8b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0094d8b1 MOV EBP,ESP */
    {   /* 0094d8b3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d8b5 PUSH 0x9971c8 */
        uint32_t v_ = 0x9971c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094d8ba MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094d8c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094d8c1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0094d8c8 SUB ESP,0x3c */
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
    {   /* 0094d8cb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d8cc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d8cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 0094d8ce MOV EDI,dword ptr [EBP + 0x10] */
    c->r[6] = c->r[1];  /* 0094d8d1 MOV ESI,ECX */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0094d8d3 MOV dword ptr [EBP + -0x10],ESP */
    {   /* 0094d8d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffb8u);  /* 0094d8d7 LEA ECX,dword ptr [EBP + -0x48] */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0094d8da MOV dword ptr [EBP + -0x14],ESI */
    {   /* 0094d8dd CALL 0x949a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d8e2u);
        recomp_call(c, 0x949a60u);
    }
    c->eip = 0x94d8ddu; recomp_jump(c, 0x94d8e2u); return;
}
__attribute__((noinline)) void fn_0094d8e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 0094d8e2 MOV EAX,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[7] + 0x14u));  /* 0094d8e5 MOV ECX,dword ptr [EDI + 0x14] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[7] + 0x18u))) & 0xffu);  /* 0094d8e8 MOV DL,byte ptr [EDI + 0x18] */
    wr32((c->r[5] + 0xffffffc8u), (uint32_t)(c->r[0]));  /* 0094d8eb MOV dword ptr [EBP + -0x38],EAX */
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 0094d8ee MOV EAX,dword ptr [EDI + 0x1c] */
    wr32((c->r[5] + 0xffffffccu), (uint32_t)(c->r[1]));  /* 0094d8f1 MOV dword ptr [EBP + -0x34],ECX */
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 0094d8f4 MOV ECX,dword ptr [EDI + 0x20] */
    wr8((c->r[5] + 0xffffffd0u), (uint8_t)((uint8_t)c->r[2]));  /* 0094d8f7 MOV byte ptr [EBP + -0x30],DL */
    c->r[2] = rd32((c->r[7] + 0x24u));  /* 0094d8fa MOV EDX,dword ptr [EDI + 0x24] */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[0]));  /* 0094d8fd MOV dword ptr [EBP + -0x2c],EAX */
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0094d900 MOV EAX,dword ptr [EDI + 0x28] */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[1]));  /* 0094d903 MOV dword ptr [EBP + -0x28],ECX */
    c->r[1] = rd32((c->r[7] + 0x2cu));  /* 0094d906 MOV ECX,dword ptr [EDI + 0x2c] */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[2]));  /* 0094d909 MOV dword ptr [EBP + -0x24],EDX */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 0094d90c MOV dword ptr [EBP + -0x20],EAX */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[1]));  /* 0094d90f MOV dword ptr [EBP + -0x1c],ECX */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0094d912 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0094d915 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094d917 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 0094d919 MOV dword ptr [EBP + -0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x94d91cu; recomp_jump(c, 0x94d934u); return; }  /* 0094d91c JE 0x94d934 */
    c->eip = 0x94d91cu; recomp_jump(c, 0x94d91eu); return;
}
__attribute__((noinline)) void fn_0094d91e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0094d91e MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0094d921 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094d923 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094d928 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d92a SAR EDX,0x3 */
    c->r[1] = c->r[2];  /* 0094d92d MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0094d92f SHR ECX,0x1f */
    {   /* 0094d932 ADD ECX,EDX */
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
    c->eip = 0x94d932u; recomp_jump(c, 0x94d934u); return;
}
__attribute__((noinline)) void fn_0094d934(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0094d934 MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 0094d937 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94d939u; recomp_jump(c, 0x94dbb8u); return; }  /* 0094d939 JE 0x94dbb8 */
    c->eip = 0x94d939u; recomp_jump(c, 0x94d93fu); return;
}
__attribute__((noinline)) void fn_0094d93f(X86 *RECOMP_CTX c) {
    {   /* 0094d93f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d941u; recomp_jump(c, 0x94d947u); return; }  /* 0094d941 JNE 0x94d947 */
    c->eip = 0x94d941u; recomp_jump(c, 0x94d943u); return;
}
__attribute__((noinline)) void fn_0094d943(X86 *RECOMP_CTX c) {
    {   /* 0094d943 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94d945u; recomp_jump(c, 0x94d95du); return;  /* 0094d945 JMP 0x94d95d */
}
__attribute__((noinline)) void fn_0094d947(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0094d947 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0094d94a SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094d94c MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094d951 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d953 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094d956 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094d958 SHR EAX,0x1f */
    {   /* 0094d95b ADD EAX,EDX */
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
    c->eip = 0x94d95bu; recomp_jump(c, 0x94d95du); return;
}
__attribute__((noinline)) void fn_0094d95d(X86 *RECOMP_CTX c) {
    c->r[2] = 0x5555555u;  /* 0094d95d MOV EDX,0x5555555 */
    {   /* 0094d962 SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 0094d964 CMP EDX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x94d966u; recomp_jump(c, 0x94d96fu); return; }  /* 0094d966 JAE 0x94d96f */
    c->eip = 0x94d966u; recomp_jump(c, 0x94d968u); return;
}
__attribute__((noinline)) void fn_0094d968(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d968 MOV ECX,ESI */
    {   /* 0094d96a CALL 0x9498b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d96fu);
        recomp_call(c, 0x9498b0u);
    }
    c->eip = 0x94d96au; recomp_jump(c, 0x94d96fu); return;
}
__attribute__((noinline)) void fn_0094d96f(X86 *RECOMP_CTX c) {
    {   /* 0094d96f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d971u; recomp_jump(c, 0x94d977u); return; }  /* 0094d971 JNE 0x94d977 */
    c->eip = 0x94d971u; recomp_jump(c, 0x94d973u); return;
}
__attribute__((noinline)) void fn_0094d973(X86 *RECOMP_CTX c) {
    {   /* 0094d973 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94d975u; recomp_jump(c, 0x94d98du); return;  /* 0094d975 JMP 0x94d98d */
}
__attribute__((noinline)) void fn_0094d977(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0094d977 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0094d97a SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094d97c MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094d981 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d983 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094d986 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094d988 SHR EAX,0x1f */
    {   /* 0094d98b ADD EAX,EDX */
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
    c->eip = 0x94d98bu; recomp_jump(c, 0x94d98du); return;
}
__attribute__((noinline)) void fn_0094d98d(X86 *RECOMP_CTX c) {
    {   /* 0094d98d ADD EAX,EDI */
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
    {   /* 0094d98f CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94d991u; recomp_jump(c, 0x94dac1u); return; }  /* 0094d991 JAE 0x94dac1 */
    c->eip = 0x94d991u; recomp_jump(c, 0x94d997u); return;
}
__attribute__((noinline)) void fn_0094d997(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0094d997 MOV EAX,ECX */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 0094d999 SHR EAX,0x1 */
    c->r[2] = 0x5555555u;  /* 0094d99b MOV EDX,0x5555555 */
    {   /* 0094d9a0 SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 0094d9a2 CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94d9a4u; recomp_jump(c, 0x94d9aau); return; }  /* 0094d9a4 JAE 0x94d9aa */
    c->eip = 0x94d9a4u; recomp_jump(c, 0x94d9a6u); return;
}
__attribute__((noinline)) void fn_0094d9a6(X86 *RECOMP_CTX c) {
    {   /* 0094d9a6 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94d9a8u; recomp_jump(c, 0x94d9acu); return;  /* 0094d9a8 JMP 0x94d9ac */
}
__attribute__((noinline)) void fn_0094d9aa(X86 *RECOMP_CTX c) {
    {   /* 0094d9aa ADD ECX,EAX */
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
    c->eip = 0x94d9aau; recomp_jump(c, 0x94d9acu); return;
}
__attribute__((noinline)) void fn_0094d9ac(X86 *RECOMP_CTX c) {
    {   /* 0094d9ac TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94d9aeu; recomp_jump(c, 0x94d9b4u); return; }  /* 0094d9ae JNE 0x94d9b4 */
    c->eip = 0x94d9aeu; recomp_jump(c, 0x94d9b0u); return;
}
__attribute__((noinline)) void fn_0094d9b0(X86 *RECOMP_CTX c) {
    {   /* 0094d9b0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94d9b2u; recomp_jump(c, 0x94d9cau); return;  /* 0094d9b2 JMP 0x94d9ca */
}
__attribute__((noinline)) void fn_0094d9b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0094d9b4 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0094d9b7 SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094d9b9 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094d9be IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094d9c0 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094d9c3 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094d9c5 SHR EAX,0x1f */
    {   /* 0094d9c8 ADD EAX,EDX */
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
    c->eip = 0x94d9c8u; recomp_jump(c, 0x94d9cau); return;
}
__attribute__((noinline)) void fn_0094d9ca(X86 *RECOMP_CTX c) {
    {   /* 0094d9ca ADD EAX,EDI */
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
    {   /* 0094d9cc CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94d9ceu; recomp_jump(c, 0x94d9dbu); return; }  /* 0094d9ce JAE 0x94d9db */
    c->eip = 0x94d9ceu; recomp_jump(c, 0x94d9d0u); return;
}
__attribute__((noinline)) void fn_0094d9d0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094d9d0 MOV ECX,ESI */
    {   /* 0094d9d2 CALL 0x949000 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d9d7u);
        recomp_call(c, 0x949000u);
    }
    c->eip = 0x94d9d2u; recomp_jump(c, 0x94d9d7u); return;
}
__attribute__((noinline)) void fn_0094d9d7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0094d9d7 MOV ECX,EAX */
    {   /* 0094d9d9 ADD ECX,EDI */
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
    c->eip = 0x94d9d9u; recomp_jump(c, 0x94d9dbu); return;
}
__attribute__((noinline)) void fn_0094d9db(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] + c->r[1] * 2u);  /* 0094d9db LEA ECX,dword ptr [ECX + ECX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0094d9de SHL ECX,0x4 */
    {   /* 0094d9e1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0094d9e2 MOV dword ptr [EBP + 0x10],ECX */
    {   /* 0094d9e5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94d9eau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x94d9e5u; recomp_jump(c, 0x94d9eau); return;
}
__attribute__((noinline)) void fn_0094d9ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0094d9ea MOV ECX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094d9ed MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094d9f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0094d9f1 MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094d9f3 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094d9f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d9f7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d9f8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094d9f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[3]));  /* 0094d9fa MOV dword ptr [EBP + -0x18],EBX */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[3]));  /* 0094d9fd MOV dword ptr [EBP + 0xc],EBX */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0094da00 MOV byte ptr [EBP + -0x4],0x1 */
    {   /* 0094da04 CALL 0x94b090 */
        c->r[4] -= 4; wr32(c->r[4], 0x94da09u);
        recomp_call(c, 0x94b090u);
    }
    c->eip = 0x94da04u; recomp_jump(c, 0x94da09u); return;
}
__attribute__((noinline)) void fn_0094da09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0094da09 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0094da0c ADD ESP,0x18 */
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
    {   /* 0094da0f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094da10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0xffffffb8u);  /* 0094da11 LEA EDX,dword ptr [EBP + -0x48] */
    {   /* 0094da14 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094da15 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094da16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0094da17 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0094da1a CALL 0x94ca10 */
        c->r[4] -= 4; wr32(c->r[4], 0x94da1fu);
        recomp_call(c, 0x94ca10u);
    }
    c->eip = 0x94da1au; recomp_jump(c, 0x94da1fu); return;
}
__attribute__((noinline)) void fn_0094da1f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094da1f MOV EDX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0094da22 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 0094da25 ADD ESP,0x14 */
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
    {   /* 0094da28 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[7] + c->r[7] * 2u);  /* 0094da29 LEA EAX,dword ptr [EDI + EDI*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0094da2c SHL EAX,0x4 */
    {   /* 0094da2f ADD ECX,EAX */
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
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094da31 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094da34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094da35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094da36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0094da37 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0094da3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[1]));  /* 0094da3b MOV dword ptr [EBP + 0xc],ECX */
    {   /* 0094da3e CALL 0x94b090 */
        c->r[4] -= 4; wr32(c->r[4], 0x94da43u);
        recomp_call(c, 0x94b090u);
    }
    c->eip = 0x94da3eu; recomp_jump(c, 0x94da43u); return;
}
__attribute__((noinline)) void fn_0094da43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094da43 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094da46 ADD ESP,0x14 */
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
    {   /* 0094da49 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94da4bu; recomp_jump(c, 0x94da63u); return; }  /* 0094da4b JE 0x94da63 */
    c->eip = 0x94da4bu; recomp_jump(c, 0x94da4du); return;
}
__attribute__((noinline)) void fn_0094da4d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094da4d MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094da50 SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094da52 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094da57 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094da59 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094da5c MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094da5e SHR EAX,0x1f */
    {   /* 0094da61 ADD EAX,EDX */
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
    c->eip = 0x94da61u; recomp_jump(c, 0x94da63u); return;
}
__attribute__((noinline)) void fn_0094da63(X86 *RECOMP_CTX c) {
    {   /* 0094da63 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094da65 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094da68 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94da6au; recomp_jump(c, 0x94da84u); return; }  /* 0094da6a JE 0x94da84 */
    c->eip = 0x94da6au; recomp_jump(c, 0x94da6cu); return;
}
__attribute__((noinline)) void fn_0094da6c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094da6c MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094da6f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094da70 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094da71 MOV ECX,ESI */
    {   /* 0094da73 CALL 0x94d290 */
        c->r[4] -= 4; wr32(c->r[4], 0x94da78u);
        recomp_call(c, 0x94d290u);
    }
    c->eip = 0x94da73u; recomp_jump(c, 0x94da78u); return;
}
__attribute__((noinline)) void fn_0094da78(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0094da78 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0094da7b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094da7c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94da81u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94da7cu; recomp_jump(c, 0x94da81u); return;
}
__attribute__((noinline)) void fn_0094da81(X86 *RECOMP_CTX c) {
    {   /* 0094da81 ADD ESP,0x4 */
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
    c->eip = 0x94da81u; recomp_jump(c, 0x94da84u); return;
}
__attribute__((noinline)) void fn_0094da84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0094da84 MOV EAX,dword ptr [EBP + 0x10] */
    c->r[1] = (c->r[7] + c->r[7] * 2u);  /* 0094da87 LEA ECX,dword ptr [EDI + EDI*0x2] */
    {   /* 0094da8a ADD EAX,EBX */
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
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0094da8c SHL ECX,0x4 */
    {   /* 0094da8f ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0094da91 MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0094da94 MOV dword ptr [ESI + 0x8],ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0094da97 MOV dword ptr [ESI + 0x4],EBX */
    c->eip = 0x94da9au; recomp_jump(c, 0x94dbb8u); return;  /* 0094da9a JMP 0x94dbb8 */
}
__attribute__((noinline)) void fn_0094dac1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094dac1 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0094dac4 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[2] = c->r[1];  /* 0094dac7 MOV EDX,ECX */
    {   /* 0094dac9 SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094dacb MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094dad0 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094dad2 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094dad5 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094dad7 SHR EAX,0x1f */
    {   /* 0094dada ADD EAX,EDX */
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
    {   /* 0094dadc CMP EAX,EDI */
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0094dade MOV dword ptr [EBP + 0x10],ECX */
    if (!c->eflags_cf) { c->eip = 0x94dae1u; recomp_jump(c, 0x94db79u); return; }  /* 0094dae1 JAE 0x94db79 */
    c->eip = 0x94dae1u; recomp_jump(c, 0x94dae7u); return;
}
__attribute__((noinline)) void fn_0094dae7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094dae7 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094daea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[7] + c->r[7] * 2u);  /* 0094daeb LEA EAX,dword ptr [EDI + EDI*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0094daee SHL EAX,0x4 */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0094daf1 MOV dword ptr [EBP + 0x10],EAX */
    {   /* 0094daf4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094daf5 ADD EAX,EBX */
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
    {   /* 0094daf7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094daf8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094daf9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dafa CALL 0x94b090 */
        c->r[4] -= 4; wr32(c->r[4], 0x94daffu);
        recomp_call(c, 0x94b090u);
    }
    c->eip = 0x94dafau; recomp_jump(c, 0x94daffu); return;
}
__attribute__((noinline)) void fn_0094daff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094daff MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094db02 ADD ESP,0x14 */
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
    c->r[0] = (c->r[5] + 0xffffffb8u);  /* 0094db05 LEA EAX,dword ptr [EBP + -0x48] */
    {   /* 0094db08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[1];  /* 0094db09 MOV EDX,ECX */
    {   /* 0094db0b SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094db0d MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094db12 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094db14 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094db17 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094db19 SHR EAX,0x1f */
    {   /* 0094db1c ADD EAX,EDX */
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
    {   /* 0094db1e SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094db20 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094db21 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094db22 MOV ECX,ESI */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x3u));  /* 0094db24 MOV byte ptr [EBP + -0x4],0x3 */
    {   /* 0094db28 CALL 0x94d310 */
        c->r[4] -= 4; wr32(c->r[4], 0x94db2du);
        recomp_call(c, 0x94d310u);
    }
    c->eip = 0x94db28u; recomp_jump(c, 0x94db2du); return;
}
__attribute__((noinline)) void fn_0094db2d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0094db2d MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0094db30 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0094db33 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094db35 MOV dword ptr [ESI + 0x8],EDI */
    c->r[1] = (c->r[5] + 0xffffffb8u);  /* 0094db38 LEA ECX,dword ptr [EBP + -0x48] */
    c->r[6] = c->r[7];  /* 0094db3b MOV ESI,EDI */
    {   /* 0094db3d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094db3e SUB ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094db40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094db41 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0094db42 MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0094db49 CALL 0x94afa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94db4eu);
        recomp_call(c, 0x94afa0u);
    }
    c->eip = 0x94db49u; recomp_jump(c, 0x94db4eu); return;
}
__attribute__((noinline)) void fn_0094db4e(X86 *RECOMP_CTX c) {
    {   /* 0094db4e ADD ESP,0xc */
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
    c->eip = 0x94db51u; recomp_jump(c, 0x94dbb8u); return;  /* 0094db51 JMP 0x94dbb8 */
}
__attribute__((noinline)) void fn_0094db79(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[7] + c->r[7] * 2u);  /* 0094db79 LEA EDI,dword ptr [EDI + EDI*0x2] */
    c->r[0] = c->r[1];  /* 0094db7c MOV EAX,ECX */
    c->r[7] = shl32_f(c, c->r[7], 0x4u);  /* 0094db7e SHL EDI,0x4 */
    {   /* 0094db81 SUB EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0094db83 MOV dword ptr [EBP + 0x8],EAX */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094db86 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094db89 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094db8a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094db8b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094db8c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094db8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094db8e CALL 0x94b090 */
        c->r[4] -= 4; wr32(c->r[4], 0x94db93u);
        recomp_call(c, 0x94b090u);
    }
    c->eip = 0x94db8eu; recomp_jump(c, 0x94db93u); return;
}
__attribute__((noinline)) void fn_0094db93(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0094db93 MOV ECX,dword ptr [EBP + 0x10] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094db96 MOV EDX,dword ptr [EBP + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0094db99 MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0094db9c MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0094db9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dba0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dba1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dba2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dba3 CALL 0x94a810 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dba8u);
        recomp_call(c, 0x94a810u);
    }
    c->eip = 0x94dba3u; recomp_jump(c, 0x94dba8u); return;
}
__attribute__((noinline)) void fn_0094dba8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffb8u);  /* 0094dba8 LEA EAX,dword ptr [EBP + -0x48] */
    {   /* 0094dbab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dbac ADD EDI,EBX */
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
    {   /* 0094dbae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dbaf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dbb0 CALL 0x94afa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dbb5u);
        recomp_call(c, 0x94afa0u);
    }
    c->eip = 0x94dbb0u; recomp_jump(c, 0x94dbb5u); return;
}
__attribute__((noinline)) void fn_0094dbb5(X86 *RECOMP_CTX c) {
    {   /* 0094dbb5 ADD ESP,0x30 */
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
    c->eip = 0x94dbb5u; recomp_jump(c, 0x94dbb8u); return;
}
__attribute__((noinline)) void fn_0094dbb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffbcu));  /* 0094dbb8 MOV EAX,dword ptr [EBP + -0x44] */
    {   /* 0094dbbb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94dbbdu; recomp_jump(c, 0x94dbc8u); return; }  /* 0094dbbd JE 0x94dbc8 */
    c->eip = 0x94dbbdu; recomp_jump(c, 0x94dbbfu); return;
}
__attribute__((noinline)) void fn_0094dbbf(X86 *RECOMP_CTX c) {
    {   /* 0094dbbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dbc0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dbc5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94dbc0u; recomp_jump(c, 0x94dbc5u); return;
}
__attribute__((noinline)) void fn_0094dbc5(X86 *RECOMP_CTX c) {
    {   /* 0094dbc5 ADD ESP,0x4 */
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
    c->eip = 0x94dbc5u; recomp_jump(c, 0x94dbc8u); return;
}
__attribute__((noinline)) void fn_0094dbc8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0094dbc8 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0094dbcb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094dbcc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094dbcd MOV dword ptr FS:[0x0],ECX */
    {   /* 0094dbd4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0094dbd5 MOV ESP,EBP */
    {   /* 0094dbd7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0094dbd8 RET 0xc */
}
__attribute__((noinline)) void fn_0094dbe0(X86 *RECOMP_CTX c) {
    {   /* 0094dbe0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 0094dbe1 MOV EBP,dword ptr [ESP + 0x8] */
    {   /* 0094dbe5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094dbe6 MOV ESI,ECX */
    {   /* 0094dbe8 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x94dbeau; recomp_jump(c, 0x94dd5cu); return; }  /* 0094dbea JE 0x94dd5c */
    c->eip = 0x94dbeau; recomp_jump(c, 0x94dbf0u); return;
}
__attribute__((noinline)) void fn_0094dbf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0094dbf0 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0094dbf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094dbf5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x94dbf6u; recomp_jump(c, 0x94dc12u); return; }  /* 0094dbf6 JE 0x94dc12 */
    c->eip = 0x94dbf6u; recomp_jump(c, 0x94dbf8u); return;
}
__attribute__((noinline)) void fn_0094dbf8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0094dbf8 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[1] = c->r[7];  /* 0094dbfb MOV ECX,EDI */
    {   /* 0094dbfd SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094dbff MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094dc04 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094dc06 SAR EDX,0x3 */
    c->r[1] = c->r[2];  /* 0094dc09 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0094dc0b SHR ECX,0x1f */
    {   /* 0094dc0e ADD ECX,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x94dc10u; recomp_jump(c, 0x94dc21u); return; }  /* 0094dc10 JNE 0x94dc21 */
    c->eip = 0x94dc10u; recomp_jump(c, 0x94dc12u); return;
}
__attribute__((noinline)) void fn_0094dc12(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094dc12 MOV ECX,ESI */
    {   /* 0094dc14 CALL 0x94d2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dc19u);
        recomp_call(c, 0x94d2c0u);
    }
    c->eip = 0x94dc14u; recomp_jump(c, 0x94dc19u); return;
}
__attribute__((noinline)) void fn_0094dc19(X86 *RECOMP_CTX c) {
    {   /* 0094dc19 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0094dc1a MOV EAX,ESI */
    {   /* 0094dc1c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094dc1d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094dc1e RET 0x4 */
}
__attribute__((noinline)) void fn_0094dc21(X86 *RECOMP_CTX c) {
    {   /* 0094dc21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0094dc22 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0094dc25 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94dc27u; recomp_jump(c, 0x94dc2du); return; }  /* 0094dc27 JNE 0x94dc2d */
    c->eip = 0x94dc27u; recomp_jump(c, 0x94dc29u); return;
}
__attribute__((noinline)) void fn_0094dc29(X86 *RECOMP_CTX c) {
    {   /* 0094dc29 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94dc2bu; recomp_jump(c, 0x94dc43u); return;  /* 0094dc2b JMP 0x94dc43 */
}
__attribute__((noinline)) void fn_0094dc2d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0094dc2d MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0094dc30 SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094dc32 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094dc37 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094dc39 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094dc3c MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094dc3e SHR EAX,0x1f */
    {   /* 0094dc41 ADD EAX,EDX */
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
    c->eip = 0x94dc41u; recomp_jump(c, 0x94dc43u); return;
}
__attribute__((noinline)) void fn_0094dc43(X86 *RECOMP_CTX c) {
    {   /* 0094dc43 CMP ECX,EAX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x94dc45u; recomp_jump(c, 0x94dcb1u); return; }  /* 0094dc45 JA 0x94dcb1 */
    c->eip = 0x94dc45u; recomp_jump(c, 0x94dc47u); return;
}
__attribute__((noinline)) void fn_0094dc47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0094dc47 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0094dc4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0094dc4c MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0094dc4f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dc50 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dc51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dc52 CALL 0x94a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dc57u);
        recomp_call(c, 0x94a7a0u);
    }
    c->eip = 0x94dc52u; recomp_jump(c, 0x94dc57u); return;
}
__attribute__((noinline)) void fn_0094dc57(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094dc57 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094dc5a ADD ESP,0x10 */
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
    {   /* 0094dc5d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dc5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094dc5f MOV ECX,ESI */
    {   /* 0094dc61 CALL 0x94d290 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dc66u);
        recomp_call(c, 0x94d290u);
    }
    c->eip = 0x94dc61u; recomp_jump(c, 0x94dc66u); return;
}
__attribute__((noinline)) void fn_0094dc66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0094dc66 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0094dc69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94dc6bu; recomp_jump(c, 0x94dc84u); return; }  /* 0094dc6b JNE 0x94dc84 */
    c->eip = 0x94dc6bu; recomp_jump(c, 0x94dc6du); return;
}
__attribute__((noinline)) void fn_0094dc6d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 0094dc6d LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094dc70 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094dc73 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0094dc74 SHL EDX,0x4 */
    {   /* 0094dc77 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 0094dc79 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0094dc7a MOV dword ptr [ESI + 0x8],EDX */
    c->r[0] = c->r[6];  /* 0094dc7d MOV EAX,ESI */
    {   /* 0094dc7f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094dc80 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094dc81 RET 0x4 */
}
__attribute__((noinline)) void fn_0094dc84(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x8u));  /* 0094dc84 MOV EBP,dword ptr [EBP + 0x8] */
    {   /* 0094dc87 SUB EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x2aaaaaabu;  /* 0094dc89 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[5]));  /* 0094dc8e IMUL EBP */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094dc90 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094dc93 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094dc95 SHR EAX,0x1f */
    {   /* 0094dc98 ADD EAX,EDX */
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
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 0094dc9a LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094dc9d MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094dca0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0094dca1 SHL EDX,0x4 */
    {   /* 0094dca4 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 0094dca6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0094dca7 MOV dword ptr [ESI + 0x8],EDX */
    c->r[0] = c->r[6];  /* 0094dcaa MOV EAX,ESI */
    {   /* 0094dcac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094dcad POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094dcae RET 0x4 */
}
__attribute__((noinline)) void fn_0094dcb1(X86 *RECOMP_CTX c) {
    {   /* 0094dcb1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94dcb3u; recomp_jump(c, 0x94dcb9u); return; }  /* 0094dcb3 JNE 0x94dcb9 */
    c->eip = 0x94dcb3u; recomp_jump(c, 0x94dcb5u); return;
}
__attribute__((noinline)) void fn_0094dcb5(X86 *RECOMP_CTX c) {
    {   /* 0094dcb5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94dcb7u; recomp_jump(c, 0x94dccfu); return;  /* 0094dcb7 JMP 0x94dccf */
}
__attribute__((noinline)) void fn_0094dcb9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0094dcb9 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0094dcbc SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094dcbe MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094dcc3 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094dcc5 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094dcc8 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094dcca SHR EAX,0x1f */
    {   /* 0094dccd ADD EAX,EDX */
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
    c->eip = 0x94dccdu; recomp_jump(c, 0x94dccfu); return;
}
__attribute__((noinline)) void fn_0094dccf(X86 *RECOMP_CTX c) {
    {   /* 0094dccf CMP ECX,EAX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x94dcd1u; recomp_jump(c, 0x94dd15u); return; }  /* 0094dcd1 JA 0x94dd15 */
    c->eip = 0x94dcd1u; recomp_jump(c, 0x94dcd3u); return;
}
__attribute__((noinline)) void fn_0094dcd3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094dcd3 MOV ECX,ESI */
    {   /* 0094dcd5 CALL 0x949000 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dcdau);
        recomp_call(c, 0x949000u);
    }
    c->eip = 0x94dcd5u; recomp_jump(c, 0x94dcdau); return;
}
__attribute__((noinline)) void fn_0094dcda(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0094dcda MOV ECX,dword ptr [ESP + 0x14] */
    c->r[7] = (c->r[0] + c->r[0] * 2u);  /* 0094dcde LEA EDI,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0094dce1 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0094dce4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = shl32_f(c, c->r[7], 0x4u);  /* 0094dce5 SHL EDI,0x4 */
    {   /* 0094dce8 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0094dcea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dceb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dcec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dced CALL 0x94a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dcf2u);
        recomp_call(c, 0x94a7a0u);
    }
    c->eip = 0x94dcedu; recomp_jump(c, 0x94dcf2u); return;
}
__attribute__((noinline)) void fn_0094dcf2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0094dcf2 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094dcf6 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[5] = rd32((c->r[5] + 0x8u));  /* 0094dcf9 MOV EBP,dword ptr [EBP + 0x8] */
    {   /* 0094dcfc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dcfd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dcfe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dcff PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dd00 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dd01 CALL 0x94b090 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dd06u);
        recomp_call(c, 0x94b090u);
    }
    c->eip = 0x94dd01u; recomp_jump(c, 0x94dd06u); return;
}
__attribute__((noinline)) void fn_0094dd06(X86 *RECOMP_CTX c) {
    {   /* 0094dd06 ADD ESP,0x24 */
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
    {   /* 0094dd09 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0094dd0a MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0094dd0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0094dd0e MOV EAX,ESI */
    {   /* 0094dd10 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094dd11 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094dd12 RET 0x4 */
}
__attribute__((noinline)) void fn_0094dd15(X86 *RECOMP_CTX c) {
    {   /* 0094dd15 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94dd17u; recomp_jump(c, 0x94dd31u); return; }  /* 0094dd17 JE 0x94dd31 */
    c->eip = 0x94dd17u; recomp_jump(c, 0x94dd19u); return;
}
__attribute__((noinline)) void fn_0094dd19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094dd19 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094dd1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dd1d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094dd1e MOV ECX,ESI */
    {   /* 0094dd20 CALL 0x94d290 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dd25u);
        recomp_call(c, 0x94d290u);
    }
    c->eip = 0x94dd20u; recomp_jump(c, 0x94dd25u); return;
}
__attribute__((noinline)) void fn_0094dd25(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0094dd25 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0094dd28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dd29 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dd2eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94dd29u; recomp_jump(c, 0x94dd2eu); return;
}
__attribute__((noinline)) void fn_0094dd2e(X86 *RECOMP_CTX c) {
    {   /* 0094dd2e ADD ESP,0x4 */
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
    c->eip = 0x94dd2eu; recomp_jump(c, 0x94dd31u); return;
}
__attribute__((noinline)) void fn_0094dd31(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0094dd31 MOV ECX,EBP */
    {   /* 0094dd33 CALL 0x949000 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dd38u);
        recomp_call(c, 0x949000u);
    }
    c->eip = 0x94dd33u; recomp_jump(c, 0x94dd38u); return;
}
__attribute__((noinline)) void fn_0094dd38(X86 *RECOMP_CTX c) {
    {   /* 0094dd38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094dd39 MOV ECX,ESI */
    {   /* 0094dd3b CALL 0x949a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dd40u);
        recomp_call(c, 0x949a10u);
    }
    c->eip = 0x94dd3bu; recomp_jump(c, 0x94dd40u); return;
}
__attribute__((noinline)) void fn_0094dd40(X86 *RECOMP_CTX c) {
    {   /* 0094dd40 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94dd42u; recomp_jump(c, 0x94dd5au); return; }  /* 0094dd42 JE 0x94dd5a */
    c->eip = 0x94dd42u; recomp_jump(c, 0x94dd44u); return;
}
__attribute__((noinline)) void fn_0094dd44(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0094dd44 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0094dd47 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 0094dd4a MOV ECX,dword ptr [EBP + 0x4] */
    {   /* 0094dd4d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dd4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dd4f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094dd50 MOV ECX,ESI */
    {   /* 0094dd52 CALL 0x94cfa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dd57u);
        recomp_call(c, 0x94cfa0u);
    }
    c->eip = 0x94dd52u; recomp_jump(c, 0x94dd57u); return;
}
__attribute__((noinline)) void fn_0094dd57(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0094dd57 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x94dd57u; recomp_jump(c, 0x94dd5au); return;
}
__attribute__((noinline)) void fn_0094dd5a(X86 *RECOMP_CTX c) {
    {   /* 0094dd5a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0094dd5b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x94dd5bu; recomp_jump(c, 0x94dd5cu); return;
}
__attribute__((noinline)) void fn_0094dd5c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0094dd5c MOV EAX,ESI */
    {   /* 0094dd5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094dd5f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094dd60 RET 0x4 */
}
__attribute__((noinline)) void fn_0094dd70(X86 *RECOMP_CTX c) {
    {   /* 0094dd70 SUB ESP,0x8 */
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
    {   /* 0094dd73 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0094dd74 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0094dd78 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dd79 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dd7a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0094dd7b MOV EDI,dword ptr [ESP + 0x20] */
    c->r[1] = c->r[7];  /* 0094dd7f MOV ECX,EDI */
    {   /* 0094dd81 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094dd83 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094dd88 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094dd8a SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094dd8d MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094dd8f SHR EAX,0x1f */
    {   /* 0094dd92 ADD EAX,EDX */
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
    {   /* 0094dd94 CMP EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94dd97u; recomp_jump(c, 0x94de50u); return; }  /* 0094dd97 JLE 0x94de50 */
    c->eip = 0x94dd97u; recomp_jump(c, 0x94dd9du); return;
}
__attribute__((noinline)) void fn_0094dd9d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0094dd9d MOV ESI,dword ptr [ESP + 0x24] */
    c->eip = 0x94dd9du; recomp_jump(c, 0x94dda1u); return;
}
__attribute__((noinline)) void fn_0094dda1(X86 *RECOMP_CTX c) {
    {   /* 0094dda1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94dda3u; recomp_jump(c, 0x94de6cu); return; }  /* 0094dda3 JLE 0x94de6c */
    c->eip = 0x94dda3u; recomp_jump(c, 0x94dda9u); return;
}
__attribute__((noinline)) void fn_0094dda9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0094dda9 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0094ddad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ddae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0094ddaf LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0094ddb3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ddb4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ddb5 CALL 0x94cfc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ddbau);
        recomp_call(c, 0x94cfc0u);
    }
    c->eip = 0x94ddb5u; recomp_jump(c, 0x94ddbau); return;
}
__attribute__((noinline)) void fn_0094ddba(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0094ddba MOV EBP,dword ptr [ESP + 0x24] */
    c->r[0] = c->r[6];  /* 0094ddbe MOV EAX,ESI */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0094ddc0 CDQ */
    {   /* 0094ddc1 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0094ddc3 SAR EAX,0x1 */
    c->r[6] = c->r[0];  /* 0094ddc5 MOV ESI,EAX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0094ddc7 CDQ */
    {   /* 0094ddc8 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0094ddca SAR EAX,0x1 */
    {   /* 0094ddcc ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    c->r[1] = c->r[7];  /* 0094ddce MOV ECX,EDI */
    {   /* 0094ddd0 SUB ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094ddd2 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094ddd7 IMUL ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0094ddd9 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094dddd SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094dde0 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094dde2 SHR EAX,0x1f */
    {   /* 0094dde5 ADD EAX,EDX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0094dde7 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 0094ddeb SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094dded MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094ddf2 IMUL ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0094ddf4 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094ddf8 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094ddfb MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094ddfd SHR EAX,0x1f */
    {   /* 0094de00 ADD EAX,EDX */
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
    {   /* 0094de02 ADD ESP,0x10 */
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
    {   /* 0094de05 CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x94de07u; recomp_jump(c, 0x94de1eu); return; }  /* 0094de07 JGE 0x94de1e */
    c->eip = 0x94de07u; recomp_jump(c, 0x94de09u); return;
}
__attribute__((noinline)) void fn_0094de09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0094de09 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0094de0d MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0094de11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de12 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de13 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de14 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de15 CALL 0x94dd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x94de1au);
        recomp_call(c, 0x94dd70u);
    }
    c->eip = 0x94de15u; recomp_jump(c, 0x94de1au); return;
}
__attribute__((noinline)) void fn_0094de1a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 0094de1a MOV EBX,EBP */
    c->eip = 0x94de1cu; recomp_jump(c, 0x94de2fu); return;  /* 0094de1c JMP 0x94de2f */
}
__attribute__((noinline)) void fn_0094de1e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0094de1e MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0094de22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de23 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de25 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de26 CALL 0x94dd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x94de2bu);
        recomp_call(c, 0x94dd70u);
    }
    c->eip = 0x94de26u; recomp_jump(c, 0x94de2bu); return;
}
__attribute__((noinline)) void fn_0094de2b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0094de2b MOV EDI,dword ptr [ESP + 0x20] */
    c->eip = 0x94de2bu; recomp_jump(c, 0x94de2fu); return;
}
__attribute__((noinline)) void fn_0094de2f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0094de2f MOV ECX,EDI */
    {   /* 0094de31 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094de33 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094de38 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094de3a SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094de3d MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094de3f SHR EAX,0x1f */
    {   /* 0094de42 ADD EAX,EDX */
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
    {   /* 0094de44 ADD ESP,0x10 */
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
    {   /* 0094de47 CMP EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x94de4au; recomp_jump(c, 0x94dda1u); return; }  /* 0094de4a JG 0x94dda1 */
    c->eip = 0x94de4au; recomp_jump(c, 0x94de50u); return;
}
__attribute__((noinline)) void fn_0094de50(X86 *RECOMP_CTX c) {
    {   /* 0094de50 CMP EAX,0x1 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94de53u; recomp_jump(c, 0x94de64u); return; }  /* 0094de53 JLE 0x94de64 */
    c->eip = 0x94de53u; recomp_jump(c, 0x94de55u); return;
}
__attribute__((noinline)) void fn_0094de55(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0094de55 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0094de59 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de5a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de5b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de5c CALL 0x94d180 */
        c->r[4] -= 4; wr32(c->r[4], 0x94de61u);
        recomp_call(c, 0x94d180u);
    }
    c->eip = 0x94de5cu; recomp_jump(c, 0x94de61u); return;
}
__attribute__((noinline)) void fn_0094de61(X86 *RECOMP_CTX c) {
    {   /* 0094de61 ADD ESP,0xc */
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
    c->eip = 0x94de61u; recomp_jump(c, 0x94de64u); return;
}
__attribute__((noinline)) void fn_0094de64(X86 *RECOMP_CTX c) {
    {   /* 0094de64 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094de65 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094de66 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0094de67 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0094de68 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094de6b RET */
}
__attribute__((noinline)) void fn_0094de6c(X86 *RECOMP_CTX c) {
    {   /* 0094de6c CMP EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94de6fu; recomp_jump(c, 0x94de50u); return; }  /* 0094de6f JLE 0x94de50 */
    c->eip = 0x94de6fu; recomp_jump(c, 0x94de71u); return;
}
__attribute__((noinline)) void fn_0094de71(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0094de71 MOV ECX,EDI */
    {   /* 0094de73 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094de75 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094de7a IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094de7c SAR EDX,0x3 */
    c->r[1] = c->r[2];  /* 0094de7f MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0094de81 SHR ECX,0x1f */
    {   /* 0094de84 ADD ECX,EDX */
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
    {   /* 0094de86 CMP ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94de89u; recomp_jump(c, 0x94de9eu); return; }  /* 0094de89 JLE 0x94de9e */
    c->eip = 0x94de89u; recomp_jump(c, 0x94de8bu); return;
}
__attribute__((noinline)) void fn_0094de8b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0094de8b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0094de8f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de91 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de93 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de94 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de95 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094de96 CALL 0x94cb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x94de9bu);
        recomp_call(c, 0x94cb50u);
    }
    c->eip = 0x94de96u; recomp_jump(c, 0x94de9bu); return;
}
__attribute__((noinline)) void fn_0094de9b(X86 *RECOMP_CTX c) {
    {   /* 0094de9b ADD ESP,0x14 */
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
    c->eip = 0x94de9bu; recomp_jump(c, 0x94de9eu); return;
}
__attribute__((noinline)) void fn_0094de9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0094de9e MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0094dea2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dea3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dea4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094dea5 CALL 0x94d410 */
        c->r[4] -= 4; wr32(c->r[4], 0x94deaau);
        recomp_call(c, 0x94d410u);
    }
    c->eip = 0x94dea5u; recomp_jump(c, 0x94deaau); return;
}
__attribute__((noinline)) void fn_0094deaa(X86 *RECOMP_CTX c) {
    {   /* 0094deaa ADD ESP,0xc */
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
    {   /* 0094dead POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094deae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094deaf POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0094deb0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0094deb1 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094deb4 RET */
}
__attribute__((noinline)) void fn_0094dec0(X86 *RECOMP_CTX c) {
    {   /* 0094dec0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0094dec1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0094dec5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0094dec6 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0094deca CMP EBX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x94deccu; recomp_jump(c, 0x94deebu); return; }  /* 0094decc JE 0x94deeb */
    c->eip = 0x94deccu; recomp_jump(c, 0x94deceu); return;
}
__attribute__((noinline)) void fn_0094dece(X86 *RECOMP_CTX c) {
    {   /* 0094dece PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0094decf MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x94decfu; recomp_jump(c, 0x94ded3u); return;
}
__attribute__((noinline)) void fn_0094ded3(X86 *RECOMP_CTX c) {
    {   /* 0094ded3 SUB ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094ded6 SUB EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094ded9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094deda MOV ECX,EDI */
    {   /* 0094dedc CALL 0x94dbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94dee1u);
        recomp_call(c, 0x94dbe0u);
    }
    c->eip = 0x94dedcu; recomp_jump(c, 0x94dee1u); return;
}
__attribute__((noinline)) void fn_0094dee1(X86 *RECOMP_CTX c) {
    {   /* 0094dee1 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x94dee3u; recomp_jump(c, 0x94ded3u); return; }  /* 0094dee3 JNE 0x94ded3 */
    c->eip = 0x94dee3u; recomp_jump(c, 0x94dee5u); return;
}
__attribute__((noinline)) void fn_0094dee5(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0094dee5 MOV EAX,EDI */
    {   /* 0094dee7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094dee8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094dee9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094deea RET */
}
__attribute__((noinline)) void fn_0094deeb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0094deeb MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0094deef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094def0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094def1 RET */
}
__attribute__((noinline)) void fn_0094df00(X86 *RECOMP_CTX c) {
    {   /* 0094df00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094df02 PUSH 0x997211 */
        uint32_t v_ = 0x997211u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094df07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094df0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094df0e MOV dword ptr FS:[0x0],ESP */
    {   /* 0094df15 SUB ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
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
    {   /* 0094df1b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094df1c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0094df1d MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0094df1f MOV EAX,dword ptr [EDI] */
    {   /* 0094df21 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094df23 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0094df25 MOV dword ptr [ESP + 0x2c],EDI */
    if (c->eflags_zf) { c->eip = 0x94df29u; recomp_jump(c, 0x94e92bu); return; }  /* 0094df29 JE 0x94e92b */
    c->eip = 0x94df29u; recomp_jump(c, 0x94df2fu); return;
}
__attribute__((noinline)) void fn_0094df2f(X86 *RECOMP_CTX c) {
    {   /* 0094df2f CMP dword ptr [EDI + 0x4],ESI */
        uint32_t ad_ = (c->r[7] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x94df32u; recomp_jump(c, 0x94e92bu); return; }  /* 0094df32 JE 0x94e92b */
    c->eip = 0x94df32u; recomp_jump(c, 0x94df38u); return;
}
__attribute__((noinline)) void fn_0094df38(X86 *RECOMP_CTX c) {
    {   /* 0094df38 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094df39 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xe8u), (uint32_t)(c->r[6]));  /* 0094df3a MOV dword ptr [ESP + 0xe8],ESI */
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[6]));  /* 0094df41 MOV dword ptr [ESP + 0xec],ESI */
    wr32((c->r[4] + 0xf0u), (uint32_t)(c->r[6]));  /* 0094df48 MOV dword ptr [ESP + 0xf0],ESI */
    wr32((c->r[4] + 0x150u), (uint32_t)(c->r[6]));  /* 0094df4f MOV dword ptr [ESP + 0x150],ESI */
    wr32((c->r[4] + 0xfcu), (uint32_t)(c->r[6]));  /* 0094df56 MOV dword ptr [ESP + 0xfc],ESI */
    wr32((c->r[4] + 0x100u), (uint32_t)(c->r[6]));  /* 0094df5d MOV dword ptr [ESP + 0x100],ESI */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[6]));  /* 0094df64 MOV dword ptr [ESP + 0x104],ESI */
    c->r[3] = rd32((c->r[4] + 0x158u));  /* 0094df6b MOV EBX,dword ptr [ESP + 0x158] */
    c->r[0] = (c->r[4] + 0xf8u);  /* 0094df72 LEA EAX,dword ptr [ESP + 0xf8] */
    {   /* 0094df79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xe8u);  /* 0094df7a LEA ECX,dword ptr [ESP + 0xe8] */
    {   /* 0094df81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094df82 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094df83 MOV ECX,EDI */
    wr8((c->r[4] + 0x15cu), (uint8_t)(0x1u));  /* 0094df85 MOV byte ptr [ESP + 0x15c],0x1 */
    {   /* 0094df8d CALL 0x94c4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94df92u);
        recomp_call(c, 0x94c4c0u);
    }
    c->eip = 0x94df8du; recomp_jump(c, 0x94df92u); return;
}
__attribute__((noinline)) void fn_0094df92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xe8u));  /* 0094df92 MOV EAX,dword ptr [ESP + 0xe8] */
    {   /* 0094df99 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x94df9bu; recomp_jump(c, 0x94dfa1u); return; }  /* 0094df9b JNE 0x94dfa1 */
    c->eip = 0x94df9bu; recomp_jump(c, 0x94df9du); return;
}
__attribute__((noinline)) void fn_0094df9d(X86 *RECOMP_CTX c) {
    {   /* 0094df9d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94df9fu; recomp_jump(c, 0x94dfbau); return;  /* 0094df9f JMP 0x94dfba */
}
__attribute__((noinline)) void fn_0094dfa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xecu));  /* 0094dfa1 MOV ECX,dword ptr [ESP + 0xec] */
    {   /* 0094dfa8 SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094dfaa MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094dfaf IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x1u);  /* 0094dfb1 SAR EDX,0x1 */
    c->r[0] = c->r[2];  /* 0094dfb3 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094dfb5 SHR EAX,0x1f */
    {   /* 0094dfb8 ADD EAX,EDX */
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
    c->eip = 0x94dfb8u; recomp_jump(c, 0x94dfbau); return;
}
__attribute__((noinline)) void fn_0094dfba(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x2cu), (uint32_t)(c->r[0]));  /* 0094dfba MOV dword ptr [EBX + 0x2c],EAX */
    c->r[2] = rd32(c->r[7]);  /* 0094dfbd MOV EDX,dword ptr [EDI] */
    c->r[0] = (uint32_t)(rd16((c->r[2] + 0x22u)));  /* 0094dfbf MOVZX EAX,word ptr [EDX + 0x22] */
    wr32((c->r[3] + 0x28u), (uint32_t)(c->r[0]));  /* 0094dfc3 MOV dword ptr [EBX + 0x28],EAX */
    {   /* 0094dfc6 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94dfc6u; recomp_jump(c, 0x94dfc8u); return;
}
__attribute__((noinline)) void fn_0094dfc8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0094dfc8 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0094dfcb CMP EAX,ESI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0094dfcd MOV dword ptr [ESP + 0x18],EBP */
    if (c->eflags_zf) { c->eip = 0x94dfd1u; recomp_jump(c, 0x94e567u); return; }  /* 0094dfd1 JE 0x94e567 */
    c->eip = 0x94dfd1u; recomp_jump(c, 0x94dfd7u); return;
}
__attribute__((noinline)) void fn_0094dfd7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0094dfd7 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0094dfda SUB ECX,EAX */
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
    c->r[0] = 0x92492493u;  /* 0094dfdc MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094dfe1 IMUL ECX */
    {   /* 0094dfe3 ADD EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0094dfe5 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0094dfe8 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094dfea SHR EAX,0x1f */
    {   /* 0094dfed ADD EAX,EDX */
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
    {   /* 0094dfef CMP EBP,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94dff1u; recomp_jump(c, 0x94e567u); return; }  /* 0094dff1 JAE 0x94e567 */
    c->eip = 0x94dff1u; recomp_jump(c, 0x94dff7u); return;
}
__attribute__((noinline)) void fn_0094dff7(X86 *RECOMP_CTX c) {
    {   /* 0094dff7 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 0094dff9 MOV dword ptr [ESP + 0x1c],EBP */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0094dffd FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x94e001u; recomp_jump(c, 0x94e009u); return; }  /* 0094e001 JGE 0x94e009 */
    c->eip = 0x94e001u; recomp_jump(c, 0x94e003u); return;
}
__attribute__((noinline)) void fn_0094e003(X86 *RECOMP_CTX c) {
    {   /* 0094e003 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x94e003u; recomp_jump(c, 0x94e009u); return;
}
__attribute__((noinline)) void fn_0094e009(X86 *RECOMP_CTX c) {
    {   /* 0094e009 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0094e00b MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0094e00f FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x94e013u; recomp_jump(c, 0x94e01bu); return; }  /* 0094e013 JGE 0x94e01b */
    c->eip = 0x94e013u; recomp_jump(c, 0x94e015u); return;
}
__attribute__((noinline)) void fn_0094e015(X86 *RECOMP_CTX c) {
    {   /* 0094e015 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x94e015u; recomp_jump(c, 0x94e01bu); return;
}
__attribute__((noinline)) void fn_0094e01b(X86 *RECOMP_CTX c) {
    {   /* 0094e01b FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 0094e021 MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 0094e024 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0094e026 MOV dword ptr [ESP + 0x14],ESI */
    {   /* 0094e02a FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0094e02c FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x94e030u; recomp_jump(c, 0x94e561u); return; }  /* 0094e030 JBE 0x94e561 */
    c->eip = 0x94e030u; recomp_jump(c, 0x94e036u); return;
}
__attribute__((noinline)) void fn_0094e036(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xfcu));  /* 0094e036 MOV ECX,dword ptr [ESP + 0xfc] */
    c->r[2] = rd32((c->r[4] + 0xe8u));  /* 0094e03d MOV EDX,dword ptr [ESP + 0xe8] */
    c->r[0] = c->r[5];  /* 0094e044 MOV EAX,EBP */
    c->r[0] = imul2_32_f(c, c->r[0], 0x38u);  /* 0094e046 IMUL EAX,EAX,0x38 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094e049 MOV dword ptr [ESP + 0x10],ECX */
    {   /* 0094e04d SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0094e04f MOV dword ptr [ESP + 0x30],EAX */
    c->r[5] = (c->r[2] + 0x8u);  /* 0094e053 LEA EBP,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0094e056 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x94e05au; recomp_jump(c, 0x94e060u); return;  /* 0094e05a JMP 0x94e060 */
}
__attribute__((noinline)) void fn_0094e05c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0094e05c MOV EAX,dword ptr [ESP + 0x30] */
    c->eip = 0x94e05cu; recomp_jump(c, 0x94e060u); return;
}
__attribute__((noinline)) void fn_0094e060(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0094e060 MOV ECX,dword ptr [ESP + 0x14] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0094e064 FILD dword ptr [ESP + 0x14] */
    {   /* 0094e068 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x94e06au; recomp_jump(c, 0x94e072u); return; }  /* 0094e06a JGE 0x94e072 */
    c->eip = 0x94e06au; recomp_jump(c, 0x94e06cu); return;
}
__attribute__((noinline)) void fn_0094e06c(X86 *RECOMP_CTX c) {
    {   /* 0094e06c FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x94e06cu; recomp_jump(c, 0x94e072u); return;
}
__attribute__((noinline)) void fn_0094e072(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x2cu));  /* 0094e072 MOV EDX,dword ptr [EBX + 0x2c] */
    fpush_int(c, (int32_t)rd32((c->r[3] + 0x2cu)));  /* 0094e075 FILD dword ptr [EBX + 0x2c] */
    {   /* 0094e078 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x94e07au; recomp_jump(c, 0x94e082u); return; }  /* 0094e07a JGE 0x94e082 */
    c->eip = 0x94e07au; recomp_jump(c, 0x94e07cu); return;
}
__attribute__((noinline)) void fn_0094e07c(X86 *RECOMP_CTX c) {
    {   /* 0094e07c FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x94e07cu; recomp_jump(c, 0x94e082u); return;
}
__attribute__((noinline)) void fn_0094e082(X86 *RECOMP_CTX c) {
    {   /* 0094e082 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0094e088 MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0094e08b ADD EAX,ECX */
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
    c->r[6] = (c->r[0] + 0xcu);  /* 0094e08d LEA ESI,dword ptr [EAX + 0xc] */
    {   /* 0094e090 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[1] = 0x9u;  /* 0094e092 MOV ECX,0x9 */
    c->r[7] = (c->r[4] + 0x98u);  /* 0094e097 LEA EDI,dword ptr [ESP + 0x98] */
    rep_movsd(c);  /* 0094e09e MOVSD.REP */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0094e0a0 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0094e0a4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xe0u), (uint32_t)(c->r[0]));  /* 0094e0a6 MOV dword ptr [ESP + 0xe0],EAX */
    c->r[6] = (c->r[0] + 0xffffffd4u);  /* 0094e0ad LEA ESI,dword ptr [EAX + -0x2c] */
    {   /* 0094e0b0 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x94e0b4u; recomp_jump(c, 0x94e0bdu); return; }  /* 0094e0b4 JNE 0x94e0bd */
    c->eip = 0x94e0b4u; recomp_jump(c, 0x94e0b6u); return;
}
__attribute__((noinline)) void fn_0094e0b6(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[4] + 0x98u);  /* 0094e0b6 LEA ESI,dword ptr [ESP + 0x98] */
    c->eip = 0x94e0b6u; recomp_jump(c, 0x94e0bdu); return;
}
__attribute__((noinline)) void fn_0094e0bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x1cu));  /* 0094e0bd MOV EDX,dword ptr [EBX + 0x1c] */
    c->r[1] = 0x9u;  /* 0094e0c0 MOV ECX,0x9 */
    c->r[7] = (c->r[4] + 0xbcu);  /* 0094e0c5 LEA EDI,dword ptr [ESP + 0xbc] */
    rep_movsd(c);  /* 0094e0cc MOVSD.REP */
    {   /* 0094e0ce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x9cu);  /* 0094e0cf LEA ECX,dword ptr [ESP + 0x9c] */
    {   /* 0094e0d6 CALL 0x943410 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e0dbu);
        recomp_call(c, 0x943410u);
    }
    c->eip = 0x94e0d6u; recomp_jump(c, 0x94e0dbu); return;
}
__attribute__((noinline)) void fn_0094e0db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1cu));  /* 0094e0db MOV EAX,dword ptr [EBX + 0x1c] */
    {   /* 0094e0de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xc0u);  /* 0094e0df LEA ECX,dword ptr [ESP + 0xc0] */
    {   /* 0094e0e6 CALL 0x943410 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e0ebu);
        recomp_call(c, 0x943410u);
    }
    c->eip = 0x94e0e6u; recomp_jump(c, 0x94e0ebu); return;
}
__attribute__((noinline)) void fn_0094e0eb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xa4u)));  /* 0094e0eb FLD float ptr [ESP + 0xa4] */
    c->r[0] = rd32((c->r[4] + 0xe0u));  /* 0094e0f2 MOV EAX,dword ptr [ESP + 0xe0] */
    {   /* 0094e0f9 FMUL float ptr [EBP + -0x4] */
        double v_ = (double)rdf32((c->r[5] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xb0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[5]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e106 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x98u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e112 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xb4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[5]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e128 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x9cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e134 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e136 FSTP float ptr [ESP + 0x10c] */
        wrf32((c->r[4] + 0x10cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xacu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xb8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[5]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e151 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e15d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e15f FSTP float ptr [ESP + 0x110] */
        wrf32((c->r[4] + 0x110u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xd4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[5]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e17a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xbcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e186 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xccu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xd8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[5]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e19c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e1a8 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e1aa FSTP float ptr [ESP + 0x118] */
        wrf32((c->r[4] + 0x118u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xd0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xdcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[5]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e1c5 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e1d1 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e1d3 FSTP float ptr [ESP + 0x11c] */
        wrf32((c->r[4] + 0x11cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e1da FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));  /* 0094e1dc FST float ptr [ESP + 0x68] */
    { const uint32_t left_ = rd32((c->r[4] + 0x118u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fpush_st(c, 0);  /* 0094e1ee FLD ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x11cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x110u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wrf32((c->r[4] + 0xf4u), fto_float(c, ST(c, 0)));  /* 0094e1fe FST float ptr [ESP + 0xf4] */
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e20f FSTP float ptr [ESP + 0x120] */
        wrf32((c->r[4] + 0x120u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0094e216 FXCH ST0,ST1 */
    {   /* 0094e218 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0094e21e FSTP float ptr [ESP + 0x124] */
        wrf32((c->r[4] + 0x124u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e225 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0094e22b FADD float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x124u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 0094e238 MOV EDI,dword ptr [ESP + 0x34] */
    fpush(c, (double)rdf32((c->r[4] + 0x120u)));  /* 0094e23c FLD float ptr [ESP + 0x120] */
    c->r[1] = (c->r[4] + 0x12cu);  /* 0094e243 LEA ECX,dword ptr [ESP + 0x12c] */
    {   /* 0094e24a FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0094e24c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[7]);  /* 0094e24d MOV ECX,dword ptr [EDI] */
    {   /* 0094e24f FSTP float ptr [ESP + 0x130] */
        wrf32((c->r[4] + 0x130u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e256 FSTP float ptr [ESP + 0x134] */
        wrf32((c->r[4] + 0x134u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e25d FSTP float ptr [ESP + 0x138] */
        wrf32((c->r[4] + 0x138u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0094e264 FXCH ST0,ST1 */
    {   /* 0094e266 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0xf8u)));  /* 0094e26a FLD float ptr [ESP + 0xf8] */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x3cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 1);  /* 0094e279 FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0094e27b FMUL ST2 */
    {   /* 0094e27d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 2);  /* 0094e27f FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0094e281 FMUL ST3 */
    {   /* 0094e283 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0094e285 FSQRT */
    {   /* 0094e287 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0094e28d FLD float ptr [ESP + 0x3c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094e291 FMUL ST1 */
    {   /* 0094e293 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 2);  /* 0094e297 FXCH ST0,ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0094e299 FMUL ST2 */
    {   /* 0094e29b FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094e29f FMUL ST1 */
    {   /* 0094e2a1 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0094e2a5 FSTP ST0 */
    {   /* 0094e2a7 CALL 0x945b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e2acu);
        recomp_call(c, 0x945b20u);
    }
    c->eip = 0x94e2a7u; recomp_jump(c, 0x94e2acu); return;
}
__attribute__((noinline)) void fn_0094e2ac(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | (((uint32_t)(rd8((c->r[3] + 0x18u)))) & 0xffffu);  /* 0094e2ac MOVZX CX,byte ptr [EBX + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 0094e2b1 MOV EDX,dword ptr [ESP + 0x64] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0094e2b5 MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[2]));  /* 0094e2b9 MOV dword ptr [ESP + 0x78],EDX */
    c->r[2] = (c->r[4] + 0x78u);  /* 0094e2bd LEA EDX,dword ptr [ESP + 0x78] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 0094e2c1 MOV dword ptr [ESP + 0x7c],EAX */
    {   /* 0094e2c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[7]);  /* 0094e2c6 MOV ECX,dword ptr [EDI] */
    {   /* 0094e2c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e2c9 CALL 0x945be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e2ceu);
        recomp_call(c, 0x945be0u);
    }
    c->eip = 0x94e2c9u; recomp_jump(c, 0x94e2ceu); return;
}
__attribute__((noinline)) void fn_0094e2ce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xb0u)));  /* 0094e2ce FLD float ptr [ESP + 0xb0] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0094e2d5 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0094e2d9 FMUL float ptr [EAX + EBP*0x1] */
        double v_ = (double)rdf32((c->r[0] + c->r[5]));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0094e2dc MOV ESI,dword ptr [ESP + 0x10] */
    { const uint32_t left_ = rd32((c->r[4] + 0x98u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e2e9 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e2f5 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x9cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xb4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + c->r[5]));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e30a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e316 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xb8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + c->r[5]));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e32b FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xacu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e337 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e339 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xd4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + c->r[5]));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e351 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xbcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[1] = rd32(c->r[7]);  /* 0094e35c MOV ECX,dword ptr [EDI] */
    {   /* 0094e35e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xd8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + c->r[5]));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e373 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xccu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e37f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e381 FSTP float ptr [ESP + 0x90] */
        wrf32((c->r[4] + 0x90u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xdcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + c->r[5]));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = (c->r[4] + 0x138u);  /* 0094e39b LEA EAX,dword ptr [ESP + 0x138] */
    {   /* 0094e3a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e3a3 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xd4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x148u), (uint32_t)(0x3f800000u));  /* 0094e3af MOV dword ptr [ESP + 0x148],0x3f800000 */
    wr32((c->r[4] + 0x144u), (uint32_t)(0x3f800000u));  /* 0094e3ba MOV dword ptr [ESP + 0x144],0x3f800000 */
    wr32((c->r[4] + 0x140u), (uint32_t)(0x3f800000u));  /* 0094e3c5 MOV dword ptr [ESP + 0x140],0x3f800000 */
    {   /* 0094e3d0 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x13cu), (uint32_t)(0x3f800000u));  /* 0094e3d2 MOV dword ptr [ESP + 0x13c],0x3f800000 */
    {   /* 0094e3dd FSTP float ptr [ESP + 0x98] */
        wrf32((c->r[4] + 0x98u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 0094e3e4 FADD ST2 */
    {   /* 0094e3e6 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 0094e3ea FLD float ptr [ESP + 0x94] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0094e3f1 FADD ST1 */
    {   /* 0094e3f3 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0094e3f5 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x98u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x60u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x48u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e40c FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0094e410 FXCH ST0,ST1 */
    {   /* 0094e412 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0094e418 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e41c FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 0);  /* 0094e422 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094e424 FMUL ST1 */
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e42e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e438 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0094e43a FSQRT */
    {   /* 0094e43c FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0094e442 FLD float ptr [ESP + 0x28] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094e446 FMUL ST1 */
    {   /* 0094e448 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0094e44c FLD float ptr [ESP + 0x2c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094e450 FMUL ST1 */
    {   /* 0094e452 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0094e456 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094e458 FMUL ST1 */
    {   /* 0094e45a FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0094e45e FSTP ST0 */
    {   /* 0094e460 CALL 0x945ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e465u);
        recomp_call(c, 0x945ac0u);
    }
    c->eip = 0x94e460u; recomp_jump(c, 0x94e465u); return;
}
__attribute__((noinline)) void fn_0094e465(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 0094e465 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0094e469 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[7]);  /* 0094e46a MOV ECX,dword ptr [EDI] */
    {   /* 0094e46c CALL 0x945bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e471u);
        recomp_call(c, 0x945bb0u);
    }
    c->eip = 0x94e46cu; recomp_jump(c, 0x94e471u); return;
}
__attribute__((noinline)) void fn_0094e471(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0094e471 MOV ECX,dword ptr [EDI] */
    c->r[2] = (c->r[4] + 0x38u);  /* 0094e473 LEA EDX,dword ptr [ESP + 0x38] */
    {   /* 0094e477 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e478 CALL 0x945da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e47du);
        recomp_call(c, 0x945da0u);
    }
    c->eip = 0x94e478u; recomp_jump(c, 0x94e47du); return;
}
__attribute__((noinline)) void fn_0094e47d(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x40u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x3cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e48d FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0094e48f FLD float ptr [ESP + 0x2c] */
    c->r[1] = rd32(c->r[7]);  /* 0094e493 MOV ECX,dword ptr [EDI] */
    {   /* 0094e495 FMUL float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = (c->r[4] + 0x80u);  /* 0094e499 LEA EAX,dword ptr [ESP + 0x80] */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0094e4a0 FLD float ptr [ESP + 0x40] */
    {   /* 0094e4a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e4a5 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0094e4a9 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x3cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e4bb FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x8cu), fto_float(c, ST(c, 0)));  /* 0094e4bd FST float ptr [ESP + 0x8c] */
    {   /* 0094e4c4 FMUL float ptr [ESP + 0x8c] */
        double v_ = (double)rdf32((c->r[4] + 0x8cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 0094e4cb FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0094e4cd FMUL ST2 */
    {   /* 0094e4cf FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 2);  /* 0094e4d1 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0094e4d3 FMUL ST3 */
    {   /* 0094e4d5 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0094e4d7 FSQRT */
    {   /* 0094e4d9 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 0094e4df FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0094e4e3 FXCH ST0,ST1 */
    {   /* 0094e4e5 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0094e4e9 FSTP float ptr [ESP + 0x84] */
        wrf32((c->r[4] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e4f0 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0094e4f4 FSTP float ptr [ESP + 0x88] */
        wrf32((c->r[4] + 0x88u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e506 FSTP float ptr [ESP + 0x8c] */
        wrf32((c->r[4] + 0x8cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e50d CALL 0x945df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e512u);
        recomp_call(c, 0x945df0u);
    }
    c->eip = 0x94e50du; recomp_jump(c, 0x94e512u); return;
}
__attribute__((noinline)) void fn_0094e512(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0094e512 MOV ECX,dword ptr [EDI] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x8u))) & 0xffu);  /* 0094e514 MOV AL,byte ptr [ECX + 0x8] */
    {   /* 0094e517 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94e519u; recomp_jump(c, 0x94e533u); return; }  /* 0094e519 JE 0x94e533 */
    c->eip = 0x94e519u; recomp_jump(c, 0x94e51bu); return;
}
__attribute__((noinline)) void fn_0094e51b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0094e51b MOV EDX,dword ptr [EBX + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0094e51e MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0094e522 ADD EAX,EDX */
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
    {   /* 0094e524 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x34u))) & 0xffu);  /* 0094e526 MOV DL,byte ptr [EAX + 0x34] */
    c->r[0] = rd32((c->r[0] + 0x30u));  /* 0094e529 MOV EAX,dword ptr [EAX + 0x30] */
    {   /* 0094e52c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e52d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e52e CALL 0x945d50 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e533u);
        recomp_call(c, 0x945d50u);
    }
    c->eip = 0x94e52eu; recomp_jump(c, 0x94e533u); return;
}
__attribute__((noinline)) void fn_0094e533(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0094e533 MOV EDI,dword ptr [EDI] */
    {   /* 0094e535 INC word ptr [EDI + 0x22] */
        uint32_t ad_ = (c->r[7] + 0x22u);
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
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0094e539 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[3] + 0x2cu));  /* 0094e53d MOV ECX,dword ptr [EBX + 0x2c] */
    {   /* 0094e540 INC EAX */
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
    {   /* 0094e541 ADD ESI,0xc */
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
    {   /* 0094e544 ADD EBP,0xc */
        uint32_t a_ = c->r[5], b_ = 0xcu;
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
    {   /* 0094e547 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0094e549 MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0094e54d MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_cf) { c->eip = 0x94e551u; recomp_jump(c, 0x94e05cu); return; }  /* 0094e551 JB 0x94e05c */
    c->eip = 0x94e551u; recomp_jump(c, 0x94e557u); return;
}
__attribute__((noinline)) void fn_0094e557(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 0094e557 MOV EDI,dword ptr [ESP + 0x34] */
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0094e55b MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0094e55f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94e55fu; recomp_jump(c, 0x94e561u); return;
}
__attribute__((noinline)) void fn_0094e561(X86 *RECOMP_CTX c) {
    {   /* 0094e561 INC EBP */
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
    c->eip = 0x94e562u; recomp_jump(c, 0x94dfc8u); return;  /* 0094e562 JMP 0x94dfc8 */
}
__attribute__((noinline)) void fn_0094e567(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[6]));  /* 0094e567 MOV dword ptr [ESP + 0x6c],ESI */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[6]));  /* 0094e56b MOV dword ptr [ESP + 0x70],ESI */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[6]));  /* 0094e56f MOV dword ptr [ESP + 0x74],ESI */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[6]));  /* 0094e573 MOV dword ptr [ESP + 0x58],ESI */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[6]));  /* 0094e577 MOV dword ptr [ESP + 0x5c],ESI */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[6]));  /* 0094e57b MOV dword ptr [ESP + 0x60],ESI */
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 0094e57f MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 0094e582 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094e584 CMP EAX,ESI */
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
    wr8((c->r[4] + 0x150u), (uint8_t)(0x3u));  /* 0094e586 MOV byte ptr [ESP + 0x150],0x3 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0094e58e MOV dword ptr [ESP + 0x18],EBP */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x94e592u; recomp_jump(c, 0x94e7e2u); return; }  /* 0094e592 JBE 0x94e7e2 */
    c->eip = 0x94e592u; recomp_jump(c, 0x94e598u); return;
}
__attribute__((noinline)) void fn_0094e598(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 0094e598 MOV dword ptr [ESP + 0x1c],EBP */
    c->r[4] = c->r[4];  /* 0094e59c LEA ESP,dword ptr [ESP] */
    c->eip = 0x94e59cu; recomp_jump(c, 0x94e5a0u); return;
}
__attribute__((noinline)) void fn_0094e5a0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0094e5a0 MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 0094e5a8 MOV dword ptr [ESP + 0x48],ESI */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[6]));  /* 0094e5ac MOV dword ptr [ESP + 0x4c],ESI */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[6]));  /* 0094e5b0 MOV dword ptr [ESP + 0x50],ESI */
    c->r[1] = (c->r[4] + 0x1cu);  /* 0094e5b4 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0094e5b8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e5b9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e5bb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094e5bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 0094e5be LEA ECX,dword ptr [ESP + 0x50] */
    wr8((c->r[4] + 0x15cu), (uint8_t)(0x4u));  /* 0094e5c2 MOV byte ptr [ESP + 0x15c],0x4 */
    {   /* 0094e5ca CALL 0x948740 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e5cfu);
        recomp_call(c, 0x948740u);
    }
    c->eip = 0x94e5cau; recomp_jump(c, 0x94e5cfu); return;
}
__attribute__((noinline)) void fn_0094e5cf(X86 *RECOMP_CTX c) {
    c->r[6] = 0x1u;  /* 0094e5cf MOV ESI,0x1 */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0094e5d4 MOV dword ptr [ESP + 0x14],ESI */
    c->eip = 0x94e5d8u; recomp_jump(c, 0x94e5e0u); return;  /* 0094e5d8 JMP 0x94e5e0 */
}
__attribute__((noinline)) void fn_0094e5e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0094e5e0 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0094e5e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94e5e5u; recomp_jump(c, 0x94e715u); return; }  /* 0094e5e5 JE 0x94e715 */
    c->eip = 0x94e5e5u; recomp_jump(c, 0x94e5ebu); return;
}
__attribute__((noinline)) void fn_0094e5eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0094e5eb MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0094e5ee SUB ECX,EAX */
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
    c->r[0] = 0x92492493u;  /* 0094e5f0 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094e5f5 IMUL ECX */
    {   /* 0094e5f7 ADD EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0094e5f9 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0094e5fc MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094e5fe SHR EAX,0x1f */
    {   /* 0094e601 ADD EAX,EDX */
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
    {   /* 0094e603 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94e605u; recomp_jump(c, 0x94e715u); return; }  /* 0094e605 JAE 0x94e715 */
    c->eip = 0x94e605u; recomp_jump(c, 0x94e60bu); return;
}
__attribute__((noinline)) void fn_0094e60b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x2cu));  /* 0094e60b MOV ECX,dword ptr [EBX + 0x2c] */
    c->r[2] = rd32((c->r[3] + 0x28u));  /* 0094e60e MOV EDX,dword ptr [EBX + 0x28] */
    c->r[0] = c->r[1];  /* 0094e611 MOV EAX,ECX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[6]);  /* 0094e613 IMUL EAX,ESI */
    {   /* 0094e616 ADD EAX,EDX */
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
    {   /* 0094e618 ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 0094e61a DEC ESI */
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
    c->r[6] = imul2_32_f(c, c->r[6], c->r[1]);  /* 0094e61b IMUL ESI,ECX */
    c->r[1] = rd32(c->r[7]);  /* 0094e61e MOV ECX,dword ptr [EDI] */
    {   /* 0094e620 ADD ESI,EDX */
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
    {   /* 0094e622 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e623 ADD ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 0094e625 CALL 0x9441a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e62au);
        recomp_call(c, 0x9441a0u);
    }
    c->eip = 0x94e625u; recomp_jump(c, 0x94e62au); return;
}
__attribute__((noinline)) void fn_0094e62a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0094e62a MOV ECX,dword ptr [EDI] */
    {   /* 0094e62c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 0094e62d MOV EBP,EAX */
    {   /* 0094e62f CALL 0x9441a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e634u);
        recomp_call(c, 0x9441a0u);
    }
    c->eip = 0x94e62fu; recomp_jump(c, 0x94e634u); return;
}
__attribute__((noinline)) void fn_0094e634(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[5]));  /* 0094e634 FLD float ptr [EBP] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0094e637 MOV EDX,dword ptr [EAX + 0x4] */
    fpush(c, (double)rdf32((c->r[5] + 0x4u)));  /* 0094e63a FLD float ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[2]));  /* 0094e63d MOV dword ptr [ESP + 0x90],EDX */
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 0094e644 FLD float ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 0094e647 MOV EDX,dword ptr [ESP + 0x48] */
    fpush(c, (double)rdf32(c->r[0]));  /* 0094e64b FLD float ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0094e64d MOV EAX,dword ptr [EAX + 0x8] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 3)));  /* 0094e650 FSUB ST3 */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[0]));  /* 0094e652 MOV dword ptr [ESP + 0x94],EAX */
    c->r[6] = rd32((c->r[4] + 0x4cu));  /* 0094e659 MOV ESI,dword ptr [ESP + 0x4c] */
    {   /* 0094e65d FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 0094e661 FLD float ptr [ESP + 0x94] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0094e668 FSUB ST1 */
    {   /* 0094e66a FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0094e66e FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x90u)));  /* 0094e670 FLD float ptr [ESP + 0x90] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0094e677 FSUB ST1 */
    {   /* 0094e679 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0094e67b FSTP ST0 */
    fpush_st(c, 0);  /* 0094e67d FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094e67f FMUL ST1 */
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e689 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0094e693 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e695 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0094e699 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[1] = sar32_f(c, c->r[1], 0x1u);  /* 0094e69d SAR ECX,0x1 */
    fdrop(c);  /* 0094e69f FSTP ST0 */
    {   /* 0094e6a1 ADD ECX,0x1fc00000 */
        uint32_t a_ = c->r[1], b_ = 0x1fc00000u;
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
    {   /* 0094e6a7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0094e6a9 MOV dword ptr [ESP + 0x20],ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0094e6b5 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x94e6b9u; recomp_jump(c, 0x94e6f0u); return; }  /* 0094e6b9 JE 0x94e6f0 */
    c->eip = 0x94e6b9u; recomp_jump(c, 0x94e6bbu); return;
}
__attribute__((noinline)) void fn_0094e6bb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0094e6bb MOV ECX,dword ptr [ESP + 0x50] */
    c->r[0] = c->r[6];  /* 0094e6bf MOV EAX,ESI */
    {   /* 0094e6c1 SUB EAX,EDX */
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
    {   /* 0094e6c3 SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0094e6c5 SAR EAX,0x2 */
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0094e6c8 SAR ECX,0x2 */
    {   /* 0094e6cb CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x94e6cdu; recomp_jump(c, 0x94e6f0u); return; }  /* 0094e6cd JAE 0x94e6f0 */
    c->eip = 0x94e6cdu; recomp_jump(c, 0x94e6cfu); return;
}
__attribute__((noinline)) void fn_0094e6cf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0094e6cf MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0094e6d3 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0094e6d7 MOV EBP,dword ptr [ESP + 0x18] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0094e6db MOV dword ptr [ESI],EDX */
    {   /* 0094e6dd ADD ESI,0x4 */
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
    {   /* 0094e6e0 INC EAX */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[6]));  /* 0094e6e1 MOV dword ptr [ESP + 0x4c],ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0094e6e5 MOV dword ptr [ESP + 0x14],EAX */
    c->r[6] = c->r[0];  /* 0094e6e9 MOV ESI,EAX */
    c->eip = 0x94e6ebu; recomp_jump(c, 0x94e5e0u); return;  /* 0094e6eb JMP 0x94e5e0 */
}
__attribute__((noinline)) void fn_0094e6f0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0094e6f0 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0094e6f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e6f5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e6f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 0094e6f8 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0094e6fc CALL 0x948740 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e701u);
        recomp_call(c, 0x948740u);
    }
    c->eip = 0x94e6fcu; recomp_jump(c, 0x94e701u); return;
}
__attribute__((noinline)) void fn_0094e701(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0094e701 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0094e705 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0094e709 INC EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0094e70a MOV dword ptr [ESP + 0x14],EAX */
    c->r[6] = c->r[0];  /* 0094e70e MOV ESI,EAX */
    c->eip = 0x94e710u; recomp_jump(c, 0x94e5e0u); return;  /* 0094e710 JMP 0x94e5e0 */
}
__attribute__((noinline)) void fn_0094e715(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 0094e715 MOV EDX,dword ptr [ESP + 0x58] */
    {   /* 0094e719 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x5cu));  /* 0094e71b MOV ESI,dword ptr [ESP + 0x5c] */
    if (c->eflags_zf) { c->eip = 0x94e71fu; recomp_jump(c, 0x94e758u); return; }  /* 0094e71f JE 0x94e758 */
    c->eip = 0x94e71fu; recomp_jump(c, 0x94e721u); return;
}
__attribute__((noinline)) void fn_0094e721(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0094e721 MOV ECX,dword ptr [ESP + 0x60] */
    c->r[0] = c->r[6];  /* 0094e725 MOV EAX,ESI */
    {   /* 0094e727 SUB EAX,EDX */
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
    {   /* 0094e729 SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094e72b SAR EAX,0x4 */
    c->r[1] = sar32_f(c, c->r[1], 0x4u);  /* 0094e72e SAR ECX,0x4 */
    {   /* 0094e731 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x94e733u; recomp_jump(c, 0x94e758u); return; }  /* 0094e733 JAE 0x94e758 */
    c->eip = 0x94e733u; recomp_jump(c, 0x94e735u); return;
}
__attribute__((noinline)) void fn_0094e735(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0094e735 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0094e739 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 0094e73a LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 0094e73e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x4cu);  /* 0094e73f LEA EAX,dword ptr [ESP + 0x4c] */
    {   /* 0094e743 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e744 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e746 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e747 CALL 0x94b000 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e74cu);
        recomp_call(c, 0x94b000u);
    }
    c->eip = 0x94e747u; recomp_jump(c, 0x94e74cu); return;
}
__attribute__((noinline)) void fn_0094e74c(X86 *RECOMP_CTX c) {
    {   /* 0094e74c ADD ESP,0x14 */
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
    {   /* 0094e74f ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[6]));  /* 0094e752 MOV dword ptr [ESP + 0x5c],ESI */
    c->eip = 0x94e756u; recomp_jump(c, 0x94e769u); return;  /* 0094e756 JMP 0x94e769 */
}
__attribute__((noinline)) void fn_0094e758(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x44u);  /* 0094e758 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0094e75c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e75d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e75f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x60u);  /* 0094e760 LEA ECX,dword ptr [ESP + 0x60] */
    {   /* 0094e764 CALL 0x94cd00 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e769u);
        recomp_call(c, 0x94cd00u);
    }
    c->eip = 0x94e764u; recomp_jump(c, 0x94e769u); return;
}
__attribute__((noinline)) void fn_0094e769(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x6cu));  /* 0094e769 MOV EDX,dword ptr [ESP + 0x6c] */
    {   /* 0094e76d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x70u));  /* 0094e76f MOV ESI,dword ptr [ESP + 0x70] */
    if (c->eflags_zf) { c->eip = 0x94e773u; recomp_jump(c, 0x94e798u); return; }  /* 0094e773 JE 0x94e798 */
    c->eip = 0x94e773u; recomp_jump(c, 0x94e775u); return;
}
__attribute__((noinline)) void fn_0094e775(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x74u));  /* 0094e775 MOV ECX,dword ptr [ESP + 0x74] */
    c->r[0] = c->r[6];  /* 0094e779 MOV EAX,ESI */
    {   /* 0094e77b SUB EAX,EDX */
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
    {   /* 0094e77d SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0094e77f SAR EAX,0x2 */
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0094e782 SAR ECX,0x2 */
    {   /* 0094e785 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x94e787u; recomp_jump(c, 0x94e798u); return; }  /* 0094e787 JAE 0x94e798 */
    c->eip = 0x94e787u; recomp_jump(c, 0x94e789u); return;
}
__attribute__((noinline)) void fn_0094e789(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0094e789 MOV EDX,dword ptr [ESP + 0x10] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0094e78d MOV dword ptr [ESI],EDX */
    {   /* 0094e78f ADD ESI,0x4 */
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
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[6]));  /* 0094e792 MOV dword ptr [ESP + 0x70],ESI */
    c->eip = 0x94e796u; recomp_jump(c, 0x94e7a9u); return;  /* 0094e796 JMP 0x94e7a9 */
}
__attribute__((noinline)) void fn_0094e798(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0094e798 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0094e79c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e79d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e79f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x74u);  /* 0094e7a0 LEA ECX,dword ptr [ESP + 0x74] */
    {   /* 0094e7a4 CALL 0x948740 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e7a9u);
        recomp_call(c, 0x948740u);
    }
    c->eip = 0x94e7a4u; recomp_jump(c, 0x94e7a9u); return;
}
__attribute__((noinline)) void fn_0094e7a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 0094e7a9 MOV EAX,dword ptr [ESP + 0x48] */
    {   /* 0094e7ad XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094e7af CMP EAX,ESI */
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
    wr8((c->r[4] + 0x150u), (uint8_t)(0x3u));  /* 0094e7b1 MOV byte ptr [ESP + 0x150],0x3 */
    if (c->eflags_zf) { c->eip = 0x94e7b9u; recomp_jump(c, 0x94e7c4u); return; }  /* 0094e7b9 JE 0x94e7c4 */
    c->eip = 0x94e7b9u; recomp_jump(c, 0x94e7bbu); return;
}
__attribute__((noinline)) void fn_0094e7bb(X86 *RECOMP_CTX c) {
    {   /* 0094e7bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e7bc CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e7c1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94e7bcu; recomp_jump(c, 0x94e7c1u); return;
}
__attribute__((noinline)) void fn_0094e7c1(X86 *RECOMP_CTX c) {
    {   /* 0094e7c1 ADD ESP,0x4 */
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
    c->eip = 0x94e7c1u; recomp_jump(c, 0x94e7c4u); return;
}
__attribute__((noinline)) void fn_0094e7c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 0094e7c4 MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 0094e7c7 INC EBP */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 0094e7c8 MOV dword ptr [ESP + 0x48],ESI */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[6]));  /* 0094e7cc MOV dword ptr [ESP + 0x4c],ESI */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[6]));  /* 0094e7d0 MOV dword ptr [ESP + 0x50],ESI */
    {   /* 0094e7d4 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094e7d6 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0094e7d8 MOV dword ptr [ESP + 0x18],EBP */
    if (c->eflags_cf) { c->eip = 0x94e7dcu; recomp_jump(c, 0x94e5a0u); return; }  /* 0094e7dc JB 0x94e5a0 */
    c->eip = 0x94e7dcu; recomp_jump(c, 0x94e7e2u); return;
}
__attribute__((noinline)) void fn_0094e7e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 0094e7e2 MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 0094e7e5 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094e7e7 CMP EAX,ESI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x94e7e9u; recomp_jump(c, 0x94e8aau); return; }  /* 0094e7e9 JBE 0x94e8aa */
    c->eip = 0x94e7e9u; recomp_jump(c, 0x94e7efu); return;
}
__attribute__((noinline)) void fn_0094e7ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 0094e7ef MOV ECX,dword ptr [ESP + 0x58] */
    {   /* 0094e7f3 ADD ECX,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0094e7f6 MOV dword ptr [ESP + 0x14],ECX */
    c->r[3] = c->r[3];  /* 0094e7fa LEA EBX,dword ptr [EBX] */
    c->eip = 0x94e7fau; recomp_jump(c, 0x94e800u); return;
}
__attribute__((noinline)) void fn_0094e800(X86 *RECOMP_CTX c) {
    c->r[6] = 0x1u;  /* 0094e800 MOV ESI,0x1 */
    c->eip = 0x94e800u; recomp_jump(c, 0x94e805u); return;
}
__attribute__((noinline)) void fn_0094e805(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0094e805 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0094e808 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94e80au; recomp_jump(c, 0x94e891u); return; }  /* 0094e80a JE 0x94e891 */
    c->eip = 0x94e80au; recomp_jump(c, 0x94e810u); return;
}
__attribute__((noinline)) void fn_0094e810(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0094e810 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0094e813 SUB ECX,EAX */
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
    c->r[0] = 0x92492493u;  /* 0094e815 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094e81a IMUL ECX */
    {   /* 0094e81c ADD EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0094e81e SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0094e821 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094e823 SHR EAX,0x1f */
    {   /* 0094e826 ADD EAX,EDX */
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
    {   /* 0094e828 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94e82au; recomp_jump(c, 0x94e891u); return; }  /* 0094e82a JAE 0x94e891 */
    c->eip = 0x94e82au; recomp_jump(c, 0x94e82cu); return;
}
__attribute__((noinline)) void fn_0094e82c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0094e82c MOV EDX,dword ptr [EDI] */
    {   /* 0094e82e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] + 0x2cu))) & 0xffffu);  /* 0094e830 MOV AX,word ptr [EBX + 0x2c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((imul2_16_f(c, (uint16_t)c->r[0], (uint16_t)c->r[6])) & 0xffffu);  /* 0094e834 IMUL AX,SI */
    {   /* 0094e838 ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 0094e83a ADD AX,word ptr [EBX + 0x28] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[3] + 0x28u));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[2] + 0x22u), (uint16_t)((uint16_t)c->r[0]));  /* 0094e83e MOV word ptr [EDX + 0x22],AX */
    c->r[1] = rd32(c->r[7]);  /* 0094e842 MOV ECX,dword ptr [EDI] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0094e844 MOVZX EAX,AX */
    {   /* 0094e847 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e848 CALL 0x9441b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e84du);
        recomp_call(c, 0x9441b0u);
    }
    c->eip = 0x94e848u; recomp_jump(c, 0x94e84du); return;
}
__attribute__((noinline)) void fn_0094e84d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0094e84d MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0094e84f MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[1]));  /* 0094e853 MOV dword ptr [ESP + 0x78],ECX */
    c->r[0] = rd32(c->r[2]);  /* 0094e857 MOV EAX,dword ptr [EDX] */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 0094e859 MOV ECX,dword ptr [ESP + 0x6c] */
    fpush(c, (double)rdf32((c->r[0] + c->r[6] * 4u)));  /* 0094e85d FLD float ptr [EAX + ESI*0x4] */
    c->r[0] = (c->r[0] + c->r[6] * 4u);  /* 0094e860 LEA EAX,dword ptr [EAX + ESI*0x4] */
    {   /* 0094e863 FDIV float ptr [ECX + EBP*0x4] */
        double v_ = (double)rdf32((c->r[1] + c->r[5] * 4u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | (((uint32_t)(rd8((c->r[3] + 0x18u)))) & 0xffffu);  /* 0094e866 MOVZX DX,byte ptr [EBX + 0x18] */
    c->r[1] = rd32(c->r[7]);  /* 0094e86b MOV ECX,dword ptr [EDI] */
    c->r[0] = (c->r[4] + 0x78u);  /* 0094e86d LEA EAX,dword ptr [ESP + 0x78] */
    {   /* 0094e871 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e872 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e873 FMUL float ptr [0xa602cc] */
        double v_ = (double)rdf32(0xa602ccu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0094e879 FSTP float ptr [ESP + 0x84] */
        wrf32((c->r[4] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094e880 CALL 0x945be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e885u);
        recomp_call(c, 0x945be0u);
    }
    c->eip = 0x94e880u; recomp_jump(c, 0x94e885u); return;
}
__attribute__((noinline)) void fn_0094e885(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0094e885 MOV EAX,dword ptr [EDI] */
    {   /* 0094e887 INC word ptr [EAX + 0x22] */
        uint32_t ad_ = (c->r[0] + 0x22u);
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
    {   /* 0094e88b INC ESI */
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
    c->eip = 0x94e88cu; recomp_jump(c, 0x94e805u); return;  /* 0094e88c JMP 0x94e805 */
}
__attribute__((noinline)) void fn_0094e891(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0094e891 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 0094e895 MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 0094e898 INC EBP */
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
    {   /* 0094e899 ADD ECX,0x10 */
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
    {   /* 0094e89c CMP EBP,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0094e89e MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_cf) { c->eip = 0x94e8a2u; recomp_jump(c, 0x94e800u); return; }  /* 0094e8a2 JB 0x94e800 */
    c->eip = 0x94e8a2u; recomp_jump(c, 0x94e8a8u); return;
}
__attribute__((noinline)) void fn_0094e8a8(X86 *RECOMP_CTX c) {
    {   /* 0094e8a8 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94e8a8u; recomp_jump(c, 0x94e8aau); return;
}
__attribute__((noinline)) void fn_0094e8aa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x58u));  /* 0094e8aa MOV EDI,dword ptr [ESP + 0x58] */
    {   /* 0094e8ae CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094e8b0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0094e8b1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x94e8b2u; recomp_jump(c, 0x94e8f2u); return; }  /* 0094e8b2 JE 0x94e8f2 */
    c->eip = 0x94e8b2u; recomp_jump(c, 0x94e8b4u); return;
}
__attribute__((noinline)) void fn_0094e8b4(X86 *RECOMP_CTX c) {
    {   /* 0094e8b4 CMP EDI,dword ptr [ESP + 0x54] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x54u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94e8b8u; recomp_jump(c, 0x94e8e9u); return; }  /* 0094e8b8 JE 0x94e8e9 */
    c->eip = 0x94e8b8u; recomp_jump(c, 0x94e8bau); return;
}
__attribute__((noinline)) void fn_0094e8ba(X86 *RECOMP_CTX c) {
    {   /* 0094e8ba ADD EDI,0x4 */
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
    c->r[1] = c->r[1];  /* 0094e8bd LEA ECX,dword ptr [ECX] */
    c->eip = 0x94e8bdu; recomp_jump(c, 0x94e8c0u); return;
}
__attribute__((noinline)) void fn_0094e8c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0094e8c0 MOV EAX,dword ptr [EDI] */
    {   /* 0094e8c2 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x94e8c4u; recomp_jump(c, 0x94e8cfu); return; }  /* 0094e8c4 JE 0x94e8cf */
    c->eip = 0x94e8c4u; recomp_jump(c, 0x94e8c6u); return;
}
__attribute__((noinline)) void fn_0094e8c6(X86 *RECOMP_CTX c) {
    {   /* 0094e8c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e8c7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e8ccu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94e8c7u; recomp_jump(c, 0x94e8ccu); return;
}
__attribute__((noinline)) void fn_0094e8cc(X86 *RECOMP_CTX c) {
    {   /* 0094e8cc ADD ESP,0x4 */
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
    c->eip = 0x94e8ccu; recomp_jump(c, 0x94e8cfu); return;
}
__attribute__((noinline)) void fn_0094e8cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0094e8cf MOV EAX,dword ptr [ESP + 0x54] */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0094e8d3 MOV dword ptr [EDI],ESI */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[6]));  /* 0094e8d5 MOV dword ptr [EDI + 0x4],ESI */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0094e8d8 MOV dword ptr [EDI + 0x8],ESI */
    {   /* 0094e8db ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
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
    c->r[1] = (c->r[7] + 0xfffffffcu);  /* 0094e8de LEA ECX,dword ptr [EDI + -0x4] */
    {   /* 0094e8e1 CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x94e8e3u; recomp_jump(c, 0x94e8c0u); return; }  /* 0094e8e3 JNE 0x94e8c0 */
    c->eip = 0x94e8e3u; recomp_jump(c, 0x94e8e5u); return;
}
__attribute__((noinline)) void fn_0094e8e5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x50u));  /* 0094e8e5 MOV EDI,dword ptr [ESP + 0x50] */
    c->eip = 0x94e8e5u; recomp_jump(c, 0x94e8e9u); return;
}
__attribute__((noinline)) void fn_0094e8e9(X86 *RECOMP_CTX c) {
    {   /* 0094e8e9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e8ea CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e8efu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94e8eau; recomp_jump(c, 0x94e8efu); return;
}
__attribute__((noinline)) void fn_0094e8ef(X86 *RECOMP_CTX c) {
    {   /* 0094e8ef ADD ESP,0x4 */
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
    c->eip = 0x94e8efu; recomp_jump(c, 0x94e8f2u); return;
}
__attribute__((noinline)) void fn_0094e8f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 0094e8f2 MOV EAX,dword ptr [ESP + 0x64] */
    {   /* 0094e8f6 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x94e8f8u; recomp_jump(c, 0x94e903u); return; }  /* 0094e8f8 JE 0x94e903 */
    c->eip = 0x94e8f8u; recomp_jump(c, 0x94e8fau); return;
}
__attribute__((noinline)) void fn_0094e8fa(X86 *RECOMP_CTX c) {
    {   /* 0094e8fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e8fb CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e900u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94e8fbu; recomp_jump(c, 0x94e900u); return;
}
__attribute__((noinline)) void fn_0094e900(X86 *RECOMP_CTX c) {
    {   /* 0094e900 ADD ESP,0x4 */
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
    c->eip = 0x94e900u; recomp_jump(c, 0x94e903u); return;
}
__attribute__((noinline)) void fn_0094e903(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xf4u));  /* 0094e903 MOV EAX,dword ptr [ESP + 0xf4] */
    {   /* 0094e90a CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x94e90cu; recomp_jump(c, 0x94e917u); return; }  /* 0094e90c JE 0x94e917 */
    c->eip = 0x94e90cu; recomp_jump(c, 0x94e90eu); return;
}
__attribute__((noinline)) void fn_0094e90e(X86 *RECOMP_CTX c) {
    {   /* 0094e90e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e90f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e914u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94e90fu; recomp_jump(c, 0x94e914u); return;
}
__attribute__((noinline)) void fn_0094e914(X86 *RECOMP_CTX c) {
    {   /* 0094e914 ADD ESP,0x4 */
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
    c->eip = 0x94e914u; recomp_jump(c, 0x94e917u); return;
}
__attribute__((noinline)) void fn_0094e917(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xe0u));  /* 0094e917 MOV EAX,dword ptr [ESP + 0xe0] */
    {   /* 0094e91e CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x94e920u; recomp_jump(c, 0x94e92bu); return; }  /* 0094e920 JE 0x94e92b */
    c->eip = 0x94e920u; recomp_jump(c, 0x94e922u); return;
}
__attribute__((noinline)) void fn_0094e922(X86 *RECOMP_CTX c) {
    {   /* 0094e922 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e923 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e928u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94e923u; recomp_jump(c, 0x94e928u); return;
}
__attribute__((noinline)) void fn_0094e928(X86 *RECOMP_CTX c) {
    {   /* 0094e928 ADD ESP,0x4 */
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
    c->eip = 0x94e928u; recomp_jump(c, 0x94e92bu); return;
}
__attribute__((noinline)) void fn_0094e92b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x140u));  /* 0094e92b MOV ECX,dword ptr [ESP + 0x140] */
    {   /* 0094e932 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094e933 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094e934 MOV dword ptr FS:[0x0],ECX */
    {   /* 0094e93b ADD ESP,0x144 */
        uint32_t a_ = c->r[4], b_ = 0x144u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094e941 RET 0x4 */
}
__attribute__((noinline)) void fn_0094e950(X86 *RECOMP_CTX c) {
    {   /* 0094e950 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0094e951 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0094e955 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e956 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0094e957 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0094e959 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0094e95c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94e95eu; recomp_jump(c, 0x94e97cu); return; }  /* 0094e95e JE 0x94e97c */
    c->eip = 0x94e95eu; recomp_jump(c, 0x94e960u); return;
}
__attribute__((noinline)) void fn_0094e960(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0094e960 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0094e963 SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094e965 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094e96a IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094e96c SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094e96f MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094e971 SHR EAX,0x1f */
    {   /* 0094e974 ADD EAX,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0094e976 MOV dword ptr [ESP + 0x14],EAX */
    if (!c->eflags_zf) { c->eip = 0x94e97au; recomp_jump(c, 0x94e980u); return; }  /* 0094e97a JNE 0x94e980 */
    c->eip = 0x94e97au; recomp_jump(c, 0x94e97cu); return;
}
__attribute__((noinline)) void fn_0094e97c(X86 *RECOMP_CTX c) {
    {   /* 0094e97c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94e97eu; recomp_jump(c, 0x94e995u); return;  /* 0094e97e JMP 0x94e995 */
}
__attribute__((noinline)) void fn_0094e980(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0094e980 MOV ECX,EBX */
    {   /* 0094e982 SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094e984 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094e989 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094e98b SAR EDX,0x3 */
    c->r[6] = c->r[2];  /* 0094e98e MOV ESI,EDX */
    c->r[6] = shr32_f(c, c->r[6], 0x1fu);  /* 0094e990 SHR ESI,0x1f */
    {   /* 0094e993 ADD ESI,EDX */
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
    c->eip = 0x94e993u; recomp_jump(c, 0x94e995u); return;
}
__attribute__((noinline)) void fn_0094e995(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0094e995 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0094e999 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e99a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094e99c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094e99d MOV ECX,EDI */
    {   /* 0094e99f CALL 0x94d8b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e9a4u);
        recomp_call(c, 0x94d8b0u);
    }
    c->eip = 0x94e99fu; recomp_jump(c, 0x94e9a4u); return;
}
__attribute__((noinline)) void fn_0094e9a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0094e9a4 MOV EAX,dword ptr [EDI + 0x4] */
    c->r[2] = (c->r[6] + c->r[6] * 2u);  /* 0094e9a7 LEA EDX,dword ptr [ESI + ESI*0x2] */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0094e9aa SHL EDX,0x4 */
    {   /* 0094e9ad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094e9ae ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0094e9b0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0094e9b4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0094e9b5 MOV dword ptr [EAX],EDX */
    {   /* 0094e9b7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0094e9b8 RET 0xc */
}
__attribute__((noinline)) void fn_0094e9c0(X86 *RECOMP_CTX c) {
    {   /* 0094e9c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0094e9c1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0094e9c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0094e9c6 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0094e9ca CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x94e9ccu; recomp_jump(c, 0x94e9e3u); return; }  /* 0094e9cc JE 0x94e9e3 */
    c->eip = 0x94e9ccu; recomp_jump(c, 0x94e9ceu); return;
}
__attribute__((noinline)) void fn_0094e9ce(X86 *RECOMP_CTX c) {
    {   /* 0094e9ce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0094e9cf MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x94e9cfu; recomp_jump(c, 0x94e9d3u); return;
}
__attribute__((noinline)) void fn_0094e9d3(X86 *RECOMP_CTX c) {
    {   /* 0094e9d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094e9d4 MOV ECX,ESI */
    {   /* 0094e9d6 CALL 0x94dbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94e9dbu);
        recomp_call(c, 0x94dbe0u);
    }
    c->eip = 0x94e9d6u; recomp_jump(c, 0x94e9dbu); return;
}
__attribute__((noinline)) void fn_0094e9db(X86 *RECOMP_CTX c) {
    {   /* 0094e9db ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 0094e9de CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x94e9e0u; recomp_jump(c, 0x94e9d3u); return; }  /* 0094e9e0 JNE 0x94e9d3 */
    c->eip = 0x94e9e0u; recomp_jump(c, 0x94e9e2u); return;
}
__attribute__((noinline)) void fn_0094e9e2(X86 *RECOMP_CTX c) {
    {   /* 0094e9e2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x94e9e2u; recomp_jump(c, 0x94e9e3u); return;
}
__attribute__((noinline)) void fn_0094e9e3(X86 *RECOMP_CTX c) {
    {   /* 0094e9e3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094e9e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094e9e5 RET */
}
__attribute__((noinline)) void fn_0094e9f0(X86 *RECOMP_CTX c) {
    {   /* 0094e9f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094e9f1 MOV ESI,ECX */
    {   /* 0094e9f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0094e9f4 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0094e9f7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94e9f9u; recomp_jump(c, 0x94e9ffu); return; }  /* 0094e9f9 JNE 0x94e9ff */
    c->eip = 0x94e9f9u; recomp_jump(c, 0x94e9fbu); return;
}
__attribute__((noinline)) void fn_0094e9fb(X86 *RECOMP_CTX c) {
    {   /* 0094e9fb XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94e9fdu; recomp_jump(c, 0x94ea15u); return;  /* 0094e9fd JMP 0x94ea15 */
}
__attribute__((noinline)) void fn_0094e9ff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094e9ff MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094ea02 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094ea04 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094ea09 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094ea0b SAR EDX,0x3 */
    c->r[1] = c->r[2];  /* 0094ea0e MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0094ea10 SHR ECX,0x1f */
    {   /* 0094ea13 ADD ECX,EDX */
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
    c->eip = 0x94ea13u; recomp_jump(c, 0x94ea15u); return;
}
__attribute__((noinline)) void fn_0094ea15(X86 *RECOMP_CTX c) {
    {   /* 0094ea15 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94ea17u; recomp_jump(c, 0x94ea57u); return; }  /* 0094ea17 JE 0x94ea57 */
    c->eip = 0x94ea17u; recomp_jump(c, 0x94ea19u); return;
}
__attribute__((noinline)) void fn_0094ea19(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0094ea19 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0094ea1c SUB EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094ea1e MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094ea23 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094ea25 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094ea28 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094ea2a SHR EAX,0x1f */
    {   /* 0094ea2d ADD EAX,EDX */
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
    {   /* 0094ea2f CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94ea31u; recomp_jump(c, 0x94ea57u); return; }  /* 0094ea31 JAE 0x94ea57 */
    c->eip = 0x94ea31u; recomp_jump(c, 0x94ea33u); return;
}
__attribute__((noinline)) void fn_0094ea33(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0094ea33 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0094ea37 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0094ea3b MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0094ea3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ea3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ea40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ea41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ea43 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ea44 CALL 0x94ca10 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ea49u);
        recomp_call(c, 0x94ca10u);
    }
    c->eip = 0x94ea44u; recomp_jump(c, 0x94ea49u); return;
}
__attribute__((noinline)) void fn_0094ea49(X86 *RECOMP_CTX c) {
    {   /* 0094ea49 ADD ESP,0x14 */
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
    {   /* 0094ea4c ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094ea4f MOV dword ptr [ESI + 0x8],EDI */
    {   /* 0094ea52 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094ea53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094ea54 RET 0x4 */
}
__attribute__((noinline)) void fn_0094ea57(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0094ea57 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ea5b MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094ea5e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ea5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0094ea60 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0094ea64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094ea65 MOV ECX,ESI */
    {   /* 0094ea67 CALL 0x94e950 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ea6cu);
        recomp_call(c, 0x94e950u);
    }
    c->eip = 0x94ea67u; recomp_jump(c, 0x94ea6cu); return;
}
__attribute__((noinline)) void fn_0094ea6c(X86 *RECOMP_CTX c) {
    {   /* 0094ea6c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094ea6d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094ea6e RET 0x4 */
}
__attribute__((noinline)) void fn_0094ea80(X86 *RECOMP_CTX c) {
    {   /* 0094ea80 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0094ea81 MOV EBP,ESP */
    {   /* 0094ea83 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ea85 PUSH 0x997231 */
        uint32_t v_ = 0x997231u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094ea8a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094ea90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094ea91 MOV dword ptr FS:[0x0],ESP */
    {   /* 0094ea98 SUB ESP,0x8 */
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
    {   /* 0094ea9b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ea9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 0094ea9d MOV ESI,dword ptr [EBP + 0x10] */
    {   /* 0094eaa0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0094eaa1 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0094eaa4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0094eaa6 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0094eaa9 MOV dword ptr [EBP + -0x14],ESI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0094eaac MOV dword ptr [EBP + -0x4],EBX */
    ;  /* 0094eaaf NOP */
    c->eip = 0x94eaafu; recomp_jump(c, 0x94eab0u); return;
}
__attribute__((noinline)) void fn_0094eab0(X86 *RECOMP_CTX c) {
    {   /* 0094eab0 CMP EDI,dword ptr [EBP + 0xc] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[5] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94eab3u; recomp_jump(c, 0x94eaf7u); return; }  /* 0094eab3 JE 0x94eaf7 */
    c->eip = 0x94eab3u; recomp_jump(c, 0x94eab5u); return;
}
__attribute__((noinline)) void fn_0094eab5(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[6]));  /* 0094eab5 MOV dword ptr [EBP + 0x8],ESI */
    {   /* 0094eab8 CMP ESI,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0094eaba MOV byte ptr [EBP + -0x4],0x1 */
    if (c->eflags_zf) { c->eip = 0x94eabeu; recomp_jump(c, 0x94eac8u); return; }  /* 0094eabe JE 0x94eac8 */
    c->eip = 0x94eabeu; recomp_jump(c, 0x94eac0u); return;
}
__attribute__((noinline)) void fn_0094eac0(X86 *RECOMP_CTX c) {
    {   /* 0094eac0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094eac1 MOV ECX,ESI */
    {   /* 0094eac3 CALL 0x94d340 */
        c->r[4] -= 4; wr32(c->r[4], 0x94eac8u);
        recomp_call(c, 0x94d340u);
    }
    c->eip = 0x94eac3u; recomp_jump(c, 0x94eac8u); return;
}
__attribute__((noinline)) void fn_0094eac8(X86 *RECOMP_CTX c) {
    {   /* 0094eac8 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0094eacb MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[6]));  /* 0094eace MOV dword ptr [EBP + 0x10],ESI */
    {   /* 0094ead1 ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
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
    c->eip = 0x94ead4u; recomp_jump(c, 0x94eab0u); return;  /* 0094ead4 JMP 0x94eab0 */
}
__attribute__((noinline)) void fn_0094eaf7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0094eaf7 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0094eafa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0094eafb MOV EAX,ESI */
    {   /* 0094eafd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094eafe MOV dword ptr FS:[0x0],ECX */
    {   /* 0094eb05 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0094eb06 MOV ESP,EBP */
    {   /* 0094eb08 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094eb09 RET */
}
__attribute__((noinline)) void fn_0094eb10(X86 *RECOMP_CTX c) {
    {   /* 0094eb10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eb12 PUSH 0x997248 */
        uint32_t v_ = 0x997248u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094eb17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094eb1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094eb1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0094eb25 SUB ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    {   /* 0094eb28 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0094eb2a MOV dword ptr [ESP + 0x4],EAX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0094eb2e MOV dword ptr [ESP + 0x8],EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0094eb32 MOV dword ptr [ESP + 0xc],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0094eb36 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0094eb3a MOV dword ptr [ESP + 0x14],EAX */
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 0094eb3e MOV byte ptr [ESP + 0x18],AL */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0094eb42 MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0094eb46 MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0094eb4a MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0094eb4e MOV dword ptr [ESP + 0x28],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0094eb52 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0094eb56 MOV dword ptr [ESP + 0x38],EAX */
    c->r[0] = c->r[4];  /* 0094eb5a LEA EAX,dword ptr [ESP] */
    {   /* 0094eb5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eb5e ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    {   /* 0094eb61 CALL 0x94e9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94eb66u);
        recomp_call(c, 0x94e9f0u);
    }
    c->eip = 0x94eb61u; recomp_jump(c, 0x94eb66u); return;
}
__attribute__((noinline)) void fn_0094eb66(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0094eb66 MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094eb6a MOV dword ptr FS:[0x0],ECX */
    {   /* 0094eb71 ADD ESP,0x3c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094eb74 RET */
}
__attribute__((noinline)) void fn_0094eb80(X86 *RECOMP_CTX c) {
    {   /* 0094eb80 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0094eb81 MOV EBP,ESP */
    {   /* 0094eb83 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eb85 PUSH 0x997271 */
        uint32_t v_ = 0x997271u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094eb8a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094eb90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094eb91 MOV dword ptr FS:[0x0],ESP */
    {   /* 0094eb98 SUB ESP,0x8 */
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
    {   /* 0094eb9b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eb9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0094eb9d MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0094eba0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0094eba1 MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 0094eba4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0094eba6 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0094eba9 MOV dword ptr [EBP + -0x14],ESI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0094ebac MOV dword ptr [EBP + -0x4],EBX */
    ;  /* 0094ebaf NOP */
    c->eip = 0x94ebafu; recomp_jump(c, 0x94ebb0u); return;
}
__attribute__((noinline)) void fn_0094ebb0(X86 *RECOMP_CTX c) {
    {   /* 0094ebb0 CMP EDI,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x94ebb2u; recomp_jump(c, 0x94ebf7u); return; }  /* 0094ebb2 JBE 0x94ebf7 */
    c->eip = 0x94ebb2u; recomp_jump(c, 0x94ebb4u); return;
}
__attribute__((noinline)) void fn_0094ebb4(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[6]));  /* 0094ebb4 MOV dword ptr [EBP + 0xc],ESI */
    {   /* 0094ebb7 CMP ESI,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0094ebb9 MOV byte ptr [EBP + -0x4],0x1 */
    if (c->eflags_zf) { c->eip = 0x94ebbdu; recomp_jump(c, 0x94ebcau); return; }  /* 0094ebbd JE 0x94ebca */
    c->eip = 0x94ebbdu; recomp_jump(c, 0x94ebbfu); return;
}
__attribute__((noinline)) void fn_0094ebbf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0094ebbf MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0094ebc2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094ebc3 MOV ECX,ESI */
    {   /* 0094ebc5 CALL 0x94d340 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ebcau);
        recomp_call(c, 0x94d340u);
    }
    c->eip = 0x94ebc5u; recomp_jump(c, 0x94ebcau); return;
}
__attribute__((noinline)) void fn_0094ebca(X86 *RECOMP_CTX c) {
    {   /* 0094ebca DEC EDI */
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
    {   /* 0094ebcb ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0094ebce MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[6]));  /* 0094ebd1 MOV dword ptr [EBP + 0x8],ESI */
    c->eip = 0x94ebd4u; recomp_jump(c, 0x94ebb0u); return;  /* 0094ebd4 JMP 0x94ebb0 */
}
__attribute__((noinline)) void fn_0094ebf7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0094ebf7 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0094ebfa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094ebfb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094ebfc MOV dword ptr FS:[0x0],ECX */
    {   /* 0094ec03 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0094ec04 MOV ESP,EBP */
    {   /* 0094ec06 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094ec07 RET */
}
__attribute__((noinline)) void fn_0094ec10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0094ec10 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0094ec14 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 0094ec15 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 0094ec19 CMP EDI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x94ec1bu; recomp_jump(c, 0x94ec61u); return; }  /* 0094ec1b JE 0x94ec61 */
    c->eip = 0x94ec1bu; recomp_jump(c, 0x94ec1du); return;
}
__attribute__((noinline)) void fn_0094ec1d(X86 *RECOMP_CTX c) {
    {   /* 0094ec1d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ec1e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ec1f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ec20 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94ec20u; recomp_jump(c, 0x94ec22u); return;
}
__attribute__((noinline)) void fn_0094ec22(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0094ec22 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0094ec25 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x94ec27u; recomp_jump(c, 0x94ec4au); return; }  /* 0094ec27 JE 0x94ec4a */
    c->eip = 0x94ec27u; recomp_jump(c, 0x94ec29u); return;
}
__attribute__((noinline)) void fn_0094ec29(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x8u));  /* 0094ec29 MOV EBX,dword ptr [EDI + 0x8] */
    {   /* 0094ec2c CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x94ec2eu; recomp_jump(c, 0x94ec3eu); return; }  /* 0094ec2e JE 0x94ec3e */
    c->eip = 0x94ec2eu; recomp_jump(c, 0x94ec30u); return;
}
__attribute__((noinline)) void fn_0094ec30(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ec30 MOV ECX,ESI */
    {   /* 0094ec32 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ec37u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x94ec32u; recomp_jump(c, 0x94ec37u); return;
}
__attribute__((noinline)) void fn_0094ec37(X86 *RECOMP_CTX c) {
    {   /* 0094ec37 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0094ec3a CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x94ec3cu; recomp_jump(c, 0x94ec30u); return; }  /* 0094ec3c JNE 0x94ec30 */
    c->eip = 0x94ec3cu; recomp_jump(c, 0x94ec3eu); return;
}
__attribute__((noinline)) void fn_0094ec3e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0094ec3e MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0094ec41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ec42 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ec47u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94ec42u; recomp_jump(c, 0x94ec47u); return;
}
__attribute__((noinline)) void fn_0094ec47(X86 *RECOMP_CTX c) {
    {   /* 0094ec47 ADD ESP,0x4 */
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
    c->eip = 0x94ec47u; recomp_jump(c, 0x94ec4au); return;
}
__attribute__((noinline)) void fn_0094ec4a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0094ec4a MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 0094ec4e MOV dword ptr [EDI + 0x4],EBP */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[5]));  /* 0094ec51 MOV dword ptr [EDI + 0x8],EBP */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[5]));  /* 0094ec54 MOV dword ptr [EDI + 0xc],EBP */
    {   /* 0094ec57 ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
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
    {   /* 0094ec5a CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x94ec5cu; recomp_jump(c, 0x94ec22u); return; }  /* 0094ec5c JNE 0x94ec22 */
    c->eip = 0x94ec5cu; recomp_jump(c, 0x94ec5eu); return;
}
__attribute__((noinline)) void fn_0094ec5e(X86 *RECOMP_CTX c) {
    {   /* 0094ec5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094ec5f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0094ec60 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x94ec60u; recomp_jump(c, 0x94ec61u); return;
}
__attribute__((noinline)) void fn_0094ec61(X86 *RECOMP_CTX c) {
    {   /* 0094ec61 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094ec62 RET */
}
__attribute__((noinline)) void fn_0094ec70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0094ec70 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0094ec74 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0094ec75 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0094ec79 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0094ec7a MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0094ec7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ec7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0094ec80 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0094ec84 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ec85 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ec86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ec87 CALL 0x94eb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ec8cu);
        recomp_call(c, 0x94eb80u);
    }
    c->eip = 0x94ec87u; recomp_jump(c, 0x94ec8cu); return;
}
__attribute__((noinline)) void fn_0094ec8c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0094ec8c MOV EAX,ESI */
    {   /* 0094ec8e ADD ESP,0x14 */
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
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0094ec91 SHL EAX,0x4 */
    {   /* 0094ec94 ADD EAX,EDI */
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
    {   /* 0094ec96 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094ec97 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0094ec98 RET 0xc */
}
__attribute__((noinline)) void fn_0094ecc0(X86 *RECOMP_CTX c) {
    {   /* 0094ecc0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0094ecc1 MOV EBP,ESP */
    {   /* 0094ecc3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ecc5 PUSH 0x997288 */
        uint32_t v_ = 0x997288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094ecca MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094ecd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094ecd1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0094ecd8 SUB ESP,0x1c */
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
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0094ecdb MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0094ecde PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ecdf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ece0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094ece1 MOV ESI,ECX */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0094ece3 MOV dword ptr [EBP + -0x10],ESP */
    {   /* 0094ece6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0094ece7 LEA ECX,dword ptr [EBP + -0x28] */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0094ecea MOV dword ptr [EBP + -0x14],ESI */
    {   /* 0094eced CALL 0x94d340 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ecf2u);
        recomp_call(c, 0x94d340u);
    }
    c->eip = 0x94ecedu; recomp_jump(c, 0x94ecf2u); return;
}
__attribute__((noinline)) void fn_0094ecf2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0094ecf2 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0094ecf5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094ecf7 CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 0094ecf9 MOV dword ptr [EBP + -0x4],ECX */
    if (!c->eflags_zf) { c->eip = 0x94ecfcu; recomp_jump(c, 0x94ed02u); return; }  /* 0094ecfc JNE 0x94ed02 */
    c->eip = 0x94ecfcu; recomp_jump(c, 0x94ecfeu); return;
}
__attribute__((noinline)) void fn_0094ecfe(X86 *RECOMP_CTX c) {
    {   /* 0094ecfe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94ed00u; recomp_jump(c, 0x94ed0au); return;  /* 0094ed00 JMP 0x94ed0a */
}
__attribute__((noinline)) void fn_0094ed02(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0094ed02 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0094ed05 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094ed07 SAR EAX,0x4 */
    c->eip = 0x94ed07u; recomp_jump(c, 0x94ed0au); return;
}
__attribute__((noinline)) void fn_0094ed0a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0094ed0a MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 0094ed0d CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94ed0fu; recomp_jump(c, 0x94ef35u); return; }  /* 0094ed0f JE 0x94ef35 */
    c->eip = 0x94ed0fu; recomp_jump(c, 0x94ed15u); return;
}
__attribute__((noinline)) void fn_0094ed15(X86 *RECOMP_CTX c) {
    {   /* 0094ed15 CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94ed17u; recomp_jump(c, 0x94ed21u); return; }  /* 0094ed17 JE 0x94ed21 */
    c->eip = 0x94ed17u; recomp_jump(c, 0x94ed19u); return;
}
__attribute__((noinline)) void fn_0094ed19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094ed19 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094ed1c SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[1] = sar32_f(c, c->r[1], 0x4u);  /* 0094ed1e SAR ECX,0x4 */
    c->eip = 0x94ed1eu; recomp_jump(c, 0x94ed21u); return;
}
__attribute__((noinline)) void fn_0094ed21(X86 *RECOMP_CTX c) {
    c->r[3] = 0xfffffffu;  /* 0094ed21 MOV EBX,0xfffffff */
    {   /* 0094ed26 SUB EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094ed28 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94ed2au; recomp_jump(c, 0x94ed33u); return; }  /* 0094ed2a JAE 0x94ed33 */
    c->eip = 0x94ed2au; recomp_jump(c, 0x94ed2cu); return;
}
__attribute__((noinline)) void fn_0094ed2c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ed2c MOV ECX,ESI */
    {   /* 0094ed2e CALL 0x9498b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ed33u);
        recomp_call(c, 0x9498b0u);
    }
    c->eip = 0x94ed2eu; recomp_jump(c, 0x94ed33u); return;
}
__attribute__((noinline)) void fn_0094ed33(X86 *RECOMP_CTX c) {
    {   /* 0094ed33 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94ed35u; recomp_jump(c, 0x94ed3bu); return; }  /* 0094ed35 JNE 0x94ed3b */
    c->eip = 0x94ed35u; recomp_jump(c, 0x94ed37u); return;
}
__attribute__((noinline)) void fn_0094ed37(X86 *RECOMP_CTX c) {
    {   /* 0094ed37 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94ed39u; recomp_jump(c, 0x94ed43u); return;  /* 0094ed39 JMP 0x94ed43 */
}
__attribute__((noinline)) void fn_0094ed3b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094ed3b MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094ed3e SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[1] = sar32_f(c, c->r[1], 0x4u);  /* 0094ed40 SAR ECX,0x4 */
    c->eip = 0x94ed40u; recomp_jump(c, 0x94ed43u); return;
}
__attribute__((noinline)) void fn_0094ed43(X86 *RECOMP_CTX c) {
    {   /* 0094ed43 ADD ECX,EDI */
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
    {   /* 0094ed45 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x94ed47u; recomp_jump(c, 0x94ee5fu); return; }  /* 0094ed47 JAE 0x94ee5f */
    c->eip = 0x94ed47u; recomp_jump(c, 0x94ed4du); return;
}
__attribute__((noinline)) void fn_0094ed4d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0094ed4d MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 0094ed4f SHR ECX,0x1 */
    c->r[3] = 0xfffffffu;  /* 0094ed51 MOV EBX,0xfffffff */
    {   /* 0094ed56 SUB EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094ed58 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94ed5au; recomp_jump(c, 0x94ed60u); return; }  /* 0094ed5a JAE 0x94ed60 */
    c->eip = 0x94ed5au; recomp_jump(c, 0x94ed5cu); return;
}
__attribute__((noinline)) void fn_0094ed5c(X86 *RECOMP_CTX c) {
    {   /* 0094ed5c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94ed5eu; recomp_jump(c, 0x94ed62u); return;  /* 0094ed5e JMP 0x94ed62 */
}
__attribute__((noinline)) void fn_0094ed60(X86 *RECOMP_CTX c) {
    {   /* 0094ed60 ADD EAX,ECX */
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
    c->eip = 0x94ed60u; recomp_jump(c, 0x94ed62u); return;
}
__attribute__((noinline)) void fn_0094ed62(X86 *RECOMP_CTX c) {
    {   /* 0094ed62 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94ed64u; recomp_jump(c, 0x94ed6au); return; }  /* 0094ed64 JNE 0x94ed6a */
    c->eip = 0x94ed64u; recomp_jump(c, 0x94ed66u); return;
}
__attribute__((noinline)) void fn_0094ed66(X86 *RECOMP_CTX c) {
    {   /* 0094ed66 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94ed68u; recomp_jump(c, 0x94ed72u); return;  /* 0094ed68 JMP 0x94ed72 */
}
__attribute__((noinline)) void fn_0094ed6a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094ed6a MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094ed6d SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[1] = sar32_f(c, c->r[1], 0x4u);  /* 0094ed6f SAR ECX,0x4 */
    c->eip = 0x94ed6fu; recomp_jump(c, 0x94ed72u); return;
}
__attribute__((noinline)) void fn_0094ed72(X86 *RECOMP_CTX c) {
    {   /* 0094ed72 ADD ECX,EDI */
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
    {   /* 0094ed74 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x94ed76u; recomp_jump(c, 0x94ed8au); return; }  /* 0094ed76 JAE 0x94ed8a */
    c->eip = 0x94ed76u; recomp_jump(c, 0x94ed78u); return;
}
__attribute__((noinline)) void fn_0094ed78(X86 *RECOMP_CTX c) {
    {   /* 0094ed78 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94ed7au; recomp_jump(c, 0x94ed80u); return; }  /* 0094ed7a JNE 0x94ed80 */
    c->eip = 0x94ed7au; recomp_jump(c, 0x94ed7cu); return;
}
__attribute__((noinline)) void fn_0094ed7c(X86 *RECOMP_CTX c) {
    {   /* 0094ed7c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94ed7eu; recomp_jump(c, 0x94ed88u); return;  /* 0094ed7e JMP 0x94ed88 */
}
__attribute__((noinline)) void fn_0094ed80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ed80 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094ed83 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094ed85 SAR EAX,0x4 */
    c->eip = 0x94ed85u; recomp_jump(c, 0x94ed88u); return;
}
__attribute__((noinline)) void fn_0094ed88(X86 *RECOMP_CTX c) {
    {   /* 0094ed88 ADD EAX,EDI */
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
    c->eip = 0x94ed88u; recomp_jump(c, 0x94ed8au); return;
}
__attribute__((noinline)) void fn_0094ed8a(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0094ed8a SHL EAX,0x4 */
    {   /* 0094ed8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0094ed8e MOV dword ptr [EBP + 0x10],EAX */
    {   /* 0094ed91 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ed96u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x94ed91u; recomp_jump(c, 0x94ed96u); return;
}
__attribute__((noinline)) void fn_0094ed96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0094ed96 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094ed99 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094ed9c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0094ed9d MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094ed9f MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094eda2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eda3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eda4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eda5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[3]));  /* 0094eda6 MOV dword ptr [EBP + -0x18],EBX */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[3]));  /* 0094eda9 MOV dword ptr [EBP + 0xc],EBX */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0094edac MOV byte ptr [EBP + -0x4],0x1 */
    {   /* 0094edb0 CALL 0x94ea80 */
        c->r[4] -= 4; wr32(c->r[4], 0x94edb5u);
        recomp_call(c, 0x94ea80u);
    }
    c->eip = 0x94edb0u; recomp_jump(c, 0x94edb5u); return;
}
__attribute__((noinline)) void fn_0094edb5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0094edb5 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0094edb8 ADD ESP,0x18 */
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
    {   /* 0094edbb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094edbc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0xffffffd8u);  /* 0094edbd LEA EDX,dword ptr [EBP + -0x28] */
    {   /* 0094edc0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094edc1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094edc2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0094edc3 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0094edc6 CALL 0x94eb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x94edcbu);
        recomp_call(c, 0x94eb80u);
    }
    c->eip = 0x94edc6u; recomp_jump(c, 0x94edcbu); return;
}
__attribute__((noinline)) void fn_0094edcb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094edcb MOV EDX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0094edce MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 0094edd1 ADD ESP,0x14 */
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
    {   /* 0094edd4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[7];  /* 0094edd5 MOV EAX,EDI */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0094edd7 SHL EAX,0x4 */
    {   /* 0094edda ADD ECX,EAX */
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
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094eddc MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094eddf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ede0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ede1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0094ede2 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0094ede5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[1]));  /* 0094ede6 MOV dword ptr [EBP + 0xc],ECX */
    {   /* 0094ede9 CALL 0x94ea80 */
        c->r[4] -= 4; wr32(c->r[4], 0x94edeeu);
        recomp_call(c, 0x94ea80u);
    }
    c->eip = 0x94ede9u; recomp_jump(c, 0x94edeeu); return;
}
__attribute__((noinline)) void fn_0094edee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0094edee MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0094edf1 ADD ESP,0x14 */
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
    {   /* 0094edf4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94edf6u; recomp_jump(c, 0x94edfcu); return; }  /* 0094edf6 JNE 0x94edfc */
    c->eip = 0x94edf6u; recomp_jump(c, 0x94edf8u); return;
}
__attribute__((noinline)) void fn_0094edf8(X86 *RECOMP_CTX c) {
    {   /* 0094edf8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94edfau; recomp_jump(c, 0x94ee04u); return;  /* 0094edfa JMP 0x94ee04 */
}
__attribute__((noinline)) void fn_0094edfc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094edfc MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094edff SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094ee01 SAR EAX,0x4 */
    c->eip = 0x94ee01u; recomp_jump(c, 0x94ee04u); return;
}
__attribute__((noinline)) void fn_0094ee04(X86 *RECOMP_CTX c) {
    {   /* 0094ee04 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0094ee06 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94ee08u; recomp_jump(c, 0x94ee25u); return; }  /* 0094ee08 JE 0x94ee25 */
    c->eip = 0x94ee08u; recomp_jump(c, 0x94ee0au); return;
}
__attribute__((noinline)) void fn_0094ee0a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094ee0a MOV EDX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ee0d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094ee10 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee12 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee13 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee14 CALL 0x94ec10 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ee19u);
        recomp_call(c, 0x94ec10u);
    }
    c->eip = 0x94ee14u; recomp_jump(c, 0x94ee19u); return;
}
__attribute__((noinline)) void fn_0094ee19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0094ee19 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0094ee1c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee1d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ee22u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94ee1du; recomp_jump(c, 0x94ee22u); return;
}
__attribute__((noinline)) void fn_0094ee22(X86 *RECOMP_CTX c) {
    {   /* 0094ee22 ADD ESP,0x14 */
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
    c->eip = 0x94ee22u; recomp_jump(c, 0x94ee25u); return;
}
__attribute__((noinline)) void fn_0094ee25(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0094ee25 MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0094ee28 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[7] = shl32_f(c, c->r[7], 0x4u);  /* 0094ee2a SHL EDI,0x4 */
    {   /* 0094ee2d ADD EDI,EBX */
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0094ee2f MOV dword ptr [ESI + 0xc],EDX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094ee32 MOV dword ptr [ESI + 0x8],EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0094ee35 MOV dword ptr [ESI + 0x4],EBX */
    c->eip = 0x94ee38u; recomp_jump(c, 0x94ef35u); return;  /* 0094ee38 JMP 0x94ef35 */
}
__attribute__((noinline)) void fn_0094ee5f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ee5f MOV EAX,dword ptr [ESI + 0x8] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0094ee62 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[1] = c->r[0];  /* 0094ee65 MOV ECX,EAX */
    {   /* 0094ee67 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[1] = sar32_f(c, c->r[1], 0x4u);  /* 0094ee69 SAR ECX,0x4 */
    {   /* 0094ee6c CMP ECX,EDI */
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
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[0]));  /* 0094ee6e MOV dword ptr [EBP + -0x18],EAX */
    if (!c->eflags_cf) { c->eip = 0x94ee71u; recomp_jump(c, 0x94eef7u); return; }  /* 0094ee71 JAE 0x94eef7 */
    c->eip = 0x94ee71u; recomp_jump(c, 0x94ee77u); return;
}
__attribute__((noinline)) void fn_0094ee77(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094ee77 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094ee7a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094ee7b MOV ECX,EDI */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0094ee7d SHL ECX,0x4 */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0094ee80 MOV dword ptr [EBP + 0x10],ECX */
    {   /* 0094ee83 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee84 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 0094ee86 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee88 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ee89 CALL 0x94ea80 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ee8eu);
        recomp_call(c, 0x94ea80u);
    }
    c->eip = 0x94ee89u; recomp_jump(c, 0x94ee8eu); return;
}
__attribute__((noinline)) void fn_0094ee8e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ee8e MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = c->r[0];  /* 0094ee91 MOV EDX,EAX */
    {   /* 0094ee93 ADD ESP,0x14 */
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
    {   /* 0094ee96 SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0094ee98 LEA ECX,dword ptr [EBP + -0x28] */
    {   /* 0094ee9b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0094ee9c SAR EDX,0x4 */
    {   /* 0094ee9f SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094eea1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eea2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094eea3 MOV ECX,ESI */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x3u));  /* 0094eea5 MOV byte ptr [EBP + -0x4],0x3 */
    {   /* 0094eea9 CALL 0x94ec70 */
        c->r[4] -= 4; wr32(c->r[4], 0x94eeaeu);
        recomp_call(c, 0x94ec70u);
    }
    c->eip = 0x94eea9u; recomp_jump(c, 0x94eeaeu); return;
}
__attribute__((noinline)) void fn_0094eeae(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0094eeae MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0094eeb1 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0094eeb4 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094eeb6 MOV dword ptr [ESI + 0x8],EDI */
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0094eeb9 LEA ECX,dword ptr [EBP + -0x28] */
    c->r[6] = c->r[7];  /* 0094eebc MOV ESI,EDI */
    {   /* 0094eebe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eebf SUB ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094eec1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094eec2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0094eec3 MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0094eeca CALL 0x94e9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94eecfu);
        recomp_call(c, 0x94e9c0u);
    }
    c->eip = 0x94eecau; recomp_jump(c, 0x94eecfu); return;
}
__attribute__((noinline)) void fn_0094eecf(X86 *RECOMP_CTX c) {
    {   /* 0094eecf ADD ESP,0xc */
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
    c->eip = 0x94eed2u; recomp_jump(c, 0x94ef35u); return;  /* 0094eed2 JMP 0x94ef35 */
}
__attribute__((noinline)) void fn_0094eef7(X86 *RECOMP_CTX c) {
    c->r[7] = shl32_f(c, c->r[7], 0x4u);  /* 0094eef7 SHL EDI,0x4 */
    c->r[1] = c->r[7];  /* 0094eefa MOV ECX,EDI */
    c->r[7] = c->r[0];  /* 0094eefc MOV EDI,EAX */
    {   /* 0094eefe SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0094ef00 MOV dword ptr [EBP + 0x10],ECX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0094ef03 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0094ef06 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef07 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef09 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef0a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef0b CALL 0x94ea80 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ef10u);
        recomp_call(c, 0x94ea80u);
    }
    c->eip = 0x94ef0bu; recomp_jump(c, 0x94ef10u); return;
}
__attribute__((noinline)) void fn_0094ef10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094ef10 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094ef13 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0094ef14 MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffe8u));  /* 0094ef17 MOV EAX,dword ptr [EBP + -0x18] */
    {   /* 0094ef1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef1b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef1c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef1d CALL 0x94dec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ef22u);
        recomp_call(c, 0x94dec0u);
    }
    c->eip = 0x94ef1du; recomp_jump(c, 0x94ef22u); return;
}
__attribute__((noinline)) void fn_0094ef22(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0094ef22 MOV EDX,dword ptr [EBP + 0x10] */
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0094ef25 LEA ECX,dword ptr [EBP + -0x28] */
    {   /* 0094ef28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef29 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 0094ef2b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef2d CALL 0x94e9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ef32u);
        recomp_call(c, 0x94e9c0u);
    }
    c->eip = 0x94ef2du; recomp_jump(c, 0x94ef32u); return;
}
__attribute__((noinline)) void fn_0094ef32(X86 *RECOMP_CTX c) {
    {   /* 0094ef32 ADD ESP,0x30 */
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
    c->eip = 0x94ef32u; recomp_jump(c, 0x94ef35u); return;
}
__attribute__((noinline)) void fn_0094ef35(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0094ef35 LEA ECX,dword ptr [EBP + -0x28] */
    {   /* 0094ef38 CALL 0x94d2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ef3du);
        recomp_call(c, 0x94d2c0u);
    }
    c->eip = 0x94ef38u; recomp_jump(c, 0x94ef3du); return;
}
__attribute__((noinline)) void fn_0094ef3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0094ef3d MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0094ef40 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094ef41 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094ef42 MOV dword ptr FS:[0x0],ECX */
    {   /* 0094ef49 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0094ef4a MOV ESP,EBP */
    {   /* 0094ef4c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0094ef4d RET 0xc */
}
__attribute__((noinline)) void fn_0094ef90(X86 *RECOMP_CTX c) {
    {   /* 0094ef90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ef92 PUSH 0x9972e5 */
        uint32_t v_ = 0x9972e5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094ef97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094ef9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094ef9e MOV dword ptr FS:[0x0],ESP */
    {   /* 0094efa5 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 0094efa8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094efa9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[3]));  /* 0094efab MOV dword ptr [ESP + 0x4],EBX */
    {   /* 0094efaf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094efb0 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0094efb2 MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0094efb4 MOV dword ptr [ESI + 0x4],EBX */
    {   /* 0094efb7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0094efb8 MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0094efbc MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0094efbf MOV dword ptr [ESI + 0x10],EBX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 0094efc2 MOV dword ptr [ESI + 0x14],EBX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 0094efc5 MOV dword ptr [ESP + 0x3c],EBX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 0094efc9 MOV dword ptr [ESI + 0x1c],EBX */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[3]));  /* 0094efcc MOV dword ptr [ESI + 0x20],EBX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 0094efcf MOV dword ptr [ESI + 0x24],EBX */
    wr32((c->r[6] + 0x28u), (uint32_t)(0x1u));  /* 0094efd2 MOV dword ptr [ESI + 0x28],0x1 */
    c->r[0] = 0x2u;  /* 0094efd9 MOV EAX,0x2 */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 0094efde MOV dword ptr [ESI + 0x2c],EAX */
    c->r[1] = 0x4u;  /* 0094efe1 MOV ECX,0x4 */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[1]));  /* 0094efe6 MOV dword ptr [ESI + 0x34],ECX */
    wr32((c->r[6] + 0x38u), (uint32_t)(0x1u));  /* 0094efe9 MOV dword ptr [ESI + 0x38],0x1 */
    wr8((c->r[6] + 0x3cu), (uint8_t)((uint8_t)c->r[3]));  /* 0094eff0 MOV byte ptr [ESI + 0x3c],BL */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 0094eff3 MOV dword ptr [ESI + 0x44],EBX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[3]));  /* 0094eff6 MOV dword ptr [ESI + 0x48],EBX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[3]));  /* 0094eff9 MOV dword ptr [ESI + 0x4c],EBX */
    {   /* 0094effc PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x40u), (uint8_t)((uint8_t)c->r[0]));  /* 0094effe MOV byte ptr [ESP + 0x40],AL */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[1]));  /* 0094f002 MOV dword ptr [ESI + 0x50],ECX */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x3f800000u));  /* 0094f005 MOV dword ptr [ESI + 0x54],0x3f800000 */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 0094f00c MOV dword ptr [ESI + 0x58],EBX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[3]));  /* 0094f00f MOV dword ptr [ESI + 0x5c],EBX */
    wr32((c->r[6] + 0x60u), (uint32_t)(0x3d4ccccdu));  /* 0094f012 MOV dword ptr [ESI + 0x60],0x3d4ccccd */
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[0]));  /* 0094f019 MOV dword ptr [ESI + 0x64],EAX */
    wr32((c->r[6] + 0x68u), (uint32_t)(0x1u));  /* 0094f01c MOV dword ptr [ESI + 0x68],0x1 */
    {   /* 0094f023 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f028u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x94f023u; recomp_jump(c, 0x94f028u); return;
}
__attribute__((noinline)) void fn_0094f028(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0094f028 MOV EDI,EAX */
    {   /* 0094f02a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0094f02d MOV dword ptr [ESP + 0x14],EDI */
    {   /* 0094f031 CMP EDI,EBX */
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
    wr8((c->r[4] + 0x3cu), (uint8_t)(0x3u));  /* 0094f033 MOV byte ptr [ESP + 0x3c],0x3 */
    if (c->eflags_zf) { c->eip = 0x94f038u; recomp_jump(c, 0x94f079u); return; }  /* 0094f038 JE 0x94f079 */
    c->eip = 0x94f038u; recomp_jump(c, 0x94f03au); return;
}
__attribute__((noinline)) void fn_0094f03a(X86 *RECOMP_CTX c) {
    {   /* 0094f03a PUSH 0x99 */
        uint32_t v_ = 0x99u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f03f PUSH 0xa60328 */
        uint32_t v_ = 0xa60328u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0094f044 LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0xfu));  /* 0094f048 MOV dword ptr [ESP + 0x38],0xf */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0094f050 MOV dword ptr [ESP + 0x34],EBX */
    wr8((c->r[4] + 0x24u), (uint8_t)((uint8_t)c->r[3]));  /* 0094f054 MOV byte ptr [ESP + 0x24],BL */
    {   /* 0094f058 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f05du);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x94f058u; recomp_jump(c, 0x94f05du); return;
}
__attribute__((noinline)) void fn_0094f05d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0094f05d LEA EAX,dword ptr [ESP + 0x18] */
    c->r[3] = 0x1u;  /* 0094f061 MOV EBX,0x1 */
    {   /* 0094f066 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094f067 MOV ECX,EDI */
    wr8((c->r[4] + 0x40u), (uint8_t)(0x4u));  /* 0094f069 MOV byte ptr [ESP + 0x40],0x4 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0094f06e MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0094f072 CALL 0x937720 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f077u);
        recomp_call(c, 0x937720u);
    }
    c->eip = 0x94f072u; recomp_jump(c, 0x94f077u); return;
}
__attribute__((noinline)) void fn_0094f077(X86 *RECOMP_CTX c) {
    c->eip = 0x94f077u; recomp_jump(c, 0x94f07bu); return;  /* 0094f077 JMP 0x94f07b */
}
__attribute__((noinline)) void fn_0094f079(X86 *RECOMP_CTX c) {
    {   /* 0094f079 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f079u; recomp_jump(c, 0x94f07bu); return;
}
__attribute__((noinline)) void fn_0094f07b(X86 *RECOMP_CTX c) {
    {   /* 0094f07b TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0094f07e MOV dword ptr [ESI + 0x30],EAX */
    if (c->eflags_zf) { c->eip = 0x94f081u; recomp_jump(c, 0x94f097u); return; }  /* 0094f081 JE 0x94f097 */
    c->eip = 0x94f081u; recomp_jump(c, 0x94f083u); return;
}
__attribute__((noinline)) void fn_0094f083(X86 *RECOMP_CTX c) {
    {   /* 0094f083 CMP dword ptr [ESP + 0x30],0x10 */
        uint32_t ad_ = (c->r[4] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x94f088u; recomp_jump(c, 0x94f097u); return; }  /* 0094f088 JB 0x94f097 */
    c->eip = 0x94f088u; recomp_jump(c, 0x94f08au); return;
}
__attribute__((noinline)) void fn_0094f08a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0094f08a MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0094f08e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f08f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f094u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94f08fu; recomp_jump(c, 0x94f094u); return;
}
__attribute__((noinline)) void fn_0094f094(X86 *RECOMP_CTX c) {
    {   /* 0094f094 ADD ESP,0x4 */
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
    c->eip = 0x94f094u; recomp_jump(c, 0x94f097u); return;
}
__attribute__((noinline)) void fn_0094f097(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0094f097 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0094f09b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0094f09c MOV EAX,ESI */
    {   /* 0094f09e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094f09f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094f0a0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0094f0a7 ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094f0aa RET */
}
__attribute__((noinline)) void fn_0094f0b0(X86 *RECOMP_CTX c) {
    {   /* 0094f0b0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f0b2 PUSH 0x997311 */
        uint32_t v_ = 0x997311u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094f0b7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094f0bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094f0be MOV dword ptr FS:[0x0],ESP */
    {   /* 0094f0c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f0c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f0c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f0c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0094f0c9 MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0094f0cb MOV dword ptr [ESP + 0xc],EDI */
    c->r[6] = rd32((c->r[7] + 0x30u));  /* 0094f0cf MOV ESI,dword ptr [EDI + 0x30] */
    {   /* 0094f0d2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094f0d4 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 0094f0d6 MOV dword ptr [ESP + 0x18],0x2 */
    if (c->eflags_zf) { c->eip = 0x94f0deu; recomp_jump(c, 0x94f0f0u); return; }  /* 0094f0de JE 0x94f0f0 */
    c->eip = 0x94f0deu; recomp_jump(c, 0x94f0e0u); return;
}
__attribute__((noinline)) void fn_0094f0e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094f0e0 MOV ECX,ESI */
    {   /* 0094f0e2 CALL 0x9357a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f0e7u);
        recomp_call(c, 0x9357a0u);
    }
    c->eip = 0x94f0e2u; recomp_jump(c, 0x94f0e7u); return;
}
__attribute__((noinline)) void fn_0094f0e7(X86 *RECOMP_CTX c) {
    {   /* 0094f0e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f0e8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f0edu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94f0e8u; recomp_jump(c, 0x94f0edu); return;
}
__attribute__((noinline)) void fn_0094f0ed(X86 *RECOMP_CTX c) {
    {   /* 0094f0ed ADD ESP,0x4 */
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
    c->eip = 0x94f0edu; recomp_jump(c, 0x94f0f0u); return;
}
__attribute__((noinline)) void fn_0094f0f0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x40u);  /* 0094f0f0 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[3]));  /* 0094f0f3 MOV dword ptr [EDI + 0x30],EBX */
    {   /* 0094f0f6 CALL 0x94a660 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f0fbu);
        recomp_call(c, 0x94a660u);
    }
    c->eip = 0x94f0f6u; recomp_jump(c, 0x94f0fbu); return;
}
__attribute__((noinline)) void fn_0094f0fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 0094f0fb MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 0094f0fe CMP EAX,EBX */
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
    c->r[6] = (c->r[7] + 0x18u);  /* 0094f100 LEA ESI,dword ptr [EDI + 0x18] */
    if (c->eflags_zf) { c->eip = 0x94f103u; recomp_jump(c, 0x94f121u); return; }  /* 0094f103 JE 0x94f121 */
    c->eip = 0x94f103u; recomp_jump(c, 0x94f105u); return;
}
__attribute__((noinline)) void fn_0094f105(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0094f105 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0094f109 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0094f10c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f10d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f10e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f10f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f110 CALL 0x94ec10 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f115u);
        recomp_call(c, 0x94ec10u);
    }
    c->eip = 0x94f110u; recomp_jump(c, 0x94f115u); return;
}
__attribute__((noinline)) void fn_0094f115(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f115 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094f118 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f119 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f11eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94f119u; recomp_jump(c, 0x94f11eu); return;
}
__attribute__((noinline)) void fn_0094f11e(X86 *RECOMP_CTX c) {
    {   /* 0094f11e ADD ESP,0x14 */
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
    c->eip = 0x94f11eu; recomp_jump(c, 0x94f121u); return;
}
__attribute__((noinline)) void fn_0094f121(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x8u);  /* 0094f121 LEA ECX,dword ptr [EDI + 0x8] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0094f124 MOV dword ptr [ESI + 0x4],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0094f127 MOV dword ptr [ESI + 0x8],EBX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0094f12a MOV dword ptr [ESI + 0xc],EBX */
    {   /* 0094f12d CALL 0x94d2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f132u);
        recomp_call(c, 0x94d2c0u);
    }
    c->eip = 0x94f12du; recomp_jump(c, 0x94f132u); return;
}
__attribute__((noinline)) void fn_0094f132(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0094f132 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0094f136 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094f137 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094f138 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094f139 MOV dword ptr FS:[0x0],ECX */
    {   /* 0094f140 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094f143 RET */
}
__attribute__((noinline)) void fn_0094f150(X86 *RECOMP_CTX c) {
    {   /* 0094f150 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f152 PUSH 0x997338 */
        uint32_t v_ = 0x997338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094f157 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094f15d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094f15e MOV dword ptr FS:[0x0],ESP */
    {   /* 0094f165 SUB ESP,0x3c */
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
    fpush(c, (double)rdf32(0xa60f94u));  /* 0094f168 FLD float ptr [0xa60f94] */
    {   /* 0094f16e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f16f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));  /* 0094f170 FST float ptr [ESP + 0xc] */
    {   /* 0094f174 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0094f175 MOV EBP,ECX */
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0094f177 MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0094f17a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f17b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0094f17d MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 0094f185 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f185u; recomp_jump(c, 0x94f187u); return;
}
__attribute__((noinline)) void fn_0094f187(X86 *RECOMP_CTX c) {
    {   /* 0094f187 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f189u; recomp_jump(c, 0x94f1ccu); return; }  /* 0094f189 JE 0x94f1cc */
    c->eip = 0x94f189u; recomp_jump(c, 0x94f18bu); return;
}
__attribute__((noinline)) void fn_0094f18b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0094f18b MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 0094f18e SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f190 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f195 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f197 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094f19a MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f19c SHR EAX,0x1f */
    {   /* 0094f19f ADD EAX,EDX */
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
    {   /* 0094f1a1 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94f1a3u; recomp_jump(c, 0x94f1ccu); return; }  /* 0094f1a3 JAE 0x94f1cc */
    c->eip = 0x94f1a3u; recomp_jump(c, 0x94f1a5u); return;
}
__attribute__((noinline)) void fn_0094f1a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0094f1a5 MOV EAX,dword ptr [EBP + 0xc] */
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + c->r[7] + 0x20u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[1] = (c->r[0] + c->r[7]);  /* 0094f1b0 LEA ECX,dword ptr [EAX + EDI*0x1] */
    {   /* 0094f1b3 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0x20u)));  /* 0094f1b7 FCOM float ptr [ECX + 0x20] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094f1ba FNSTSW AX */
    {   /* 0094f1bc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x94f1bfu; recomp_jump(c, 0x94f1c6u); return; }  /* 0094f1bf JP 0x94f1c6 */
    c->eip = 0x94f1bfu; recomp_jump(c, 0x94f1c1u); return;
}
__attribute__((noinline)) void fn_0094f1c1(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0094f1c1 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[1] + 0x20u)));  /* 0094f1c3 FLD float ptr [ECX + 0x20] */
    c->eip = 0x94f1c3u; recomp_jump(c, 0x94f1c6u); return;
}
__attribute__((noinline)) void fn_0094f1c6(X86 *RECOMP_CTX c) {
    {   /* 0094f1c6 INC ESI */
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
    {   /* 0094f1c7 ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    c->eip = 0x94f1cau; recomp_jump(c, 0x94f187u); return;  /* 0094f1ca JMP 0x94f187 */
}
__attribute__((noinline)) void fn_0094f1cc(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 0094f1cc FST float ptr [ESP + 0x14] */
    c->r[1] = (c->r[4] + 0x20u);  /* 0094f1d0 LEA ECX,dword ptr [ESP + 0x20] */
    fpush_st(c, 0);  /* 0094f1d4 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094f1d6 FMUL ST1 */
    {   /* 0094f1d8 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0094f1dc FSTP ST0 */
    {   /* 0094f1de CALL 0x93f080 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f1e3u);
        recomp_call(c, 0x93f080u);
    }
    c->eip = 0x94f1deu; recomp_jump(c, 0x94f1e3u); return;
}
__attribute__((noinline)) void fn_0094f1e3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0094f1e3 FLD float ptr [0x9eb4e0] */
    {   /* 0094f1e9 FSUB float ptr [EBP + 0x60] */
        double v_ = (double)rdf32((c->r[5] + 0x60u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0094f1ec XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[6]));  /* 0094f1ee MOV dword ptr [ESP + 0x54],ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[6]));  /* 0094f1f2 MOV dword ptr [ESP + 0x40],ESI */
    {   /* 0094f1f6 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[6]));  /* 0094f1fa MOV dword ptr [ESP + 0x44],ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 0094f1fe MOV dword ptr [ESP + 0x48],ESI */
    wr8((c->r[4] + 0x54u), (uint8_t)(0x1u));  /* 0094f202 MOV byte ptr [ESP + 0x54],0x1 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0094f207 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0094f20b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[1];  /* 0094f20d LEA ECX,dword ptr [ECX] */
    c->eip = 0x94f20du; recomp_jump(c, 0x94f210u); return;
}
__attribute__((noinline)) void fn_0094f210(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0094f210 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0094f213 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x94f215u; recomp_jump(c, 0x94f313u); return; }  /* 0094f215 JE 0x94f313 */
    c->eip = 0x94f215u; recomp_jump(c, 0x94f21bu); return;
}
__attribute__((noinline)) void fn_0094f21b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0094f21b MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 0094f21e SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f220 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f225 IMUL ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0094f227 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f22b SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094f22e MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f230 SHR EAX,0x1f */
    {   /* 0094f233 ADD EAX,EDX */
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
    {   /* 0094f235 CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94f237u; recomp_jump(c, 0x94f313u); return; }  /* 0094f237 JAE 0x94f313 */
    c->eip = 0x94f237u; recomp_jump(c, 0x94f23du); return;
}
__attribute__((noinline)) void fn_0094f23d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0094f23d MOV ECX,dword ptr [EBP + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + c->r[3] + 0x20u)));  /* 0094f240 FLD float ptr [ECX + EBX*0x1 + 0x20] */
    {   /* 0094f244 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));  /* 0094f246 FST float ptr [ESP + 0x24] */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fxch(c, 1);  /* 0094f252 FXCH ST0,ST1 */
    {   /* 0094f254 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094f256 FNSTSW AX */
    {   /* 0094f258 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94f25bu; recomp_jump(c, 0x94f2d8u); return; }  /* 0094f25b JNE 0x94f2d8 */
    c->eip = 0x94f25bu; recomp_jump(c, 0x94f25du); return;
}
__attribute__((noinline)) void fn_0094f25d(X86 *RECOMP_CTX c) {
    {   /* 0094f25d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 0094f25e LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0094f262 CALL 0x94e9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f267u);
        recomp_call(c, 0x94e9f0u);
    }
    c->eip = 0x94f262u; recomp_jump(c, 0x94f267u); return;
}
__attribute__((noinline)) void fn_0094f267(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0094f267 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0094f26a MOV EDX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0094f26e MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 0094f271 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f272 ADD EAX,EBX */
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
    {   /* 0094f274 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f275 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f276 ADD EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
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
    {   /* 0094f279 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f27a CALL 0x94a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f27fu);
        recomp_call(c, 0x94a7a0u);
    }
    c->eip = 0x94f27au; recomp_jump(c, 0x94f27fu); return;
}
__attribute__((noinline)) void fn_0094f27f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 0094f27f MOV EDI,dword ptr [EBP + 0x10] */
    c->r[6] = (c->r[7] + 0xffffffd0u);  /* 0094f282 LEA ESI,dword ptr [EDI + -0x30] */
    {   /* 0094f285 ADD ESP,0x10 */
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
    {   /* 0094f288 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x94f28au; recomp_jump(c, 0x94f2b4u); return; }  /* 0094f28a JE 0x94f2b4 */
    c->eip = 0x94f28au; recomp_jump(c, 0x94f28cu); return;
}
__attribute__((noinline)) void fn_0094f28c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0094f28c LEA ESP,dword ptr [ESP] */
    c->eip = 0x94f28cu; recomp_jump(c, 0x94f290u); return;
}
__attribute__((noinline)) void fn_0094f290(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f290 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094f293 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094f295 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x94f297u; recomp_jump(c, 0x94f2a4u); return; }  /* 0094f297 JE 0x94f2a4 */
    c->eip = 0x94f297u; recomp_jump(c, 0x94f299u); return;
}
__attribute__((noinline)) void fn_0094f299(X86 *RECOMP_CTX c) {
    {   /* 0094f299 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f29a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f29fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94f29au; recomp_jump(c, 0x94f29fu); return;
}
__attribute__((noinline)) void fn_0094f29f(X86 *RECOMP_CTX c) {
    {   /* 0094f29f ADD ESP,0x4 */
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
    {   /* 0094f2a2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f2a2u; recomp_jump(c, 0x94f2a4u); return;
}
__attribute__((noinline)) void fn_0094f2a4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0094f2a4 MOV dword ptr [ESI + 0x4],ECX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0094f2a7 MOV dword ptr [ESI + 0x8],ECX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0094f2aa MOV dword ptr [ESI + 0xc],ECX */
    {   /* 0094f2ad ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0094f2b0 CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x94f2b2u; recomp_jump(c, 0x94f290u); return; }  /* 0094f2b2 JNE 0x94f290 */
    c->eip = 0x94f2b2u; recomp_jump(c, 0x94f2b4u); return;
}
__attribute__((noinline)) void fn_0094f2b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0094f2b4 MOV EDX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0094f2b7 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0094f2bb ADD EDX,-0x30 */
        uint32_t a_ = c->r[2], b_ = 0xffffffd0u;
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
    {   /* 0094f2be DEC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094f2bf MOV dword ptr [ESP + 0x10],ECX */
    {   /* 0094f2c3 SUB EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094f2c6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094f2c8 INC ECX */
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[2]));  /* 0094f2c9 MOV dword ptr [EBP + 0x10],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094f2cc MOV dword ptr [ESP + 0x10],ECX */
    {   /* 0094f2d0 ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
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
    c->eip = 0x94f2d3u; recomp_jump(c, 0x94f210u); return;  /* 0094f2d3 JMP 0x94f210 */
}
__attribute__((noinline)) void fn_0094f2d8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x5cu));  /* 0094f2d8 MOV EDX,dword ptr [EBP + 0x5c] */
    {   /* 0094f2db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f2dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0094f2dd LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0094f2e1 CALL 0x93ef90 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f2e6u);
        recomp_call(c, 0x93ef90u);
    }
    c->eip = 0x94f2e1u; recomp_jump(c, 0x94f2e6u); return;
}
__attribute__((noinline)) void fn_0094f2e6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0094f2e6 FLD float ptr [0x9eb4e0] */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0094f2ec MOV EAX,dword ptr [EBP + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0094f2ef FSUB ST1 */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0094f2f1 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0094f2f5 ADD EAX,EBX */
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
    {   /* 0094f2f7 FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fxch(c, 1);  /* 0094f2fb FXCH ST0,ST1 */
    {   /* 0094f2fd INC ECX */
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
    {   /* 0094f2fe FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094f302 MOV dword ptr [ESP + 0x10],ECX */
    {   /* 0094f306 ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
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
    {   /* 0094f309 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094f30b FSTP float ptr [EAX + 0x24] */
        wrf32((c->r[0] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94f30eu; recomp_jump(c, 0x94f210u); return;  /* 0094f30e JMP 0x94f210 */
}
__attribute__((noinline)) void fn_0094f313(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 0094f313 MOV ESI,dword ptr [EBP + 0x10] */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0094f316 MOV EDI,dword ptr [EBP + 0xc] */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x0u));  /* 0094f319 MOV byte ptr [ESP + 0x28],0x0 */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0094f31e MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0094f322 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0094f323 MOV ECX,ESI */
    {   /* 0094f325 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f327 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f32c IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f32e SAR EDX,0x3 */
    c->r[1] = c->r[2];  /* 0094f331 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0094f333 SHR ECX,0x1f */
    {   /* 0094f336 ADD ECX,EDX */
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
    {   /* 0094f338 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f339 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f33a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f33b CALL 0x94dd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f340u);
        recomp_call(c, 0x94dd70u);
    }
    c->eip = 0x94f33bu; recomp_jump(c, 0x94f340u); return;
}
__attribute__((noinline)) void fn_0094f340(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x54u));  /* 0094f340 MOV EDI,dword ptr [ESP + 0x54] */
    c->r[3] = rd32((c->r[4] + 0x50u));  /* 0094f344 MOV EBX,dword ptr [ESP + 0x50] */
    c->r[1] = c->r[7];  /* 0094f348 MOV ECX,EDI */
    {   /* 0094f34a SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f34c MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f351 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f353 SAR EDX,0x3 */
    c->r[6] = c->r[2];  /* 0094f356 MOV ESI,EDX */
    c->r[6] = shr32_f(c, c->r[6], 0x1fu);  /* 0094f358 SHR ESI,0x1f */
    {   /* 0094f35b ADD ESI,EDX */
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
    wr8((c->r[4] + 0x38u), (uint8_t)(0x0u));  /* 0094f35d MOV byte ptr [ESP + 0x38],0x0 */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0094f362 MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 0094f366 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f367 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f368 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f369 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f36a CALL 0x94dd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f36fu);
        recomp_call(c, 0x94dd70u);
    }
    c->eip = 0x94f36au; recomp_jump(c, 0x94f36fu); return;
}
__attribute__((noinline)) void fn_0094f36f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0094f36f MOV ECX,dword ptr [ESP + 0x60] */
    {   /* 0094f373 ADD ESP,0x20 */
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
    {   /* 0094f376 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[1];  /* 0094f378 MOV EDI,ECX */
    c->r[3] = c->r[3];  /* 0094f37a LEA EBX,dword ptr [EBX] */
    c->eip = 0x94f37au; recomp_jump(c, 0x94f380u); return;
}
__attribute__((noinline)) void fn_0094f380(X86 *RECOMP_CTX c) {
    {   /* 0094f380 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f382u; recomp_jump(c, 0x94f3a1u); return; }  /* 0094f382 JE 0x94f3a1 */
    c->eip = 0x94f382u; recomp_jump(c, 0x94f384u); return;
}
__attribute__((noinline)) void fn_0094f384(X86 *RECOMP_CTX c) {
    {   /* 0094f384 CMP EBX,ESI */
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
    if (!c->eflags_cf) { c->eip = 0x94f386u; recomp_jump(c, 0x94f3a1u); return; }  /* 0094f386 JAE 0x94f3a1 */
    c->eip = 0x94f386u; recomp_jump(c, 0x94f388u); return;
}
__attribute__((noinline)) void fn_0094f388(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0094f388 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0094f38b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f38c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f38e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x8u);  /* 0094f38f LEA ECX,dword ptr [EBP + 0x8] */
    {   /* 0094f392 CALL 0x94d8b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f397u);
        recomp_call(c, 0x94d8b0u);
    }
    c->eip = 0x94f392u; recomp_jump(c, 0x94f397u); return;
}
__attribute__((noinline)) void fn_0094f397(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0094f397 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0094f39b INC EBX */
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
    {   /* 0094f39c ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    c->eip = 0x94f39fu; recomp_jump(c, 0x94f380u); return;  /* 0094f39f JMP 0x94f380 */
}
__attribute__((noinline)) void fn_0094f3a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x50u));  /* 0094f3a1 MOV EAX,dword ptr [EBP + 0x50] */
    {   /* 0094f3a4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0094f3a6 MOV dword ptr [ESP + 0x10],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x94f3aeu; recomp_jump(c, 0x94f536u); return; }  /* 0094f3ae JBE 0x94f536 */
    c->eip = 0x94f3aeu; recomp_jump(c, 0x94f3b4u); return;
}
__attribute__((noinline)) void fn_0094f3b4(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[5] + 0x18u);  /* 0094f3b4 LEA EBX,dword ptr [EBP + 0x18] */
    c->eip = 0x94f3b4u; recomp_jump(c, 0x94f3b7u); return;
}
__attribute__((noinline)) void fn_0094f3b7(X86 *RECOMP_CTX c) {
    {   /* 0094f3b7 CMP EAX,0x1 */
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
    fpush(c, (double)rdf32((c->r[5] + 0x54u)));  /* 0094f3ba FLD float ptr [EBP + 0x54] */
    if (c->eflags_zf) { c->eip = 0x94f3bdu; recomp_jump(c, 0x94f3efu); return; }  /* 0094f3bd JE 0x94f3ef */
    c->eip = 0x94f3bdu; recomp_jump(c, 0x94f3bfu); return;
}
__attribute__((noinline)) void fn_0094f3bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0094f3bf MOV ECX,dword ptr [ESP + 0x10] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0094f3c3 FILD dword ptr [ESP + 0x10] */
    {   /* 0094f3c7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x94f3c9u; recomp_jump(c, 0x94f3d1u); return; }  /* 0094f3c9 JGE 0x94f3d1 */
    c->eip = 0x94f3c9u; recomp_jump(c, 0x94f3cbu); return;
}
__attribute__((noinline)) void fn_0094f3cb(X86 *RECOMP_CTX c) {
    {   /* 0094f3cb FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x94f3cbu; recomp_jump(c, 0x94f3d1u); return;
}
__attribute__((noinline)) void fn_0094f3d1(X86 *RECOMP_CTX c) {
    {   /* 0094f3d1 DEC EAX */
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
    {   /* 0094f3d2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0094f3d4 MOV dword ptr [ESP + 0x28],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 0094f3d8 FILD dword ptr [ESP + 0x28] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x94f3dcu; recomp_jump(c, 0x94f3e4u); return; }  /* 0094f3dc JGE 0x94f3e4 */
    c->eip = 0x94f3dcu; recomp_jump(c, 0x94f3deu); return;
}
__attribute__((noinline)) void fn_0094f3de(X86 *RECOMP_CTX c) {
    {   /* 0094f3de FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x94f3deu; recomp_jump(c, 0x94f3e4u); return;
}
__attribute__((noinline)) void fn_0094f3e4(X86 *RECOMP_CTX c) {
    {   /* 0094f3e4 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[5] + 0x58u)));  /* 0094f3e6 FLD float ptr [EBP + 0x58] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 0094f3e9 FSUB ST2 */
    {   /* 0094f3eb FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094f3ed FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94f3edu; recomp_jump(c, 0x94f3efu); return;
}
__attribute__((noinline)) void fn_0094f3ef(X86 *RECOMP_CTX c) {
    {   /* 0094f3ef FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0094f3f3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0094f3f5 MOV dword ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 0094f3fd MOV dword ptr [ESP + 0x30],ESI */
    {   /* 0094f401 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 0094f405 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[6]));  /* 0094f409 MOV dword ptr [ESP + 0x38],ESI */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0094f40d FLD float ptr [ESP + 0x1c] */
    {   /* 0094f411 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    wr8((c->r[4] + 0x54u), (uint8_t)(0x2u));  /* 0094f417 MOV byte ptr [ESP + 0x54],0x2 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094f41c FNSTSW AX */
    {   /* 0094f41e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94f421u; recomp_jump(c, 0x94f477u); return; }  /* 0094f421 JNE 0x94f477 */
    c->eip = 0x94f421u; recomp_jump(c, 0x94f423u); return;
}
__attribute__((noinline)) void fn_0094f423(X86 *RECOMP_CTX c) {
    {   /* 0094f423 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f423u; recomp_jump(c, 0x94f425u); return;
}
__attribute__((noinline)) void fn_0094f425(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0094f425 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0094f428 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f42au; recomp_jump(c, 0x94f477u); return; }  /* 0094f42a JE 0x94f477 */
    c->eip = 0x94f42au; recomp_jump(c, 0x94f42cu); return;
}
__attribute__((noinline)) void fn_0094f42c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0094f42c MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 0094f42f SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f431 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f436 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f438 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094f43b MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f43d SHR EAX,0x1f */
    {   /* 0094f440 ADD EAX,EDX */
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
    {   /* 0094f442 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94f444u; recomp_jump(c, 0x94f477u); return; }  /* 0094f444 JAE 0x94f477 */
    c->eip = 0x94f444u; recomp_jump(c, 0x94f446u); return;
}
__attribute__((noinline)) void fn_0094f446(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0094f446 FLD float ptr [ESP + 0x14] */
    {   /* 0094f44a FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094f44e FNSTSW AX */
    {   /* 0094f450 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x94f453u; recomp_jump(c, 0x94f477u); return; }  /* 0094f453 JP 0x94f477 */
    c->eip = 0x94f453u; recomp_jump(c, 0x94f455u); return;
}
__attribute__((noinline)) void fn_0094f455(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0094f455 MOV EDX,dword ptr [EBP + 0xc] */
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + c->r[7] + 0x20u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = (c->r[2] + c->r[7]);  /* 0094f460 LEA EAX,dword ptr [EDX + EDI*0x1] */
    {   /* 0094f463 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0094f464 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0094f468 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094f46c CALL 0x94e9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f471u);
        recomp_call(c, 0x94e9f0u);
    }
    c->eip = 0x94f46cu; recomp_jump(c, 0x94f471u); return;
}
__attribute__((noinline)) void fn_0094f471(X86 *RECOMP_CTX c) {
    {   /* 0094f471 INC ESI */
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
    {   /* 0094f472 ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    c->eip = 0x94f475u; recomp_jump(c, 0x94f425u); return;  /* 0094f475 JMP 0x94f425 */
}
__attribute__((noinline)) void fn_0094f477(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0094f477 MOV EDX,dword ptr [EBX + 0x4] */
    {   /* 0094f47a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94f47cu; recomp_jump(c, 0x94f482u); return; }  /* 0094f47c JNE 0x94f482 */
    c->eip = 0x94f47cu; recomp_jump(c, 0x94f47eu); return;
}
__attribute__((noinline)) void fn_0094f47e(X86 *RECOMP_CTX c) {
    {   /* 0094f47e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f480u; recomp_jump(c, 0x94f48au); return;  /* 0094f480 JMP 0x94f48a */
}
__attribute__((noinline)) void fn_0094f482(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0094f482 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0094f485 SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[1] = sar32_f(c, c->r[1], 0x4u);  /* 0094f487 SAR ECX,0x4 */
    c->eip = 0x94f487u; recomp_jump(c, 0x94f48au); return;
}
__attribute__((noinline)) void fn_0094f48a(X86 *RECOMP_CTX c) {
    {   /* 0094f48a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f48cu; recomp_jump(c, 0x94f4bbu); return; }  /* 0094f48c JE 0x94f4bb */
    c->eip = 0x94f48cu; recomp_jump(c, 0x94f48eu); return;
}
__attribute__((noinline)) void fn_0094f48e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 0094f48e MOV EAX,dword ptr [EBX + 0xc] */
    {   /* 0094f491 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094f493 SAR EAX,0x4 */
    {   /* 0094f496 CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94f498u; recomp_jump(c, 0x94f4bbu); return; }  /* 0094f498 JAE 0x94f4bb */
    c->eip = 0x94f498u; recomp_jump(c, 0x94f49au); return;
}
__attribute__((noinline)) void fn_0094f49a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0094f49a MOV EAX,dword ptr [ESP + 0x28] */
    c->r[6] = rd32((c->r[3] + 0x8u));  /* 0094f49e MOV ESI,dword ptr [EBX + 0x8] */
    {   /* 0094f4a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f4a2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0094f4a3 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0094f4a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f4a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f4aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f4ab CALL 0x94eb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f4b0u);
        recomp_call(c, 0x94eb80u);
    }
    c->eip = 0x94f4abu; recomp_jump(c, 0x94f4b0u); return;
}
__attribute__((noinline)) void fn_0094f4b0(X86 *RECOMP_CTX c) {
    {   /* 0094f4b0 ADD ESP,0x14 */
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
    {   /* 0094f4b3 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[6]));  /* 0094f4b6 MOV dword ptr [EBX + 0x8],ESI */
    c->eip = 0x94f4b9u; recomp_jump(c, 0x94f4cdu); return;  /* 0094f4b9 JMP 0x94f4cd */
}
__attribute__((noinline)) void fn_0094f4bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0094f4bb MOV EAX,dword ptr [EBX + 0x8] */
    c->r[2] = (c->r[4] + 0x2cu);  /* 0094f4be LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0094f4c2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f4c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f4c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0094f4c6 MOV ECX,EBX */
    {   /* 0094f4c8 CALL 0x94ecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f4cdu);
        recomp_call(c, 0x94ecc0u);
    }
    c->eip = 0x94f4c8u; recomp_jump(c, 0x94f4cdu); return;
}
__attribute__((noinline)) void fn_0094f4cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0094f4cd MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0094f4d1 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094f4d3 CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x94f4d5u; recomp_jump(c, 0x94f512u); return; }  /* 0094f4d5 JE 0x94f512 */
    c->eip = 0x94f4d5u; recomp_jump(c, 0x94f4d7u); return;
}
__attribute__((noinline)) void fn_0094f4d7(X86 *RECOMP_CTX c) {
    {   /* 0094f4d7 CMP ECX,dword ptr [ESP + 0x34] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[4] + 0x34u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f4dbu; recomp_jump(c, 0x94f509u); return; }  /* 0094f4db JE 0x94f509 */
    c->eip = 0x94f4dbu; recomp_jump(c, 0x94f4ddu); return;
}
__attribute__((noinline)) void fn_0094f4dd(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[1] + 0x4u);  /* 0094f4dd LEA ESI,dword ptr [ECX + 0x4] */
    c->eip = 0x94f4ddu; recomp_jump(c, 0x94f4e0u); return;
}
__attribute__((noinline)) void fn_0094f4e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0094f4e0 MOV EAX,dword ptr [ESI] */
    {   /* 0094f4e2 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x94f4e4u; recomp_jump(c, 0x94f4f3u); return; }  /* 0094f4e4 JE 0x94f4f3 */
    c->eip = 0x94f4e4u; recomp_jump(c, 0x94f4e6u); return;
}
__attribute__((noinline)) void fn_0094f4e6(X86 *RECOMP_CTX c) {
    {   /* 0094f4e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f4e7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f4ecu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94f4e7u; recomp_jump(c, 0x94f4ecu); return;
}
__attribute__((noinline)) void fn_0094f4ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0094f4ec MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0094f4f0 ADD ESP,0x4 */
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
    c->eip = 0x94f4f0u; recomp_jump(c, 0x94f4f3u); return;
}
__attribute__((noinline)) void fn_0094f4f3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0094f4f3 MOV EDX,dword ptr [ESP + 0x34] */
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0094f4f7 MOV dword ptr [ESI],EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0094f4f9 MOV dword ptr [ESI + 0x4],EDI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0094f4fc MOV dword ptr [ESI + 0x8],EDI */
    {   /* 0094f4ff ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    c->r[0] = (c->r[6] + 0xfffffffcu);  /* 0094f502 LEA EAX,dword ptr [ESI + -0x4] */
    {   /* 0094f505 CMP EAX,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x94f507u; recomp_jump(c, 0x94f4e0u); return; }  /* 0094f507 JNE 0x94f4e0 */
    c->eip = 0x94f507u; recomp_jump(c, 0x94f509u); return;
}
__attribute__((noinline)) void fn_0094f509(X86 *RECOMP_CTX c) {
    {   /* 0094f509 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f50a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f50fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94f50au; recomp_jump(c, 0x94f50fu); return;
}
__attribute__((noinline)) void fn_0094f50f(X86 *RECOMP_CTX c) {
    {   /* 0094f50f ADD ESP,0x4 */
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
    c->eip = 0x94f50fu; recomp_jump(c, 0x94f512u); return;
}
__attribute__((noinline)) void fn_0094f512(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0094f512 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[5] + 0x50u));  /* 0094f516 MOV EAX,dword ptr [EBP + 0x50] */
    {   /* 0094f519 INC ECX */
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
    {   /* 0094f51a CMP ECX,EAX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0094f51c MOV dword ptr [ESP + 0x30],EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 0094f520 MOV dword ptr [ESP + 0x34],EDI */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0094f524 MOV dword ptr [ESP + 0x38],EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094f528 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_cf) { c->eip = 0x94f52cu; recomp_jump(c, 0x94f3b7u); return; }  /* 0094f52c JB 0x94f3b7 */
    c->eip = 0x94f52cu; recomp_jump(c, 0x94f532u); return;
}
__attribute__((noinline)) void fn_0094f532(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0094f532 MOV ECX,dword ptr [ESP + 0x40] */
    c->eip = 0x94f532u; recomp_jump(c, 0x94f536u); return;
}
__attribute__((noinline)) void fn_0094f536(X86 *RECOMP_CTX c) {
    {   /* 0094f536 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094f538 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f53au; recomp_jump(c, 0x94f577u); return; }  /* 0094f53a JE 0x94f577 */
    c->eip = 0x94f53au; recomp_jump(c, 0x94f53cu); return;
}
__attribute__((noinline)) void fn_0094f53c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 0094f53c MOV EDI,dword ptr [ESP + 0x44] */
    {   /* 0094f540 CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x94f542u; recomp_jump(c, 0x94f56eu); return; }  /* 0094f542 JE 0x94f56e */
    c->eip = 0x94f542u; recomp_jump(c, 0x94f544u); return;
}
__attribute__((noinline)) void fn_0094f544(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[1] + 0x4u);  /* 0094f544 LEA ESI,dword ptr [ECX + 0x4] */
    c->eip = 0x94f544u; recomp_jump(c, 0x94f547u); return;
}
__attribute__((noinline)) void fn_0094f547(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0094f547 MOV EAX,dword ptr [ESI] */
    {   /* 0094f549 CMP EAX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x94f54bu; recomp_jump(c, 0x94f55au); return; }  /* 0094f54b JE 0x94f55a */
    c->eip = 0x94f54bu; recomp_jump(c, 0x94f54du); return;
}
__attribute__((noinline)) void fn_0094f54d(X86 *RECOMP_CTX c) {
    {   /* 0094f54d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f54e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f553u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94f54eu; recomp_jump(c, 0x94f553u); return;
}
__attribute__((noinline)) void fn_0094f553(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0094f553 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 0094f557 ADD ESP,0x4 */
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
    c->eip = 0x94f557u; recomp_jump(c, 0x94f55au); return;
}
__attribute__((noinline)) void fn_0094f55a(X86 *RECOMP_CTX c) {
    {   /* 0094f55a XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0094f55c MOV dword ptr [ESI],EDX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0094f55e MOV dword ptr [ESI + 0x4],EDX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0094f561 MOV dword ptr [ESI + 0x8],EDX */
    {   /* 0094f564 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    c->r[0] = (c->r[6] + 0xfffffffcu);  /* 0094f567 LEA EAX,dword ptr [ESI + -0x4] */
    {   /* 0094f56a CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x94f56cu; recomp_jump(c, 0x94f547u); return; }  /* 0094f56c JNE 0x94f547 */
    c->eip = 0x94f56cu; recomp_jump(c, 0x94f56eu); return;
}
__attribute__((noinline)) void fn_0094f56e(X86 *RECOMP_CTX c) {
    {   /* 0094f56e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f56f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f574u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94f56fu; recomp_jump(c, 0x94f574u); return;
}
__attribute__((noinline)) void fn_0094f574(X86 *RECOMP_CTX c) {
    {   /* 0094f574 ADD ESP,0x4 */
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
    c->eip = 0x94f574u; recomp_jump(c, 0x94f577u); return;
}
__attribute__((noinline)) void fn_0094f577(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0094f577 LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x54u), (uint32_t)(0xffffffffu));  /* 0094f57b MOV dword ptr [ESP + 0x54],0xffffffff */
    {   /* 0094f583 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f588u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x94f583u; recomp_jump(c, 0x94f588u); return;
}
__attribute__((noinline)) void fn_0094f588(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0094f588 MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 0094f58c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094f58d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094f58e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0094f58f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094f590 MOV dword ptr FS:[0x0],ECX */
    {   /* 0094f597 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094f59a RET */
}
__attribute__((noinline)) void fn_0094f5a0(X86 *RECOMP_CTX c) {
    {   /* 0094f5a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f5a2 PUSH 0x997373 */
        uint32_t v_ = 0x997373u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094f5a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094f5ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094f5ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0094f5b5 SUB ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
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
    c->r[0] = rd32((c->r[4] + 0x9cu));  /* 0094f5bb MOV EAX,dword ptr [ESP + 0x9c] */
    {   /* 0094f5c2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f5c3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f5c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f5c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0094f5c6 MOV EDI,ECX */
    c->r[1] = rd32((c->r[4] + 0xb0u));  /* 0094f5c8 MOV ECX,dword ptr [ESP + 0xb0] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 0094f5cf MOV dword ptr [EDI + 0x4],ECX */
    {   /* 0094f5d2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 0094f5d4 MOV ECX,EDI */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0094f5d6 MOV dword ptr [EDI],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0094f5d8 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0094f5dc CALL 0x94f150 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f5e1u);
        recomp_call(c, 0x94f150u);
    }
    c->eip = 0x94f5dcu; recomp_jump(c, 0x94f5e1u); return;
}
__attribute__((noinline)) void fn_0094f5e1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x1cu));  /* 0094f5e1 MOV ESI,dword ptr [EDI + 0x1c] */
    {   /* 0094f5e4 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f5e6u; recomp_jump(c, 0x94f5f0u); return;  /* 0094f5e6 JMP 0x94f5f0 */
}
__attribute__((noinline)) void fn_0094f5f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f5f0 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094f5f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f5f5u; recomp_jump(c, 0x94f6fdu); return; }  /* 0094f5f5 JE 0x94f6fd */
    c->eip = 0x94f5f5u; recomp_jump(c, 0x94f5fbu); return;
}
__attribute__((noinline)) void fn_0094f5fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094f5fb MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094f5fe SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f600 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f605 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f607 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094f60a MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f60c SHR EAX,0x1f */
    {   /* 0094f60f ADD EAX,EDX */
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
    {   /* 0094f611 CMP EBP,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94f613u; recomp_jump(c, 0x94f6fdu); return; }  /* 0094f613 JAE 0x94f6fd */
    c->eip = 0x94f613u; recomp_jump(c, 0x94f619u); return;
}
__attribute__((noinline)) void fn_0094f619(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0094f619 MOV EAX,dword ptr [EDI + 0x28] */
    {   /* 0094f61c SUB EAX,0x0 */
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
    if (c->eflags_zf) { c->eip = 0x94f61fu; recomp_jump(c, 0x94f66bu); return; }  /* 0094f61f JE 0x94f66b */
    c->eip = 0x94f61fu; recomp_jump(c, 0x94f621u); return;
}
__attribute__((noinline)) void fn_0094f621(X86 *RECOMP_CTX c) {
    {   /* 0094f621 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x94f622u; recomp_jump(c, 0x94f6aeu); return; }  /* 0094f622 JNE 0x94f6ae */
    c->eip = 0x94f622u; recomp_jump(c, 0x94f628u); return;
}
__attribute__((noinline)) void fn_0094f628(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f628 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32((c->r[0] + c->r[3] + 0x4u));  /* 0094f62b MOV EDX,dword ptr [EAX + EBX*0x1 + 0x4] */
    {   /* 0094f62f ADD EAX,EBX */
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
    {   /* 0094f631 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94f633u; recomp_jump(c, 0x94f639u); return; }  /* 0094f633 JNE 0x94f639 */
    c->eip = 0x94f633u; recomp_jump(c, 0x94f635u); return;
}
__attribute__((noinline)) void fn_0094f635(X86 *RECOMP_CTX c) {
    {   /* 0094f635 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f637u; recomp_jump(c, 0x94f651u); return;  /* 0094f637 JMP 0x94f651 */
}
__attribute__((noinline)) void fn_0094f639(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0094f639 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0094f63c SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[0] = 0x92492493u;  /* 0094f63e MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f643 IMUL ECX */
    {   /* 0094f645 ADD EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0094f647 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0094f64a MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f64c SHR EAX,0x1f */
    {   /* 0094f64f ADD EAX,EDX */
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
    c->eip = 0x94f64fu; recomp_jump(c, 0x94f651u); return;
}
__attribute__((noinline)) void fn_0094f651(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x34u));  /* 0094f651 MOV EDX,dword ptr [EDI + 0x34] */
    c->r[1] = (c->r[2] + c->r[2] + 0xffffffffu);  /* 0094f654 LEA ECX,dword ptr [EDX + EDX*0x1 + -0x1] */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[0]);  /* 0094f658 IMUL ECX,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0094f65b MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0094f65f ADD EAX,ECX */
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
    {   /* 0094f661 INC EBP */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0094f662 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0094f666 ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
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
    c->eip = 0x94f669u; recomp_jump(c, 0x94f5f0u); return;  /* 0094f669 JMP 0x94f5f0 */
}
__attribute__((noinline)) void fn_0094f66b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f66b MOV EAX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32((c->r[0] + c->r[3] + 0x4u));  /* 0094f66e MOV EDX,dword ptr [EAX + EBX*0x1 + 0x4] */
    {   /* 0094f672 ADD EAX,EBX */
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
    {   /* 0094f674 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94f676u; recomp_jump(c, 0x94f67cu); return; }  /* 0094f676 JNE 0x94f67c */
    c->eip = 0x94f676u; recomp_jump(c, 0x94f678u); return;
}
__attribute__((noinline)) void fn_0094f678(X86 *RECOMP_CTX c) {
    {   /* 0094f678 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f67au; recomp_jump(c, 0x94f694u); return;  /* 0094f67a JMP 0x94f694 */
}
__attribute__((noinline)) void fn_0094f67c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0094f67c MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0094f67f SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[0] = 0x92492493u;  /* 0094f681 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f686 IMUL ECX */
    {   /* 0094f688 ADD EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0094f68a SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0094f68d MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f68f SHR EAX,0x1f */
    {   /* 0094f692 ADD EAX,EDX */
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
    c->eip = 0x94f692u; recomp_jump(c, 0x94f694u); return;
}
__attribute__((noinline)) void fn_0094f694(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x2cu));  /* 0094f694 MOV EDX,dword ptr [EDI + 0x2c] */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[0]);  /* 0094f697 IMUL EDX,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0094f69a MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = (c->r[0] + c->r[2] * 2u);  /* 0094f69e LEA ECX,dword ptr [EAX + EDX*0x2] */
    {   /* 0094f6a1 INC EBP */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0094f6a2 MOV dword ptr [ESP + 0x10],ECX */
    {   /* 0094f6a6 ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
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
    c->eip = 0x94f6a9u; recomp_jump(c, 0x94f5f0u); return;  /* 0094f6a9 JMP 0x94f5f0 */
}
__attribute__((noinline)) void fn_0094f6ae(X86 *RECOMP_CTX c) {
    {   /* 0094f6ae PUSH 0x2a */
        uint32_t v_ = 0x2au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f6b0 PUSH 0xa603e0 */
        uint32_t v_ = 0xa603e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0094f6b5 LEA ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(0xfu));  /* 0094f6b9 MOV dword ptr [ESP + 0x5c],0xf */
    wr32((c->r[4] + 0x58u), (uint32_t)(0x0u));  /* 0094f6c1 MOV dword ptr [ESP + 0x58],0x0 */
    wr8((c->r[4] + 0x48u), (uint8_t)(0x0u));  /* 0094f6c9 MOV byte ptr [ESP + 0x48],0x0 */
    {   /* 0094f6ce CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f6d3u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x94f6ceu; recomp_jump(c, 0x94f6d3u); return;
}
__attribute__((noinline)) void fn_0094f6d3(X86 *RECOMP_CTX c) {
    {   /* 0094f6d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x40u);  /* 0094f6d5 LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 0094f6d9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0094f6da LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0xacu), (uint32_t)(0x0u));  /* 0094f6de MOV dword ptr [ESP + 0xac],0x0 */
    {   /* 0094f6e9 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f6eeu);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x94f6e9u; recomp_jump(c, 0x94f6eeu); return;
}
__attribute__((noinline)) void fn_0094f6ee(X86 *RECOMP_CTX c) {
    {   /* 0094f6ee PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0094f6f3 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0094f6f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f6f8 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x94f6fdu);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x94f6f8u; recomp_jump(c, 0x94f6fdu); return;
}
__attribute__((noinline)) void fn_0094f6fd(X86 *RECOMP_CTX c) {
    {   /* 0094f6fd CMP dword ptr [ESP + 0x10],0xffff */
        uint32_t ad_ = (c->r[4] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94f705u; recomp_jump(c, 0x94f77du); return; }  /* 0094f705 JLE 0x94f77d */
    c->eip = 0x94f705u; recomp_jump(c, 0x94f707u); return;
}
__attribute__((noinline)) void fn_0094f707(X86 *RECOMP_CTX c) {
    {   /* 0094f707 PUSH 0xffff */
        uint32_t v_ = 0xffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f70c PUSH 0xa603c4 */
        uint32_t v_ = 0xa603c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[4] + 0x44u);  /* 0094f711 LEA ESI,dword ptr [ESP + 0x44] */
    {   /* 0094f715 CALL 0x9525f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f71au);
        recomp_call(c, 0x9525f0u);
    }
    c->eip = 0x94f715u; recomp_jump(c, 0x94f71au); return;
}
__attribute__((noinline)) void fn_0094f71a(X86 *RECOMP_CTX c) {
    {   /* 0094f71a ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 0094f71d MOV ESI,EAX */
    c->r[3] = 0x1u;  /* 0094f71f MOV EBX,0x1 */
    c->r[1] = (c->r[4] + 0x14u);  /* 0094f724 LEA ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[3]));  /* 0094f728 MOV dword ptr [ESP + 0xa4],EBX */
    {   /* 0094f72f CALL 0x962497 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f734u);
        recomp_call(c, 0x962497u);
    }
    c->eip = 0x94f72fu; recomp_jump(c, 0x94f734u); return;
}
__attribute__((noinline)) void fn_0094f734(X86 *RECOMP_CTX c) {
    {   /* 0094f734 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f736 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f738 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0094f739 LEA ECX,dword ptr [ESP + 0x2c] */
    wr8((c->r[4] + 0xb0u), (uint8_t)(0x2u));  /* 0094f73d MOV byte ptr [ESP + 0xb0],0x2 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xa5f654u));  /* 0094f745 MOV dword ptr [ESP + 0x20],0xa5f654 */
    wr32((c->r[4] + 0x44u), (uint32_t)(0xfu));  /* 0094f74d MOV dword ptr [ESP + 0x44],0xf */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0094f755 MOV dword ptr [ESP + 0x40],0x0 */
    wr8((c->r[4] + 0x30u), (uint8_t)(0x0u));  /* 0094f75d MOV byte ptr [ESP + 0x30],0x0 */
    {   /* 0094f762 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f767u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x94f762u; recomp_jump(c, 0x94f767u); return;
}
__attribute__((noinline)) void fn_0094f767(X86 *RECOMP_CTX c) {
    {   /* 0094f767 PUSH 0xa9e504 */
        uint32_t v_ = 0xa9e504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0094f76c LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0094f770 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xacu), (uint8_t)((uint8_t)c->r[3]));  /* 0094f771 MOV byte ptr [ESP + 0xac],BL */
    {   /* 0094f778 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x94f77du);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x94f778u; recomp_jump(c, 0x94f77du); return;
}
__attribute__((noinline)) void fn_0094f77d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0094f77d MOV ECX,dword ptr [EDI] */
    {   /* 0094f77f XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[7] + 0x50u))) & 0xffffu);  /* 0094f781 MOV DX,word ptr [EDI + 0x50] */
    {   /* 0094f785 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f786 CALL 0x947540 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f78bu);
        recomp_call(c, 0x947540u);
    }
    c->eip = 0x94f786u; recomp_jump(c, 0x94f78bu); return;
}
__attribute__((noinline)) void fn_0094f78b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0094f78b MOV EAX,dword ptr [EDI + 0x28] */
    {   /* 0094f78e XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094f790 SUB EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x94f792u; recomp_jump(c, 0x94f8c0u); return; }  /* 0094f792 JE 0x94f8c0 */
    c->eip = 0x94f792u; recomp_jump(c, 0x94f798u); return;
}
__attribute__((noinline)) void fn_0094f798(X86 *RECOMP_CTX c) {
    {   /* 0094f798 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x94f799u; recomp_jump(c, 0x94f7e5u); return; }  /* 0094f799 JE 0x94f7e5 */
    c->eip = 0x94f799u; recomp_jump(c, 0x94f79bu); return;
}
__attribute__((noinline)) void fn_0094f79b(X86 *RECOMP_CTX c) {
    {   /* 0094f79b PUSH 0x2a */
        uint32_t v_ = 0x2au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f79d PUSH 0xa603e0 */
        uint32_t v_ = 0xa603e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x60u);  /* 0094f7a2 LEA ECX,dword ptr [ESP + 0x60] */
    wr32((c->r[4] + 0x78u), (uint32_t)(0xfu));  /* 0094f7a6 MOV dword ptr [ESP + 0x78],0xf */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[5]));  /* 0094f7ae MOV dword ptr [ESP + 0x74],EBP */
    wr8((c->r[4] + 0x64u), (uint8_t)(0x0u));  /* 0094f7b2 MOV byte ptr [ESP + 0x64],0x0 */
    {   /* 0094f7b7 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f7bcu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x94f7b7u; recomp_jump(c, 0x94f7bcu); return;
}
__attribute__((noinline)) void fn_0094f7bc(X86 *RECOMP_CTX c) {
    {   /* 0094f7bc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x5cu);  /* 0094f7bd LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 0094f7c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x7cu);  /* 0094f7c2 LEA ECX,dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0xacu), (uint32_t)(0x3u));  /* 0094f7c6 MOV dword ptr [ESP + 0xac],0x3 */
    {   /* 0094f7d1 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f7d6u);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x94f7d1u; recomp_jump(c, 0x94f7d6u); return;
}
__attribute__((noinline)) void fn_0094f7d6(X86 *RECOMP_CTX c) {
    {   /* 0094f7d6 PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x78u);  /* 0094f7db LEA ECX,dword ptr [ESP + 0x78] */
    {   /* 0094f7df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f7e0 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x94f7e5u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x94f7e0u; recomp_jump(c, 0x94f7e5u); return;
}
__attribute__((noinline)) void fn_0094f7e5(X86 *RECOMP_CTX c) {
    {   /* 0094f7e5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f7e5u; recomp_jump(c, 0x94f7e7u); return;
}
__attribute__((noinline)) void fn_0094f7e7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x1cu));  /* 0094f7e7 MOV ESI,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f7ea MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094f7ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f7efu; recomp_jump(c, 0x94f81eu); return; }  /* 0094f7ef JE 0x94f81e */
    c->eip = 0x94f7efu; recomp_jump(c, 0x94f7f1u); return;
}
__attribute__((noinline)) void fn_0094f7f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094f7f1 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094f7f4 SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f7f6 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f7fb IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f7fd SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094f800 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f802 SHR EAX,0x1f */
    {   /* 0094f805 ADD EAX,EDX */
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
    {   /* 0094f807 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94f809u; recomp_jump(c, 0x94f81eu); return; }  /* 0094f809 JAE 0x94f81e */
    c->eip = 0x94f809u; recomp_jump(c, 0x94f80bu); return;
}
__attribute__((noinline)) void fn_0094f80b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f80b MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094f80e ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 0094f810 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094f811 MOV ECX,EDI */
    {   /* 0094f813 CALL 0x94df00 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f818u);
        recomp_call(c, 0x94df00u);
    }
    c->eip = 0x94f813u; recomp_jump(c, 0x94f818u); return;
}
__attribute__((noinline)) void fn_0094f818(X86 *RECOMP_CTX c) {
    {   /* 0094f818 INC EBX */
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
    {   /* 0094f819 ADD EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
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
    c->eip = 0x94f81cu; recomp_jump(c, 0x94f7e7u); return;  /* 0094f81c JMP 0x94f7e7 */
}
__attribute__((noinline)) void fn_0094f81e(X86 *RECOMP_CTX c) {
    {   /* 0094f81e XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0094f820 MOV dword ptr [ESP + 0x10],EDX */
    c->eip = 0x94f820u; recomp_jump(c, 0x94f824u); return;
}
__attribute__((noinline)) void fn_0094f824(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 0094f824 MOV ECX,dword ptr [EDI + 0x1c] */
    {   /* 0094f827 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94f829u; recomp_jump(c, 0x94f82fu); return; }  /* 0094f829 JNE 0x94f82f */
    c->eip = 0x94f829u; recomp_jump(c, 0x94f82bu); return;
}
__attribute__((noinline)) void fn_0094f82b(X86 *RECOMP_CTX c) {
    {   /* 0094f82b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f82du; recomp_jump(c, 0x94f837u); return;  /* 0094f82d JMP 0x94f837 */
}
__attribute__((noinline)) void fn_0094f82f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 0094f82f MOV EAX,dword ptr [EDI + 0x20] */
    {   /* 0094f832 SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094f834 SAR EAX,0x4 */
    c->eip = 0x94f834u; recomp_jump(c, 0x94f837u); return;
}
__attribute__((noinline)) void fn_0094f837(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)((uint16_t)c->r[2]);  /* 0094f837 MOVZX EBP,DX */
    {   /* 0094f83a CMP EBP,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94f83cu; recomp_jump(c, 0x94f989u); return; }  /* 0094f83c JAE 0x94f989 */
    c->eip = 0x94f83cu; recomp_jump(c, 0x94f842u); return;
}
__attribute__((noinline)) void fn_0094f842(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0094f842 MOV ECX,dword ptr [EDI] */
    {   /* 0094f844 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f845 CALL 0x943ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f84au);
        recomp_call(c, 0x943ea0u);
    }
    c->eip = 0x94f845u; recomp_jump(c, 0x94f84au); return;
}
__attribute__((noinline)) void fn_0094f84a(X86 *RECOMP_CTX c) {
    {   /* 0094f84a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = shl32_f(c, c->r[5], 0x4u);  /* 0094f84c SHL EBP,0x4 */
    {   /* 0094f84f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f84fu; recomp_jump(c, 0x94f851u); return;
}
__attribute__((noinline)) void fn_0094f851(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 0094f851 MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[1] + c->r[5] + 0x4u));  /* 0094f854 MOV EAX,dword ptr [ECX + EBP*0x1 + 0x4] */
    {   /* 0094f858 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f85au; recomp_jump(c, 0x94f8b0u); return; }  /* 0094f85a JE 0x94f8b0 */
    c->eip = 0x94f85au; recomp_jump(c, 0x94f85cu); return;
}
__attribute__((noinline)) void fn_0094f85c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + c->r[5] + 0x8u));  /* 0094f85c MOV EDX,dword ptr [ECX + EBP*0x1 + 0x8] */
    {   /* 0094f860 SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f862 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094f867 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f869 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094f86c MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f86e SHR EAX,0x1f */
    {   /* 0094f871 ADD EAX,EDX */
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
    {   /* 0094f873 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94f875u; recomp_jump(c, 0x94f8b0u); return; }  /* 0094f875 JAE 0x94f8b0 */
    c->eip = 0x94f875u; recomp_jump(c, 0x94f877u); return;
}
__attribute__((noinline)) void fn_0094f877(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0094f877 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + c->r[5] + 0x4u));  /* 0094f87a MOV ECX,dword ptr [ECX + EBP*0x1 + 0x4] */
    c->r[2] = rd32((c->r[0] + c->r[6] + 0x2cu));  /* 0094f87e MOV EDX,dword ptr [EAX + ESI*0x1 + 0x2c] */
    {   /* 0094f882 ADD EAX,ESI */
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
    {   /* 0094f884 ADD ECX,ESI */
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
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 0094f886 MOV dword ptr [ECX + 0x2c],EDX */
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 0094f889 MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[1] + c->r[5] + 0x4u));  /* 0094f88c MOV EAX,dword ptr [ECX + EBP*0x1 + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0094f890 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0094f893 ADD EAX,ESI */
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
    {   /* 0094f895 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + c->r[6] + 0x28u));  /* 0094f896 MOV EAX,dword ptr [ECX + ESI*0x1 + 0x28] */
    {   /* 0094f89a ADD ECX,ESI */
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
    {   /* 0094f89c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 0094f89d MOVZX EAX,word ptr [ESP + 0x18] */
    {   /* 0094f8a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094f8a3 MOV ECX,EDI */
    {   /* 0094f8a5 CALL 0x949160 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f8aau);
        recomp_call(c, 0x949160u);
    }
    c->eip = 0x94f8a5u; recomp_jump(c, 0x94f8aau); return;
}
__attribute__((noinline)) void fn_0094f8aa(X86 *RECOMP_CTX c) {
    {   /* 0094f8aa INC EBX */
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
    {   /* 0094f8ab ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    c->eip = 0x94f8aeu; recomp_jump(c, 0x94f851u); return;  /* 0094f8ae JMP 0x94f851 */
}
__attribute__((noinline)) void fn_0094f8b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0094f8b0 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0094f8b4 INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0094f8b5 MOV dword ptr [ESP + 0x10],EAX */
    c->r[2] = c->r[0];  /* 0094f8b9 MOV EDX,EAX */
    c->eip = 0x94f8bbu; recomp_jump(c, 0x94f824u); return;  /* 0094f8bb JMP 0x94f824 */
}
__attribute__((noinline)) void fn_0094f8c0(X86 *RECOMP_CTX c) {
    {   /* 0094f8c0 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f8c0u; recomp_jump(c, 0x94f8c2u); return;
}
__attribute__((noinline)) void fn_0094f8c2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x1cu));  /* 0094f8c2 MOV ESI,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f8c5 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094f8c8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f8cau; recomp_jump(c, 0x94f8f9u); return; }  /* 0094f8ca JE 0x94f8f9 */
    c->eip = 0x94f8cau; recomp_jump(c, 0x94f8ccu); return;
}
__attribute__((noinline)) void fn_0094f8cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0094f8cc MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0094f8cf SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f8d1 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0094f8d6 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f8d8 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094f8db MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f8dd SHR EAX,0x1f */
    {   /* 0094f8e0 ADD EAX,EDX */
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
    {   /* 0094f8e2 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94f8e4u; recomp_jump(c, 0x94f8f9u); return; }  /* 0094f8e4 JAE 0x94f8f9 */
    c->eip = 0x94f8e4u; recomp_jump(c, 0x94f8e6u); return;
}
__attribute__((noinline)) void fn_0094f8e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094f8e6 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094f8e9 ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 0094f8eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094f8ec MOV ECX,EDI */
    {   /* 0094f8ee CALL 0x94b4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f8f3u);
        recomp_call(c, 0x94b4b0u);
    }
    c->eip = 0x94f8eeu; recomp_jump(c, 0x94f8f3u); return;
}
__attribute__((noinline)) void fn_0094f8f3(X86 *RECOMP_CTX c) {
    {   /* 0094f8f3 INC EBX */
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
    {   /* 0094f8f4 ADD EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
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
    c->eip = 0x94f8f7u; recomp_jump(c, 0x94f8c2u); return;  /* 0094f8f7 JMP 0x94f8c2 */
}
__attribute__((noinline)) void fn_0094f8f9(X86 *RECOMP_CTX c) {
    {   /* 0094f8f9 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0094f8fb MOV dword ptr [ESP + 0x10],EDX */
    ;  /* 0094f8ff NOP */
    c->eip = 0x94f8ffu; recomp_jump(c, 0x94f900u); return;
}
__attribute__((noinline)) void fn_0094f900(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 0094f900 MOV ECX,dword ptr [EDI + 0x1c] */
    {   /* 0094f903 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94f905u; recomp_jump(c, 0x94f90bu); return; }  /* 0094f905 JNE 0x94f90b */
    c->eip = 0x94f905u; recomp_jump(c, 0x94f907u); return;
}
__attribute__((noinline)) void fn_0094f907(X86 *RECOMP_CTX c) {
    {   /* 0094f907 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94f909u; recomp_jump(c, 0x94f913u); return;  /* 0094f909 JMP 0x94f913 */
}
__attribute__((noinline)) void fn_0094f90b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 0094f90b MOV EAX,dword ptr [EDI + 0x20] */
    {   /* 0094f90e SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094f910 SAR EAX,0x4 */
    c->eip = 0x94f910u; recomp_jump(c, 0x94f913u); return;
}
__attribute__((noinline)) void fn_0094f913(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)((uint16_t)c->r[2]);  /* 0094f913 MOVZX ESI,DX */
    {   /* 0094f916 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94f918u; recomp_jump(c, 0x94f989u); return; }  /* 0094f918 JAE 0x94f989 */
    c->eip = 0x94f918u; recomp_jump(c, 0x94f91au); return;
}
__attribute__((noinline)) void fn_0094f91a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0094f91a MOV ECX,dword ptr [EDI] */
    {   /* 0094f91c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f91d CALL 0x943ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f922u);
        recomp_call(c, 0x943ea0u);
    }
    c->eip = 0x94f91du; recomp_jump(c, 0x94f922u); return;
}
__attribute__((noinline)) void fn_0094f922(X86 *RECOMP_CTX c) {
    {   /* 0094f922 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = shl32_f(c, c->r[6], 0x4u);  /* 0094f924 SHL ESI,0x4 */
    {   /* 0094f927 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 0094f929 LEA ESP,dword ptr [ESP] */
    c->eip = 0x94f929u; recomp_jump(c, 0x94f930u); return;
}
__attribute__((noinline)) void fn_0094f930(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 0094f930 MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[1] + c->r[6] + 0x4u));  /* 0094f933 MOV EAX,dword ptr [ECX + ESI*0x1 + 0x4] */
    {   /* 0094f937 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94f939u; recomp_jump(c, 0x94f979u); return; }  /* 0094f939 JE 0x94f979 */
    c->eip = 0x94f939u; recomp_jump(c, 0x94f93bu); return;
}
__attribute__((noinline)) void fn_0094f93b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + c->r[6] + 0x8u));  /* 0094f93b MOV EDX,dword ptr [ECX + ESI*0x1 + 0x8] */
    {   /* 0094f93f SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    c->r[0] = 0x2aaaaaabu;  /* 0094f941 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0094f946 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0094f948 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0094f94b MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0094f94d SHR EAX,0x1f */
    {   /* 0094f950 ADD EAX,EDX */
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
    {   /* 0094f952 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94f954u; recomp_jump(c, 0x94f979u); return; }  /* 0094f954 JAE 0x94f979 */
    c->eip = 0x94f954u; recomp_jump(c, 0x94f956u); return;
}
__attribute__((noinline)) void fn_0094f956(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[6] + 0x4u));  /* 0094f956 MOV EAX,dword ptr [ECX + ESI*0x1 + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0094f95a MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0094f95d ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 0094f95f ADD ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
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
    c->r[1] = rd32((c->r[1] + 0x28u));  /* 0094f961 MOV ECX,dword ptr [ECX + 0x28] */
    {   /* 0094f964 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 0094f965 MOVZX EAX,word ptr [ESP + 0x14] */
    {   /* 0094f96a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094f96b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094f96c MOV ECX,EDI */
    {   /* 0094f96e CALL 0x949050 */
        c->r[4] -= 4; wr32(c->r[4], 0x94f973u);
        recomp_call(c, 0x949050u);
    }
    c->eip = 0x94f96eu; recomp_jump(c, 0x94f973u); return;
}
__attribute__((noinline)) void fn_0094f973(X86 *RECOMP_CTX c) {
    {   /* 0094f973 INC EBX */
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
    {   /* 0094f974 ADD EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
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
    c->eip = 0x94f977u; recomp_jump(c, 0x94f930u); return;  /* 0094f977 JMP 0x94f930 */
}
__attribute__((noinline)) void fn_0094f979(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0094f979 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0094f97d INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0094f97e MOV dword ptr [ESP + 0x10],EAX */
    c->r[2] = c->r[0];  /* 0094f982 MOV EDX,EAX */
    c->eip = 0x94f984u; recomp_jump(c, 0x94f900u); return;  /* 0094f984 JMP 0x94f900 */
}
__attribute__((noinline)) void fn_0094f989(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x9cu));  /* 0094f989 MOV ECX,dword ptr [ESP + 0x9c] */
    {   /* 0094f990 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094f991 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094f992 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0094f993 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094f994 MOV dword ptr FS:[0x0],ECX */
    {   /* 0094f99b ADD ESP,0x98 */
        uint32_t a_ = c->r[4], b_ = 0x98u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0094f9a1 RET 0x8 */
}
__attribute__((noinline)) void fn_0094f9b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4cu));  /* 0094f9b0 MOV EAX,dword ptr [ECX + 0x4c] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0094f9b3 MOV EDX,dword ptr [ESP + 0x4] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0094f9b7 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x50u));  /* 0094f9b9 MOV EAX,dword ptr [ECX + 0x50] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0094f9bc MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0094f9c0 MOV dword ptr [ECX],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0094f9c2 RET 0x8 */
}
__attribute__((noinline)) void fn_0094f9d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0094f9d0 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0094f9d4 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4cu), (uint32_t)(c->r[0]));  /* 0094f9d8 MOV dword ptr [ECX + 0x4c],EAX */
    wr32((c->r[1] + 0x50u), (uint32_t)(c->r[2]));  /* 0094f9db MOV dword ptr [ECX + 0x50],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0094f9de RET 0x8 */
}
__attribute__((noinline)) void fn_0094f9f0(X86 *RECOMP_CTX c) {
    {   /* 0094f9f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0094f9f1 FLD float ptr [ECX + 0xc] */
    {   /* 0094f9f4 FSUB float ptr [0xb53d90] */
        double v_ = (double)rdf32(0xb53d90u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 0094f9fa FLD float ptr [ECX + 0x8] */
    {   /* 0094f9fd FSUB float ptr [0xb53d8c] */
        double v_ = (double)rdf32(0xb53d8cu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0094fa03 FLD float ptr [ECX + 0x4] */
    {   /* 0094fa06 FSUB float ptr [0xb53d88] */
        double v_ = (double)rdf32(0xb53d88u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0094fa0c FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0094fa0e FMUL ST1 */
    fpush_st(c, 2);  /* 0094fa10 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0094fa12 FMUL ST3 */
    {   /* 0094fa14 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0094fa16 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0094fa18 FMUL ST4 */
    {   /* 0094fa1a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0094fa1c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[4]);  /* 0094fa1f MOV EAX,dword ptr [ESP] */
    fdrop(c);  /* 0094fa22 FSTP ST0 */
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0094fa24 SAR EAX,0x1 */
    fdrop(c);  /* 0094fa26 FSTP ST0 */
    {   /* 0094fa28 ADD EAX,0x1fc00000 */
        uint32_t a_ = c->r[0], b_ = 0x1fc00000u;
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
    fdrop(c);  /* 0094fa2d FSTP ST0 */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0094fa2f MOV dword ptr [ESP],EAX */
    fpush(c, (double)rdf32(c->r[4]));  /* 0094fa32 FLD float ptr [ESP] */
    {   /* 0094fa35 FSUB float ptr [ECX + 0x44] */
        double v_ = (double)rdf32((c->r[1] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x40u)));  /* 0094fa38 FLD float ptr [ECX + 0x40] */
    {   /* 0094fa3b FSUB float ptr [ECX + 0x44] */
        double v_ = (double)rdf32((c->r[1] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0094fa3e FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0094fa40 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));  /* 0094fa46 FCOM float ptr [0x9eb4e0] */
    wrf32((c->r[1] + 0x14u), fto_float(c, ST(c, 0)));  /* 0094fa4c FST float ptr [ECX + 0x14] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094fa4f FNSTSW AX */
    {   /* 0094fa51 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94fa54u; recomp_jump(c, 0x94fa64u); return; }  /* 0094fa54 JNE 0x94fa64 */
    c->eip = 0x94fa54u; recomp_jump(c, 0x94fa56u); return;
}
__attribute__((noinline)) void fn_0094fa56(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0094fa56 FSTP ST0 */
    wr32((c->r[1] + 0x14u), (uint32_t)(0x3f800000u));  /* 0094fa58 MOV dword ptr [ECX + 0x14],0x3f800000 */
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0094fa5f FLD float ptr [ECX + 0x14] */
    {   /* 0094fa62 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094fa63 RET */
}
__attribute__((noinline)) void fn_0094fa64(X86 *RECOMP_CTX c) {
    {   /* 0094fa64 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094fa6a FNSTSW AX */
    {   /* 0094fa6c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x94fa6fu; recomp_jump(c, 0x94fa78u); return; }  /* 0094fa6f JP 0x94fa78 */
    c->eip = 0x94fa6fu; recomp_jump(c, 0x94fa71u); return;
}
__attribute__((noinline)) void fn_0094fa71(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x14u), (uint32_t)(0x0u));  /* 0094fa71 MOV dword ptr [ECX + 0x14],0x0 */
    c->eip = 0x94fa71u; recomp_jump(c, 0x94fa78u); return;
}
__attribute__((noinline)) void fn_0094fa78(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0094fa78 FLD float ptr [ECX + 0x14] */
    {   /* 0094fa7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094fa7c RET */
}
__attribute__((noinline)) void fn_0094fa80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0094fa80 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0094fa84 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[0]));  /* 0094fa88 MOV dword ptr [ECX + 0x44],EAX */
    wr32((c->r[1] + 0x40u), (uint32_t)(c->r[2]));  /* 0094fa8b MOV dword ptr [ECX + 0x40],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0094fa8e RET 0x8 */
}
__attribute__((noinline)) void fn_0094faa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0094faa0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0094faa4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094faa6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094faa7 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x94faa9u; recomp_jump(c, 0x94fad6u); return; }  /* 0094faa9 JNE 0x94fad6 */
    c->eip = 0x94faa9u; recomp_jump(c, 0x94faabu); return;
}
__attribute__((noinline)) void fn_0094faab(X86 *RECOMP_CTX c) {
    {   /* 0094faab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x20u);  /* 0094faac LEA EDI,dword ptr [ESI + 0x20] */
    {   /* 0094faaf PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094fab1 MOV ECX,EDI */
    {   /* 0094fab3 CALL 0x93efb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fab8u);
        recomp_call(c, 0x93efb0u);
    }
    c->eip = 0x94fab3u; recomp_jump(c, 0x94fab8u); return;
}
__attribute__((noinline)) void fn_0094fab8(X86 *RECOMP_CTX c) {
    {   /* 0094fab8 PUSH 0x49742400 */
        uint32_t v_ = 0x49742400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fabd PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0094fac2 MOV ECX,EDI */
    {   /* 0094fac4 CALL 0x93ef90 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fac9u);
        recomp_call(c, 0x93ef90u);
    }
    c->eip = 0x94fac4u; recomp_jump(c, 0x94fac9u); return;
}
__attribute__((noinline)) void fn_0094fac9(X86 *RECOMP_CTX c) {
    {   /* 0094fac9 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x94faceu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x94fac9u; recomp_jump(c, 0x94faceu); return;
}
__attribute__((noinline)) void fn_0094face(X86 *RECOMP_CTX c) {
    {   /* 0094face POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0094facf MOV dword ptr [ESI + 0x48],EAX */
    {   /* 0094fad2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094fad3 RET 0x4 */
}
__attribute__((noinline)) void fn_0094fad6(X86 *RECOMP_CTX c) {
    {   /* 0094fad6 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x94fad9u; recomp_jump(c, 0x94fadeu); return; }  /* 0094fad9 JE 0x94fade */
    c->eip = 0x94fad9u; recomp_jump(c, 0x94fadbu); return;
}
__attribute__((noinline)) void fn_0094fadb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0094fadb MOV dword ptr [ESI + 0x48],EAX */
    c->eip = 0x94fadbu; recomp_jump(c, 0x94fadeu); return;
}
__attribute__((noinline)) void fn_0094fade(X86 *RECOMP_CTX c) {
    {   /* 0094fade POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094fadf RET 0x4 */
}
__attribute__((noinline)) void fn_0094faf0(X86 *RECOMP_CTX c) {
    {   /* 0094faf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094faf1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0094faf3 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0094faf7 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fafcu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94faf7u; recomp_jump(c, 0x94fafcu); return;
}
__attribute__((noinline)) void fn_0094fafc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[0]));  /* 0094fafc MOV dword ptr [ESI + 0x54],EAX */
    {   /* 0094faff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094fb00 RET 0x4 */
}
__attribute__((noinline)) void fn_0094fb10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0094fb10 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0094fb14 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0094fb18 SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    {   /* 0094fb1a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0094fb1b SAR EAX,0x2 */
    c->r[6] = c->r[0] * 4u;  /* 0094fb1e LEA ESI,dword ptr [EAX*0x4] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0094fb25 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0094fb29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fb2a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fb2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fb2c CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fb31u);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x94fb2cu; recomp_jump(c, 0x94fb31u); return;
}
__attribute__((noinline)) void fn_0094fb31(X86 *RECOMP_CTX c) {
    {   /* 0094fb31 ADD ESP,0xc */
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
    {   /* 0094fb34 ADD EAX,ESI */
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
    {   /* 0094fb36 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094fb37 RET */
}
__attribute__((noinline)) void fn_0094fb40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0094fb40 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0094fb44 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0094fb48 SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0094fb4a SAR EAX,0x2 */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0094fb4d SHL EAX,0x2 */
    {   /* 0094fb50 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fb51 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0094fb52 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0094fb56 SUB ECX,EAX */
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
    {   /* 0094fb58 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fb59 CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fb5eu);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x94fb59u; recomp_jump(c, 0x94fb5eu); return;
}
__attribute__((noinline)) void fn_0094fb5e(X86 *RECOMP_CTX c) {
    {   /* 0094fb5e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094fb61 RET */
}
__attribute__((noinline)) void fn_0094fb70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0094fb70 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0094fb74 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0094fb78 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0094fb7a MOV EAX,dword ptr [ESP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x94fb7eu; recomp_jump(c, 0x94fb94u); return; }  /* 0094fb7e JE 0x94fb94 */
    c->eip = 0x94fb7eu; recomp_jump(c, 0x94fb80u); return;
}
__attribute__((noinline)) void fn_0094fb80(X86 *RECOMP_CTX c) {
    {   /* 0094fb80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x94fb80u; recomp_jump(c, 0x94fb81u); return;
}
__attribute__((noinline)) void fn_0094fb81(X86 *RECOMP_CTX c) {
    {   /* 0094fb81 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94fb83u; recomp_jump(c, 0x94fb89u); return; }  /* 0094fb83 JE 0x94fb89 */
    c->eip = 0x94fb83u; recomp_jump(c, 0x94fb85u); return;
}
__attribute__((noinline)) void fn_0094fb85(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 0094fb85 MOV ESI,dword ptr [ECX] */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0094fb87 MOV dword ptr [EAX],ESI */
    c->eip = 0x94fb87u; recomp_jump(c, 0x94fb89u); return;
}
__attribute__((noinline)) void fn_0094fb89(X86 *RECOMP_CTX c) {
    {   /* 0094fb89 ADD ECX,0x4 */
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
    {   /* 0094fb8c ADD EAX,0x4 */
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
    {   /* 0094fb8f CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94fb91u; recomp_jump(c, 0x94fb81u); return; }  /* 0094fb91 JNE 0x94fb81 */
    c->eip = 0x94fb91u; recomp_jump(c, 0x94fb93u); return;
}
__attribute__((noinline)) void fn_0094fb93(X86 *RECOMP_CTX c) {
    {   /* 0094fb93 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x94fb93u; recomp_jump(c, 0x94fb94u); return;
}
__attribute__((noinline)) void fn_0094fb94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094fb94 RET */
}
__attribute__((noinline)) void fn_0094fba0(X86 *RECOMP_CTX c) {
    {   /* 0094fba0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094fba1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094fba3 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094fba6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94fba8u; recomp_jump(c, 0x94fbb3u); return; }  /* 0094fba8 JE 0x94fbb3 */
    c->eip = 0x94fba8u; recomp_jump(c, 0x94fbaau); return;
}
__attribute__((noinline)) void fn_0094fbaa(X86 *RECOMP_CTX c) {
    {   /* 0094fbaa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fbab CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fbb0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94fbabu; recomp_jump(c, 0x94fbb0u); return;
}
__attribute__((noinline)) void fn_0094fbb0(X86 *RECOMP_CTX c) {
    {   /* 0094fbb0 ADD ESP,0x4 */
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
    c->eip = 0x94fbb0u; recomp_jump(c, 0x94fbb3u); return;
}
__attribute__((noinline)) void fn_0094fbb3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 0094fbb3 MOV dword ptr [ESI + 0x4],0x0 */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0094fbba MOV dword ptr [ESI + 0x8],0x0 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0094fbc1 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 0094fbc8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094fbc9 RET */
}
__attribute__((noinline)) void fn_0094fbd0(X86 *RECOMP_CTX c) {
    {   /* 0094fbd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0094fbd1 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0094fbd5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094fbd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0094fbd8 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 0094fbdc MOV EAX,EDI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x94fbdeu; recomp_jump(c, 0x94fbf2u); return; }  /* 0094fbde JBE 0x94fbf2 */
    c->eip = 0x94fbdeu; recomp_jump(c, 0x94fbe0u); return;
}
__attribute__((noinline)) void fn_0094fbe0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0094fbe0 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[6];  /* 0094fbe4 MOV ECX,ESI */
    {   /* 0094fbe6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x94fbe6u; recomp_jump(c, 0x94fbe7u); return;
}
__attribute__((noinline)) void fn_0094fbe7(X86 *RECOMP_CTX c) {
L_0094fbe7: ;
    c->r[3] = rd32(c->r[2]);  /* 0094fbe7 MOV EBX,dword ptr [EDX] */
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0094fbe9 MOV dword ptr [EAX],EBX */
    {   /* 0094fbeb ADD EAX,0x4 */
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
    {   /* 0094fbee DEC ECX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0094fbe7u); }  /* 0094fbef JNE 0x94fbe7 */
    c->eip = 0x94fbefu; recomp_jump(c, 0x94fbf1u); return;
}
__attribute__((noinline)) void fn_0094fbf1(X86 *RECOMP_CTX c) {
    {   /* 0094fbf1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x94fbf1u; recomp_jump(c, 0x94fbf2u); return;
}
__attribute__((noinline)) void fn_0094fbf2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + c->r[6] * 4u);  /* 0094fbf2 LEA EAX,dword ptr [EDI + ESI*0x4] */
    {   /* 0094fbf5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094fbf6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0094fbf7 RET 0xc */
}
__attribute__((noinline)) void fn_0094fc00(X86 *RECOMP_CTX c) {
    {   /* 0094fc00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094fc01 MOV ESI,ECX */
    {   /* 0094fc03 CMP dword ptr [ESI + 0x2c],0x10 */
        uint32_t ad_ = (c->r[6] + 0x2cu);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x94fc07u; recomp_jump(c, 0x94fc15u); return; }  /* 0094fc07 JB 0x94fc15 */
    c->eip = 0x94fc07u; recomp_jump(c, 0x94fc09u); return;
}
__attribute__((noinline)) void fn_0094fc09(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0094fc09 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0094fc0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fc0d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fc12u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94fc0du; recomp_jump(c, 0x94fc12u); return;
}
__attribute__((noinline)) void fn_0094fc12(X86 *RECOMP_CTX c) {
    {   /* 0094fc12 ADD ESP,0x4 */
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
    c->eip = 0x94fc12u; recomp_jump(c, 0x94fc15u); return;
}
__attribute__((noinline)) void fn_0094fc15(X86 *RECOMP_CTX c) {
    {   /* 0094fc15 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(0xfu));  /* 0094fc17 MOV dword ptr [ESI + 0x2c],0xf */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 0094fc1e MOV dword ptr [ESI + 0x28],EAX */
    wr8((c->r[6] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 0094fc21 MOV byte ptr [ESI + 0x18],AL */
    {   /* 0094fc24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094fc25 RET */
}
__attribute__((noinline)) void fn_0094fc30(X86 *RECOMP_CTX c) {
    {   /* 0094fc30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fc31 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094fc32 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x21u))) & 0xffu);  /* 0094fc34 MOV AL,byte ptr [ESI + 0x21] */
    {   /* 0094fc37 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94fc39u; recomp_jump(c, 0x94fda5u); return; }  /* 0094fc39 JE 0x94fda5 */
    c->eip = 0x94fc39u; recomp_jump(c, 0x94fc3fu); return;
}
__attribute__((noinline)) void fn_0094fc3f(X86 *RECOMP_CTX c) {
    {   /* 0094fc3f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fc40 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 0094fc41 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 0094fc44 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094fc46 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x94fc48u; recomp_jump(c, 0x94fc5au); return; }  /* 0094fc48 JE 0x94fc5a */
    c->eip = 0x94fc48u; recomp_jump(c, 0x94fc4au); return;
}
__attribute__((noinline)) void fn_0094fc4a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0094fc4a MOV ECX,EDI */
    {   /* 0094fc4c CALL 0x9409c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fc51u);
        recomp_call(c, 0x9409c0u);
    }
    c->eip = 0x94fc4cu; recomp_jump(c, 0x94fc51u); return;
}
__attribute__((noinline)) void fn_0094fc51(X86 *RECOMP_CTX c) {
    {   /* 0094fc51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fc52 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fc57u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94fc52u; recomp_jump(c, 0x94fc57u); return;
}
__attribute__((noinline)) void fn_0094fc57(X86 *RECOMP_CTX c) {
    {   /* 0094fc57 ADD ESP,0x4 */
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
    c->eip = 0x94fc57u; recomp_jump(c, 0x94fc5au); return;
}
__attribute__((noinline)) void fn_0094fc5a(X86 *RECOMP_CTX c) {
    {   /* 0094fc5a CMP dword ptr [ESI + 0xc0],EBP */
        uint32_t ad_ = (c->r[6] + 0xc0u);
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
    {   /* 0094fc60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[5]));  /* 0094fc61 MOV dword ptr [ESI + 0x58],EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0094fc64 MOV dword ptr [ESP + 0x10],EBP */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x94fc68u; recomp_jump(c, 0x94fd0bu); return; }  /* 0094fc68 JLE 0x94fd0b */
    c->eip = 0x94fc68u; recomp_jump(c, 0x94fc6eu); return;
}
__attribute__((noinline)) void fn_0094fc6e(X86 *RECOMP_CTX c) {
    {   /* 0094fc6e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94fc6eu; recomp_jump(c, 0x94fc70u); return;
}
__attribute__((noinline)) void fn_0094fc70(X86 *RECOMP_CTX c) {
    {   /* 0094fc70 CMP dword ptr [ESI + 0xd4],EBP */
        uint32_t ad_ = (c->r[6] + 0xd4u);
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
    if (c->eflags_zf) { c->eip = 0x94fc76u; recomp_jump(c, 0x94fcf1u); return; }  /* 0094fc76 JE 0x94fcf1 */
    c->eip = 0x94fc76u; recomp_jump(c, 0x94fc78u); return;
}
__attribute__((noinline)) void fn_0094fc78(X86 *RECOMP_CTX c) {
    c->eip = 0x94fc78u; recomp_jump(c, 0x94fc80u); return;  /* 0094fc78 JMP 0x94fc80 */
}
__attribute__((noinline)) void fn_0094fc80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd4u));  /* 0094fc80 MOV EAX,dword ptr [ESI + 0xd4] */
    c->r[2] = rd32((c->r[3] + c->r[0] + 0x4u));  /* 0094fc86 MOV EDX,dword ptr [EBX + EAX*0x1 + 0x4] */
    {   /* 0094fc8a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[3] + c->r[0]);  /* 0094fc8c LEA ECX,dword ptr [EBX + EAX*0x1] */
    if (c->eflags_zf) { c->eip = 0x94fc8fu; recomp_jump(c, 0x94fccbu); return; }  /* 0094fc8f JE 0x94fccb */
    c->eip = 0x94fc8fu; recomp_jump(c, 0x94fc91u); return;
}
__attribute__((noinline)) void fn_0094fc91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0094fc91 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0094fc94 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0094fc96 SAR EAX,0x2 */
    {   /* 0094fc99 CMP EBP,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x94fc9bu; recomp_jump(c, 0x94fccbu); return; }  /* 0094fc9b JAE 0x94fccb */
    c->eip = 0x94fc9bu; recomp_jump(c, 0x94fc9du); return;
}
__attribute__((noinline)) void fn_0094fc9d(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[5] * 4u;  /* 0094fc9d LEA EDI,dword ptr [EBP*0x4] */
    c->r[0] = c->r[2];  /* 0094fca4 MOV EAX,EDX */
    {   /* 0094fca6 ADD EAX,EDI */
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
    c->r[0] = rd32(c->r[0]);  /* 0094fca8 MOV EAX,dword ptr [EAX] */
    {   /* 0094fcaa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94fcacu; recomp_jump(c, 0x94fcb6u); return; }  /* 0094fcac JE 0x94fcb6 */
    c->eip = 0x94fcacu; recomp_jump(c, 0x94fcaeu); return;
}
__attribute__((noinline)) void fn_0094fcae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0094fcae MOV EDX,dword ptr [EAX] */
    {   /* 0094fcb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0094fcb2 MOV ECX,EAX */
    {   /* 0094fcb4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x94fcb6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x94fcb4u; recomp_jump(c, 0x94fcb6u); return;
}
__attribute__((noinline)) void fn_0094fcb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd4u));  /* 0094fcb6 MOV EAX,dword ptr [ESI + 0xd4] */
    c->r[0] = rd32((c->r[3] + c->r[0] + 0x4u));  /* 0094fcbc MOV EAX,dword ptr [EBX + EAX*0x1 + 0x4] */
    {   /* 0094fcc0 ADD EAX,EDI */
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
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0094fcc2 MOV dword ptr [EAX],0x0 */
    {   /* 0094fcc8 INC EBP */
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
    c->eip = 0x94fcc9u; recomp_jump(c, 0x94fc80u); return;  /* 0094fcc9 JMP 0x94fc80 */
}
__attribute__((noinline)) void fn_0094fccb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xd4u));  /* 0094fccb MOV EDI,dword ptr [ESI + 0xd4] */
    c->r[0] = rd32((c->r[7] + c->r[3] + 0x4u));  /* 0094fcd1 MOV EAX,dword ptr [EDI + EBX*0x1 + 0x4] */
    {   /* 0094fcd5 ADD EDI,EBX */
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
    {   /* 0094fcd7 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094fcd9 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x94fcdbu; recomp_jump(c, 0x94fce6u); return; }  /* 0094fcdb JE 0x94fce6 */
    c->eip = 0x94fcdbu; recomp_jump(c, 0x94fcddu); return;
}
__attribute__((noinline)) void fn_0094fcdd(X86 *RECOMP_CTX c) {
    {   /* 0094fcdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fcde CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fce3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94fcdeu; recomp_jump(c, 0x94fce3u); return;
}
__attribute__((noinline)) void fn_0094fce3(X86 *RECOMP_CTX c) {
    {   /* 0094fce3 ADD ESP,0x4 */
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
    c->eip = 0x94fce3u; recomp_jump(c, 0x94fce6u); return;
}
__attribute__((noinline)) void fn_0094fce6(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 0094fce6 MOV dword ptr [EDI + 0x4],EBP */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[5]));  /* 0094fce9 MOV dword ptr [EDI + 0x8],EBP */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[5]));  /* 0094fcec MOV dword ptr [EDI + 0xc],EBP */
    {   /* 0094fcef XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94fcefu; recomp_jump(c, 0x94fcf1u); return;
}
__attribute__((noinline)) void fn_0094fcf1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0094fcf1 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0xc0u));  /* 0094fcf5 MOV ECX,dword ptr [ESI + 0xc0] */
    {   /* 0094fcfb INC EAX */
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
    {   /* 0094fcfc ADD EBX,0x10 */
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
    {   /* 0094fcff CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0094fd01 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x94fd05u; recomp_jump(c, 0x94fc70u); return; }  /* 0094fd05 JL 0x94fc70 */
    c->eip = 0x94fd05u; recomp_jump(c, 0x94fd0bu); return;
}
__attribute__((noinline)) void fn_0094fd0b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd4u));  /* 0094fd0b MOV EAX,dword ptr [ESI + 0xd4] */
    {   /* 0094fd11 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x94fd13u; recomp_jump(c, 0x94fd32u); return; }  /* 0094fd13 JE 0x94fd32 */
    c->eip = 0x94fd13u; recomp_jump(c, 0x94fd15u); return;
}
__attribute__((noinline)) void fn_0094fd15(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 0094fd15 MOV ECX,dword ptr [EAX + -0x4] */
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 0094fd18 LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 0094fd1b PUSH 0x94fba0 */
        uint32_t v_ = 0x94fba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fd20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fd21 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fd23 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fd24 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x94fd29u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x94fd24u; recomp_jump(c, 0x94fd29u); return;
}
__attribute__((noinline)) void fn_0094fd29(X86 *RECOMP_CTX c) {
    {   /* 0094fd29 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fd2a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fd2fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94fd2au; recomp_jump(c, 0x94fd2fu); return;
}
__attribute__((noinline)) void fn_0094fd2f(X86 *RECOMP_CTX c) {
    {   /* 0094fd2f ADD ESP,0x4 */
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
    c->eip = 0x94fd2fu; recomp_jump(c, 0x94fd32u); return;
}
__attribute__((noinline)) void fn_0094fd32(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[5]));  /* 0094fd32 MOV dword ptr [ESI + 0xd4],EBP */
    {   /* 0094fd38 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[3];  /* 0094fd3a LEA EBX,dword ptr [EBX] */
    c->eip = 0x94fd3au; recomp_jump(c, 0x94fd40u); return;
}
__attribute__((noinline)) void fn_0094fd40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 0094fd40 MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 0094fd43 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x94fd45u; recomp_jump(c, 0x94fd85u); return; }  /* 0094fd45 JE 0x94fd85 */
    c->eip = 0x94fd45u; recomp_jump(c, 0x94fd47u); return;
}
__attribute__((noinline)) void fn_0094fd47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 0094fd47 MOV EAX,dword ptr [ESI + 0x68] */
    {   /* 0094fd4a SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0094fd4c SAR EAX,0x2 */
    {   /* 0094fd4f CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x94fd51u; recomp_jump(c, 0x94fd85u); return; }  /* 0094fd51 JAE 0x94fd85 */
    c->eip = 0x94fd51u; recomp_jump(c, 0x94fd53u); return;
}
__attribute__((noinline)) void fn_0094fd53(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[3] * 4u;  /* 0094fd53 LEA EDI,dword ptr [EBX*0x4] */
    c->r[0] = c->r[1];  /* 0094fd5a MOV EAX,ECX */
    c->r[5] = rd32((c->r[0] + c->r[7]));  /* 0094fd5c MOV EBP,dword ptr [EAX + EDI*0x1] */
    {   /* 0094fd5f ADD EAX,EDI */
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
    {   /* 0094fd61 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x94fd63u; recomp_jump(c, 0x94fd75u); return; }  /* 0094fd63 JE 0x94fd75 */
    c->eip = 0x94fd63u; recomp_jump(c, 0x94fd65u); return;
}
__attribute__((noinline)) void fn_0094fd65(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0094fd65 MOV ECX,EBP */
    {   /* 0094fd67 CALL 0x9547f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fd6cu);
        recomp_call(c, 0x9547f0u);
    }
    c->eip = 0x94fd67u; recomp_jump(c, 0x94fd6cu); return;
}
__attribute__((noinline)) void fn_0094fd6c(X86 *RECOMP_CTX c) {
    {   /* 0094fd6c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fd6d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fd72u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94fd6du; recomp_jump(c, 0x94fd72u); return;
}
__attribute__((noinline)) void fn_0094fd72(X86 *RECOMP_CTX c) {
    {   /* 0094fd72 ADD ESP,0x4 */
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
    c->eip = 0x94fd72u; recomp_jump(c, 0x94fd75u); return;
}
__attribute__((noinline)) void fn_0094fd75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 0094fd75 MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 0094fd78 ADD EAX,EDI */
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
    {   /* 0094fd7a INC EBX */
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
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0094fd7b MOV dword ptr [EAX],0x0 */
    {   /* 0094fd81 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94fd83u; recomp_jump(c, 0x94fd40u); return;  /* 0094fd83 JMP 0x94fd40 */
}
__attribute__((noinline)) void fn_0094fd85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 0094fd85 MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 0094fd88 CMP EAX,EBP */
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
    {   /* 0094fd8a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x94fd8bu; recomp_jump(c, 0x94fd96u); return; }  /* 0094fd8b JE 0x94fd96 */
    c->eip = 0x94fd8bu; recomp_jump(c, 0x94fd8du); return;
}
__attribute__((noinline)) void fn_0094fd8d(X86 *RECOMP_CTX c) {
    {   /* 0094fd8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fd8e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fd93u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x94fd8eu; recomp_jump(c, 0x94fd93u); return;
}
__attribute__((noinline)) void fn_0094fd93(X86 *RECOMP_CTX c) {
    {   /* 0094fd93 ADD ESP,0x4 */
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
    c->eip = 0x94fd93u; recomp_jump(c, 0x94fd96u); return;
}
__attribute__((noinline)) void fn_0094fd96(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[5]));  /* 0094fd96 MOV dword ptr [ESI + 0x64],EBP */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[5]));  /* 0094fd99 MOV dword ptr [ESI + 0x68],EBP */
    wr32((c->r[6] + 0x6cu), (uint32_t)(c->r[5]));  /* 0094fd9c MOV dword ptr [ESI + 0x6c],EBP */
    {   /* 0094fd9f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x21u), (uint8_t)(0x0u));  /* 0094fda0 MOV byte ptr [ESI + 0x21],0x0 */
    {   /* 0094fda4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x94fda4u; recomp_jump(c, 0x94fda5u); return;
}
__attribute__((noinline)) void fn_0094fda5(X86 *RECOMP_CTX c) {
    {   /* 0094fda5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094fda6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0094fda7 RET */
}
__attribute__((noinline)) void fn_0094fdb0(X86 *RECOMP_CTX c) {
    {   /* 0094fdb0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fdb2 PUSH 0x997578 */
        uint32_t v_ = 0x997578u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0094fdb7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094fdbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094fdbe MOV dword ptr FS:[0x0],ESP */
    {   /* 0094fdc5 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    {   /* 0094fdc8 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fdca PUSH 0x9f8a10 */
        uint32_t v_ = 0x9f8a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0094fdcf LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xfu));  /* 0094fdd3 MOV dword ptr [ESP + 0x20],0xf */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0094fddb MOV dword ptr [ESP + 0x1c],0x0 */
    wr8((c->r[4] + 0xcu), (uint8_t)(0x0u));  /* 0094fde3 MOV byte ptr [ESP + 0xc],0x0 */
    {   /* 0094fde8 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fdedu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x94fde8u; recomp_jump(c, 0x94fdedu); return;
}
__attribute__((noinline)) void fn_0094fded(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[4];  /* 0094fded LEA EAX,dword ptr [ESP] */
    {   /* 0094fdf0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0094fdf1 LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x50u), (uint32_t)(0x0u));  /* 0094fdf5 MOV dword ptr [ESP + 0x50],0x0 */
    {   /* 0094fdfd CALL 0x413fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fe02u);
        recomp_call(c, 0x413fd0u);
    }
    c->eip = 0x94fdfdu; recomp_jump(c, 0x94fe02u); return;
}
__attribute__((noinline)) void fn_0094fe02(X86 *RECOMP_CTX c) {
    {   /* 0094fe02 PUSH 0xa7d3c8 */
        uint32_t v_ = 0xa7d3c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0094fe07 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0094fe0b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x9f8a08u));  /* 0094fe0c MOV dword ptr [ESP + 0x24],0x9f8a08 */
    {   /* 0094fe14 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x94fe19u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x94fe14u; recomp_jump(c, 0x94fe19u); return;
}
__attribute__((noinline)) void fn_0094fe20(X86 *RECOMP_CTX c) {
    {   /* 0094fe20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0094fe21 MOV ESI,ECX */
    {   /* 0094fe23 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0094fe24 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0094fe28 MOV AL,byte ptr [EDI] */
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[0]));  /* 0094fe2a MOV byte ptr [ESI],AL */
    c->r[1] = (c->r[7] + 0x4u);  /* 0094fe2c LEA ECX,dword ptr [EDI + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 0094fe2f MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[6] + 0x4u);  /* 0094fe31 LEA EDX,dword ptr [ESI + 0x4] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0094fe34 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0094fe36 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 0094fe39 MOV dword ptr [EDX + 0x4],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0094fe3c MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0094fe3f MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = rd32((c->r[7] + 0x10u));  /* 0094fe42 MOV EDX,dword ptr [EDI + 0x10] */
    {   /* 0094fe45 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[6] + 0x14u);  /* 0094fe47 LEA ECX,dword ptr [ESI + 0x14] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[2]));  /* 0094fe4a MOV dword ptr [ESI + 0x10],EDX */
    {   /* 0094fe4d PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[0]));  /* 0094fe4f MOV dword ptr [ECX + 0x14],EAX */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0094fe52 MOV dword ptr [ECX + 0x18],0xf */
    {   /* 0094fe59 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0094fe5a MOV byte ptr [ECX + 0x4],AL */
    c->r[0] = (c->r[7] + 0x14u);  /* 0094fe5d LEA EAX,dword ptr [EDI + 0x14] */
    {   /* 0094fe60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fe61 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fe66u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x94fe61u; recomp_jump(c, 0x94fe66u); return;
}
__attribute__((noinline)) void fn_0094fe66(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x30u);  /* 0094fe66 LEA ECX,dword ptr [EDI + 0x30] */
    c->r[0] = rd32(c->r[1]);  /* 0094fe69 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[6] + 0x30u);  /* 0094fe6b LEA EDX,dword ptr [ESI + 0x30] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0094fe6e MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0094fe70 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 0094fe73 MOV dword ptr [EDX + 0x4],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0094fe76 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0094fe79 MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = (c->r[7] + 0x3cu);  /* 0094fe7c LEA EDX,dword ptr [EDI + 0x3c] */
    c->r[1] = rd32(c->r[2]);  /* 0094fe7f MOV ECX,dword ptr [EDX] */
    c->r[0] = (c->r[6] + 0x3cu);  /* 0094fe81 LEA EAX,dword ptr [ESI + 0x3c] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0094fe84 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0094fe86 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0094fe89 MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0094fe8c MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0094fe8f MOV dword ptr [EAX + 0x8],EDX */
    {   /* 0094fe92 ADD EDI,0x48 */
        uint32_t a_ = c->r[7], b_ = 0x48u;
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
    c->r[1] = rd32(c->r[7]);  /* 0094fe95 MOV ECX,dword ptr [EDI] */
    c->r[0] = (c->r[6] + 0x48u);  /* 0094fe97 LEA EAX,dword ptr [ESI + 0x48] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0094fe9a MOV dword ptr [EAX],ECX */
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0094fe9c MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0094fe9f MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0094fea2 MOV ECX,dword ptr [EDI + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0094fea5 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0094fea8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0094fea9 MOV EAX,ESI */
    {   /* 0094feab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094feac RET 0x4 */
}
__attribute__((noinline)) void fn_0094feb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0094feb0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0094feb6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094feb8 PUSH 0x997578 */
        uint32_t v_ = 0x997578u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094febd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0094febe MOV dword ptr FS:[0x0],ESP */
    {   /* 0094fec5 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    {   /* 0094fec8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094fec9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x5cu));  /* 0094feca MOV ESI,dword ptr [ESP + 0x5c] */
    {   /* 0094fece PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0094fecf MOV EDI,ECX */
    c->r[1] = c->r[6];  /* 0094fed1 MOV ECX,ESI */
    {   /* 0094fed3 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fed8u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94fed3u; recomp_jump(c, 0x94fed8u); return;
}
__attribute__((noinline)) void fn_0094fed8(X86 *RECOMP_CTX c) {
    c->r[3] = 0x3dcccccdu;  /* 0094fed8 MOV EBX,0x3dcccccd */
    c->r[1] = c->r[1];  /* 0094fedd LEA ECX,dword ptr [ECX] */
    c->eip = 0x94feddu; recomp_jump(c, 0x94fee0u); return;
}
__attribute__((noinline)) void fn_0094fee0(X86 *RECOMP_CTX c) {
    {   /* 0094fee0 ADD EAX,0xffffdcd1 */
        uint32_t a_ = c->r[0], b_ = 0xffffdcd1u;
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
    {   /* 0094fee5 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x94fee8u; recomp_jump(c, 0x94ff96u); return; }  /* 0094fee8 JA 0x94ff96 */
    c->eip = 0x94fee8u; recomp_jump(c, 0x94feeeu); return;
}
__attribute__((noinline)) void fn_0094feee(X86 *RECOMP_CTX c) {
    {   /* 0094feee JMP dword ptr [EAX*0x4 + 0x94ffdc] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x94ffdcu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0094fef5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094fef5 MOV ECX,ESI */
    {   /* 0094fef7 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94fefcu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94fef7u; recomp_jump(c, 0x94fefcu); return;
}
__attribute__((noinline)) void fn_0094fefc(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x70u), (uint32_t)(c->r[0]));  /* 0094fefc MOV dword ptr [EDI + 0x70],EAX */
    c->eip = 0x94feffu; recomp_jump(c, 0x94ff70u); return;  /* 0094feff JMP 0x94ff70 */
}
__attribute__((noinline)) void fn_0094ff01(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ff01 MOV ECX,ESI */
    {   /* 0094ff03 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ff08u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94ff03u; recomp_jump(c, 0x94ff08u); return;
}
__attribute__((noinline)) void fn_0094ff08(X86 *RECOMP_CTX c) {
    {   /* 0094ff08 FSTP float ptr [EDI + 0xdc] */
        wrf32((c->r[7] + 0xdcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94ff0eu; recomp_jump(c, 0x94ff70u); return;  /* 0094ff0e JMP 0x94ff70 */
}
__attribute__((noinline)) void fn_0094ff10(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ff10 MOV ECX,ESI */
    {   /* 0094ff12 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ff17u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94ff12u; recomp_jump(c, 0x94ff17u); return;
}
__attribute__((noinline)) void fn_0094ff17(X86 *RECOMP_CTX c) {
    wrf32((c->r[7] + 0xe4u), fto_float(c, ST(c, 0)));  /* 0094ff17 FST float ptr [EDI + 0xe4] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0094ff1d FLD float ptr [0xa60f94] */
    fxch(c, 1);  /* 0094ff23 FXCH ST0,ST1 */
    {   /* 0094ff25 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0094ff27 FNSTSW AX */
    {   /* 0094ff29 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x94ff2cu; recomp_jump(c, 0x94ff70u); return; }  /* 0094ff2c JP 0x94ff70 */
    c->eip = 0x94ff2cu; recomp_jump(c, 0x94ff2eu); return;
}
__attribute__((noinline)) void fn_0094ff2e(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xe4u), (uint32_t)(c->r[3]));  /* 0094ff2e MOV dword ptr [EDI + 0xe4],EBX */
    c->eip = 0x94ff34u; recomp_jump(c, 0x94ff70u); return;  /* 0094ff34 JMP 0x94ff70 */
}
__attribute__((noinline)) void fn_0094ff36(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ff36 MOV ECX,ESI */
    {   /* 0094ff38 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ff3du);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94ff38u; recomp_jump(c, 0x94ff3du); return;
}
__attribute__((noinline)) void fn_0094ff3d(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xc0u), (uint32_t)(c->r[0]));  /* 0094ff3d MOV dword ptr [EDI + 0xc0],EAX */
    c->eip = 0x94ff43u; recomp_jump(c, 0x94ff70u); return;  /* 0094ff43 JMP 0x94ff70 */
}
__attribute__((noinline)) void fn_0094ff45(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ff45 MOV ECX,ESI */
    {   /* 0094ff47 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ff4cu);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94ff47u; recomp_jump(c, 0x94ff4cu); return;
}
__attribute__((noinline)) void fn_0094ff4c(X86 *RECOMP_CTX c) {
    {   /* 0094ff4c FSTP float ptr [EDI + 0xe0] */
        wrf32((c->r[7] + 0xe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94ff52u; recomp_jump(c, 0x94ff70u); return;  /* 0094ff52 JMP 0x94ff70 */
}
__attribute__((noinline)) void fn_0094ff54(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ff54 MOV ECX,ESI */
    {   /* 0094ff56 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ff5bu);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94ff56u; recomp_jump(c, 0x94ff5bu); return;
}
__attribute__((noinline)) void fn_0094ff5b(X86 *RECOMP_CTX c) {
    {   /* 0094ff5b FSTP float ptr [EDI + 0xe8] */
        wrf32((c->r[7] + 0xe8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94ff61u; recomp_jump(c, 0x94ff70u); return;  /* 0094ff61 JMP 0x94ff70 */
}
__attribute__((noinline)) void fn_0094ff63(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ff63 MOV ECX,ESI */
    {   /* 0094ff65 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ff6au);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x94ff65u; recomp_jump(c, 0x94ff6au); return;
}
__attribute__((noinline)) void fn_0094ff6a(X86 *RECOMP_CTX c) {
    {   /* 0094ff6a FSTP float ptr [EDI + 0xec] */
        wrf32((c->r[7] + 0xecu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x94ff6au; recomp_jump(c, 0x94ff70u); return;
}
__attribute__((noinline)) void fn_0094ff70(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0094ff70 MOV ECX,ESI */
    {   /* 0094ff72 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ff77u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x94ff72u; recomp_jump(c, 0x94ff77u); return;
}
__attribute__((noinline)) void fn_0094ff77(X86 *RECOMP_CTX c) {
    {   /* 0094ff77 CMP EAX,0x232e */
        uint32_t a_ = c->r[0], b_ = 0x232eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94ff7cu; recomp_jump(c, 0x94fee0u); return; }  /* 0094ff7c JNE 0x94fee0 */
    c->eip = 0x94ff7cu; recomp_jump(c, 0x94ff82u); return;
}
__attribute__((noinline)) void fn_0094ff82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0094ff82 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0094ff86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0094ff87 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0094ff88 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0094ff89 MOV dword ptr FS:[0x0],ECX */
    {   /* 0094ff90 ADD ESP,0x50 */
        uint32_t a_ = c->r[4], b_ = 0x50u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0094ff93 RET 0x4 */
}
__attribute__((noinline)) void fn_0094ff96(X86 *RECOMP_CTX c) {
    {   /* 0094ff96 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ff98 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0094ff9a PUSH 0xa60428 */
        uint32_t v_ = 0xa60428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0094ff9f LEA ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xfu));  /* 0094ffa3 MOV dword ptr [ESP + 0x2c],0xf */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0094ffab MOV dword ptr [ESP + 0x28],EBX */
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[3]));  /* 0094ffaf MOV byte ptr [ESP + 0x18],BL */
    {   /* 0094ffb3 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ffb8u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x94ffb3u; recomp_jump(c, 0x94ffb8u); return;
}
__attribute__((noinline)) void fn_0094ffb8(X86 *RECOMP_CTX c) {
    {   /* 0094ffb8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 0094ffb9 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0094ffbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0094ffbe LEA ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[3]));  /* 0094ffc2 MOV dword ptr [ESP + 0x60],EBX */
    {   /* 0094ffc6 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ffcbu);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x94ffc6u; recomp_jump(c, 0x94ffcbu); return;
}
__attribute__((noinline)) void fn_0094ffcb(X86 *RECOMP_CTX c) {
    {   /* 0094ffcb PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0094ffd0 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0094ffd4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ffd5 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x94ffdau);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x94ffd5u; recomp_jump(c, 0x94ffdau); return;
}
bool unit_0094ce38(X86* c, uint32_t va) {
    switch (va) {
    case 0x94ce38: fn_0094ce38(c); return true;
    case 0x94ce3c: fn_0094ce3c(c); return true;
    case 0x94ce44: fn_0094ce44(c); return true;
    case 0x94ce4a: fn_0094ce4a(c); return true;
    case 0x94ce59: fn_0094ce59(c); return true;
    case 0x94ce62: fn_0094ce62(c); return true;
    case 0x94ce65: fn_0094ce65(c); return true;
    case 0x94ce9f: fn_0094ce9f(c); return true;
    case 0x94ceb7: fn_0094ceb7(c); return true;
    case 0x94cece: fn_0094cece(c); return true;
    case 0x94ceee: fn_0094ceee(c); return true;
    case 0x94cf0f: fn_0094cf0f(c); return true;
    case 0x94cf37: fn_0094cf37(c); return true;
    case 0x94cf50: fn_0094cf50(c); return true;
    case 0x94cf62: fn_0094cf62(c); return true;
    case 0x94cf72: fn_0094cf72(c); return true;
    case 0x94cf75: fn_0094cf75(c); return true;
    case 0x94cf7c: fn_0094cf7c(c); return true;
    case 0x94cf82: fn_0094cf82(c); return true;
    case 0x94cf85: fn_0094cf85(c); return true;
    case 0x94cfa0: fn_0094cfa0(c); return true;
    case 0x94cfba: fn_0094cfba(c); return true;
    case 0x94cfc0: fn_0094cfc0(c); return true;
    case 0x94cfff: fn_0094cfff(c); return true;
    case 0x94d009: fn_0094d009(c); return true;
    case 0x94d010: fn_0094d010(c); return true;
    case 0x94d01d: fn_0094d01d(c); return true;
    case 0x94d02a: fn_0094d02a(c); return true;
    case 0x94d031: fn_0094d031(c); return true;
    case 0x94d035: fn_0094d035(c); return true;
    case 0x94d042: fn_0094d042(c); return true;
    case 0x94d04f: fn_0094d04f(c); return true;
    case 0x94d056: fn_0094d056(c); return true;
    case 0x94d060: fn_0094d060(c); return true;
    case 0x94d064: fn_0094d064(c); return true;
    case 0x94d071: fn_0094d071(c); return true;
    case 0x94d07e: fn_0094d07e(c); return true;
    case 0x94d08a: fn_0094d08a(c); return true;
    case 0x94d091: fn_0094d091(c); return true;
    case 0x94d098: fn_0094d098(c); return true;
    case 0x94d09e: fn_0094d09e(c); return true;
    case 0x94d0a1: fn_0094d0a1(c); return true;
    case 0x94d0ad: fn_0094d0ad(c); return true;
    case 0x94d0b9: fn_0094d0b9(c); return true;
    case 0x94d0c6: fn_0094d0c6(c); return true;
    case 0x94d0cd: fn_0094d0cd(c); return true;
    case 0x94d0df: fn_0094d0df(c); return true;
    case 0x94d0e9: fn_0094d0e9(c); return true;
    case 0x94d0eb: fn_0094d0eb(c); return true;
    case 0x94d0ef: fn_0094d0ef(c); return true;
    case 0x94d0f3: fn_0094d0f3(c); return true;
    case 0x94d0fa: fn_0094d0fa(c); return true;
    case 0x94d0fd: fn_0094d0fd(c); return true;
    case 0x94d111: fn_0094d111(c); return true;
    case 0x94d11d: fn_0094d11d(c); return true;
    case 0x94d128: fn_0094d128(c); return true;
    case 0x94d12f: fn_0094d12f(c); return true;
    case 0x94d136: fn_0094d136(c); return true;
    case 0x94d139: fn_0094d139(c); return true;
    case 0x94d143: fn_0094d143(c); return true;
    case 0x94d14f: fn_0094d14f(c); return true;
    case 0x94d15b: fn_0094d15b(c); return true;
    case 0x94d167: fn_0094d167(c); return true;
    case 0x94d180: fn_0094d180(c); return true;
    case 0x94d18e: fn_0094d18e(c); return true;
    case 0x94d196: fn_0094d196(c); return true;
    case 0x94d1a3: fn_0094d1a3(c); return true;
    case 0x94d1aa: fn_0094d1aa(c); return true;
    case 0x94d1ae: fn_0094d1ae(c); return true;
    case 0x94d1b7: fn_0094d1b7(c); return true;
    case 0x94d1c0: fn_0094d1c0(c); return true;
    case 0x94d1d0: fn_0094d1d0(c); return true;
    case 0x94d1d4: fn_0094d1d4(c); return true;
    case 0x94d1d8: fn_0094d1d8(c); return true;
    case 0x94d1df: fn_0094d1df(c); return true;
    case 0x94d1e6: fn_0094d1e6(c); return true;
    case 0x94d1eb: fn_0094d1eb(c); return true;
    case 0x94d1ee: fn_0094d1ee(c); return true;
    case 0x94d1f5: fn_0094d1f5(c); return true;
    case 0x94d1f6: fn_0094d1f6(c); return true;
    case 0x94d200: fn_0094d200(c); return true;
    case 0x94d20b: fn_0094d20b(c); return true;
    case 0x94d20f: fn_0094d20f(c); return true;
    case 0x94d225: fn_0094d225(c); return true;
    case 0x94d229: fn_0094d229(c); return true;
    case 0x94d243: fn_0094d243(c); return true;
    case 0x94d259: fn_0094d259(c); return true;
    case 0x94d267: fn_0094d267(c); return true;
    case 0x94d27c: fn_0094d27c(c); return true;
    case 0x94d290: fn_0094d290(c); return true;
    case 0x94d29e: fn_0094d29e(c); return true;
    case 0x94d2a0: fn_0094d2a0(c); return true;
    case 0x94d2a7: fn_0094d2a7(c); return true;
    case 0x94d2ae: fn_0094d2ae(c); return true;
    case 0x94d2c0: fn_0094d2c0(c); return true;
    case 0x94d2cb: fn_0094d2cb(c); return true;
    case 0x94d2d3: fn_0094d2d3(c); return true;
    case 0x94d2da: fn_0094d2da(c); return true;
    case 0x94d2e1: fn_0094d2e1(c); return true;
    case 0x94d2ea: fn_0094d2ea(c); return true;
    case 0x94d2ee: fn_0094d2ee(c); return true;
    case 0x94d310: fn_0094d310(c); return true;
    case 0x94d32c: fn_0094d32c(c); return true;
    case 0x94d340: fn_0094d340(c); return true;
    case 0x94d372: fn_0094d372(c); return true;
    case 0x94d376: fn_0094d376(c); return true;
    case 0x94d38c: fn_0094d38c(c); return true;
    case 0x94d399: fn_0094d399(c); return true;
    case 0x94d3a0: fn_0094d3a0(c); return true;
    case 0x94d3a7: fn_0094d3a7(c); return true;
    case 0x94d3b3: fn_0094d3b3(c); return true;
    case 0x94d3d8: fn_0094d3d8(c); return true;
    case 0x94d3de: fn_0094d3de(c); return true;
    case 0x94d410: fn_0094d410(c); return true;
    case 0x94d434: fn_0094d434(c); return true;
    case 0x94d439: fn_0094d439(c); return true;
    case 0x94d443: fn_0094d443(c); return true;
    case 0x94d463: fn_0094d463(c); return true;
    case 0x94d464: fn_0094d464(c); return true;
    case 0x94d470: fn_0094d470(c); return true;
    case 0x94d4ab: fn_0094d4ab(c); return true;
    case 0x94d4b0: fn_0094d4b0(c); return true;
    case 0x94d4bb: fn_0094d4bb(c); return true;
    case 0x94d4c1: fn_0094d4c1(c); return true;
    case 0x94d4d0: fn_0094d4d0(c); return true;
    case 0x94d4d7: fn_0094d4d7(c); return true;
    case 0x94d4de: fn_0094d4de(c); return true;
    case 0x94d4e6: fn_0094d4e6(c); return true;
    case 0x94d4ed: fn_0094d4ed(c); return true;
    case 0x94d4f5: fn_0094d4f5(c); return true;
    case 0x94d4fc: fn_0094d4fc(c); return true;
    case 0x94d504: fn_0094d504(c); return true;
    case 0x94d50b: fn_0094d50b(c); return true;
    case 0x94d513: fn_0094d513(c); return true;
    case 0x94d518: fn_0094d518(c); return true;
    case 0x94d51f: fn_0094d51f(c); return true;
    case 0x94d527: fn_0094d527(c); return true;
    case 0x94d540: fn_0094d540(c); return true;
    case 0x94d547: fn_0094d547(c); return true;
    case 0x94d54f: fn_0094d54f(c); return true;
    case 0x94d556: fn_0094d556(c); return true;
    case 0x94d55e: fn_0094d55e(c); return true;
    case 0x94d565: fn_0094d565(c); return true;
    case 0x94d56d: fn_0094d56d(c); return true;
    case 0x94d574: fn_0094d574(c); return true;
    case 0x94d57c: fn_0094d57c(c); return true;
    case 0x94d583: fn_0094d583(c); return true;
    case 0x94d58b: fn_0094d58b(c); return true;
    case 0x94d593: fn_0094d593(c); return true;
    case 0x94d59a: fn_0094d59a(c); return true;
    case 0x94d5a8: fn_0094d5a8(c); return true;
    case 0x94d5b0: fn_0094d5b0(c); return true;
    case 0x94d603: fn_0094d603(c); return true;
    case 0x94d60a: fn_0094d60a(c); return true;
    case 0x94d610: fn_0094d610(c); return true;
    case 0x94d61f: fn_0094d61f(c); return true;
    case 0x94d626: fn_0094d626(c); return true;
    case 0x94d637: fn_0094d637(c); return true;
    case 0x94d640: fn_0094d640(c); return true;
    case 0x94d65c: fn_0094d65c(c); return true;
    case 0x94d66a: fn_0094d66a(c); return true;
    case 0x94d674: fn_0094d674(c); return true;
    case 0x94d677: fn_0094d677(c); return true;
    case 0x94d698: fn_0094d698(c); return true;
    case 0x94d6b0: fn_0094d6b0(c); return true;
    case 0x94d6be: fn_0094d6be(c); return true;
    case 0x94d6c8: fn_0094d6c8(c); return true;
    case 0x94d6cb: fn_0094d6cb(c); return true;
    case 0x94d6dd: fn_0094d6dd(c); return true;
    case 0x94d6e4: fn_0094d6e4(c); return true;
    case 0x94d6ed: fn_0094d6ed(c); return true;
    case 0x94d6f4: fn_0094d6f4(c); return true;
    case 0x94d6fd: fn_0094d6fd(c); return true;
    case 0x94d704: fn_0094d704(c); return true;
    case 0x94d70d: fn_0094d70d(c); return true;
    case 0x94d714: fn_0094d714(c); return true;
    case 0x94d71b: fn_0094d71b(c); return true;
    case 0x94d722: fn_0094d722(c); return true;
    case 0x94d72d: fn_0094d72d(c); return true;
    case 0x94d73d: fn_0094d73d(c); return true;
    case 0x94d752: fn_0094d752(c); return true;
    case 0x94d75f: fn_0094d75f(c); return true;
    case 0x94d762: fn_0094d762(c); return true;
    case 0x94d788: fn_0094d788(c); return true;
    case 0x94d78a: fn_0094d78a(c); return true;
    case 0x94d791: fn_0094d791(c); return true;
    case 0x94d796: fn_0094d796(c); return true;
    case 0x94d79d: fn_0094d79d(c); return true;
    case 0x94d7a4: fn_0094d7a4(c); return true;
    case 0x94d7a7: fn_0094d7a7(c); return true;
    case 0x94d7ae: fn_0094d7ae(c); return true;
    case 0x94d7b9: fn_0094d7b9(c); return true;
    case 0x94d7d3: fn_0094d7d3(c); return true;
    case 0x94d7e0: fn_0094d7e0(c); return true;
    case 0x94d7f2: fn_0094d7f2(c); return true;
    case 0x94d80b: fn_0094d80b(c); return true;
    case 0x94d81a: fn_0094d81a(c); return true;
    case 0x94d82c: fn_0094d82c(c); return true;
    case 0x94d845: fn_0094d845(c); return true;
    case 0x94d8b0: fn_0094d8b0(c); return true;
    case 0x94d8e2: fn_0094d8e2(c); return true;
    case 0x94d91e: fn_0094d91e(c); return true;
    case 0x94d934: fn_0094d934(c); return true;
    case 0x94d93f: fn_0094d93f(c); return true;
    case 0x94d943: fn_0094d943(c); return true;
    case 0x94d947: fn_0094d947(c); return true;
    case 0x94d95d: fn_0094d95d(c); return true;
    case 0x94d968: fn_0094d968(c); return true;
    case 0x94d96f: fn_0094d96f(c); return true;
    case 0x94d973: fn_0094d973(c); return true;
    case 0x94d977: fn_0094d977(c); return true;
    case 0x94d98d: fn_0094d98d(c); return true;
    case 0x94d997: fn_0094d997(c); return true;
    case 0x94d9a6: fn_0094d9a6(c); return true;
    case 0x94d9aa: fn_0094d9aa(c); return true;
    case 0x94d9ac: fn_0094d9ac(c); return true;
    case 0x94d9b0: fn_0094d9b0(c); return true;
    case 0x94d9b4: fn_0094d9b4(c); return true;
    case 0x94d9ca: fn_0094d9ca(c); return true;
    case 0x94d9d0: fn_0094d9d0(c); return true;
    case 0x94d9d7: fn_0094d9d7(c); return true;
    case 0x94d9db: fn_0094d9db(c); return true;
    case 0x94d9ea: fn_0094d9ea(c); return true;
    case 0x94da09: fn_0094da09(c); return true;
    case 0x94da1f: fn_0094da1f(c); return true;
    case 0x94da43: fn_0094da43(c); return true;
    case 0x94da4d: fn_0094da4d(c); return true;
    case 0x94da63: fn_0094da63(c); return true;
    case 0x94da6c: fn_0094da6c(c); return true;
    case 0x94da78: fn_0094da78(c); return true;
    case 0x94da81: fn_0094da81(c); return true;
    case 0x94da84: fn_0094da84(c); return true;
    case 0x94dac1: fn_0094dac1(c); return true;
    case 0x94dae7: fn_0094dae7(c); return true;
    case 0x94daff: fn_0094daff(c); return true;
    case 0x94db2d: fn_0094db2d(c); return true;
    case 0x94db4e: fn_0094db4e(c); return true;
    case 0x94db79: fn_0094db79(c); return true;
    case 0x94db93: fn_0094db93(c); return true;
    case 0x94dba8: fn_0094dba8(c); return true;
    case 0x94dbb5: fn_0094dbb5(c); return true;
    case 0x94dbb8: fn_0094dbb8(c); return true;
    case 0x94dbbf: fn_0094dbbf(c); return true;
    case 0x94dbc5: fn_0094dbc5(c); return true;
    case 0x94dbc8: fn_0094dbc8(c); return true;
    case 0x94dbe0: fn_0094dbe0(c); return true;
    case 0x94dbf0: fn_0094dbf0(c); return true;
    case 0x94dbf8: fn_0094dbf8(c); return true;
    case 0x94dc12: fn_0094dc12(c); return true;
    case 0x94dc19: fn_0094dc19(c); return true;
    case 0x94dc21: fn_0094dc21(c); return true;
    case 0x94dc29: fn_0094dc29(c); return true;
    case 0x94dc2d: fn_0094dc2d(c); return true;
    case 0x94dc43: fn_0094dc43(c); return true;
    case 0x94dc47: fn_0094dc47(c); return true;
    case 0x94dc57: fn_0094dc57(c); return true;
    case 0x94dc66: fn_0094dc66(c); return true;
    case 0x94dc6d: fn_0094dc6d(c); return true;
    case 0x94dc84: fn_0094dc84(c); return true;
    case 0x94dcb1: fn_0094dcb1(c); return true;
    case 0x94dcb5: fn_0094dcb5(c); return true;
    case 0x94dcb9: fn_0094dcb9(c); return true;
    case 0x94dccf: fn_0094dccf(c); return true;
    case 0x94dcd3: fn_0094dcd3(c); return true;
    case 0x94dcda: fn_0094dcda(c); return true;
    case 0x94dcf2: fn_0094dcf2(c); return true;
    case 0x94dd06: fn_0094dd06(c); return true;
    case 0x94dd15: fn_0094dd15(c); return true;
    case 0x94dd19: fn_0094dd19(c); return true;
    case 0x94dd25: fn_0094dd25(c); return true;
    case 0x94dd2e: fn_0094dd2e(c); return true;
    case 0x94dd31: fn_0094dd31(c); return true;
    case 0x94dd38: fn_0094dd38(c); return true;
    case 0x94dd40: fn_0094dd40(c); return true;
    case 0x94dd44: fn_0094dd44(c); return true;
    case 0x94dd57: fn_0094dd57(c); return true;
    case 0x94dd5a: fn_0094dd5a(c); return true;
    case 0x94dd5c: fn_0094dd5c(c); return true;
    case 0x94dd70: fn_0094dd70(c); return true;
    case 0x94dd9d: fn_0094dd9d(c); return true;
    case 0x94dda1: fn_0094dda1(c); return true;
    case 0x94dda9: fn_0094dda9(c); return true;
    case 0x94ddba: fn_0094ddba(c); return true;
    case 0x94de09: fn_0094de09(c); return true;
    case 0x94de1a: fn_0094de1a(c); return true;
    case 0x94de1e: fn_0094de1e(c); return true;
    case 0x94de2b: fn_0094de2b(c); return true;
    case 0x94de2f: fn_0094de2f(c); return true;
    case 0x94de50: fn_0094de50(c); return true;
    case 0x94de55: fn_0094de55(c); return true;
    case 0x94de61: fn_0094de61(c); return true;
    case 0x94de64: fn_0094de64(c); return true;
    case 0x94de6c: fn_0094de6c(c); return true;
    case 0x94de71: fn_0094de71(c); return true;
    case 0x94de8b: fn_0094de8b(c); return true;
    case 0x94de9b: fn_0094de9b(c); return true;
    case 0x94de9e: fn_0094de9e(c); return true;
    case 0x94deaa: fn_0094deaa(c); return true;
    case 0x94dec0: fn_0094dec0(c); return true;
    case 0x94dece: fn_0094dece(c); return true;
    case 0x94ded3: fn_0094ded3(c); return true;
    case 0x94dee1: fn_0094dee1(c); return true;
    case 0x94dee5: fn_0094dee5(c); return true;
    case 0x94deeb: fn_0094deeb(c); return true;
    case 0x94df00: fn_0094df00(c); return true;
    case 0x94df2f: fn_0094df2f(c); return true;
    case 0x94df38: fn_0094df38(c); return true;
    case 0x94df92: fn_0094df92(c); return true;
    case 0x94df9d: fn_0094df9d(c); return true;
    case 0x94dfa1: fn_0094dfa1(c); return true;
    case 0x94dfba: fn_0094dfba(c); return true;
    case 0x94dfc8: fn_0094dfc8(c); return true;
    case 0x94dfd7: fn_0094dfd7(c); return true;
    case 0x94dff7: fn_0094dff7(c); return true;
    case 0x94e003: fn_0094e003(c); return true;
    case 0x94e009: fn_0094e009(c); return true;
    case 0x94e015: fn_0094e015(c); return true;
    case 0x94e01b: fn_0094e01b(c); return true;
    case 0x94e036: fn_0094e036(c); return true;
    case 0x94e05c: fn_0094e05c(c); return true;
    case 0x94e060: fn_0094e060(c); return true;
    case 0x94e06c: fn_0094e06c(c); return true;
    case 0x94e072: fn_0094e072(c); return true;
    case 0x94e07c: fn_0094e07c(c); return true;
    case 0x94e082: fn_0094e082(c); return true;
    case 0x94e0b6: fn_0094e0b6(c); return true;
    case 0x94e0bd: fn_0094e0bd(c); return true;
    case 0x94e0db: fn_0094e0db(c); return true;
    case 0x94e0eb: fn_0094e0eb(c); return true;
    case 0x94e2ac: fn_0094e2ac(c); return true;
    case 0x94e2ce: fn_0094e2ce(c); return true;
    case 0x94e465: fn_0094e465(c); return true;
    case 0x94e471: fn_0094e471(c); return true;
    case 0x94e47d: fn_0094e47d(c); return true;
    case 0x94e512: fn_0094e512(c); return true;
    case 0x94e51b: fn_0094e51b(c); return true;
    case 0x94e533: fn_0094e533(c); return true;
    case 0x94e557: fn_0094e557(c); return true;
    case 0x94e561: fn_0094e561(c); return true;
    case 0x94e567: fn_0094e567(c); return true;
    case 0x94e598: fn_0094e598(c); return true;
    case 0x94e5a0: fn_0094e5a0(c); return true;
    case 0x94e5cf: fn_0094e5cf(c); return true;
    case 0x94e5e0: fn_0094e5e0(c); return true;
    case 0x94e5eb: fn_0094e5eb(c); return true;
    case 0x94e60b: fn_0094e60b(c); return true;
    case 0x94e62a: fn_0094e62a(c); return true;
    case 0x94e634: fn_0094e634(c); return true;
    case 0x94e6bb: fn_0094e6bb(c); return true;
    case 0x94e6cf: fn_0094e6cf(c); return true;
    case 0x94e6f0: fn_0094e6f0(c); return true;
    case 0x94e701: fn_0094e701(c); return true;
    case 0x94e715: fn_0094e715(c); return true;
    case 0x94e721: fn_0094e721(c); return true;
    case 0x94e735: fn_0094e735(c); return true;
    case 0x94e74c: fn_0094e74c(c); return true;
    case 0x94e758: fn_0094e758(c); return true;
    case 0x94e769: fn_0094e769(c); return true;
    case 0x94e775: fn_0094e775(c); return true;
    case 0x94e789: fn_0094e789(c); return true;
    case 0x94e798: fn_0094e798(c); return true;
    case 0x94e7a9: fn_0094e7a9(c); return true;
    case 0x94e7bb: fn_0094e7bb(c); return true;
    case 0x94e7c1: fn_0094e7c1(c); return true;
    case 0x94e7c4: fn_0094e7c4(c); return true;
    case 0x94e7e2: fn_0094e7e2(c); return true;
    case 0x94e7ef: fn_0094e7ef(c); return true;
    case 0x94e800: fn_0094e800(c); return true;
    case 0x94e805: fn_0094e805(c); return true;
    case 0x94e810: fn_0094e810(c); return true;
    case 0x94e82c: fn_0094e82c(c); return true;
    case 0x94e84d: fn_0094e84d(c); return true;
    case 0x94e885: fn_0094e885(c); return true;
    case 0x94e891: fn_0094e891(c); return true;
    case 0x94e8a8: fn_0094e8a8(c); return true;
    case 0x94e8aa: fn_0094e8aa(c); return true;
    case 0x94e8b4: fn_0094e8b4(c); return true;
    case 0x94e8ba: fn_0094e8ba(c); return true;
    case 0x94e8c0: fn_0094e8c0(c); return true;
    case 0x94e8c6: fn_0094e8c6(c); return true;
    case 0x94e8cc: fn_0094e8cc(c); return true;
    case 0x94e8cf: fn_0094e8cf(c); return true;
    case 0x94e8e5: fn_0094e8e5(c); return true;
    case 0x94e8e9: fn_0094e8e9(c); return true;
    case 0x94e8ef: fn_0094e8ef(c); return true;
    case 0x94e8f2: fn_0094e8f2(c); return true;
    case 0x94e8fa: fn_0094e8fa(c); return true;
    case 0x94e900: fn_0094e900(c); return true;
    case 0x94e903: fn_0094e903(c); return true;
    case 0x94e90e: fn_0094e90e(c); return true;
    case 0x94e914: fn_0094e914(c); return true;
    case 0x94e917: fn_0094e917(c); return true;
    case 0x94e922: fn_0094e922(c); return true;
    case 0x94e928: fn_0094e928(c); return true;
    case 0x94e92b: fn_0094e92b(c); return true;
    case 0x94e950: fn_0094e950(c); return true;
    case 0x94e960: fn_0094e960(c); return true;
    case 0x94e97c: fn_0094e97c(c); return true;
    case 0x94e980: fn_0094e980(c); return true;
    case 0x94e995: fn_0094e995(c); return true;
    case 0x94e9a4: fn_0094e9a4(c); return true;
    case 0x94e9c0: fn_0094e9c0(c); return true;
    case 0x94e9ce: fn_0094e9ce(c); return true;
    case 0x94e9d3: fn_0094e9d3(c); return true;
    case 0x94e9db: fn_0094e9db(c); return true;
    case 0x94e9e2: fn_0094e9e2(c); return true;
    case 0x94e9e3: fn_0094e9e3(c); return true;
    case 0x94e9f0: fn_0094e9f0(c); return true;
    case 0x94e9fb: fn_0094e9fb(c); return true;
    case 0x94e9ff: fn_0094e9ff(c); return true;
    case 0x94ea15: fn_0094ea15(c); return true;
    case 0x94ea19: fn_0094ea19(c); return true;
    case 0x94ea33: fn_0094ea33(c); return true;
    case 0x94ea49: fn_0094ea49(c); return true;
    case 0x94ea57: fn_0094ea57(c); return true;
    case 0x94ea6c: fn_0094ea6c(c); return true;
    case 0x94ea80: fn_0094ea80(c); return true;
    case 0x94eab0: fn_0094eab0(c); return true;
    case 0x94eab5: fn_0094eab5(c); return true;
    case 0x94eac0: fn_0094eac0(c); return true;
    case 0x94eac8: fn_0094eac8(c); return true;
    case 0x94eaf7: fn_0094eaf7(c); return true;
    case 0x94eb10: fn_0094eb10(c); return true;
    case 0x94eb66: fn_0094eb66(c); return true;
    case 0x94eb80: fn_0094eb80(c); return true;
    case 0x94ebb0: fn_0094ebb0(c); return true;
    case 0x94ebb4: fn_0094ebb4(c); return true;
    case 0x94ebbf: fn_0094ebbf(c); return true;
    case 0x94ebca: fn_0094ebca(c); return true;
    case 0x94ebf7: fn_0094ebf7(c); return true;
    case 0x94ec10: fn_0094ec10(c); return true;
    case 0x94ec1d: fn_0094ec1d(c); return true;
    case 0x94ec22: fn_0094ec22(c); return true;
    case 0x94ec29: fn_0094ec29(c); return true;
    case 0x94ec30: fn_0094ec30(c); return true;
    case 0x94ec37: fn_0094ec37(c); return true;
    case 0x94ec3e: fn_0094ec3e(c); return true;
    case 0x94ec47: fn_0094ec47(c); return true;
    case 0x94ec4a: fn_0094ec4a(c); return true;
    case 0x94ec5e: fn_0094ec5e(c); return true;
    case 0x94ec61: fn_0094ec61(c); return true;
    case 0x94ec70: fn_0094ec70(c); return true;
    case 0x94ec8c: fn_0094ec8c(c); return true;
    case 0x94ecc0: fn_0094ecc0(c); return true;
    case 0x94ecf2: fn_0094ecf2(c); return true;
    case 0x94ecfe: fn_0094ecfe(c); return true;
    case 0x94ed02: fn_0094ed02(c); return true;
    case 0x94ed0a: fn_0094ed0a(c); return true;
    case 0x94ed15: fn_0094ed15(c); return true;
    case 0x94ed19: fn_0094ed19(c); return true;
    case 0x94ed21: fn_0094ed21(c); return true;
    case 0x94ed2c: fn_0094ed2c(c); return true;
    case 0x94ed33: fn_0094ed33(c); return true;
    case 0x94ed37: fn_0094ed37(c); return true;
    case 0x94ed3b: fn_0094ed3b(c); return true;
    case 0x94ed43: fn_0094ed43(c); return true;
    case 0x94ed4d: fn_0094ed4d(c); return true;
    case 0x94ed5c: fn_0094ed5c(c); return true;
    case 0x94ed60: fn_0094ed60(c); return true;
    case 0x94ed62: fn_0094ed62(c); return true;
    case 0x94ed66: fn_0094ed66(c); return true;
    case 0x94ed6a: fn_0094ed6a(c); return true;
    case 0x94ed72: fn_0094ed72(c); return true;
    case 0x94ed78: fn_0094ed78(c); return true;
    case 0x94ed7c: fn_0094ed7c(c); return true;
    case 0x94ed80: fn_0094ed80(c); return true;
    case 0x94ed88: fn_0094ed88(c); return true;
    case 0x94ed8a: fn_0094ed8a(c); return true;
    case 0x94ed96: fn_0094ed96(c); return true;
    case 0x94edb5: fn_0094edb5(c); return true;
    case 0x94edcb: fn_0094edcb(c); return true;
    case 0x94edee: fn_0094edee(c); return true;
    case 0x94edf8: fn_0094edf8(c); return true;
    case 0x94edfc: fn_0094edfc(c); return true;
    case 0x94ee04: fn_0094ee04(c); return true;
    case 0x94ee0a: fn_0094ee0a(c); return true;
    case 0x94ee19: fn_0094ee19(c); return true;
    case 0x94ee22: fn_0094ee22(c); return true;
    case 0x94ee25: fn_0094ee25(c); return true;
    case 0x94ee5f: fn_0094ee5f(c); return true;
    case 0x94ee77: fn_0094ee77(c); return true;
    case 0x94ee8e: fn_0094ee8e(c); return true;
    case 0x94eeae: fn_0094eeae(c); return true;
    case 0x94eecf: fn_0094eecf(c); return true;
    case 0x94eef7: fn_0094eef7(c); return true;
    case 0x94ef10: fn_0094ef10(c); return true;
    case 0x94ef22: fn_0094ef22(c); return true;
    case 0x94ef32: fn_0094ef32(c); return true;
    case 0x94ef35: fn_0094ef35(c); return true;
    case 0x94ef3d: fn_0094ef3d(c); return true;
    case 0x94ef90: fn_0094ef90(c); return true;
    case 0x94f028: fn_0094f028(c); return true;
    case 0x94f03a: fn_0094f03a(c); return true;
    case 0x94f05d: fn_0094f05d(c); return true;
    case 0x94f077: fn_0094f077(c); return true;
    case 0x94f079: fn_0094f079(c); return true;
    case 0x94f07b: fn_0094f07b(c); return true;
    case 0x94f083: fn_0094f083(c); return true;
    case 0x94f08a: fn_0094f08a(c); return true;
    case 0x94f094: fn_0094f094(c); return true;
    case 0x94f097: fn_0094f097(c); return true;
    case 0x94f0b0: fn_0094f0b0(c); return true;
    case 0x94f0e0: fn_0094f0e0(c); return true;
    case 0x94f0e7: fn_0094f0e7(c); return true;
    case 0x94f0ed: fn_0094f0ed(c); return true;
    case 0x94f0f0: fn_0094f0f0(c); return true;
    case 0x94f0fb: fn_0094f0fb(c); return true;
    case 0x94f105: fn_0094f105(c); return true;
    case 0x94f115: fn_0094f115(c); return true;
    case 0x94f11e: fn_0094f11e(c); return true;
    case 0x94f121: fn_0094f121(c); return true;
    case 0x94f132: fn_0094f132(c); return true;
    case 0x94f150: fn_0094f150(c); return true;
    case 0x94f187: fn_0094f187(c); return true;
    case 0x94f18b: fn_0094f18b(c); return true;
    case 0x94f1a5: fn_0094f1a5(c); return true;
    case 0x94f1c1: fn_0094f1c1(c); return true;
    case 0x94f1c6: fn_0094f1c6(c); return true;
    case 0x94f1cc: fn_0094f1cc(c); return true;
    case 0x94f1e3: fn_0094f1e3(c); return true;
    case 0x94f210: fn_0094f210(c); return true;
    case 0x94f21b: fn_0094f21b(c); return true;
    case 0x94f23d: fn_0094f23d(c); return true;
    case 0x94f25d: fn_0094f25d(c); return true;
    case 0x94f267: fn_0094f267(c); return true;
    case 0x94f27f: fn_0094f27f(c); return true;
    case 0x94f28c: fn_0094f28c(c); return true;
    case 0x94f290: fn_0094f290(c); return true;
    case 0x94f299: fn_0094f299(c); return true;
    case 0x94f29f: fn_0094f29f(c); return true;
    case 0x94f2a4: fn_0094f2a4(c); return true;
    case 0x94f2b4: fn_0094f2b4(c); return true;
    case 0x94f2d8: fn_0094f2d8(c); return true;
    case 0x94f2e6: fn_0094f2e6(c); return true;
    case 0x94f313: fn_0094f313(c); return true;
    case 0x94f340: fn_0094f340(c); return true;
    case 0x94f36f: fn_0094f36f(c); return true;
    case 0x94f380: fn_0094f380(c); return true;
    case 0x94f384: fn_0094f384(c); return true;
    case 0x94f388: fn_0094f388(c); return true;
    case 0x94f397: fn_0094f397(c); return true;
    case 0x94f3a1: fn_0094f3a1(c); return true;
    case 0x94f3b4: fn_0094f3b4(c); return true;
    case 0x94f3b7: fn_0094f3b7(c); return true;
    case 0x94f3bf: fn_0094f3bf(c); return true;
    case 0x94f3cb: fn_0094f3cb(c); return true;
    case 0x94f3d1: fn_0094f3d1(c); return true;
    case 0x94f3de: fn_0094f3de(c); return true;
    case 0x94f3e4: fn_0094f3e4(c); return true;
    case 0x94f3ef: fn_0094f3ef(c); return true;
    case 0x94f423: fn_0094f423(c); return true;
    case 0x94f425: fn_0094f425(c); return true;
    case 0x94f42c: fn_0094f42c(c); return true;
    case 0x94f446: fn_0094f446(c); return true;
    case 0x94f455: fn_0094f455(c); return true;
    case 0x94f471: fn_0094f471(c); return true;
    case 0x94f477: fn_0094f477(c); return true;
    case 0x94f47e: fn_0094f47e(c); return true;
    case 0x94f482: fn_0094f482(c); return true;
    case 0x94f48a: fn_0094f48a(c); return true;
    case 0x94f48e: fn_0094f48e(c); return true;
    case 0x94f49a: fn_0094f49a(c); return true;
    case 0x94f4b0: fn_0094f4b0(c); return true;
    case 0x94f4bb: fn_0094f4bb(c); return true;
    case 0x94f4cd: fn_0094f4cd(c); return true;
    case 0x94f4d7: fn_0094f4d7(c); return true;
    case 0x94f4dd: fn_0094f4dd(c); return true;
    case 0x94f4e0: fn_0094f4e0(c); return true;
    case 0x94f4e6: fn_0094f4e6(c); return true;
    case 0x94f4ec: fn_0094f4ec(c); return true;
    case 0x94f4f3: fn_0094f4f3(c); return true;
    case 0x94f509: fn_0094f509(c); return true;
    case 0x94f50f: fn_0094f50f(c); return true;
    case 0x94f512: fn_0094f512(c); return true;
    case 0x94f532: fn_0094f532(c); return true;
    case 0x94f536: fn_0094f536(c); return true;
    case 0x94f53c: fn_0094f53c(c); return true;
    case 0x94f544: fn_0094f544(c); return true;
    case 0x94f547: fn_0094f547(c); return true;
    case 0x94f54d: fn_0094f54d(c); return true;
    case 0x94f553: fn_0094f553(c); return true;
    case 0x94f55a: fn_0094f55a(c); return true;
    case 0x94f56e: fn_0094f56e(c); return true;
    case 0x94f574: fn_0094f574(c); return true;
    case 0x94f577: fn_0094f577(c); return true;
    case 0x94f588: fn_0094f588(c); return true;
    case 0x94f5a0: fn_0094f5a0(c); return true;
    case 0x94f5e1: fn_0094f5e1(c); return true;
    case 0x94f5f0: fn_0094f5f0(c); return true;
    case 0x94f5fb: fn_0094f5fb(c); return true;
    case 0x94f619: fn_0094f619(c); return true;
    case 0x94f621: fn_0094f621(c); return true;
    case 0x94f628: fn_0094f628(c); return true;
    case 0x94f635: fn_0094f635(c); return true;
    case 0x94f639: fn_0094f639(c); return true;
    case 0x94f651: fn_0094f651(c); return true;
    case 0x94f66b: fn_0094f66b(c); return true;
    case 0x94f678: fn_0094f678(c); return true;
    case 0x94f67c: fn_0094f67c(c); return true;
    case 0x94f694: fn_0094f694(c); return true;
    case 0x94f6ae: fn_0094f6ae(c); return true;
    case 0x94f6d3: fn_0094f6d3(c); return true;
    case 0x94f6ee: fn_0094f6ee(c); return true;
    case 0x94f6fd: fn_0094f6fd(c); return true;
    case 0x94f707: fn_0094f707(c); return true;
    case 0x94f71a: fn_0094f71a(c); return true;
    case 0x94f734: fn_0094f734(c); return true;
    case 0x94f767: fn_0094f767(c); return true;
    case 0x94f77d: fn_0094f77d(c); return true;
    case 0x94f78b: fn_0094f78b(c); return true;
    case 0x94f798: fn_0094f798(c); return true;
    case 0x94f79b: fn_0094f79b(c); return true;
    case 0x94f7bc: fn_0094f7bc(c); return true;
    case 0x94f7d6: fn_0094f7d6(c); return true;
    case 0x94f7e5: fn_0094f7e5(c); return true;
    case 0x94f7e7: fn_0094f7e7(c); return true;
    case 0x94f7f1: fn_0094f7f1(c); return true;
    case 0x94f80b: fn_0094f80b(c); return true;
    case 0x94f818: fn_0094f818(c); return true;
    case 0x94f81e: fn_0094f81e(c); return true;
    case 0x94f824: fn_0094f824(c); return true;
    case 0x94f82b: fn_0094f82b(c); return true;
    case 0x94f82f: fn_0094f82f(c); return true;
    case 0x94f837: fn_0094f837(c); return true;
    case 0x94f842: fn_0094f842(c); return true;
    case 0x94f84a: fn_0094f84a(c); return true;
    case 0x94f851: fn_0094f851(c); return true;
    case 0x94f85c: fn_0094f85c(c); return true;
    case 0x94f877: fn_0094f877(c); return true;
    case 0x94f8aa: fn_0094f8aa(c); return true;
    case 0x94f8b0: fn_0094f8b0(c); return true;
    case 0x94f8c0: fn_0094f8c0(c); return true;
    case 0x94f8c2: fn_0094f8c2(c); return true;
    case 0x94f8cc: fn_0094f8cc(c); return true;
    case 0x94f8e6: fn_0094f8e6(c); return true;
    case 0x94f8f3: fn_0094f8f3(c); return true;
    case 0x94f8f9: fn_0094f8f9(c); return true;
    case 0x94f900: fn_0094f900(c); return true;
    case 0x94f907: fn_0094f907(c); return true;
    case 0x94f90b: fn_0094f90b(c); return true;
    case 0x94f913: fn_0094f913(c); return true;
    case 0x94f91a: fn_0094f91a(c); return true;
    case 0x94f922: fn_0094f922(c); return true;
    case 0x94f930: fn_0094f930(c); return true;
    case 0x94f93b: fn_0094f93b(c); return true;
    case 0x94f956: fn_0094f956(c); return true;
    case 0x94f973: fn_0094f973(c); return true;
    case 0x94f979: fn_0094f979(c); return true;
    case 0x94f989: fn_0094f989(c); return true;
    case 0x94f9b0: fn_0094f9b0(c); return true;
    case 0x94f9d0: fn_0094f9d0(c); return true;
    case 0x94f9f0: fn_0094f9f0(c); return true;
    case 0x94fa56: fn_0094fa56(c); return true;
    case 0x94fa64: fn_0094fa64(c); return true;
    case 0x94fa71: fn_0094fa71(c); return true;
    case 0x94fa78: fn_0094fa78(c); return true;
    case 0x94fa80: fn_0094fa80(c); return true;
    case 0x94faa0: fn_0094faa0(c); return true;
    case 0x94faab: fn_0094faab(c); return true;
    case 0x94fab8: fn_0094fab8(c); return true;
    case 0x94fac9: fn_0094fac9(c); return true;
    case 0x94face: fn_0094face(c); return true;
    case 0x94fad6: fn_0094fad6(c); return true;
    case 0x94fadb: fn_0094fadb(c); return true;
    case 0x94fade: fn_0094fade(c); return true;
    case 0x94faf0: fn_0094faf0(c); return true;
    case 0x94fafc: fn_0094fafc(c); return true;
    case 0x94fb10: fn_0094fb10(c); return true;
    case 0x94fb31: fn_0094fb31(c); return true;
    case 0x94fb40: fn_0094fb40(c); return true;
    case 0x94fb5e: fn_0094fb5e(c); return true;
    case 0x94fb70: fn_0094fb70(c); return true;
    case 0x94fb80: fn_0094fb80(c); return true;
    case 0x94fb81: fn_0094fb81(c); return true;
    case 0x94fb85: fn_0094fb85(c); return true;
    case 0x94fb89: fn_0094fb89(c); return true;
    case 0x94fb93: fn_0094fb93(c); return true;
    case 0x94fb94: fn_0094fb94(c); return true;
    case 0x94fba0: fn_0094fba0(c); return true;
    case 0x94fbaa: fn_0094fbaa(c); return true;
    case 0x94fbb0: fn_0094fbb0(c); return true;
    case 0x94fbb3: fn_0094fbb3(c); return true;
    case 0x94fbd0: fn_0094fbd0(c); return true;
    case 0x94fbe0: fn_0094fbe0(c); return true;
    case 0x94fbe7: fn_0094fbe7(c); return true;
    case 0x94fbf1: fn_0094fbf1(c); return true;
    case 0x94fbf2: fn_0094fbf2(c); return true;
    case 0x94fc00: fn_0094fc00(c); return true;
    case 0x94fc09: fn_0094fc09(c); return true;
    case 0x94fc12: fn_0094fc12(c); return true;
    case 0x94fc15: fn_0094fc15(c); return true;
    case 0x94fc30: fn_0094fc30(c); return true;
    case 0x94fc3f: fn_0094fc3f(c); return true;
    case 0x94fc4a: fn_0094fc4a(c); return true;
    case 0x94fc51: fn_0094fc51(c); return true;
    case 0x94fc57: fn_0094fc57(c); return true;
    case 0x94fc5a: fn_0094fc5a(c); return true;
    case 0x94fc6e: fn_0094fc6e(c); return true;
    case 0x94fc70: fn_0094fc70(c); return true;
    case 0x94fc78: fn_0094fc78(c); return true;
    case 0x94fc80: fn_0094fc80(c); return true;
    case 0x94fc91: fn_0094fc91(c); return true;
    case 0x94fc9d: fn_0094fc9d(c); return true;
    case 0x94fcae: fn_0094fcae(c); return true;
    case 0x94fcb6: fn_0094fcb6(c); return true;
    case 0x94fccb: fn_0094fccb(c); return true;
    case 0x94fcdd: fn_0094fcdd(c); return true;
    case 0x94fce3: fn_0094fce3(c); return true;
    case 0x94fce6: fn_0094fce6(c); return true;
    case 0x94fcf1: fn_0094fcf1(c); return true;
    case 0x94fd0b: fn_0094fd0b(c); return true;
    case 0x94fd15: fn_0094fd15(c); return true;
    case 0x94fd29: fn_0094fd29(c); return true;
    case 0x94fd2f: fn_0094fd2f(c); return true;
    case 0x94fd32: fn_0094fd32(c); return true;
    case 0x94fd40: fn_0094fd40(c); return true;
    case 0x94fd47: fn_0094fd47(c); return true;
    case 0x94fd53: fn_0094fd53(c); return true;
    case 0x94fd65: fn_0094fd65(c); return true;
    case 0x94fd6c: fn_0094fd6c(c); return true;
    case 0x94fd72: fn_0094fd72(c); return true;
    case 0x94fd75: fn_0094fd75(c); return true;
    case 0x94fd85: fn_0094fd85(c); return true;
    case 0x94fd8d: fn_0094fd8d(c); return true;
    case 0x94fd93: fn_0094fd93(c); return true;
    case 0x94fd96: fn_0094fd96(c); return true;
    case 0x94fda5: fn_0094fda5(c); return true;
    case 0x94fdb0: fn_0094fdb0(c); return true;
    case 0x94fded: fn_0094fded(c); return true;
    case 0x94fe02: fn_0094fe02(c); return true;
    case 0x94fe20: fn_0094fe20(c); return true;
    case 0x94fe66: fn_0094fe66(c); return true;
    case 0x94feb0: fn_0094feb0(c); return true;
    case 0x94fed8: fn_0094fed8(c); return true;
    case 0x94fee0: fn_0094fee0(c); return true;
    case 0x94feee: fn_0094feee(c); return true;
    case 0x94fef5: fn_0094fef5(c); return true;
    case 0x94fefc: fn_0094fefc(c); return true;
    case 0x94ff01: fn_0094ff01(c); return true;
    case 0x94ff08: fn_0094ff08(c); return true;
    case 0x94ff10: fn_0094ff10(c); return true;
    case 0x94ff17: fn_0094ff17(c); return true;
    case 0x94ff2e: fn_0094ff2e(c); return true;
    case 0x94ff36: fn_0094ff36(c); return true;
    case 0x94ff3d: fn_0094ff3d(c); return true;
    case 0x94ff45: fn_0094ff45(c); return true;
    case 0x94ff4c: fn_0094ff4c(c); return true;
    case 0x94ff54: fn_0094ff54(c); return true;
    case 0x94ff5b: fn_0094ff5b(c); return true;
    case 0x94ff63: fn_0094ff63(c); return true;
    case 0x94ff6a: fn_0094ff6a(c); return true;
    case 0x94ff70: fn_0094ff70(c); return true;
    case 0x94ff77: fn_0094ff77(c); return true;
    case 0x94ff82: fn_0094ff82(c); return true;
    case 0x94ff96: fn_0094ff96(c); return true;
    case 0x94ffb8: fn_0094ffb8(c); return true;
    case 0x94ffcb: fn_0094ffcb(c); return true;
    default: return false;
    }
}
