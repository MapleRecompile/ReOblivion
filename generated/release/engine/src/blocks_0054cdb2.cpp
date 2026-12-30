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
__attribute__((noinline)) void fn_0094cdb2(X86 *RECOMP_CTX c) {
    {   /* 0094cdb2 ADD ECX,EDI */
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
    {   /* 0094cdb4 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x94cdb6u; recomp_jump(c, 0x94cdcau); return; }  /* 0094cdb6 JAE 0x94cdca */
    c->eip = 0x94cdb6u; recomp_jump(c, 0x94cdb8u); return;
}
__attribute__((noinline)) void fn_0094cdb8(X86 *RECOMP_CTX c) {
    {   /* 0094cdb8 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94cdbau; recomp_jump(c, 0x94cdc0u); return; }  /* 0094cdba JNE 0x94cdc0 */
    c->eip = 0x94cdbau; recomp_jump(c, 0x94cdbcu); return;
}
__attribute__((noinline)) void fn_0094cdbc(X86 *RECOMP_CTX c) {
    {   /* 0094cdbc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x94cdbeu; recomp_jump(c, 0x94cdc8u); return;  /* 0094cdbe JMP 0x94cdc8 */
}
__attribute__((noinline)) void fn_0094cdc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094cdc0 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094cdc3 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 0094cdc5 SAR EAX,0x4 */
    c->eip = 0x94cdc5u; recomp_jump(c, 0x94cdc8u); return;
}
__attribute__((noinline)) void fn_0094cdc8(X86 *RECOMP_CTX c) {
    {   /* 0094cdc8 ADD EAX,EDI */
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
    c->eip = 0x94cdc8u; recomp_jump(c, 0x94cdcau); return;
}
__attribute__((noinline)) void fn_0094cdca(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0094cdca SHL EAX,0x4 */
    {   /* 0094cdcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0094cdce MOV dword ptr [EBP + 0x10],EAX */
    {   /* 0094cdd1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cdd6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x94cdd1u; recomp_jump(c, 0x94cdd6u); return;
}
__attribute__((noinline)) void fn_0094cdd6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0094cdd6 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094cdd9 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0094cddc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0094cddd MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0094cddf MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0094cde2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cde3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cde4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cde5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[3]));  /* 0094cde6 MOV dword ptr [EBP + -0x18],EBX */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[3]));  /* 0094cde9 MOV dword ptr [EBP + 0xc],EBX */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0094cdec MOV byte ptr [EBP + -0x4],0x1 */
    {   /* 0094cdf0 CALL 0x94a920 */
        c->r[4] -= 4; wr32(c->r[4], 0x94cdf5u);
        recomp_call(c, 0x94a920u);
    }
    c->eip = 0x94cdf0u; recomp_jump(c, 0x94cdf5u); return;
}
__attribute__((noinline)) void fn_0094cdf5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0094cdf5 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0094cdf8 ADD ESP,0x18 */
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
    {   /* 0094cdfb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094cdfc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0xffffffd8u);  /* 0094cdfd LEA EDX,dword ptr [EBP + -0x28] */
    {   /* 0094ce00 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce02 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0094ce03 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0094ce06 CALL 0x94b000 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ce0bu);
        recomp_call(c, 0x94b000u);
    }
    c->eip = 0x94ce06u; recomp_jump(c, 0x94ce0bu); return;
}
__attribute__((noinline)) void fn_0094ce0b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0094ce0b MOV EDX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0094ce0e MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 0094ce11 ADD ESP,0x14 */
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
    {   /* 0094ce14 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[7];  /* 0094ce15 MOV EAX,EDI */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0094ce17 SHL EAX,0x4 */
    {   /* 0094ce1a ADD ECX,EAX */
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
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0094ce1c MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0094ce1f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0094ce21 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0094ce22 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0094ce25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[1]));  /* 0094ce26 MOV dword ptr [EBP + 0xc],ECX */
    {   /* 0094ce29 CALL 0x94a920 */
        c->r[4] -= 4; wr32(c->r[4], 0x94ce2eu);
        recomp_call(c, 0x94a920u);
    }
    c->eip = 0x94ce29u; recomp_jump(c, 0x94ce2eu); return;
}
__attribute__((noinline)) void fn_0094ce2e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0094ce2e MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0094ce31 ADD ESP,0x14 */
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
    {   /* 0094ce34 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x94ce36u; recomp_jump(c, 0x94ce3cu); return; }  /* 0094ce36 JNE 0x94ce3c */
    c->eip = 0x94ce36u; recomp_jump(c, 0x94ce38u); return;
}
bool unit_0094cdb2(X86* c, uint32_t va) {
    switch (va) {
    case 0x94cdb2: fn_0094cdb2(c); return true;
    case 0x94cdb8: fn_0094cdb8(c); return true;
    case 0x94cdbc: fn_0094cdbc(c); return true;
    case 0x94cdc0: fn_0094cdc0(c); return true;
    case 0x94cdc8: fn_0094cdc8(c); return true;
    case 0x94cdca: fn_0094cdca(c); return true;
    case 0x94cdd6: fn_0094cdd6(c); return true;
    case 0x94cdf5: fn_0094cdf5(c); return true;
    case 0x94ce0b: fn_0094ce0b(c); return true;
    case 0x94ce2e: fn_0094ce2e(c); return true;
    default: return false;
    }
}
