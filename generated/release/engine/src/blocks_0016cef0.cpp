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
__attribute__((noinline)) void fn_0056cef0(X86 *RECOMP_CTX c) {
    {   /* 0056cef0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cef2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cef4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cef9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cef4u; recomp_jump(c, 0x56cef9u); return;
}
__attribute__((noinline)) void fn_0056cef9(X86 *RECOMP_CTX c) {
    {   /* 0056cef9 ADD ESP,0x8 */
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
    {   /* 0056cefc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cefeu; recomp_jump(c, 0x56cf2bu); return; }  /* 0056cefe JE 0x56cf2b */
    c->eip = 0x56cefeu; recomp_jump(c, 0x56cf00u); return;
}
__attribute__((noinline)) void fn_0056cf00(X86 *RECOMP_CTX c) {
    {   /* 0056cf00 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf02 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf04 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cf09u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cf04u; recomp_jump(c, 0x56cf09u); return;
}
__attribute__((noinline)) void fn_0056cf09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056cf09 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056cf0c ADD ESP,0x8 */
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
    {   /* 0056cf0f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cf11u; recomp_jump(c, 0x56cf2bu); return; }  /* 0056cf11 JE 0x56cf2b */
    c->eip = 0x56cf11u; recomp_jump(c, 0x56cf13u); return;
}
__attribute__((noinline)) void fn_0056cf13(X86 *RECOMP_CTX c) {
    {   /* 0056cf13 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf15 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf17 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cf1cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cf17u; recomp_jump(c, 0x56cf1cu); return;
}
__attribute__((noinline)) void fn_0056cf1c(X86 *RECOMP_CTX c) {
    {   /* 0056cf1c ADD ESP,0x8 */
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
    wr8((c->r[0] + 0xb8u), (uint8_t)(0x1u));  /* 0056cf1f MOV byte ptr [EAX + 0xb8],0x1 */
    c->eip = 0x56cf26u; recomp_jump(c, 0x583580u); return;  /* 0056cf26 JMP 0x583580 */
}
__attribute__((noinline)) void fn_0056cf2b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056cf2b RET */
}
__attribute__((noinline)) void fn_0056cf30(X86 *RECOMP_CTX c) {
    {   /* 0056cf30 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf32 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf34 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cf39u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cf34u; recomp_jump(c, 0x56cf39u); return;
}
__attribute__((noinline)) void fn_0056cf39(X86 *RECOMP_CTX c) {
    {   /* 0056cf39 ADD ESP,0x8 */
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
    {   /* 0056cf3c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cf3eu; recomp_jump(c, 0x56cf66u); return; }  /* 0056cf3e JE 0x56cf66 */
    c->eip = 0x56cf3eu; recomp_jump(c, 0x56cf40u); return;
}
__attribute__((noinline)) void fn_0056cf40(X86 *RECOMP_CTX c) {
    {   /* 0056cf40 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf42 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf44 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cf49u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cf44u; recomp_jump(c, 0x56cf49u); return;
}
__attribute__((noinline)) void fn_0056cf49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056cf49 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056cf4c ADD ESP,0x8 */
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
    {   /* 0056cf4f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cf51u; recomp_jump(c, 0x56cf66u); return; }  /* 0056cf51 JE 0x56cf66 */
    c->eip = 0x56cf51u; recomp_jump(c, 0x56cf53u); return;
}
__attribute__((noinline)) void fn_0056cf53(X86 *RECOMP_CTX c) {
    {   /* 0056cf53 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf55 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf57 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cf5cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cf57u; recomp_jump(c, 0x56cf5cu); return;
}
__attribute__((noinline)) void fn_0056cf5c(X86 *RECOMP_CTX c) {
    {   /* 0056cf5c ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056cf5f MOV ECX,EAX */
    c->eip = 0x56cf61u; recomp_jump(c, 0x570d00u); return;  /* 0056cf61 JMP 0x570d00 */
}
__attribute__((noinline)) void fn_0056cf66(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056cf66 RET */
}
__attribute__((noinline)) void fn_0056cf70(X86 *RECOMP_CTX c) {
    {   /* 0056cf70 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf72 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf74 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cf79u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cf74u; recomp_jump(c, 0x56cf79u); return;
}
__attribute__((noinline)) void fn_0056cf79(X86 *RECOMP_CTX c) {
    {   /* 0056cf79 ADD ESP,0x8 */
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
    {   /* 0056cf7c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cf7eu; recomp_jump(c, 0x56cfc8u); return; }  /* 0056cf7e JE 0x56cfc8 */
    c->eip = 0x56cf7eu; recomp_jump(c, 0x56cf80u); return;
}
__attribute__((noinline)) void fn_0056cf80(X86 *RECOMP_CTX c) {
    {   /* 0056cf80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf84 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cf89u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cf84u; recomp_jump(c, 0x56cf89u); return;
}
__attribute__((noinline)) void fn_0056cf89(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056cf89 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056cf8c ADD ESP,0x8 */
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
    {   /* 0056cf8f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cf91u; recomp_jump(c, 0x56cfc8u); return; }  /* 0056cf91 JE 0x56cfc8 */
    c->eip = 0x56cf91u; recomp_jump(c, 0x56cf93u); return;
}
__attribute__((noinline)) void fn_0056cf93(X86 *RECOMP_CTX c) {
    {   /* 0056cf93 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cf95 CALL 0x579270 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cf9au);
        recomp_call(c, 0x579270u);
    }
    c->eip = 0x56cf95u; recomp_jump(c, 0x56cf9au); return;
}
__attribute__((noinline)) void fn_0056cf9a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x31u))) & 0xffu);  /* 0056cf9a MOV CL,byte ptr [EAX + 0x31] */
    {   /* 0056cf9d ADD ESP,0x4 */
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
    {   /* 0056cfa0 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x56cfa2u; recomp_jump(c, 0x56cfadu); return; }  /* 0056cfa2 JG 0x56cfad */
    c->eip = 0x56cfa2u; recomp_jump(c, 0x56cfa4u); return;
}
__attribute__((noinline)) void fn_0056cfa4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4148u)) & 0xffu);  /* 0056cfa4 MOV AL,byte ptr [0xae4148] */
    {   /* 0056cfa9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cfabu; recomp_jump(c, 0x56cfc8u); return; }  /* 0056cfab JE 0x56cfc8 */
    c->eip = 0x56cfabu; recomp_jump(c, 0x56cfadu); return;
}
__attribute__((noinline)) void fn_0056cfad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0056cfad MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = (c->r[4] + 0x8u);  /* 0056cfb1 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0056cfb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cfb6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cfb7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cfb9 CALL 0x579270 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cfbeu);
        recomp_call(c, 0x579270u);
    }
    c->eip = 0x56cfb9u; recomp_jump(c, 0x56cfbeu); return;
}
__attribute__((noinline)) void fn_0056cfbe(X86 *RECOMP_CTX c) {
    {   /* 0056cfbe ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056cfc1 MOV ECX,EAX */
    {   /* 0056cfc3 CALL 0x5792f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cfc8u);
        recomp_call(c, 0x5792f0u);
    }
    c->eip = 0x56cfc3u; recomp_jump(c, 0x56cfc8u); return;
}
__attribute__((noinline)) void fn_0056cfc8(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056cfc8 RET */
}
__attribute__((noinline)) void fn_0056cfd0(X86 *RECOMP_CTX c) {
    {   /* 0056cfd0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cfd2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cfd4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cfd9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cfd4u; recomp_jump(c, 0x56cfd9u); return;
}
__attribute__((noinline)) void fn_0056cfd9(X86 *RECOMP_CTX c) {
    {   /* 0056cfd9 ADD ESP,0x8 */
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
    {   /* 0056cfdc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cfdeu; recomp_jump(c, 0x56d018u); return; }  /* 0056cfde JE 0x56d018 */
    c->eip = 0x56cfdeu; recomp_jump(c, 0x56cfe0u); return;
}
__attribute__((noinline)) void fn_0056cfe0(X86 *RECOMP_CTX c) {
    {   /* 0056cfe0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cfe2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cfe4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cfe9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56cfe4u; recomp_jump(c, 0x56cfe9u); return;
}
__attribute__((noinline)) void fn_0056cfe9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056cfe9 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056cfec ADD ESP,0x8 */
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
    {   /* 0056cfef TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cff1u; recomp_jump(c, 0x56d018u); return; }  /* 0056cff1 JE 0x56d018 */
    c->eip = 0x56cff1u; recomp_jump(c, 0x56cff3u); return;
}
__attribute__((noinline)) void fn_0056cff3(X86 *RECOMP_CTX c) {
    {   /* 0056cff3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056cff5 CALL 0x579270 */
        c->r[4] -= 4; wr32(c->r[4], 0x56cffau);
        recomp_call(c, 0x579270u);
    }
    c->eip = 0x56cff5u; recomp_jump(c, 0x56cffau); return;
}
__attribute__((noinline)) void fn_0056cffa(X86 *RECOMP_CTX c) {
    {   /* 0056cffa ADD ESP,0x4 */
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
    {   /* 0056cffd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56cfffu; recomp_jump(c, 0x56d018u); return; }  /* 0056cfff JE 0x56d018 */
    c->eip = 0x56cfffu; recomp_jump(c, 0x56d001u); return;
}
__attribute__((noinline)) void fn_0056d001(X86 *RECOMP_CTX c) {
    {   /* 0056d001 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d003 CALL 0x579270 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d008u);
        recomp_call(c, 0x579270u);
    }
    c->eip = 0x56d003u; recomp_jump(c, 0x56d008u); return;
}
__attribute__((noinline)) void fn_0056d008(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x31u))) & 0xffu);  /* 0056d008 MOV DL,byte ptr [EAX + 0x31] */
    {   /* 0056d00b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056d00d ADD ESP,0x4 */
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
    {   /* 0056d010 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 0056d012 SETG CL */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 0056d015 MOV AL,CL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d017 RET */
}
__attribute__((noinline)) void fn_0056d018(X86 *RECOMP_CTX c) {
    {   /* 0056d018 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d01a RET */
}
__attribute__((noinline)) void fn_0056d020(X86 *RECOMP_CTX c) {
    {   /* 0056d020 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d021 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d023 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d025 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d02au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d025u; recomp_jump(c, 0x56d02au); return;
}
__attribute__((noinline)) void fn_0056d02a(X86 *RECOMP_CTX c) {
    {   /* 0056d02a ADD ESP,0x8 */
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
    {   /* 0056d02d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d02fu; recomp_jump(c, 0x56d0f8u); return; }  /* 0056d02f JE 0x56d0f8 */
    c->eip = 0x56d02fu; recomp_jump(c, 0x56d035u); return;
}
__attribute__((noinline)) void fn_0056d035(X86 *RECOMP_CTX c) {
    {   /* 0056d035 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d037 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d039 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d03eu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d039u; recomp_jump(c, 0x56d03eu); return;
}
__attribute__((noinline)) void fn_0056d03e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d03e MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d041 ADD ESP,0x8 */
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
    {   /* 0056d044 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d046u; recomp_jump(c, 0x56d0f8u); return; }  /* 0056d046 JE 0x56d0f8 */
    c->eip = 0x56d046u; recomp_jump(c, 0x56d04cu); return;
}
__attribute__((noinline)) void fn_0056d04c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0056d04c LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0056d050 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d052 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0056d054 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0056d058 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d05du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d058u; recomp_jump(c, 0x56d05du); return;
}
__attribute__((noinline)) void fn_0056d05d(X86 *RECOMP_CTX c) {
    {   /* 0056d05d ADD ESP,0x8 */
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
    {   /* 0056d060 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d062u; recomp_jump(c, 0x56d0d6u); return; }  /* 0056d062 JE 0x56d0d6 */
    c->eip = 0x56d062u; recomp_jump(c, 0x56d064u); return;
}
__attribute__((noinline)) void fn_0056d064(X86 *RECOMP_CTX c) {
    {   /* 0056d064 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d066 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d068 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d06du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d068u; recomp_jump(c, 0x56d06du); return;
}
__attribute__((noinline)) void fn_0056d06d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d06d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d070 ADD ESP,0x8 */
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
    {   /* 0056d073 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d075u; recomp_jump(c, 0x56d0d6u); return; }  /* 0056d075 JE 0x56d0d6 */
    c->eip = 0x56d075u; recomp_jump(c, 0x56d077u); return;
}
__attribute__((noinline)) void fn_0056d077(X86 *RECOMP_CTX c) {
    {   /* 0056d077 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d079 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d07b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d080u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d07bu; recomp_jump(c, 0x56d080u); return;
}
__attribute__((noinline)) void fn_0056d080(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d080 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d083 ADD ESP,0x8 */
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
    {   /* 0056d086 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d088u; recomp_jump(c, 0x56d0d6u); return; }  /* 0056d088 JE 0x56d0d6 */
    c->eip = 0x56d088u; recomp_jump(c, 0x56d08au); return;
}
__attribute__((noinline)) void fn_0056d08a(X86 *RECOMP_CTX c) {
    {   /* 0056d08a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d08c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d08e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d093u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d08eu; recomp_jump(c, 0x56d093u); return;
}
__attribute__((noinline)) void fn_0056d093(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d093 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d096 ADD ESP,0x8 */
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
    {   /* 0056d099 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d09e MOV ECX,EAX */
    {   /* 0056d0a0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d0a5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d0a0u; recomp_jump(c, 0x56d0a5u); return;
}
__attribute__((noinline)) void fn_0056d0a5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d0a5 FLD float ptr [0x9f5b50] */
    {   /* 0056d0ab FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d0ad FNSTSW AX */
    {   /* 0056d0af TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d0b2u; recomp_jump(c, 0x56d0d6u); return; }  /* 0056d0b2 JP 0x56d0d6 */
    c->eip = 0x56d0b2u; recomp_jump(c, 0x56d0b4u); return;
}
__attribute__((noinline)) void fn_0056d0b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0056d0b4 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0056d0b8 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[4];  /* 0056d0bc LEA ECX,dword ptr [ESP] */
    {   /* 0056d0bf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0056d0c0 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0056d0c4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0056d0c5 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0056d0c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d0ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d0cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d0cc CALL 0x5adf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d0d1u);
        recomp_call(c, 0x5adf70u);
    }
    c->eip = 0x56d0ccu; recomp_jump(c, 0x56d0d1u); return;
}
__attribute__((noinline)) void fn_0056d0d1(X86 *RECOMP_CTX c) {
    {   /* 0056d0d1 ADD ESP,0x14 */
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
    {   /* 0056d0d4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d0d5 RET */
}
__attribute__((noinline)) void fn_0056d0d6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0056d0d6 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0056d0da MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = c->r[4];  /* 0056d0de LEA EAX,dword ptr [ESP] */
    {   /* 0056d0e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0056d0e2 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0056d0e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0056d0e7 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0056d0eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d0ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d0ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d0ee CALL 0x5ae2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d0f3u);
        recomp_call(c, 0x5ae2c0u);
    }
    c->eip = 0x56d0eeu; recomp_jump(c, 0x56d0f3u); return;
}
__attribute__((noinline)) void fn_0056d0f3(X86 *RECOMP_CTX c) {
    {   /* 0056d0f3 ADD ESP,0x14 */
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
    {   /* 0056d0f6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d0f7 RET */
}
__attribute__((noinline)) void fn_0056d0f8(X86 *RECOMP_CTX c) {
    {   /* 0056d0f8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056d0fa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d0fb RET */
}
__attribute__((noinline)) void fn_0056d100(X86 *RECOMP_CTX c) {
    {   /* 0056d100 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d101 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d103 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d105 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d10au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d105u; recomp_jump(c, 0x56d10au); return;
}
__attribute__((noinline)) void fn_0056d10a(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[0] + 0xb0u))) & 0xffu);  /* 0056d10a MOV BL,byte ptr [EAX + 0xb0] */
    {   /* 0056d110 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d112 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d114 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d119u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d114u; recomp_jump(c, 0x56d119u); return;
}
__attribute__((noinline)) void fn_0056d119(X86 *RECOMP_CTX c) {
    {   /* 0056d119 ADD ESP,0x10 */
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
    wr8((c->r[0] + 0xb0u), (uint8_t)(0xffu));  /* 0056d11c MOV byte ptr [EAX + 0xb0],0xff */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0056d123 MOV AL,BL */
    {   /* 0056d125 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d126 RET */
}
__attribute__((noinline)) void fn_0056d130(X86 *RECOMP_CTX c) {
    {   /* 0056d130 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d135 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d13au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d135u; recomp_jump(c, 0x56d13au); return;
}
__attribute__((noinline)) void fn_0056d13a(X86 *RECOMP_CTX c) {
    {   /* 0056d13a ADD ESP,0x4 */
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
    {   /* 0056d13d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d13fu; recomp_jump(c, 0x56d149u); return; }  /* 0056d13f JE 0x56d149 */
    c->eip = 0x56d13fu; recomp_jump(c, 0x56d141u); return;
}
__attribute__((noinline)) void fn_0056d141(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0056d141 MOV EDX,dword ptr [EAX] */
    {   /* 0056d143 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d145 MOV ECX,EAX */
    {   /* 0056d147 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x56d149u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56d147u; recomp_jump(c, 0x56d149u); return;
}
__attribute__((noinline)) void fn_0056d149(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d149 RET */
}
__attribute__((noinline)) void fn_0056d180(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae1350u);  /* 0056d180 MOV ECX,dword ptr [0xae1350] */
    {   /* 0056d186 SUB ESP,0x20 */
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
    {   /* 0056d189 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d18b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xabe808u, (uint8_t)(0xffu));  /* 0056d18d MOV byte ptr [0xabe808],0xff */
    {   /* 0056d194 CALL 0x566340 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d199u);
        recomp_call(c, 0x566340u);
    }
    c->eip = 0x56d194u; recomp_jump(c, 0x56d199u); return;
}
__attribute__((noinline)) void fn_0056d199(X86 *RECOMP_CTX c) {
    {   /* 0056d199 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d19b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d19d CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d1a2u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d19du; recomp_jump(c, 0x56d1a2u); return;
}
__attribute__((noinline)) void fn_0056d1a2(X86 *RECOMP_CTX c) {
    {   /* 0056d1a2 ADD ESP,0x8 */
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
    {   /* 0056d1a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d1a7u; recomp_jump(c, 0x56d411u); return; }  /* 0056d1a7 JE 0x56d411 */
    c->eip = 0x56d1a7u; recomp_jump(c, 0x56d1adu); return;
}
__attribute__((noinline)) void fn_0056d1ad(X86 *RECOMP_CTX c) {
    {   /* 0056d1ad PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d1af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d1b1 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d1b6u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d1b1u; recomp_jump(c, 0x56d1b6u); return;
}
__attribute__((noinline)) void fn_0056d1b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d1b6 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d1b9 ADD ESP,0x8 */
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
    {   /* 0056d1bc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d1beu; recomp_jump(c, 0x56d411u); return; }  /* 0056d1be JE 0x56d411 */
    c->eip = 0x56d1beu; recomp_jump(c, 0x56d1c4u); return;
}
__attribute__((noinline)) void fn_0056d1c4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x30u);  /* 0056d1c4 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0056d1c8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d1ca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0056d1cc MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0056d1d0 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d1d5u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d1d0u; recomp_jump(c, 0x56d1d5u); return;
}
__attribute__((noinline)) void fn_0056d1d5(X86 *RECOMP_CTX c) {
    {   /* 0056d1d5 ADD ESP,0x8 */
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
    {   /* 0056d1d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d1dau; recomp_jump(c, 0x56d24bu); return; }  /* 0056d1da JE 0x56d24b */
    c->eip = 0x56d1dau; recomp_jump(c, 0x56d1dcu); return;
}
__attribute__((noinline)) void fn_0056d1dc(X86 *RECOMP_CTX c) {
    {   /* 0056d1dc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d1de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d1e0 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d1e5u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d1e0u; recomp_jump(c, 0x56d1e5u); return;
}
__attribute__((noinline)) void fn_0056d1e5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d1e5 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d1e8 ADD ESP,0x8 */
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
    {   /* 0056d1eb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d1edu; recomp_jump(c, 0x56d24bu); return; }  /* 0056d1ed JE 0x56d24b */
    c->eip = 0x56d1edu; recomp_jump(c, 0x56d1efu); return;
}
__attribute__((noinline)) void fn_0056d1ef(X86 *RECOMP_CTX c) {
    {   /* 0056d1ef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d1f1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d1f3 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d1f8u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d1f3u; recomp_jump(c, 0x56d1f8u); return;
}
__attribute__((noinline)) void fn_0056d1f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d1f8 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d1fb ADD ESP,0x8 */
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
    {   /* 0056d1fe TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d200u; recomp_jump(c, 0x56d24bu); return; }  /* 0056d200 JE 0x56d24b */
    c->eip = 0x56d200u; recomp_jump(c, 0x56d202u); return;
}
__attribute__((noinline)) void fn_0056d202(X86 *RECOMP_CTX c) {
    {   /* 0056d202 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d204 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d206 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d20bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d206u; recomp_jump(c, 0x56d20bu); return;
}
__attribute__((noinline)) void fn_0056d20b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d20b MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d20e ADD ESP,0x8 */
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
    {   /* 0056d211 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d216 MOV ECX,EAX */
    {   /* 0056d218 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d21du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d218u; recomp_jump(c, 0x56d21du); return;
}
__attribute__((noinline)) void fn_0056d21d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d21d FLD float ptr [0x9f5b50] */
    {   /* 0056d223 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d225 FNSTSW AX */
    {   /* 0056d227 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d22au; recomp_jump(c, 0x56d24bu); return; }  /* 0056d22a JP 0x56d24b */
    c->eip = 0x56d22au; recomp_jump(c, 0x56d22cu); return;
}
__attribute__((noinline)) void fn_0056d22c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0056d22c MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0056d230 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = c->r[4];  /* 0056d234 LEA ECX,dword ptr [ESP] */
    {   /* 0056d237 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0056d238 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0056d23c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d23d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d23e PUSH 0x56d150 */
        uint32_t v_ = 0x56d150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d243 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d244 CALL 0x5adf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d249u);
        recomp_call(c, 0x5adf70u);
    }
    c->eip = 0x56d244u; recomp_jump(c, 0x56d249u); return;
}
__attribute__((noinline)) void fn_0056d249(X86 *RECOMP_CTX c) {
    c->eip = 0x56d249u; recomp_jump(c, 0x56d268u); return;  /* 0056d249 JMP 0x56d268 */
}
__attribute__((noinline)) void fn_0056d24b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0056d24b MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0056d24f MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = c->r[4];  /* 0056d253 LEA EDX,dword ptr [ESP] */
    {   /* 0056d256 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0056d257 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0056d25b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d25c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d25d PUSH 0x56d150 */
        uint32_t v_ = 0x56d150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d262 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d263 CALL 0x5ae2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d268u);
        recomp_call(c, 0x5ae2c0u);
    }
    c->eip = 0x56d263u; recomp_jump(c, 0x56d268u); return;
}
__attribute__((noinline)) void fn_0056d268(X86 *RECOMP_CTX c) {
    {   /* 0056d268 ADD ESP,0x14 */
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
    {   /* 0056d26b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d26du; recomp_jump(c, 0x56d411u); return; }  /* 0056d26d JE 0x56d411 */
    c->eip = 0x56d26du; recomp_jump(c, 0x56d273u); return;
}
__attribute__((noinline)) void fn_0056d273(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xabe808u)) & 0xffu);  /* 0056d273 MOV AL,byte ptr [0xabe808] */
    {   /* 0056d278 CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56d27au; recomp_jump(c, 0x56d413u); return; }  /* 0056d27a JNE 0x56d413 */
    c->eip = 0x56d27au; recomp_jump(c, 0x56d280u); return;
}
__attribute__((noinline)) void fn_0056d280(X86 *RECOMP_CTX c) {
    {   /* 0056d280 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0x9eb25cu);  /* 0056d281 MOV EBX,dword ptr [0x9eb25c] */
    {   /* 0056d287 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0x9eb264u);  /* 0056d288 MOV ESI,dword ptr [0x9eb264] */
    {   /* 0056d28e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0x9eb260u);  /* 0056d28f MOV EDI,dword ptr [0x9eb260] */
    c->eip = 0x56d28fu; recomp_jump(c, 0x56d295u); return;
}
__attribute__((noinline)) void fn_0056d295(X86 *RECOMP_CTX c) {
    {   /* 0056d295 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0056d297 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0056d29b MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0056d29f MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0056d2a3 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0056d2a7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0056d2a9 MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0056d2ad MOV dword ptr [ESP + 0x28],EAX */
    {   /* 0056d2b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0056d2b4 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0056d2b8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0056d2b9 MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 0056d2bd CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x56d2bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56d2bdu; recomp_jump(c, 0x56d2bfu); return;
}
__attribute__((noinline)) void fn_0056d2bf(X86 *RECOMP_CTX c) {
    {   /* 0056d2bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d2c1u; recomp_jump(c, 0x56d2e4u); return; }  /* 0056d2c1 JE 0x56d2e4 */
    c->eip = 0x56d2c1u; recomp_jump(c, 0x56d2c3u); return;
}
__attribute__((noinline)) void fn_0056d2c3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 0056d2c3 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0056d2c7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2c8 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x56d2cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56d2c8u; recomp_jump(c, 0x56d2cau); return;
}
__attribute__((noinline)) void fn_0056d2ca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0056d2ca LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0056d2ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2cf CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x56d2d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56d2cfu; recomp_jump(c, 0x56d2d1u); return;
}
__attribute__((noinline)) void fn_0056d2d1(X86 *RECOMP_CTX c) {
    {   /* 0056d2d1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2d7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0056d2d9 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0056d2dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2de CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x56d2e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56d2deu; recomp_jump(c, 0x56d2e0u); return;
}
__attribute__((noinline)) void fn_0056d2e0(X86 *RECOMP_CTX c) {
    {   /* 0056d2e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56d2e2u; recomp_jump(c, 0x56d2c3u); return; }  /* 0056d2e2 JNE 0x56d2c3 */
    c->eip = 0x56d2e2u; recomp_jump(c, 0x56d2e4u); return;
}
__attribute__((noinline)) void fn_0056d2e4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51a8u);  /* 0056d2e4 MOV EDX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[2] + 0x1cu));  /* 0056d2ea MOV ECX,dword ptr [EDX + 0x1c] */
    {   /* 0056d2ed CALL 0x403950 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d2f2u);
        recomp_call(c, 0x403950u);
    }
    c->eip = 0x56d2edu; recomp_jump(c, 0x56d2f2u); return;
}
__attribute__((noinline)) void fn_0056d2f2(X86 *RECOMP_CTX c) {
    {   /* 0056d2f2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d2f6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d2fbu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d2f6u; recomp_jump(c, 0x56d2fbu); return;
}
__attribute__((noinline)) void fn_0056d2fb(X86 *RECOMP_CTX c) {
    {   /* 0056d2fb ADD ESP,0x8 */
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
    {   /* 0056d2fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d300u; recomp_jump(c, 0x56d328u); return; }  /* 0056d300 JE 0x56d328 */
    c->eip = 0x56d300u; recomp_jump(c, 0x56d302u); return;
}
__attribute__((noinline)) void fn_0056d302(X86 *RECOMP_CTX c) {
    {   /* 0056d302 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d304 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d306 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d30bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d306u; recomp_jump(c, 0x56d30bu); return;
}
__attribute__((noinline)) void fn_0056d30b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d30b MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d30e ADD ESP,0x8 */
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
    {   /* 0056d311 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d313u; recomp_jump(c, 0x56d328u); return; }  /* 0056d313 JE 0x56d328 */
    c->eip = 0x56d313u; recomp_jump(c, 0x56d315u); return;
}
__attribute__((noinline)) void fn_0056d315(X86 *RECOMP_CTX c) {
    {   /* 0056d315 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d317 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d319 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d31eu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d319u; recomp_jump(c, 0x56d31eu); return;
}
__attribute__((noinline)) void fn_0056d31e(X86 *RECOMP_CTX c) {
    {   /* 0056d31e ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056d321 MOV ECX,EAX */
    {   /* 0056d323 CALL 0x5772c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d328u);
        recomp_call(c, 0x5772c0u);
    }
    c->eip = 0x56d323u; recomp_jump(c, 0x56d328u); return;
}
__attribute__((noinline)) void fn_0056d328(X86 *RECOMP_CTX c) {
    {   /* 0056d328 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d32a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d32c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d331u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d32cu; recomp_jump(c, 0x56d331u); return;
}
__attribute__((noinline)) void fn_0056d331(X86 *RECOMP_CTX c) {
    {   /* 0056d331 ADD ESP,0x8 */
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
    {   /* 0056d334 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d336u; recomp_jump(c, 0x56d35eu); return; }  /* 0056d336 JE 0x56d35e */
    c->eip = 0x56d336u; recomp_jump(c, 0x56d338u); return;
}
__attribute__((noinline)) void fn_0056d338(X86 *RECOMP_CTX c) {
    {   /* 0056d338 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d33a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d33c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d341u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d33cu; recomp_jump(c, 0x56d341u); return;
}
__attribute__((noinline)) void fn_0056d341(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d341 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d344 ADD ESP,0x8 */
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
    {   /* 0056d347 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d349u; recomp_jump(c, 0x56d35eu); return; }  /* 0056d349 JE 0x56d35e */
    c->eip = 0x56d349u; recomp_jump(c, 0x56d34bu); return;
}
__attribute__((noinline)) void fn_0056d34b(X86 *RECOMP_CTX c) {
    {   /* 0056d34b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d34d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d34f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d354u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d34fu; recomp_jump(c, 0x56d354u); return;
}
__attribute__((noinline)) void fn_0056d354(X86 *RECOMP_CTX c) {
    {   /* 0056d354 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056d357 MOV ECX,EAX */
    {   /* 0056d359 CALL 0x5756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d35eu);
        recomp_call(c, 0x5756b0u);
    }
    c->eip = 0x56d359u; recomp_jump(c, 0x56d35eu); return;
}
__attribute__((noinline)) void fn_0056d35e(X86 *RECOMP_CTX c) {
    {   /* 0056d35e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d360 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d362 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d367u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d362u; recomp_jump(c, 0x56d367u); return;
}
__attribute__((noinline)) void fn_0056d367(X86 *RECOMP_CTX c) {
    {   /* 0056d367 ADD ESP,0x8 */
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
    {   /* 0056d36a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d36cu; recomp_jump(c, 0x56d394u); return; }  /* 0056d36c JE 0x56d394 */
    c->eip = 0x56d36cu; recomp_jump(c, 0x56d36eu); return;
}
__attribute__((noinline)) void fn_0056d36e(X86 *RECOMP_CTX c) {
    {   /* 0056d36e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d370 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d372 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d377u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d372u; recomp_jump(c, 0x56d377u); return;
}
__attribute__((noinline)) void fn_0056d377(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d377 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d37a ADD ESP,0x8 */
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
    {   /* 0056d37d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d37fu; recomp_jump(c, 0x56d394u); return; }  /* 0056d37f JE 0x56d394 */
    c->eip = 0x56d37fu; recomp_jump(c, 0x56d381u); return;
}
__attribute__((noinline)) void fn_0056d381(X86 *RECOMP_CTX c) {
    {   /* 0056d381 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d383 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d385 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d38au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d385u; recomp_jump(c, 0x56d38au); return;
}
__attribute__((noinline)) void fn_0056d38a(X86 *RECOMP_CTX c) {
    {   /* 0056d38a ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056d38d MOV ECX,EAX */
    {   /* 0056d38f CALL 0x5773a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d394u);
        recomp_call(c, 0x5773a0u);
    }
    c->eip = 0x56d38fu; recomp_jump(c, 0x56d394u); return;
}
__attribute__((noinline)) void fn_0056d394(X86 *RECOMP_CTX c) {
    {   /* 0056d394 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d396 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d398 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d39du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d398u; recomp_jump(c, 0x56d39du); return;
}
__attribute__((noinline)) void fn_0056d39d(X86 *RECOMP_CTX c) {
    {   /* 0056d39d ADD ESP,0x8 */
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
    {   /* 0056d3a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d3a2u; recomp_jump(c, 0x56d3d5u); return; }  /* 0056d3a2 JE 0x56d3d5 */
    c->eip = 0x56d3a2u; recomp_jump(c, 0x56d3a4u); return;
}
__attribute__((noinline)) void fn_0056d3a4(X86 *RECOMP_CTX c) {
    {   /* 0056d3a4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3a6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3a8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d3adu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d3a8u; recomp_jump(c, 0x56d3adu); return;
}
__attribute__((noinline)) void fn_0056d3ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d3ad MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d3b0 ADD ESP,0x8 */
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
    {   /* 0056d3b3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d3b5u; recomp_jump(c, 0x56d3d5u); return; }  /* 0056d3b5 JE 0x56d3d5 */
    c->eip = 0x56d3b5u; recomp_jump(c, 0x56d3b7u); return;
}
__attribute__((noinline)) void fn_0056d3b7(X86 *RECOMP_CTX c) {
    {   /* 0056d3b7 CALL 0x40fd50 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d3bcu);
        recomp_call(c, 0x40fd50u);
    }
    c->eip = 0x56d3b7u; recomp_jump(c, 0x56d3bcu); return;
}
__attribute__((noinline)) void fn_0056d3bc(X86 *RECOMP_CTX c) {
    {   /* 0056d3bc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56d3beu; recomp_jump(c, 0x56d3d5u); return; }  /* 0056d3be JNE 0x56d3d5 */
    c->eip = 0x56d3beu; recomp_jump(c, 0x56d3c0u); return;
}
__attribute__((noinline)) void fn_0056d3c0(X86 *RECOMP_CTX c) {
    {   /* 0056d3c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3c2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3c6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d3cbu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d3c6u; recomp_jump(c, 0x56d3cbu); return;
}
__attribute__((noinline)) void fn_0056d3cb(X86 *RECOMP_CTX c) {
    {   /* 0056d3cb ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056d3ce MOV ECX,EAX */
    {   /* 0056d3d0 CALL 0x571ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d3d5u);
        recomp_call(c, 0x571ac0u);
    }
    c->eip = 0x56d3d0u; recomp_jump(c, 0x56d3d5u); return;
}
__attribute__((noinline)) void fn_0056d3d5(X86 *RECOMP_CTX c) {
    {   /* 0056d3d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3d7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3d9 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d3deu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d3d9u; recomp_jump(c, 0x56d3deu); return;
}
__attribute__((noinline)) void fn_0056d3de(X86 *RECOMP_CTX c) {
    {   /* 0056d3de ADD ESP,0x8 */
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
    {   /* 0056d3e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d3e3u; recomp_jump(c, 0x56d3fdu); return; }  /* 0056d3e3 JE 0x56d3fd */
    c->eip = 0x56d3e3u; recomp_jump(c, 0x56d3e5u); return;
}
__attribute__((noinline)) void fn_0056d3e5(X86 *RECOMP_CTX c) {
    {   /* 0056d3e5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3e7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d3e9 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d3eeu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d3e9u; recomp_jump(c, 0x56d3eeu); return;
}
__attribute__((noinline)) void fn_0056d3ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d3ee MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d3f1 ADD ESP,0x8 */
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
    {   /* 0056d3f4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d3f6u; recomp_jump(c, 0x56d3fdu); return; }  /* 0056d3f6 JE 0x56d3fd */
    c->eip = 0x56d3f6u; recomp_jump(c, 0x56d3f8u); return;
}
__attribute__((noinline)) void fn_0056d3f8(X86 *RECOMP_CTX c) {
    {   /* 0056d3f8 CALL 0x40fd50 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d3fdu);
        recomp_call(c, 0x40fd50u);
    }
    c->eip = 0x56d3f8u; recomp_jump(c, 0x56d3fdu); return;
}
__attribute__((noinline)) void fn_0056d3fd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xabe808u)) & 0xffu);  /* 0056d3fd MOV AL,byte ptr [0xabe808] */
    {   /* 0056d402 CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d404u; recomp_jump(c, 0x56d295u); return; }  /* 0056d404 JE 0x56d295 */
    c->eip = 0x56d404u; recomp_jump(c, 0x56d40au); return;
}
__attribute__((noinline)) void fn_0056d40a(X86 *RECOMP_CTX c) {
    {   /* 0056d40a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0056d40b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0056d40c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0056d40d ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d410 RET */
}
__attribute__((noinline)) void fn_0056d411(X86 *RECOMP_CTX c) {
    {   /* 0056d411 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x56d411u; recomp_jump(c, 0x56d413u); return;
}
__attribute__((noinline)) void fn_0056d413(X86 *RECOMP_CTX c) {
    {   /* 0056d413 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d416 RET */
}
__attribute__((noinline)) void fn_0056d420(X86 *RECOMP_CTX c) {
    {   /* 0056d420 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d422 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d424 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d429u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d424u; recomp_jump(c, 0x56d429u); return;
}
__attribute__((noinline)) void fn_0056d429(X86 *RECOMP_CTX c) {
    {   /* 0056d429 ADD ESP,0x8 */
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
    {   /* 0056d42c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d42eu; recomp_jump(c, 0x56d45bu); return; }  /* 0056d42e JE 0x56d45b */
    c->eip = 0x56d42eu; recomp_jump(c, 0x56d430u); return;
}
__attribute__((noinline)) void fn_0056d430(X86 *RECOMP_CTX c) {
    {   /* 0056d430 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d432 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d434 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d439u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d434u; recomp_jump(c, 0x56d439u); return;
}
__attribute__((noinline)) void fn_0056d439(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d439 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d43c ADD ESP,0x8 */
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
    {   /* 0056d43f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d441u; recomp_jump(c, 0x56d45bu); return; }  /* 0056d441 JE 0x56d45b */
    c->eip = 0x56d441u; recomp_jump(c, 0x56d443u); return;
}
__attribute__((noinline)) void fn_0056d443(X86 *RECOMP_CTX c) {
    {   /* 0056d443 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d445 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d447 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d44cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d447u; recomp_jump(c, 0x56d44cu); return;
}
__attribute__((noinline)) void fn_0056d44c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0056d44c MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0056d44f ADD ESP,0x8 */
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
    {   /* 0056d452 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d454u; recomp_jump(c, 0x56d45bu); return; }  /* 0056d454 JE 0x56d45b */
    c->eip = 0x56d454u; recomp_jump(c, 0x56d456u); return;
}
__attribute__((noinline)) void fn_0056d456(X86 *RECOMP_CTX c) {
    c->eip = 0x56d456u; recomp_jump(c, 0x5acd70u); return;  /* 0056d456 JMP 0x5acd70 */
}
__attribute__((noinline)) void fn_0056d45b(X86 *RECOMP_CTX c) {
    {   /* 0056d45b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d45d RET */
}
__attribute__((noinline)) void fn_0056d460(X86 *RECOMP_CTX c) {
    {   /* 0056d460 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d462 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d464 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d469u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d464u; recomp_jump(c, 0x56d469u); return;
}
__attribute__((noinline)) void fn_0056d469(X86 *RECOMP_CTX c) {
    {   /* 0056d469 ADD ESP,0x8 */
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
    {   /* 0056d46c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d46eu; recomp_jump(c, 0x56d4f9u); return; }  /* 0056d46e JE 0x56d4f9 */
    c->eip = 0x56d46eu; recomp_jump(c, 0x56d474u); return;
}
__attribute__((noinline)) void fn_0056d474(X86 *RECOMP_CTX c) {
    {   /* 0056d474 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d476 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d478 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d47du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d478u; recomp_jump(c, 0x56d47du); return;
}
__attribute__((noinline)) void fn_0056d47d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d47d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d480 ADD ESP,0x8 */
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
    {   /* 0056d483 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d485u; recomp_jump(c, 0x56d4f9u); return; }  /* 0056d485 JE 0x56d4f9 */
    c->eip = 0x56d485u; recomp_jump(c, 0x56d487u); return;
}
__attribute__((noinline)) void fn_0056d487(X86 *RECOMP_CTX c) {
    {   /* 0056d487 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d489 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d48b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d490u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d48bu; recomp_jump(c, 0x56d490u); return;
}
__attribute__((noinline)) void fn_0056d490(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d490 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d493 ADD ESP,0x8 */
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
    {   /* 0056d496 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d498u; recomp_jump(c, 0x56d4f9u); return; }  /* 0056d498 JE 0x56d4f9 */
    c->eip = 0x56d498u; recomp_jump(c, 0x56d49au); return;
}
__attribute__((noinline)) void fn_0056d49a(X86 *RECOMP_CTX c) {
    {   /* 0056d49a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d49c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d49e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d4a3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d49eu; recomp_jump(c, 0x56d4a3u); return;
}
__attribute__((noinline)) void fn_0056d4a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d4a3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d4a6 ADD ESP,0x8 */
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
    {   /* 0056d4a9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d4ae MOV ECX,EAX */
    {   /* 0056d4b0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d4b5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d4b0u; recomp_jump(c, 0x56d4b5u); return;
}
__attribute__((noinline)) void fn_0056d4b5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d4b5 FLD float ptr [0x9f5b50] */
    {   /* 0056d4bb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d4bd FNSTSW AX */
    {   /* 0056d4bf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d4c2u; recomp_jump(c, 0x56d4f9u); return; }  /* 0056d4c2 JP 0x56d4f9 */
    c->eip = 0x56d4c2u; recomp_jump(c, 0x56d4c4u); return;
}
__attribute__((noinline)) void fn_0056d4c4(X86 *RECOMP_CTX c) {
    {   /* 0056d4c4 PUSH 0x3ff */
        uint32_t v_ = 0x3ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d4c9 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d4ceu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d4c9u; recomp_jump(c, 0x56d4ceu); return;
}
__attribute__((noinline)) void fn_0056d4ce(X86 *RECOMP_CTX c) {
    {   /* 0056d4ce ADD ESP,0x4 */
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
    {   /* 0056d4d1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d4d3u; recomp_jump(c, 0x56d4f6u); return; }  /* 0056d4d3 JE 0x56d4f6 */
    c->eip = 0x56d4d3u; recomp_jump(c, 0x56d4d5u); return;
}
__attribute__((noinline)) void fn_0056d4d5(X86 *RECOMP_CTX c) {
    {   /* 0056d4d5 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d4da MOV ECX,EAX */
    {   /* 0056d4dc CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d4e1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d4dcu; recomp_jump(c, 0x56d4e1u); return;
}
__attribute__((noinline)) void fn_0056d4e1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0056d4e1 FLD float ptr [0x9eb4e0] */
    {   /* 0056d4e7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d4e9 FNSTSW AX */
    {   /* 0056d4eb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x56d4eeu; recomp_jump(c, 0x56d4f6u); return; }  /* 0056d4ee JNP 0x56d4f6 */
    c->eip = 0x56d4eeu; recomp_jump(c, 0x56d4f0u); return;
}
__attribute__((noinline)) void fn_0056d4f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056d4f0 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d4f5 RET */
}
__attribute__((noinline)) void fn_0056d4f6(X86 *RECOMP_CTX c) {
    {   /* 0056d4f6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d4f8 RET */
}
__attribute__((noinline)) void fn_0056d4f9(X86 *RECOMP_CTX c) {
    {   /* 0056d4f9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d4fb RET */
}
__attribute__((noinline)) void fn_0056d500(X86 *RECOMP_CTX c) {
    {   /* 0056d500 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d502 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d504 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d509u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d504u; recomp_jump(c, 0x56d509u); return;
}
__attribute__((noinline)) void fn_0056d509(X86 *RECOMP_CTX c) {
    {   /* 0056d509 ADD ESP,0x8 */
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
    {   /* 0056d50c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d50eu; recomp_jump(c, 0x56d565u); return; }  /* 0056d50e JE 0x56d565 */
    c->eip = 0x56d50eu; recomp_jump(c, 0x56d510u); return;
}
__attribute__((noinline)) void fn_0056d510(X86 *RECOMP_CTX c) {
    {   /* 0056d510 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d512 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d514 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d519u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d514u; recomp_jump(c, 0x56d519u); return;
}
__attribute__((noinline)) void fn_0056d519(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d519 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d51c ADD ESP,0x8 */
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
    {   /* 0056d51f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d521u; recomp_jump(c, 0x56d565u); return; }  /* 0056d521 JE 0x56d565 */
    c->eip = 0x56d521u; recomp_jump(c, 0x56d523u); return;
}
__attribute__((noinline)) void fn_0056d523(X86 *RECOMP_CTX c) {
    {   /* 0056d523 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d525 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d527 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d52cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d527u; recomp_jump(c, 0x56d52cu); return;
}
__attribute__((noinline)) void fn_0056d52c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d52c MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d52f ADD ESP,0x8 */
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
    {   /* 0056d532 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d534u; recomp_jump(c, 0x56d565u); return; }  /* 0056d534 JE 0x56d565 */
    c->eip = 0x56d534u; recomp_jump(c, 0x56d536u); return;
}
__attribute__((noinline)) void fn_0056d536(X86 *RECOMP_CTX c) {
    {   /* 0056d536 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d538 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d53a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d53fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d53au; recomp_jump(c, 0x56d53fu); return;
}
__attribute__((noinline)) void fn_0056d53f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d53f MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d542 ADD ESP,0x8 */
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
    {   /* 0056d545 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d54a MOV ECX,EAX */
    {   /* 0056d54c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d551u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d54cu; recomp_jump(c, 0x56d551u); return;
}
__attribute__((noinline)) void fn_0056d551(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d551 FLD float ptr [0x9f5b50] */
    {   /* 0056d557 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d559 FNSTSW AX */
    {   /* 0056d55b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d55eu; recomp_jump(c, 0x56d565u); return; }  /* 0056d55e JP 0x56d565 */
    c->eip = 0x56d55eu; recomp_jump(c, 0x56d560u); return;
}
__attribute__((noinline)) void fn_0056d560(X86 *RECOMP_CTX c) {
    c->eip = 0x56d560u; recomp_jump(c, 0x5ac890u); return;  /* 0056d560 JMP 0x5ac890 */
}
__attribute__((noinline)) void fn_0056d565(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d565 RET */
}
__attribute__((noinline)) void fn_0056d570(X86 *RECOMP_CTX c) {
    {   /* 0056d570 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d572 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d574 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d579u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d574u; recomp_jump(c, 0x56d579u); return;
}
__attribute__((noinline)) void fn_0056d579(X86 *RECOMP_CTX c) {
    {   /* 0056d579 ADD ESP,0x8 */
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
    {   /* 0056d57c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d57eu; recomp_jump(c, 0x56d613u); return; }  /* 0056d57e JE 0x56d613 */
    c->eip = 0x56d57eu; recomp_jump(c, 0x56d584u); return;
}
__attribute__((noinline)) void fn_0056d584(X86 *RECOMP_CTX c) {
    {   /* 0056d584 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d586 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d588 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d58du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d588u; recomp_jump(c, 0x56d58du); return;
}
__attribute__((noinline)) void fn_0056d58d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d58d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d590 ADD ESP,0x8 */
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
    {   /* 0056d593 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d595u; recomp_jump(c, 0x56d613u); return; }  /* 0056d595 JE 0x56d613 */
    c->eip = 0x56d595u; recomp_jump(c, 0x56d597u); return;
}
__attribute__((noinline)) void fn_0056d597(X86 *RECOMP_CTX c) {
    {   /* 0056d597 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d599 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d59b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d5a0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d59bu; recomp_jump(c, 0x56d5a0u); return;
}
__attribute__((noinline)) void fn_0056d5a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d5a0 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d5a3 ADD ESP,0x8 */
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
    {   /* 0056d5a6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d5a8u; recomp_jump(c, 0x56d613u); return; }  /* 0056d5a8 JE 0x56d613 */
    c->eip = 0x56d5a8u; recomp_jump(c, 0x56d5aau); return;
}
__attribute__((noinline)) void fn_0056d5aa(X86 *RECOMP_CTX c) {
    {   /* 0056d5aa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d5ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d5ae CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d5b3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d5aeu; recomp_jump(c, 0x56d5b3u); return;
}
__attribute__((noinline)) void fn_0056d5b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d5b3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d5b6 ADD ESP,0x8 */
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
    {   /* 0056d5b9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d5be MOV ECX,EAX */
    {   /* 0056d5c0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d5c5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d5c0u; recomp_jump(c, 0x56d5c5u); return;
}
__attribute__((noinline)) void fn_0056d5c5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d5c5 FLD float ptr [0x9f5b50] */
    {   /* 0056d5cb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d5cd FNSTSW AX */
    {   /* 0056d5cf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d5d2u; recomp_jump(c, 0x56d613u); return; }  /* 0056d5d2 JP 0x56d613 */
    c->eip = 0x56d5d2u; recomp_jump(c, 0x56d5d4u); return;
}
__attribute__((noinline)) void fn_0056d5d4(X86 *RECOMP_CTX c) {
    {   /* 0056d5d4 PUSH 0x3ff */
        uint32_t v_ = 0x3ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d5d9 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d5deu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d5d9u; recomp_jump(c, 0x56d5deu); return;
}
__attribute__((noinline)) void fn_0056d5de(X86 *RECOMP_CTX c) {
    {   /* 0056d5de ADD ESP,0x4 */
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
    {   /* 0056d5e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d5e3u; recomp_jump(c, 0x56d613u); return; }  /* 0056d5e3 JE 0x56d613 */
    c->eip = 0x56d5e3u; recomp_jump(c, 0x56d5e5u); return;
}
__attribute__((noinline)) void fn_0056d5e5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056d5e5 MOV ECX,EAX */
    {   /* 0056d5e7 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d5ecu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56d5e7u; recomp_jump(c, 0x56d5ecu); return;
}
__attribute__((noinline)) void fn_0056d5ec(X86 *RECOMP_CTX c) {
    {   /* 0056d5ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d5eeu; recomp_jump(c, 0x56d613u); return; }  /* 0056d5ee JE 0x56d613 */
    c->eip = 0x56d5eeu; recomp_jump(c, 0x56d5f0u); return;
}
__attribute__((noinline)) void fn_0056d5f0(X86 *RECOMP_CTX c) {
    {   /* 0056d5f0 CALL 0x5aab10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d5f5u);
        recomp_call(c, 0x5aab10u);
    }
    c->eip = 0x56d5f0u; recomp_jump(c, 0x56d5f5u); return;
}
__attribute__((noinline)) void fn_0056d5f5(X86 *RECOMP_CTX c) {
    {   /* 0056d5f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d5f7u; recomp_jump(c, 0x56d613u); return; }  /* 0056d5f7 JE 0x56d613 */
    c->eip = 0x56d5f7u; recomp_jump(c, 0x56d5f9u); return;
}
__attribute__((noinline)) void fn_0056d5f9(X86 *RECOMP_CTX c) {
    {   /* 0056d5f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d5fb MOV ECX,EAX */
    wr8(0xae2111u, (uint8_t)(0x1u));  /* 0056d5fd MOV byte ptr [0xae2111],0x1 */
    {   /* 0056d604 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d609u);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x56d604u; recomp_jump(c, 0x56d609u); return;
}
__attribute__((noinline)) void fn_0056d609(X86 *RECOMP_CTX c) {
    wr8(0xae2111u, (uint8_t)(0x0u));  /* 0056d609 MOV byte ptr [0xae2111],0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0056d610 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d612 RET */
}
__attribute__((noinline)) void fn_0056d613(X86 *RECOMP_CTX c) {
    {   /* 0056d613 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d615 RET */
}
__attribute__((noinline)) void fn_0056d620(X86 *RECOMP_CTX c) {
    {   /* 0056d620 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d622 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d624 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d629u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d624u; recomp_jump(c, 0x56d629u); return;
}
__attribute__((noinline)) void fn_0056d629(X86 *RECOMP_CTX c) {
    {   /* 0056d629 ADD ESP,0x8 */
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
    {   /* 0056d62c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d62eu; recomp_jump(c, 0x56d65bu); return; }  /* 0056d62e JE 0x56d65b */
    c->eip = 0x56d62eu; recomp_jump(c, 0x56d630u); return;
}
__attribute__((noinline)) void fn_0056d630(X86 *RECOMP_CTX c) {
    {   /* 0056d630 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d632 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d634 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d639u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d634u; recomp_jump(c, 0x56d639u); return;
}
__attribute__((noinline)) void fn_0056d639(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d639 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d63c ADD ESP,0x8 */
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
    {   /* 0056d63f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d641u; recomp_jump(c, 0x56d65bu); return; }  /* 0056d641 JE 0x56d65b */
    c->eip = 0x56d641u; recomp_jump(c, 0x56d643u); return;
}
__attribute__((noinline)) void fn_0056d643(X86 *RECOMP_CTX c) {
    {   /* 0056d643 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d645 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d647 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d64cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d647u; recomp_jump(c, 0x56d64cu); return;
}
__attribute__((noinline)) void fn_0056d64c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0056d64c MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0056d64f ADD ESP,0x8 */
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
    {   /* 0056d652 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d654u; recomp_jump(c, 0x56d65bu); return; }  /* 0056d654 JE 0x56d65b */
    c->eip = 0x56d654u; recomp_jump(c, 0x56d656u); return;
}
__attribute__((noinline)) void fn_0056d656(X86 *RECOMP_CTX c) {
    c->eip = 0x56d656u; recomp_jump(c, 0x5a5530u); return;  /* 0056d656 JMP 0x5a5530 */
}
__attribute__((noinline)) void fn_0056d65b(X86 *RECOMP_CTX c) {
    {   /* 0056d65b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d65d RET */
}
__attribute__((noinline)) void fn_0056d660(X86 *RECOMP_CTX c) {
    {   /* 0056d660 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d662 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d664 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d669u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d664u; recomp_jump(c, 0x56d669u); return;
}
__attribute__((noinline)) void fn_0056d669(X86 *RECOMP_CTX c) {
    {   /* 0056d669 ADD ESP,0x8 */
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
    {   /* 0056d66c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d66eu; recomp_jump(c, 0x56d6f9u); return; }  /* 0056d66e JE 0x56d6f9 */
    c->eip = 0x56d66eu; recomp_jump(c, 0x56d674u); return;
}
__attribute__((noinline)) void fn_0056d674(X86 *RECOMP_CTX c) {
    {   /* 0056d674 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d676 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d678 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d67du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d678u; recomp_jump(c, 0x56d67du); return;
}
__attribute__((noinline)) void fn_0056d67d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d67d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d680 ADD ESP,0x8 */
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
    {   /* 0056d683 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d685u; recomp_jump(c, 0x56d6f9u); return; }  /* 0056d685 JE 0x56d6f9 */
    c->eip = 0x56d685u; recomp_jump(c, 0x56d687u); return;
}
__attribute__((noinline)) void fn_0056d687(X86 *RECOMP_CTX c) {
    {   /* 0056d687 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d689 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d68b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d690u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d68bu; recomp_jump(c, 0x56d690u); return;
}
__attribute__((noinline)) void fn_0056d690(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d690 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d693 ADD ESP,0x8 */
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
    {   /* 0056d696 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d698u; recomp_jump(c, 0x56d6f9u); return; }  /* 0056d698 JE 0x56d6f9 */
    c->eip = 0x56d698u; recomp_jump(c, 0x56d69au); return;
}
__attribute__((noinline)) void fn_0056d69a(X86 *RECOMP_CTX c) {
    {   /* 0056d69a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d69c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d69e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d6a3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d69eu; recomp_jump(c, 0x56d6a3u); return;
}
__attribute__((noinline)) void fn_0056d6a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d6a3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d6a6 ADD ESP,0x8 */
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
    {   /* 0056d6a9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d6ae MOV ECX,EAX */
    {   /* 0056d6b0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d6b5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d6b0u; recomp_jump(c, 0x56d6b5u); return;
}
__attribute__((noinline)) void fn_0056d6b5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d6b5 FLD float ptr [0x9f5b50] */
    {   /* 0056d6bb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d6bd FNSTSW AX */
    {   /* 0056d6bf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d6c2u; recomp_jump(c, 0x56d6f9u); return; }  /* 0056d6c2 JP 0x56d6f9 */
    c->eip = 0x56d6c2u; recomp_jump(c, 0x56d6c4u); return;
}
__attribute__((noinline)) void fn_0056d6c4(X86 *RECOMP_CTX c) {
    {   /* 0056d6c4 PUSH 0x3fe */
        uint32_t v_ = 0x3feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d6c9 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d6ceu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d6c9u; recomp_jump(c, 0x56d6ceu); return;
}
__attribute__((noinline)) void fn_0056d6ce(X86 *RECOMP_CTX c) {
    {   /* 0056d6ce ADD ESP,0x4 */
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
    {   /* 0056d6d1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d6d3u; recomp_jump(c, 0x56d6f6u); return; }  /* 0056d6d3 JE 0x56d6f6 */
    c->eip = 0x56d6d3u; recomp_jump(c, 0x56d6d5u); return;
}
__attribute__((noinline)) void fn_0056d6d5(X86 *RECOMP_CTX c) {
    {   /* 0056d6d5 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d6da MOV ECX,EAX */
    {   /* 0056d6dc CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d6e1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d6dcu; recomp_jump(c, 0x56d6e1u); return;
}
__attribute__((noinline)) void fn_0056d6e1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0056d6e1 FLD float ptr [0x9eb4e0] */
    {   /* 0056d6e7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d6e9 FNSTSW AX */
    {   /* 0056d6eb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x56d6eeu; recomp_jump(c, 0x56d6f6u); return; }  /* 0056d6ee JNP 0x56d6f6 */
    c->eip = 0x56d6eeu; recomp_jump(c, 0x56d6f0u); return;
}
__attribute__((noinline)) void fn_0056d6f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056d6f0 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d6f5 RET */
}
__attribute__((noinline)) void fn_0056d6f6(X86 *RECOMP_CTX c) {
    {   /* 0056d6f6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d6f8 RET */
}
__attribute__((noinline)) void fn_0056d6f9(X86 *RECOMP_CTX c) {
    {   /* 0056d6f9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d6fb RET */
}
__attribute__((noinline)) void fn_0056d700(X86 *RECOMP_CTX c) {
    {   /* 0056d700 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d702 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d704 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d709u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d704u; recomp_jump(c, 0x56d709u); return;
}
__attribute__((noinline)) void fn_0056d709(X86 *RECOMP_CTX c) {
    {   /* 0056d709 ADD ESP,0x8 */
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
    {   /* 0056d70c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d70eu; recomp_jump(c, 0x56d765u); return; }  /* 0056d70e JE 0x56d765 */
    c->eip = 0x56d70eu; recomp_jump(c, 0x56d710u); return;
}
__attribute__((noinline)) void fn_0056d710(X86 *RECOMP_CTX c) {
    {   /* 0056d710 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d712 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d714 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d719u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d714u; recomp_jump(c, 0x56d719u); return;
}
__attribute__((noinline)) void fn_0056d719(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d719 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d71c ADD ESP,0x8 */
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
    {   /* 0056d71f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d721u; recomp_jump(c, 0x56d765u); return; }  /* 0056d721 JE 0x56d765 */
    c->eip = 0x56d721u; recomp_jump(c, 0x56d723u); return;
}
__attribute__((noinline)) void fn_0056d723(X86 *RECOMP_CTX c) {
    {   /* 0056d723 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d725 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d727 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d72cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d727u; recomp_jump(c, 0x56d72cu); return;
}
__attribute__((noinline)) void fn_0056d72c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d72c MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d72f ADD ESP,0x8 */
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
    {   /* 0056d732 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d734u; recomp_jump(c, 0x56d765u); return; }  /* 0056d734 JE 0x56d765 */
    c->eip = 0x56d734u; recomp_jump(c, 0x56d736u); return;
}
__attribute__((noinline)) void fn_0056d736(X86 *RECOMP_CTX c) {
    {   /* 0056d736 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d738 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d73a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d73fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d73au; recomp_jump(c, 0x56d73fu); return;
}
__attribute__((noinline)) void fn_0056d73f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d73f MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d742 ADD ESP,0x8 */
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
    {   /* 0056d745 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d74a MOV ECX,EAX */
    {   /* 0056d74c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d751u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d74cu; recomp_jump(c, 0x56d751u); return;
}
__attribute__((noinline)) void fn_0056d751(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d751 FLD float ptr [0x9f5b50] */
    {   /* 0056d757 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d759 FNSTSW AX */
    {   /* 0056d75b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d75eu; recomp_jump(c, 0x56d765u); return; }  /* 0056d75e JP 0x56d765 */
    c->eip = 0x56d75eu; recomp_jump(c, 0x56d760u); return;
}
__attribute__((noinline)) void fn_0056d760(X86 *RECOMP_CTX c) {
    c->eip = 0x56d760u; recomp_jump(c, 0x5a4950u); return;  /* 0056d760 JMP 0x5a4950 */
}
__attribute__((noinline)) void fn_0056d765(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d765 RET */
}
__attribute__((noinline)) void fn_0056d770(X86 *RECOMP_CTX c) {
    {   /* 0056d770 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d772 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d774 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d779u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d774u; recomp_jump(c, 0x56d779u); return;
}
__attribute__((noinline)) void fn_0056d779(X86 *RECOMP_CTX c) {
    {   /* 0056d779 ADD ESP,0x8 */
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
    {   /* 0056d77c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d77eu; recomp_jump(c, 0x56d7abu); return; }  /* 0056d77e JE 0x56d7ab */
    c->eip = 0x56d77eu; recomp_jump(c, 0x56d780u); return;
}
__attribute__((noinline)) void fn_0056d780(X86 *RECOMP_CTX c) {
    {   /* 0056d780 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d782 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d784 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d789u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d784u; recomp_jump(c, 0x56d789u); return;
}
__attribute__((noinline)) void fn_0056d789(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d789 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d78c ADD ESP,0x8 */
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
    {   /* 0056d78f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d791u; recomp_jump(c, 0x56d7abu); return; }  /* 0056d791 JE 0x56d7ab */
    c->eip = 0x56d791u; recomp_jump(c, 0x56d793u); return;
}
__attribute__((noinline)) void fn_0056d793(X86 *RECOMP_CTX c) {
    {   /* 0056d793 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d795 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d797 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d79cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d797u; recomp_jump(c, 0x56d79cu); return;
}
__attribute__((noinline)) void fn_0056d79c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0056d79c MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0056d79f ADD ESP,0x8 */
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
    {   /* 0056d7a2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d7a4u; recomp_jump(c, 0x56d7abu); return; }  /* 0056d7a4 JE 0x56d7ab */
    c->eip = 0x56d7a4u; recomp_jump(c, 0x56d7a6u); return;
}
__attribute__((noinline)) void fn_0056d7a6(X86 *RECOMP_CTX c) {
    c->eip = 0x56d7a6u; recomp_jump(c, 0x59d670u); return;  /* 0056d7a6 JMP 0x59d670 */
}
__attribute__((noinline)) void fn_0056d7ab(X86 *RECOMP_CTX c) {
    {   /* 0056d7ab XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d7ad RET */
}
__attribute__((noinline)) void fn_0056d7b0(X86 *RECOMP_CTX c) {
    {   /* 0056d7b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d7b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d7b4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d7b9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d7b4u; recomp_jump(c, 0x56d7b9u); return;
}
__attribute__((noinline)) void fn_0056d7b9(X86 *RECOMP_CTX c) {
    {   /* 0056d7b9 ADD ESP,0x8 */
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
    {   /* 0056d7bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d7beu; recomp_jump(c, 0x56d849u); return; }  /* 0056d7be JE 0x56d849 */
    c->eip = 0x56d7beu; recomp_jump(c, 0x56d7c4u); return;
}
__attribute__((noinline)) void fn_0056d7c4(X86 *RECOMP_CTX c) {
    {   /* 0056d7c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d7c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d7c8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d7cdu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d7c8u; recomp_jump(c, 0x56d7cdu); return;
}
__attribute__((noinline)) void fn_0056d7cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d7cd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d7d0 ADD ESP,0x8 */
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
    {   /* 0056d7d3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d7d5u; recomp_jump(c, 0x56d849u); return; }  /* 0056d7d5 JE 0x56d849 */
    c->eip = 0x56d7d5u; recomp_jump(c, 0x56d7d7u); return;
}
__attribute__((noinline)) void fn_0056d7d7(X86 *RECOMP_CTX c) {
    {   /* 0056d7d7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d7d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d7db CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d7e0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d7dbu; recomp_jump(c, 0x56d7e0u); return;
}
__attribute__((noinline)) void fn_0056d7e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d7e0 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d7e3 ADD ESP,0x8 */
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
    {   /* 0056d7e6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d7e8u; recomp_jump(c, 0x56d849u); return; }  /* 0056d7e8 JE 0x56d849 */
    c->eip = 0x56d7e8u; recomp_jump(c, 0x56d7eau); return;
}
__attribute__((noinline)) void fn_0056d7ea(X86 *RECOMP_CTX c) {
    {   /* 0056d7ea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d7ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d7ee CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d7f3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d7eeu; recomp_jump(c, 0x56d7f3u); return;
}
__attribute__((noinline)) void fn_0056d7f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d7f3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d7f6 ADD ESP,0x8 */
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
    {   /* 0056d7f9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d7fe MOV ECX,EAX */
    {   /* 0056d800 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d805u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d800u; recomp_jump(c, 0x56d805u); return;
}
__attribute__((noinline)) void fn_0056d805(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d805 FLD float ptr [0x9f5b50] */
    {   /* 0056d80b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d80d FNSTSW AX */
    {   /* 0056d80f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d812u; recomp_jump(c, 0x56d849u); return; }  /* 0056d812 JP 0x56d849 */
    c->eip = 0x56d812u; recomp_jump(c, 0x56d814u); return;
}
__attribute__((noinline)) void fn_0056d814(X86 *RECOMP_CTX c) {
    {   /* 0056d814 PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d819 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d81eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d819u; recomp_jump(c, 0x56d81eu); return;
}
__attribute__((noinline)) void fn_0056d81e(X86 *RECOMP_CTX c) {
    {   /* 0056d81e ADD ESP,0x4 */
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
    {   /* 0056d821 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d823u; recomp_jump(c, 0x56d846u); return; }  /* 0056d823 JE 0x56d846 */
    c->eip = 0x56d823u; recomp_jump(c, 0x56d825u); return;
}
__attribute__((noinline)) void fn_0056d825(X86 *RECOMP_CTX c) {
    {   /* 0056d825 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d82a MOV ECX,EAX */
    {   /* 0056d82c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d831u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d82cu; recomp_jump(c, 0x56d831u); return;
}
__attribute__((noinline)) void fn_0056d831(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0056d831 FLD float ptr [0x9eb4e0] */
    {   /* 0056d837 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d839 FNSTSW AX */
    {   /* 0056d83b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x56d83eu; recomp_jump(c, 0x56d846u); return; }  /* 0056d83e JNP 0x56d846 */
    c->eip = 0x56d83eu; recomp_jump(c, 0x56d840u); return;
}
__attribute__((noinline)) void fn_0056d840(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056d840 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d845 RET */
}
__attribute__((noinline)) void fn_0056d846(X86 *RECOMP_CTX c) {
    {   /* 0056d846 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d848 RET */
}
__attribute__((noinline)) void fn_0056d849(X86 *RECOMP_CTX c) {
    {   /* 0056d849 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d84b RET */
}
__attribute__((noinline)) void fn_0056d850(X86 *RECOMP_CTX c) {
    {   /* 0056d850 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d852 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d854 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d859u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d854u; recomp_jump(c, 0x56d859u); return;
}
__attribute__((noinline)) void fn_0056d859(X86 *RECOMP_CTX c) {
    {   /* 0056d859 ADD ESP,0x8 */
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
    {   /* 0056d85c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d85eu; recomp_jump(c, 0x56d8d9u); return; }  /* 0056d85e JE 0x56d8d9 */
    c->eip = 0x56d85eu; recomp_jump(c, 0x56d860u); return;
}
__attribute__((noinline)) void fn_0056d860(X86 *RECOMP_CTX c) {
    {   /* 0056d860 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d862 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d864 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d869u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d864u; recomp_jump(c, 0x56d869u); return;
}
__attribute__((noinline)) void fn_0056d869(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d869 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d86c ADD ESP,0x8 */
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
    {   /* 0056d86f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d871u; recomp_jump(c, 0x56d8d9u); return; }  /* 0056d871 JE 0x56d8d9 */
    c->eip = 0x56d871u; recomp_jump(c, 0x56d873u); return;
}
__attribute__((noinline)) void fn_0056d873(X86 *RECOMP_CTX c) {
    {   /* 0056d873 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d875 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d877 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d87cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d877u; recomp_jump(c, 0x56d87cu); return;
}
__attribute__((noinline)) void fn_0056d87c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d87c MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d87f ADD ESP,0x8 */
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
    {   /* 0056d882 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d884u; recomp_jump(c, 0x56d8d9u); return; }  /* 0056d884 JE 0x56d8d9 */
    c->eip = 0x56d884u; recomp_jump(c, 0x56d886u); return;
}
__attribute__((noinline)) void fn_0056d886(X86 *RECOMP_CTX c) {
    {   /* 0056d886 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d888 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d88a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d88fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d88au; recomp_jump(c, 0x56d88fu); return;
}
__attribute__((noinline)) void fn_0056d88f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d88f MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d892 ADD ESP,0x8 */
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
    {   /* 0056d895 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d89a MOV ECX,EAX */
    {   /* 0056d89c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d8a1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d89cu; recomp_jump(c, 0x56d8a1u); return;
}
__attribute__((noinline)) void fn_0056d8a1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d8a1 FLD float ptr [0x9f5b50] */
    {   /* 0056d8a7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d8a9 FNSTSW AX */
    {   /* 0056d8ab TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d8aeu; recomp_jump(c, 0x56d8d9u); return; }  /* 0056d8ae JP 0x56d8d9 */
    c->eip = 0x56d8aeu; recomp_jump(c, 0x56d8b0u); return;
}
__attribute__((noinline)) void fn_0056d8b0(X86 *RECOMP_CTX c) {
    {   /* 0056d8b0 PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d8b5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d8bau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d8b5u; recomp_jump(c, 0x56d8bau); return;
}
__attribute__((noinline)) void fn_0056d8ba(X86 *RECOMP_CTX c) {
    {   /* 0056d8ba ADD ESP,0x4 */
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
    {   /* 0056d8bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d8bfu; recomp_jump(c, 0x56d8d9u); return; }  /* 0056d8bf JE 0x56d8d9 */
    c->eip = 0x56d8bfu; recomp_jump(c, 0x56d8c1u); return;
}
__attribute__((noinline)) void fn_0056d8c1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0056d8c1 MOV CL,byte ptr [ESP + 0x4] */
    {   /* 0056d8c5 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56d8c7u; recomp_jump(c, 0x56d8d4u); return; }  /* 0056d8c7 JNE 0x56d8d4 */
    c->eip = 0x56d8c7u; recomp_jump(c, 0x56d8c9u); return;
}
__attribute__((noinline)) void fn_0056d8c9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056d8c9 MOV ECX,EAX */
    {   /* 0056d8cb CALL 0x57c1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d8d0u);
        recomp_call(c, 0x57c1b0u);
    }
    c->eip = 0x56d8cbu; recomp_jump(c, 0x56d8d0u); return;
}
__attribute__((noinline)) void fn_0056d8d0(X86 *RECOMP_CTX c) {
    {   /* 0056d8d0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d8d2u; recomp_jump(c, 0x56d8d9u); return; }  /* 0056d8d2 JE 0x56d8d9 */
    c->eip = 0x56d8d2u; recomp_jump(c, 0x56d8d4u); return;
}
__attribute__((noinline)) void fn_0056d8d4(X86 *RECOMP_CTX c) {
    c->eip = 0x56d8d4u; recomp_jump(c, 0x59ceb0u); return;  /* 0056d8d4 JMP 0x59ceb0 */
}
__attribute__((noinline)) void fn_0056d8d9(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d8d9 RET */
}
__attribute__((noinline)) void fn_0056d8e0(X86 *RECOMP_CTX c) {
    {   /* 0056d8e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d8e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d8e4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d8e9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d8e4u; recomp_jump(c, 0x56d8e9u); return;
}
__attribute__((noinline)) void fn_0056d8e9(X86 *RECOMP_CTX c) {
    {   /* 0056d8e9 ADD ESP,0x8 */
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
    {   /* 0056d8ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d8eeu; recomp_jump(c, 0x56d91bu); return; }  /* 0056d8ee JE 0x56d91b */
    c->eip = 0x56d8eeu; recomp_jump(c, 0x56d8f0u); return;
}
__attribute__((noinline)) void fn_0056d8f0(X86 *RECOMP_CTX c) {
    {   /* 0056d8f0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d8f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d8f4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d8f9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d8f4u; recomp_jump(c, 0x56d8f9u); return;
}
__attribute__((noinline)) void fn_0056d8f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d8f9 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d8fc ADD ESP,0x8 */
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
    {   /* 0056d8ff TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d901u; recomp_jump(c, 0x56d91bu); return; }  /* 0056d901 JE 0x56d91b */
    c->eip = 0x56d901u; recomp_jump(c, 0x56d903u); return;
}
__attribute__((noinline)) void fn_0056d903(X86 *RECOMP_CTX c) {
    {   /* 0056d903 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d905 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d907 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d90cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d907u; recomp_jump(c, 0x56d90cu); return;
}
__attribute__((noinline)) void fn_0056d90c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0056d90c MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0056d90f ADD ESP,0x8 */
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
    {   /* 0056d912 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d914u; recomp_jump(c, 0x56d91bu); return; }  /* 0056d914 JE 0x56d91b */
    c->eip = 0x56d914u; recomp_jump(c, 0x56d916u); return;
}
__attribute__((noinline)) void fn_0056d916(X86 *RECOMP_CTX c) {
    c->eip = 0x56d916u; recomp_jump(c, 0x5cd1f0u); return;  /* 0056d916 JMP 0x5cd1f0 */
}
__attribute__((noinline)) void fn_0056d91b(X86 *RECOMP_CTX c) {
    {   /* 0056d91b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056d91d RET */
}
__attribute__((noinline)) void fn_0056d920(X86 *RECOMP_CTX c) {
    {   /* 0056d920 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d922 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d924 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d929u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d924u; recomp_jump(c, 0x56d929u); return;
}
__attribute__((noinline)) void fn_0056d929(X86 *RECOMP_CTX c) {
    {   /* 0056d929 ADD ESP,0x8 */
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
    {   /* 0056d92c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d92eu; recomp_jump(c, 0x56dae7u); return; }  /* 0056d92e JE 0x56dae7 */
    c->eip = 0x56d92eu; recomp_jump(c, 0x56d934u); return;
}
__attribute__((noinline)) void fn_0056d934(X86 *RECOMP_CTX c) {
    {   /* 0056d934 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d936 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d938 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d93du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d938u; recomp_jump(c, 0x56d93du); return;
}
__attribute__((noinline)) void fn_0056d93d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056d93d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056d940 ADD ESP,0x8 */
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
    {   /* 0056d943 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d945u; recomp_jump(c, 0x56dae7u); return; }  /* 0056d945 JE 0x56dae7 */
    c->eip = 0x56d945u; recomp_jump(c, 0x56d94bu); return;
}
__attribute__((noinline)) void fn_0056d94b(X86 *RECOMP_CTX c) {
    {   /* 0056d94b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d94d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d94f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d954u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d94fu; recomp_jump(c, 0x56d954u); return;
}
__attribute__((noinline)) void fn_0056d954(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056d954 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056d957 ADD ESP,0x8 */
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
    {   /* 0056d95a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d95cu; recomp_jump(c, 0x56dae7u); return; }  /* 0056d95c JE 0x56dae7 */
    c->eip = 0x56d95cu; recomp_jump(c, 0x56d962u); return;
}
__attribute__((noinline)) void fn_0056d962(X86 *RECOMP_CTX c) {
    {   /* 0056d962 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d964 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d966 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d96bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56d966u; recomp_jump(c, 0x56d96bu); return;
}
__attribute__((noinline)) void fn_0056d96b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056d96b MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056d96e ADD ESP,0x8 */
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
    {   /* 0056d971 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056d976 MOV ECX,EAX */
    {   /* 0056d978 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d97du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56d978u; recomp_jump(c, 0x56d97du); return;
}
__attribute__((noinline)) void fn_0056d97d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056d97d FLD float ptr [0x9f5b50] */
    {   /* 0056d983 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056d985 FNSTSW AX */
    {   /* 0056d987 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56d98au; recomp_jump(c, 0x56dae7u); return; }  /* 0056d98a JP 0x56dae7 */
    c->eip = 0x56d98au; recomp_jump(c, 0x56d990u); return;
}
__attribute__((noinline)) void fn_0056d990(X86 *RECOMP_CTX c) {
    {   /* 0056d990 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d991 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d992 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d993 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d994 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d999 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d99eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d999u; recomp_jump(c, 0x56d99eu); return;
}
__attribute__((noinline)) void fn_0056d99e(X86 *RECOMP_CTX c) {
    {   /* 0056d99e PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0056d9a3 MOV ESI,EAX */
    {   /* 0056d9a5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d9aau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d9a5u; recomp_jump(c, 0x56d9aau); return;
}
__attribute__((noinline)) void fn_0056d9aa(X86 *RECOMP_CTX c) {
    {   /* 0056d9aa PUSH 0x3fe */
        uint32_t v_ = 0x3feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0056d9af MOV EDI,EAX */
    {   /* 0056d9b1 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d9b6u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d9b1u; recomp_jump(c, 0x56d9b6u); return;
}
__attribute__((noinline)) void fn_0056d9b6(X86 *RECOMP_CTX c) {
    {   /* 0056d9b6 PUSH 0x3ff */
        uint32_t v_ = 0x3ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0056d9bb MOV EBX,EAX */
    {   /* 0056d9bd CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d9c2u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56d9bdu; recomp_jump(c, 0x56d9c2u); return;
}
__attribute__((noinline)) void fn_0056d9c2(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0056d9c2 MOV EBP,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 0056d9c4 MOV AL,byte ptr [ESP + 0x28] */
    {   /* 0056d9c8 NEG AL */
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
    {   /* 0056d9ca SBB EAX,EAX */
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
    {   /* 0056d9cc AND EAX,0xb */
        uint32_t r_ = (c->r[0] & 0xbu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056d9cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d9d0 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056d9d5 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d9dau);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x56d9d5u; recomp_jump(c, 0x56d9dau); return;
}
__attribute__((noinline)) void fn_0056d9da(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0056d9da MOV CL,byte ptr [ESP + 0x2c] */
    {   /* 0056d9de ADD ESP,0x18 */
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
    {   /* 0056d9e1 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d9e3u; recomp_jump(c, 0x56da9au); return; }  /* 0056d9e3 JE 0x56da9a */
    c->eip = 0x56d9e3u; recomp_jump(c, 0x56d9e9u); return;
}
__attribute__((noinline)) void fn_0056d9e9(X86 *RECOMP_CTX c) {
    {   /* 0056d9e9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56d9ebu; recomp_jump(c, 0x56dacbu); return; }  /* 0056d9eb JNE 0x56dacb */
    c->eip = 0x56d9ebu; recomp_jump(c, 0x56d9f1u); return;
}
__attribute__((noinline)) void fn_0056d9f1(X86 *RECOMP_CTX c) {
    {   /* 0056d9f1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56d9f3u; recomp_jump(c, 0x56da03u); return; }  /* 0056d9f3 JE 0x56da03 */
    c->eip = 0x56d9f3u; recomp_jump(c, 0x56d9f5u); return;
}
__attribute__((noinline)) void fn_0056d9f5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0056d9f5 MOV ECX,EDI */
    {   /* 0056d9f7 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56d9fcu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56d9f7u; recomp_jump(c, 0x56d9fcu); return;
}
__attribute__((noinline)) void fn_0056d9fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056d9fc MOV ECX,EAX */
    {   /* 0056d9fe CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da03u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56d9feu; recomp_jump(c, 0x56da03u); return;
}
__attribute__((noinline)) void fn_0056da03(X86 *RECOMP_CTX c) {
    {   /* 0056da03 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56da05u; recomp_jump(c, 0x56da15u); return; }  /* 0056da05 JE 0x56da15 */
    c->eip = 0x56da05u; recomp_jump(c, 0x56da07u); return;
}
__attribute__((noinline)) void fn_0056da07(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0056da07 MOV ECX,EBX */
    {   /* 0056da09 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da0eu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56da09u; recomp_jump(c, 0x56da0eu); return;
}
__attribute__((noinline)) void fn_0056da0e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056da0e MOV ECX,EAX */
    {   /* 0056da10 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da15u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56da10u; recomp_jump(c, 0x56da15u); return;
}
__attribute__((noinline)) void fn_0056da15(X86 *RECOMP_CTX c) {
    {   /* 0056da15 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56da17u; recomp_jump(c, 0x56da27u); return; }  /* 0056da17 JE 0x56da27 */
    c->eip = 0x56da17u; recomp_jump(c, 0x56da19u); return;
}
__attribute__((noinline)) void fn_0056da19(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0056da19 MOV ECX,EBP */
    {   /* 0056da1b CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da20u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56da1bu; recomp_jump(c, 0x56da20u); return;
}
__attribute__((noinline)) void fn_0056da20(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056da20 MOV ECX,EAX */
    {   /* 0056da22 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da27u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56da22u; recomp_jump(c, 0x56da27u); return;
}
__attribute__((noinline)) void fn_0056da27(X86 *RECOMP_CTX c) {
    {   /* 0056da27 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56da29u; recomp_jump(c, 0x56da36u); return; }  /* 0056da29 JNE 0x56da36 */
    c->eip = 0x56da29u; recomp_jump(c, 0x56da2bu); return;
}
__attribute__((noinline)) void fn_0056da2b(X86 *RECOMP_CTX c) {
    {   /* 0056da2b CALL 0x56d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da30u);
        recomp_call(c, 0x56d8e0u);
    }
    c->eip = 0x56da2bu; recomp_jump(c, 0x56da30u); return;
}
__attribute__((noinline)) void fn_0056da30(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056da30 MOV ESI,EAX */
    {   /* 0056da32 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56da34u; recomp_jump(c, 0x56da54u); return; }  /* 0056da34 JE 0x56da54 */
    c->eip = 0x56da34u; recomp_jump(c, 0x56da36u); return;
}
__attribute__((noinline)) void fn_0056da36(X86 *RECOMP_CTX c) {
    {   /* 0056da36 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056da38 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056da3a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da3fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56da3au; recomp_jump(c, 0x56da3fu); return;
}
__attribute__((noinline)) void fn_0056da3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056da3f MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056da42 ADD ESP,0x8 */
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
    {   /* 0056da45 PUSH 0x447ac000 */
        uint32_t v_ = 0x447ac000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056da4a PUSH 0x1771 */
        uint32_t v_ = 0x1771u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056da4f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da54u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x56da4fu; recomp_jump(c, 0x56da54u); return;
}
__attribute__((noinline)) void fn_0056da54(X86 *RECOMP_CTX c) {
    {   /* 0056da54 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056da56 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056da58 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da5du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56da58u; recomp_jump(c, 0x56da5du); return;
}
__attribute__((noinline)) void fn_0056da5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056da5d MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0056da60 AND byte ptr [EAX + 0x100],0xfe */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056da67 ADD ESP,0x8 */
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
    {   /* 0056da6a CALL 0x5a5d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da6fu);
        recomp_call(c, 0x5a5d90u);
    }
    c->eip = 0x56da6au; recomp_jump(c, 0x56da6fu); return;
}
__attribute__((noinline)) void fn_0056da6f(X86 *RECOMP_CTX c) {
    {   /* 0056da6f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56da71u; recomp_jump(c, 0x56dacbu); return; }  /* 0056da71 JE 0x56dacb */
    c->eip = 0x56da71u; recomp_jump(c, 0x56da73u); return;
}
__attribute__((noinline)) void fn_0056da73(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056da73 MOV ECX,ESI */
    {   /* 0056da75 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da7au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56da75u; recomp_jump(c, 0x56da7au); return;
}
__attribute__((noinline)) void fn_0056da7a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056da7a MOV ECX,EAX */
    {   /* 0056da7c CALL 0x5ce640 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da81u);
        recomp_call(c, 0x5ce640u);
    }
    c->eip = 0x56da7cu; recomp_jump(c, 0x56da81u); return;
}
__attribute__((noinline)) void fn_0056da81(X86 *RECOMP_CTX c) {
    {   /* 0056da81 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0056da83 MOV ECX,ESI */
    {   /* 0056da85 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da8au);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x56da85u; recomp_jump(c, 0x56da8au); return;
}
__attribute__((noinline)) void fn_0056da8a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056da8a MOV ECX,ESI */
    {   /* 0056da8c CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da91u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56da8cu; recomp_jump(c, 0x56da91u); return;
}
__attribute__((noinline)) void fn_0056da91(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056da91 MOV ECX,EAX */
    {   /* 0056da93 CALL 0x577af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56da98u);
        recomp_call(c, 0x577af0u);
    }
    c->eip = 0x56da93u; recomp_jump(c, 0x56da98u); return;
}
__attribute__((noinline)) void fn_0056da98(X86 *RECOMP_CTX c) {
    c->eip = 0x56da98u; recomp_jump(c, 0x56dacbu); return;  /* 0056da98 JMP 0x56dacb */
}
__attribute__((noinline)) void fn_0056da9a(X86 *RECOMP_CTX c) {
    {   /* 0056da9a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56da9cu; recomp_jump(c, 0x56dacbu); return; }  /* 0056da9c JE 0x56dacb */
    c->eip = 0x56da9cu; recomp_jump(c, 0x56da9eu); return;
}
__attribute__((noinline)) void fn_0056da9e(X86 *RECOMP_CTX c) {
    {   /* 0056da9e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56daa0u; recomp_jump(c, 0x56dacbu); return; }  /* 0056daa0 JE 0x56dacb */
    c->eip = 0x56daa0u; recomp_jump(c, 0x56daa2u); return;
}
__attribute__((noinline)) void fn_0056daa2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056daa2 MOV ECX,ESI */
    {   /* 0056daa4 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56daa9u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56daa4u; recomp_jump(c, 0x56daa9u); return;
}
__attribute__((noinline)) void fn_0056daa9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056daa9 MOV ECX,EAX */
    {   /* 0056daab CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dab0u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56daabu; recomp_jump(c, 0x56dab0u); return;
}
__attribute__((noinline)) void fn_0056dab0(X86 *RECOMP_CTX c) {
    {   /* 0056dab0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dab2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dab4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dab9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dab4u; recomp_jump(c, 0x56dab9u); return;
}
__attribute__((noinline)) void fn_0056dab9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056dab9 MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0056dabc OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056dac3 ADD ESP,0x8 */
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
    {   /* 0056dac6 CALL 0x5a5d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dacbu);
        recomp_call(c, 0x5a5d90u);
    }
    c->eip = 0x56dac6u; recomp_jump(c, 0x56dacbu); return;
}
__attribute__((noinline)) void fn_0056dacb(X86 *RECOMP_CTX c) {
    {   /* 0056dacb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dacd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dacf CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dad4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dacfu; recomp_jump(c, 0x56dad4u); return;
}
__attribute__((noinline)) void fn_0056dad4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0056dad4 MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0056dad7 ADD ESP,0x8 */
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
    {   /* 0056dada PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dadc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dade CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dae3u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x56dadeu; recomp_jump(c, 0x56dae3u); return;
}
__attribute__((noinline)) void fn_0056dae3(X86 *RECOMP_CTX c) {
    {   /* 0056dae3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0056dae4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0056dae5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0056dae6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x56dae6u; recomp_jump(c, 0x56dae7u); return;
}
__attribute__((noinline)) void fn_0056dae7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056dae7 RET */
}
__attribute__((noinline)) void fn_0056daf0(X86 *RECOMP_CTX c) {
    {   /* 0056daf0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056daf2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056daf4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56daf9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56daf4u; recomp_jump(c, 0x56daf9u); return;
}
__attribute__((noinline)) void fn_0056daf9(X86 *RECOMP_CTX c) {
    {   /* 0056daf9 ADD ESP,0x8 */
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
    {   /* 0056dafc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dafeu; recomp_jump(c, 0x56db89u); return; }  /* 0056dafe JE 0x56db89 */
    c->eip = 0x56dafeu; recomp_jump(c, 0x56db04u); return;
}
__attribute__((noinline)) void fn_0056db04(X86 *RECOMP_CTX c) {
    {   /* 0056db04 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db06 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db08 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56db0du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56db08u; recomp_jump(c, 0x56db0du); return;
}
__attribute__((noinline)) void fn_0056db0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056db0d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056db10 ADD ESP,0x8 */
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
    {   /* 0056db13 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56db15u; recomp_jump(c, 0x56db89u); return; }  /* 0056db15 JE 0x56db89 */
    c->eip = 0x56db15u; recomp_jump(c, 0x56db17u); return;
}
__attribute__((noinline)) void fn_0056db17(X86 *RECOMP_CTX c) {
    {   /* 0056db17 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db1b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56db20u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56db1bu; recomp_jump(c, 0x56db20u); return;
}
__attribute__((noinline)) void fn_0056db20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056db20 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056db23 ADD ESP,0x8 */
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
    {   /* 0056db26 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56db28u; recomp_jump(c, 0x56db89u); return; }  /* 0056db28 JE 0x56db89 */
    c->eip = 0x56db28u; recomp_jump(c, 0x56db2au); return;
}
__attribute__((noinline)) void fn_0056db2a(X86 *RECOMP_CTX c) {
    {   /* 0056db2a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db2c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db2e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56db33u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56db2eu; recomp_jump(c, 0x56db33u); return;
}
__attribute__((noinline)) void fn_0056db33(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056db33 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056db36 ADD ESP,0x8 */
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
    {   /* 0056db39 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056db3e MOV ECX,EAX */
    {   /* 0056db40 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56db45u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56db40u; recomp_jump(c, 0x56db45u); return;
}
__attribute__((noinline)) void fn_0056db45(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056db45 FLD float ptr [0x9f5b50] */
    {   /* 0056db4b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056db4d FNSTSW AX */
    {   /* 0056db4f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56db52u; recomp_jump(c, 0x56db89u); return; }  /* 0056db52 JP 0x56db89 */
    c->eip = 0x56db52u; recomp_jump(c, 0x56db54u); return;
}
__attribute__((noinline)) void fn_0056db54(X86 *RECOMP_CTX c) {
    {   /* 0056db54 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db59 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56db5eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56db59u; recomp_jump(c, 0x56db5eu); return;
}
__attribute__((noinline)) void fn_0056db5e(X86 *RECOMP_CTX c) {
    {   /* 0056db5e ADD ESP,0x4 */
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
    {   /* 0056db61 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56db63u; recomp_jump(c, 0x56db86u); return; }  /* 0056db63 JE 0x56db86 */
    c->eip = 0x56db63u; recomp_jump(c, 0x56db65u); return;
}
__attribute__((noinline)) void fn_0056db65(X86 *RECOMP_CTX c) {
    {   /* 0056db65 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056db6a MOV ECX,EAX */
    {   /* 0056db6c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56db71u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56db6cu; recomp_jump(c, 0x56db71u); return;
}
__attribute__((noinline)) void fn_0056db71(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0056db71 FLD float ptr [0x9eb4e0] */
    {   /* 0056db77 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056db79 FNSTSW AX */
    {   /* 0056db7b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x56db7eu; recomp_jump(c, 0x56db86u); return; }  /* 0056db7e JNP 0x56db86 */
    c->eip = 0x56db7eu; recomp_jump(c, 0x56db80u); return;
}
__attribute__((noinline)) void fn_0056db80(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056db80 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056db85 RET */
}
__attribute__((noinline)) void fn_0056db86(X86 *RECOMP_CTX c) {
    {   /* 0056db86 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056db88 RET */
}
__attribute__((noinline)) void fn_0056db89(X86 *RECOMP_CTX c) {
    {   /* 0056db89 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056db8b RET */
}
__attribute__((noinline)) void fn_0056db90(X86 *RECOMP_CTX c) {
    {   /* 0056db90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056db94 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56db99u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56db94u; recomp_jump(c, 0x56db99u); return;
}
__attribute__((noinline)) void fn_0056db99(X86 *RECOMP_CTX c) {
    {   /* 0056db99 ADD ESP,0x8 */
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
    {   /* 0056db9c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56db9eu; recomp_jump(c, 0x56dc70u); return; }  /* 0056db9e JE 0x56dc70 */
    c->eip = 0x56db9eu; recomp_jump(c, 0x56dba4u); return;
}
__attribute__((noinline)) void fn_0056dba4(X86 *RECOMP_CTX c) {
    {   /* 0056dba4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dba6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dba8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dbadu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dba8u; recomp_jump(c, 0x56dbadu); return;
}
__attribute__((noinline)) void fn_0056dbad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056dbad MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056dbb0 ADD ESP,0x8 */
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
    {   /* 0056dbb3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dbb5u; recomp_jump(c, 0x56dc70u); return; }  /* 0056dbb5 JE 0x56dc70 */
    c->eip = 0x56dbb5u; recomp_jump(c, 0x56dbbbu); return;
}
__attribute__((noinline)) void fn_0056dbbb(X86 *RECOMP_CTX c) {
    {   /* 0056dbbb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dbbd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dbbf CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dbc4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dbbfu; recomp_jump(c, 0x56dbc4u); return;
}
__attribute__((noinline)) void fn_0056dbc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056dbc4 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056dbc7 ADD ESP,0x8 */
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
    {   /* 0056dbca TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dbccu; recomp_jump(c, 0x56dc70u); return; }  /* 0056dbcc JE 0x56dc70 */
    c->eip = 0x56dbccu; recomp_jump(c, 0x56dbd2u); return;
}
__attribute__((noinline)) void fn_0056dbd2(X86 *RECOMP_CTX c) {
    {   /* 0056dbd2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dbd4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dbd6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dbdbu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dbd6u; recomp_jump(c, 0x56dbdbu); return;
}
__attribute__((noinline)) void fn_0056dbdb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056dbdb MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056dbde ADD ESP,0x8 */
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
    {   /* 0056dbe1 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056dbe6 MOV ECX,EAX */
    {   /* 0056dbe8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dbedu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56dbe8u; recomp_jump(c, 0x56dbedu); return;
}
__attribute__((noinline)) void fn_0056dbed(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056dbed FLD float ptr [0x9f5b50] */
    {   /* 0056dbf3 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056dbf5 FNSTSW AX */
    {   /* 0056dbf7 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56dbfau; recomp_jump(c, 0x56dc70u); return; }  /* 0056dbfa JP 0x56dc70 */
    c->eip = 0x56dbfau; recomp_jump(c, 0x56dbfcu); return;
}
__attribute__((noinline)) void fn_0056dbfc(X86 *RECOMP_CTX c) {
    {   /* 0056dbfc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dbfd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dbff PUSH 0xabe858 */
        uint32_t v_ = 0xabe858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc04 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc09 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc0b PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc10 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc15u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56dc10u; recomp_jump(c, 0x56dc15u); return;
}
__attribute__((noinline)) void fn_0056dc15(X86 *RECOMP_CTX c) {
    {   /* 0056dc15 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056dc18 MOV ECX,EAX */
    {   /* 0056dc1a CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc1fu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56dc1au; recomp_jump(c, 0x56dc1fu); return;
}
__attribute__((noinline)) void fn_0056dc1f(X86 *RECOMP_CTX c) {
    {   /* 0056dc1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc20 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc25u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56dc20u; recomp_jump(c, 0x56dc25u); return;
}
__attribute__((noinline)) void fn_0056dc25(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0056dc25 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0056dc29 ADD ESP,0x14 */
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
    {   /* 0056dc2c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dc2eu; recomp_jump(c, 0x56dc38u); return; }  /* 0056dc2e JE 0x56dc38 */
    c->eip = 0x56dc2eu; recomp_jump(c, 0x56dc30u); return;
}
__attribute__((noinline)) void fn_0056dc30(X86 *RECOMP_CTX c) {
    {   /* 0056dc30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056dc31 MOV ECX,EAX */
    {   /* 0056dc33 CALL 0x5caaf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc38u);
        recomp_call(c, 0x5caaf0u);
    }
    c->eip = 0x56dc33u; recomp_jump(c, 0x56dc38u); return;
}
__attribute__((noinline)) void fn_0056dc38(X86 *RECOMP_CTX c) {
    {   /* 0056dc38 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc3a PUSH 0xab5a78 */
        uint32_t v_ = 0xab5a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc3f PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc44 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc46 PUSH 0x3ec */
        uint32_t v_ = 0x3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc4b CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc50u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56dc4bu; recomp_jump(c, 0x56dc50u); return;
}
__attribute__((noinline)) void fn_0056dc50(X86 *RECOMP_CTX c) {
    {   /* 0056dc50 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056dc53 MOV ECX,EAX */
    {   /* 0056dc55 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc5au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56dc55u; recomp_jump(c, 0x56dc5au); return;
}
__attribute__((noinline)) void fn_0056dc5a(X86 *RECOMP_CTX c) {
    {   /* 0056dc5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc5b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc60u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56dc5bu; recomp_jump(c, 0x56dc60u); return;
}
__attribute__((noinline)) void fn_0056dc60(X86 *RECOMP_CTX c) {
    {   /* 0056dc60 ADD ESP,0x14 */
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
    {   /* 0056dc63 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dc65u; recomp_jump(c, 0x56dc6fu); return; }  /* 0056dc65 JE 0x56dc6f */
    c->eip = 0x56dc65u; recomp_jump(c, 0x56dc67u); return;
}
__attribute__((noinline)) void fn_0056dc67(X86 *RECOMP_CTX c) {
    {   /* 0056dc67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056dc68 MOV ECX,EAX */
    {   /* 0056dc6a CALL 0x598110 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc6fu);
        recomp_call(c, 0x598110u);
    }
    c->eip = 0x56dc6au; recomp_jump(c, 0x56dc6fu); return;
}
__attribute__((noinline)) void fn_0056dc6f(X86 *RECOMP_CTX c) {
    {   /* 0056dc6f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x56dc6fu; recomp_jump(c, 0x56dc70u); return;
}
__attribute__((noinline)) void fn_0056dc70(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056dc70 RET */
}
__attribute__((noinline)) void fn_0056dc80(X86 *RECOMP_CTX c) {
    {   /* 0056dc80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc84 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc89u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dc84u; recomp_jump(c, 0x56dc89u); return;
}
__attribute__((noinline)) void fn_0056dc89(X86 *RECOMP_CTX c) {
    {   /* 0056dc89 ADD ESP,0x8 */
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
    {   /* 0056dc8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dc8eu; recomp_jump(c, 0x56dd03u); return; }  /* 0056dc8e JE 0x56dd03 */
    c->eip = 0x56dc8eu; recomp_jump(c, 0x56dc90u); return;
}
__attribute__((noinline)) void fn_0056dc90(X86 *RECOMP_CTX c) {
    {   /* 0056dc90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dc94 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dc99u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dc94u; recomp_jump(c, 0x56dc99u); return;
}
__attribute__((noinline)) void fn_0056dc99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056dc99 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056dc9c ADD ESP,0x8 */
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
    {   /* 0056dc9f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dca1u; recomp_jump(c, 0x56dd03u); return; }  /* 0056dca1 JE 0x56dd03 */
    c->eip = 0x56dca1u; recomp_jump(c, 0x56dca3u); return;
}
__attribute__((noinline)) void fn_0056dca3(X86 *RECOMP_CTX c) {
    {   /* 0056dca3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dca5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dca7 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dcacu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dca7u; recomp_jump(c, 0x56dcacu); return;
}
__attribute__((noinline)) void fn_0056dcac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056dcac MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056dcaf ADD ESP,0x8 */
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
    {   /* 0056dcb2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dcb4u; recomp_jump(c, 0x56dd03u); return; }  /* 0056dcb4 JE 0x56dd03 */
    c->eip = 0x56dcb4u; recomp_jump(c, 0x56dcb6u); return;
}
__attribute__((noinline)) void fn_0056dcb6(X86 *RECOMP_CTX c) {
    {   /* 0056dcb6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dcb8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dcba CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dcbfu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dcbau; recomp_jump(c, 0x56dcbfu); return;
}
__attribute__((noinline)) void fn_0056dcbf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056dcbf MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056dcc2 ADD ESP,0x8 */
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
    {   /* 0056dcc5 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056dcca MOV ECX,EAX */
    {   /* 0056dccc CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dcd1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56dcccu; recomp_jump(c, 0x56dcd1u); return;
}
__attribute__((noinline)) void fn_0056dcd1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056dcd1 FLD float ptr [0x9f5b50] */
    {   /* 0056dcd7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056dcd9 FNSTSW AX */
    {   /* 0056dcdb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56dcdeu; recomp_jump(c, 0x56dd03u); return; }  /* 0056dcde JP 0x56dd03 */
    c->eip = 0x56dcdeu; recomp_jump(c, 0x56dce0u); return;
}
__attribute__((noinline)) void fn_0056dce0(X86 *RECOMP_CTX c) {
    {   /* 0056dce0 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dce5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dceau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56dce5u; recomp_jump(c, 0x56dceau); return;
}
__attribute__((noinline)) void fn_0056dcea(X86 *RECOMP_CTX c) {
    {   /* 0056dcea ADD ESP,0x4 */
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
    {   /* 0056dced TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dcefu; recomp_jump(c, 0x56dd03u); return; }  /* 0056dcef JE 0x56dd03 */
    c->eip = 0x56dcefu; recomp_jump(c, 0x56dcf1u); return;
}
__attribute__((noinline)) void fn_0056dcf1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056dcf1 MOV ECX,EAX */
    {   /* 0056dcf3 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dcf8u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56dcf3u; recomp_jump(c, 0x56dcf8u); return;
}
__attribute__((noinline)) void fn_0056dcf8(X86 *RECOMP_CTX c) {
    {   /* 0056dcf8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dcfau; recomp_jump(c, 0x56dd03u); return; }  /* 0056dcfa JE 0x56dd03 */
    c->eip = 0x56dcfau; recomp_jump(c, 0x56dcfcu); return;
}
__attribute__((noinline)) void fn_0056dcfc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056dcfc MOV ECX,EAX */
    c->eip = 0x56dcfeu; recomp_jump(c, 0x5caa50u); return;  /* 0056dcfe JMP 0x5caa50 */
}
__attribute__((noinline)) void fn_0056dd03(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056dd03 RET */
}
__attribute__((noinline)) void fn_0056dd10(X86 *RECOMP_CTX c) {
    {   /* 0056dd10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd14 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dd19u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dd14u; recomp_jump(c, 0x56dd19u); return;
}
__attribute__((noinline)) void fn_0056dd19(X86 *RECOMP_CTX c) {
    {   /* 0056dd19 ADD ESP,0x8 */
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
    {   /* 0056dd1c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dd1eu; recomp_jump(c, 0x56dd93u); return; }  /* 0056dd1e JE 0x56dd93 */
    c->eip = 0x56dd1eu; recomp_jump(c, 0x56dd20u); return;
}
__attribute__((noinline)) void fn_0056dd20(X86 *RECOMP_CTX c) {
    {   /* 0056dd20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd24 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dd29u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dd24u; recomp_jump(c, 0x56dd29u); return;
}
__attribute__((noinline)) void fn_0056dd29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056dd29 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056dd2c ADD ESP,0x8 */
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
    {   /* 0056dd2f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dd31u; recomp_jump(c, 0x56dd93u); return; }  /* 0056dd31 JE 0x56dd93 */
    c->eip = 0x56dd31u; recomp_jump(c, 0x56dd33u); return;
}
__attribute__((noinline)) void fn_0056dd33(X86 *RECOMP_CTX c) {
    {   /* 0056dd33 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd35 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd37 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dd3cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dd37u; recomp_jump(c, 0x56dd3cu); return;
}
__attribute__((noinline)) void fn_0056dd3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056dd3c MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056dd3f ADD ESP,0x8 */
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
    {   /* 0056dd42 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dd44u; recomp_jump(c, 0x56dd93u); return; }  /* 0056dd44 JE 0x56dd93 */
    c->eip = 0x56dd44u; recomp_jump(c, 0x56dd46u); return;
}
__attribute__((noinline)) void fn_0056dd46(X86 *RECOMP_CTX c) {
    {   /* 0056dd46 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd48 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd4a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dd4fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dd4au; recomp_jump(c, 0x56dd4fu); return;
}
__attribute__((noinline)) void fn_0056dd4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056dd4f MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056dd52 ADD ESP,0x8 */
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
    {   /* 0056dd55 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056dd5a MOV ECX,EAX */
    {   /* 0056dd5c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dd61u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56dd5cu; recomp_jump(c, 0x56dd61u); return;
}
__attribute__((noinline)) void fn_0056dd61(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056dd61 FLD float ptr [0x9f5b50] */
    {   /* 0056dd67 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056dd69 FNSTSW AX */
    {   /* 0056dd6b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56dd6eu; recomp_jump(c, 0x56dd93u); return; }  /* 0056dd6e JP 0x56dd93 */
    c->eip = 0x56dd6eu; recomp_jump(c, 0x56dd70u); return;
}
__attribute__((noinline)) void fn_0056dd70(X86 *RECOMP_CTX c) {
    {   /* 0056dd70 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dd75 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dd7au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56dd75u; recomp_jump(c, 0x56dd7au); return;
}
__attribute__((noinline)) void fn_0056dd7a(X86 *RECOMP_CTX c) {
    {   /* 0056dd7a ADD ESP,0x4 */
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
    {   /* 0056dd7d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dd7fu; recomp_jump(c, 0x56dd93u); return; }  /* 0056dd7f JE 0x56dd93 */
    c->eip = 0x56dd7fu; recomp_jump(c, 0x56dd81u); return;
}
__attribute__((noinline)) void fn_0056dd81(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056dd81 MOV ECX,EAX */
    {   /* 0056dd83 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dd88u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56dd83u; recomp_jump(c, 0x56dd88u); return;
}
__attribute__((noinline)) void fn_0056dd88(X86 *RECOMP_CTX c) {
    {   /* 0056dd88 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dd8au; recomp_jump(c, 0x56dd93u); return; }  /* 0056dd8a JE 0x56dd93 */
    c->eip = 0x56dd8au; recomp_jump(c, 0x56dd8cu); return;
}
__attribute__((noinline)) void fn_0056dd8c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056dd8c MOV ECX,EAX */
    c->eip = 0x56dd8eu; recomp_jump(c, 0x5ce640u); return;  /* 0056dd8e JMP 0x5ce640 */
}
__attribute__((noinline)) void fn_0056dd93(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056dd93 RET */
}
__attribute__((noinline)) void fn_0056dda0(X86 *RECOMP_CTX c) {
    {   /* 0056dda0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dda2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dda4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dda9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dda4u; recomp_jump(c, 0x56dda9u); return;
}
__attribute__((noinline)) void fn_0056dda9(X86 *RECOMP_CTX c) {
    {   /* 0056dda9 ADD ESP,0x8 */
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
    {   /* 0056ddac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ddaeu; recomp_jump(c, 0x56de05u); return; }  /* 0056ddae JE 0x56de05 */
    c->eip = 0x56ddaeu; recomp_jump(c, 0x56ddb0u); return;
}
__attribute__((noinline)) void fn_0056ddb0(X86 *RECOMP_CTX c) {
    {   /* 0056ddb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ddb2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ddb4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ddb9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ddb4u; recomp_jump(c, 0x56ddb9u); return;
}
__attribute__((noinline)) void fn_0056ddb9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056ddb9 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056ddbc ADD ESP,0x8 */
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
    {   /* 0056ddbf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ddc1u; recomp_jump(c, 0x56de05u); return; }  /* 0056ddc1 JE 0x56de05 */
    c->eip = 0x56ddc1u; recomp_jump(c, 0x56ddc3u); return;
}
__attribute__((noinline)) void fn_0056ddc3(X86 *RECOMP_CTX c) {
    {   /* 0056ddc3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ddc5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ddc7 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ddccu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ddc7u; recomp_jump(c, 0x56ddccu); return;
}
__attribute__((noinline)) void fn_0056ddcc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056ddcc MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056ddcf ADD ESP,0x8 */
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
    {   /* 0056ddd2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ddd4u; recomp_jump(c, 0x56de05u); return; }  /* 0056ddd4 JE 0x56de05 */
    c->eip = 0x56ddd4u; recomp_jump(c, 0x56ddd6u); return;
}
__attribute__((noinline)) void fn_0056ddd6(X86 *RECOMP_CTX c) {
    {   /* 0056ddd6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ddd8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ddda CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dddfu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dddau; recomp_jump(c, 0x56dddfu); return;
}
__attribute__((noinline)) void fn_0056dddf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056dddf MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056dde2 ADD ESP,0x8 */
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
    {   /* 0056dde5 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ddea MOV ECX,EAX */
    {   /* 0056ddec CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ddf1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56ddecu; recomp_jump(c, 0x56ddf1u); return;
}
__attribute__((noinline)) void fn_0056ddf1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ddf1 FLD float ptr [0x9f5b50] */
    {   /* 0056ddf7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056ddf9 FNSTSW AX */
    {   /* 0056ddfb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56ddfeu; recomp_jump(c, 0x56de05u); return; }  /* 0056ddfe JP 0x56de05 */
    c->eip = 0x56ddfeu; recomp_jump(c, 0x56de00u); return;
}
__attribute__((noinline)) void fn_0056de00(X86 *RECOMP_CTX c) {
    c->eip = 0x56de00u; recomp_jump(c, 0x58cd10u); return;  /* 0056de00 JMP 0x58cd10 */
}
__attribute__((noinline)) void fn_0056de05(X86 *RECOMP_CTX c) {
    {   /* 0056de05 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056de07 RET */
}
__attribute__((noinline)) void fn_0056de10(X86 *RECOMP_CTX c) {
    {   /* 0056de10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de14 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56de19u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56de14u; recomp_jump(c, 0x56de19u); return;
}
__attribute__((noinline)) void fn_0056de19(X86 *RECOMP_CTX c) {
    {   /* 0056de19 ADD ESP,0x8 */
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
    {   /* 0056de1c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56de1eu; recomp_jump(c, 0x56de75u); return; }  /* 0056de1e JE 0x56de75 */
    c->eip = 0x56de1eu; recomp_jump(c, 0x56de20u); return;
}
__attribute__((noinline)) void fn_0056de20(X86 *RECOMP_CTX c) {
    {   /* 0056de20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de24 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56de29u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56de24u; recomp_jump(c, 0x56de29u); return;
}
__attribute__((noinline)) void fn_0056de29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056de29 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056de2c ADD ESP,0x8 */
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
    {   /* 0056de2f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56de31u; recomp_jump(c, 0x56de75u); return; }  /* 0056de31 JE 0x56de75 */
    c->eip = 0x56de31u; recomp_jump(c, 0x56de33u); return;
}
__attribute__((noinline)) void fn_0056de33(X86 *RECOMP_CTX c) {
    {   /* 0056de33 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de35 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de37 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56de3cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56de37u; recomp_jump(c, 0x56de3cu); return;
}
__attribute__((noinline)) void fn_0056de3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056de3c MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056de3f ADD ESP,0x8 */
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
    {   /* 0056de42 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56de44u; recomp_jump(c, 0x56de75u); return; }  /* 0056de44 JE 0x56de75 */
    c->eip = 0x56de44u; recomp_jump(c, 0x56de46u); return;
}
__attribute__((noinline)) void fn_0056de46(X86 *RECOMP_CTX c) {
    {   /* 0056de46 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de48 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de4a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56de4fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56de4au; recomp_jump(c, 0x56de4fu); return;
}
__attribute__((noinline)) void fn_0056de4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056de4f MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056de52 ADD ESP,0x8 */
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
    {   /* 0056de55 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056de5a MOV ECX,EAX */
    {   /* 0056de5c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56de61u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56de5cu; recomp_jump(c, 0x56de61u); return;
}
__attribute__((noinline)) void fn_0056de61(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056de61 FLD float ptr [0x9f5b50] */
    {   /* 0056de67 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056de69 FNSTSW AX */
    {   /* 0056de6b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56de6eu; recomp_jump(c, 0x56de75u); return; }  /* 0056de6e JP 0x56de75 */
    c->eip = 0x56de6eu; recomp_jump(c, 0x56de70u); return;
}
__attribute__((noinline)) void fn_0056de70(X86 *RECOMP_CTX c) {
    c->eip = 0x56de70u; recomp_jump(c, 0x5cf160u); return;  /* 0056de70 JMP 0x5cf160 */
}
__attribute__((noinline)) void fn_0056de75(X86 *RECOMP_CTX c) {
    {   /* 0056de75 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056de77 RET */
}
__attribute__((noinline)) void fn_0056de80(X86 *RECOMP_CTX c) {
    {   /* 0056de80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de84 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56de89u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56de84u; recomp_jump(c, 0x56de89u); return;
}
__attribute__((noinline)) void fn_0056de89(X86 *RECOMP_CTX c) {
    {   /* 0056de89 ADD ESP,0x8 */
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
    {   /* 0056de8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56de8eu; recomp_jump(c, 0x56deedu); return; }  /* 0056de8e JE 0x56deed */
    c->eip = 0x56de8eu; recomp_jump(c, 0x56de90u); return;
}
__attribute__((noinline)) void fn_0056de90(X86 *RECOMP_CTX c) {
    {   /* 0056de90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056de94 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56de99u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56de94u; recomp_jump(c, 0x56de99u); return;
}
__attribute__((noinline)) void fn_0056de99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056de99 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056de9c ADD ESP,0x8 */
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
    {   /* 0056de9f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dea1u; recomp_jump(c, 0x56deedu); return; }  /* 0056dea1 JE 0x56deed */
    c->eip = 0x56dea1u; recomp_jump(c, 0x56dea3u); return;
}
__attribute__((noinline)) void fn_0056dea3(X86 *RECOMP_CTX c) {
    {   /* 0056dea3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dea5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dea7 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56deacu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dea7u; recomp_jump(c, 0x56deacu); return;
}
__attribute__((noinline)) void fn_0056deac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056deac MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056deaf ADD ESP,0x8 */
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
    {   /* 0056deb2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56deb4u; recomp_jump(c, 0x56deedu); return; }  /* 0056deb4 JE 0x56deed */
    c->eip = 0x56deb4u; recomp_jump(c, 0x56deb6u); return;
}
__attribute__((noinline)) void fn_0056deb6(X86 *RECOMP_CTX c) {
    {   /* 0056deb6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056deb8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056deba CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56debfu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56debau; recomp_jump(c, 0x56debfu); return;
}
__attribute__((noinline)) void fn_0056debf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056debf MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056dec2 ADD ESP,0x8 */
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
    {   /* 0056dec5 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056deca MOV ECX,EAX */
    {   /* 0056decc CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ded1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56deccu; recomp_jump(c, 0x56ded1u); return;
}
__attribute__((noinline)) void fn_0056ded1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ded1 FLD float ptr [0x9f5b50] */
    {   /* 0056ded7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056ded9 FNSTSW AX */
    {   /* 0056dedb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56dedeu; recomp_jump(c, 0x56deedu); return; }  /* 0056dede JP 0x56deed */
    c->eip = 0x56dedeu; recomp_jump(c, 0x56dee0u); return;
}
__attribute__((noinline)) void fn_0056dee0(X86 *RECOMP_CTX c) {
    {   /* 0056dee0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dee2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dee4 CALL 0x5c6e50 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dee9u);
        recomp_call(c, 0x5c6e50u);
    }
    c->eip = 0x56dee4u; recomp_jump(c, 0x56dee9u); return;
}
__attribute__((noinline)) void fn_0056dee9(X86 *RECOMP_CTX c) {
    {   /* 0056dee9 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056deec RET */
}
__attribute__((noinline)) void fn_0056deed(X86 *RECOMP_CTX c) {
    {   /* 0056deed XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056deef RET */
}
__attribute__((noinline)) void fn_0056def0(X86 *RECOMP_CTX c) {
    {   /* 0056def0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056def2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056def4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56def9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56def4u; recomp_jump(c, 0x56def9u); return;
}
__attribute__((noinline)) void fn_0056def9(X86 *RECOMP_CTX c) {
    {   /* 0056def9 ADD ESP,0x8 */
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
    {   /* 0056defc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56defeu; recomp_jump(c, 0x56df55u); return; }  /* 0056defe JE 0x56df55 */
    c->eip = 0x56defeu; recomp_jump(c, 0x56df00u); return;
}
__attribute__((noinline)) void fn_0056df00(X86 *RECOMP_CTX c) {
    {   /* 0056df00 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df02 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df04 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56df09u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56df04u; recomp_jump(c, 0x56df09u); return;
}
__attribute__((noinline)) void fn_0056df09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056df09 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056df0c ADD ESP,0x8 */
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
    {   /* 0056df0f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56df11u; recomp_jump(c, 0x56df55u); return; }  /* 0056df11 JE 0x56df55 */
    c->eip = 0x56df11u; recomp_jump(c, 0x56df13u); return;
}
__attribute__((noinline)) void fn_0056df13(X86 *RECOMP_CTX c) {
    {   /* 0056df13 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df15 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df17 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56df1cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56df17u; recomp_jump(c, 0x56df1cu); return;
}
__attribute__((noinline)) void fn_0056df1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056df1c MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056df1f ADD ESP,0x8 */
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
    {   /* 0056df22 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56df24u; recomp_jump(c, 0x56df55u); return; }  /* 0056df24 JE 0x56df55 */
    c->eip = 0x56df24u; recomp_jump(c, 0x56df26u); return;
}
__attribute__((noinline)) void fn_0056df26(X86 *RECOMP_CTX c) {
    {   /* 0056df26 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df28 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df2a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56df2fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56df2au; recomp_jump(c, 0x56df2fu); return;
}
__attribute__((noinline)) void fn_0056df2f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056df2f MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056df32 ADD ESP,0x8 */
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
    {   /* 0056df35 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056df3a MOV ECX,EAX */
    {   /* 0056df3c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56df41u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56df3cu; recomp_jump(c, 0x56df41u); return;
}
__attribute__((noinline)) void fn_0056df41(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056df41 FLD float ptr [0x9f5b50] */
    {   /* 0056df47 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056df49 FNSTSW AX */
    {   /* 0056df4b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56df4eu; recomp_jump(c, 0x56df55u); return; }  /* 0056df4e JP 0x56df55 */
    c->eip = 0x56df4eu; recomp_jump(c, 0x56df50u); return;
}
__attribute__((noinline)) void fn_0056df50(X86 *RECOMP_CTX c) {
    c->eip = 0x56df50u; recomp_jump(c, 0x58a440u); return;  /* 0056df50 JMP 0x58a440 */
}
__attribute__((noinline)) void fn_0056df55(X86 *RECOMP_CTX c) {
    {   /* 0056df55 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056df57 RET */
}
__attribute__((noinline)) void fn_0056df60(X86 *RECOMP_CTX c) {
    {   /* 0056df60 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df62 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df64 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56df69u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56df64u; recomp_jump(c, 0x56df69u); return;
}
__attribute__((noinline)) void fn_0056df69(X86 *RECOMP_CTX c) {
    {   /* 0056df69 ADD ESP,0x8 */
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
    {   /* 0056df6c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56df6eu; recomp_jump(c, 0x56dfc5u); return; }  /* 0056df6e JE 0x56dfc5 */
    c->eip = 0x56df6eu; recomp_jump(c, 0x56df70u); return;
}
__attribute__((noinline)) void fn_0056df70(X86 *RECOMP_CTX c) {
    {   /* 0056df70 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df72 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df74 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56df79u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56df74u; recomp_jump(c, 0x56df79u); return;
}
__attribute__((noinline)) void fn_0056df79(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056df79 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056df7c ADD ESP,0x8 */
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
    {   /* 0056df7f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56df81u; recomp_jump(c, 0x56dfc5u); return; }  /* 0056df81 JE 0x56dfc5 */
    c->eip = 0x56df81u; recomp_jump(c, 0x56df83u); return;
}
__attribute__((noinline)) void fn_0056df83(X86 *RECOMP_CTX c) {
    {   /* 0056df83 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df85 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df87 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56df8cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56df87u; recomp_jump(c, 0x56df8cu); return;
}
__attribute__((noinline)) void fn_0056df8c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056df8c MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056df8f ADD ESP,0x8 */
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
    {   /* 0056df92 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56df94u; recomp_jump(c, 0x56dfc5u); return; }  /* 0056df94 JE 0x56dfc5 */
    c->eip = 0x56df94u; recomp_jump(c, 0x56df96u); return;
}
__attribute__((noinline)) void fn_0056df96(X86 *RECOMP_CTX c) {
    {   /* 0056df96 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df98 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056df9a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56df9fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56df9au; recomp_jump(c, 0x56df9fu); return;
}
__attribute__((noinline)) void fn_0056df9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056df9f MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056dfa2 ADD ESP,0x8 */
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
    {   /* 0056dfa5 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056dfaa MOV ECX,EAX */
    {   /* 0056dfac CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dfb1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56dfacu; recomp_jump(c, 0x56dfb1u); return;
}
__attribute__((noinline)) void fn_0056dfb1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056dfb1 FLD float ptr [0x9f5b50] */
    {   /* 0056dfb7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056dfb9 FNSTSW AX */
    {   /* 0056dfbb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56dfbeu; recomp_jump(c, 0x56dfc5u); return; }  /* 0056dfbe JP 0x56dfc5 */
    c->eip = 0x56dfbeu; recomp_jump(c, 0x56dfc0u); return;
}
__attribute__((noinline)) void fn_0056dfc0(X86 *RECOMP_CTX c) {
    c->eip = 0x56dfc0u; recomp_jump(c, 0x58b0e0u); return;  /* 0056dfc0 JMP 0x58b0e0 */
}
__attribute__((noinline)) void fn_0056dfc5(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056dfc5 RET */
}
__attribute__((noinline)) void fn_0056dfd0(X86 *RECOMP_CTX c) {
    {   /* 0056dfd0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dfd2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dfd4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dfd9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dfd4u; recomp_jump(c, 0x56dfd9u); return;
}
__attribute__((noinline)) void fn_0056dfd9(X86 *RECOMP_CTX c) {
    {   /* 0056dfd9 ADD ESP,0x8 */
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
    {   /* 0056dfdc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dfdeu; recomp_jump(c, 0x56e035u); return; }  /* 0056dfde JE 0x56e035 */
    c->eip = 0x56dfdeu; recomp_jump(c, 0x56dfe0u); return;
}
__attribute__((noinline)) void fn_0056dfe0(X86 *RECOMP_CTX c) {
    {   /* 0056dfe0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dfe2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dfe4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dfe9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dfe4u; recomp_jump(c, 0x56dfe9u); return;
}
__attribute__((noinline)) void fn_0056dfe9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056dfe9 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056dfec ADD ESP,0x8 */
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
    {   /* 0056dfef TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56dff1u; recomp_jump(c, 0x56e035u); return; }  /* 0056dff1 JE 0x56e035 */
    c->eip = 0x56dff1u; recomp_jump(c, 0x56dff3u); return;
}
__attribute__((noinline)) void fn_0056dff3(X86 *RECOMP_CTX c) {
    {   /* 0056dff3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dff5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056dff7 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56dffcu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56dff7u; recomp_jump(c, 0x56dffcu); return;
}
__attribute__((noinline)) void fn_0056dffc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056dffc MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056dfff ADD ESP,0x8 */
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
    {   /* 0056e002 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e004u; recomp_jump(c, 0x56e035u); return; }  /* 0056e004 JE 0x56e035 */
    c->eip = 0x56e004u; recomp_jump(c, 0x56e006u); return;
}
__attribute__((noinline)) void fn_0056e006(X86 *RECOMP_CTX c) {
    {   /* 0056e006 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e008 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e00a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e00fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e00au; recomp_jump(c, 0x56e00fu); return;
}
__attribute__((noinline)) void fn_0056e00f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e00f MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e012 ADD ESP,0x8 */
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
    {   /* 0056e015 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e01a MOV ECX,EAX */
    {   /* 0056e01c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e021u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e01cu; recomp_jump(c, 0x56e021u); return;
}
__attribute__((noinline)) void fn_0056e021(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e021 FLD float ptr [0x9f5b50] */
    {   /* 0056e027 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e029 FNSTSW AX */
    {   /* 0056e02b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e02eu; recomp_jump(c, 0x56e035u); return; }  /* 0056e02e JP 0x56e035 */
    c->eip = 0x56e02eu; recomp_jump(c, 0x56e030u); return;
}
__attribute__((noinline)) void fn_0056e030(X86 *RECOMP_CTX c) {
    c->eip = 0x56e030u; recomp_jump(c, 0x591890u); return;  /* 0056e030 JMP 0x591890 */
}
__attribute__((noinline)) void fn_0056e035(X86 *RECOMP_CTX c) {
    {   /* 0056e035 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e037 RET */
}
__attribute__((noinline)) void fn_0056e040(X86 *RECOMP_CTX c) {
    {   /* 0056e040 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e042 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e044 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e049u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e044u; recomp_jump(c, 0x56e049u); return;
}
__attribute__((noinline)) void fn_0056e049(X86 *RECOMP_CTX c) {
    {   /* 0056e049 ADD ESP,0x8 */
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
    {   /* 0056e04c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e04eu; recomp_jump(c, 0x56e0e3u); return; }  /* 0056e04e JE 0x56e0e3 */
    c->eip = 0x56e04eu; recomp_jump(c, 0x56e054u); return;
}
__attribute__((noinline)) void fn_0056e054(X86 *RECOMP_CTX c) {
    {   /* 0056e054 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e056 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e058 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e05du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e058u; recomp_jump(c, 0x56e05du); return;
}
__attribute__((noinline)) void fn_0056e05d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e05d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e060 ADD ESP,0x8 */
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
    {   /* 0056e063 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e065u; recomp_jump(c, 0x56e0e3u); return; }  /* 0056e065 JE 0x56e0e3 */
    c->eip = 0x56e065u; recomp_jump(c, 0x56e067u); return;
}
__attribute__((noinline)) void fn_0056e067(X86 *RECOMP_CTX c) {
    {   /* 0056e067 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e069 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e06b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e070u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e06bu; recomp_jump(c, 0x56e070u); return;
}
__attribute__((noinline)) void fn_0056e070(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e070 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e073 ADD ESP,0x8 */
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
    {   /* 0056e076 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e078u; recomp_jump(c, 0x56e0e3u); return; }  /* 0056e078 JE 0x56e0e3 */
    c->eip = 0x56e078u; recomp_jump(c, 0x56e07au); return;
}
__attribute__((noinline)) void fn_0056e07a(X86 *RECOMP_CTX c) {
    {   /* 0056e07a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e07c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e07e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e083u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e07eu; recomp_jump(c, 0x56e083u); return;
}
__attribute__((noinline)) void fn_0056e083(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e083 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e086 ADD ESP,0x8 */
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
    {   /* 0056e089 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e08e MOV ECX,EAX */
    {   /* 0056e090 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e095u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e090u; recomp_jump(c, 0x56e095u); return;
}
__attribute__((noinline)) void fn_0056e095(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e095 FLD float ptr [0x9f5b50] */
    {   /* 0056e09b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e09d FNSTSW AX */
    {   /* 0056e09f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e0a2u; recomp_jump(c, 0x56e0e3u); return; }  /* 0056e0a2 JP 0x56e0e3 */
    c->eip = 0x56e0a2u; recomp_jump(c, 0x56e0a4u); return;
}
__attribute__((noinline)) void fn_0056e0a4(X86 *RECOMP_CTX c) {
    {   /* 0056e0a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e0a6 PUSH 0xab5a40 */
        uint32_t v_ = 0xab5a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e0ab PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e0b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e0b2 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e0b7 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e0bcu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e0b7u; recomp_jump(c, 0x56e0bcu); return;
}
__attribute__((noinline)) void fn_0056e0bc(X86 *RECOMP_CTX c) {
    {   /* 0056e0bc ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e0bf MOV ECX,EAX */
    {   /* 0056e0c1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e0c6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e0c1u; recomp_jump(c, 0x56e0c6u); return;
}
__attribute__((noinline)) void fn_0056e0c6(X86 *RECOMP_CTX c) {
    {   /* 0056e0c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e0c7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e0ccu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e0c7u; recomp_jump(c, 0x56e0ccu); return;
}
__attribute__((noinline)) void fn_0056e0cc(X86 *RECOMP_CTX c) {
    {   /* 0056e0cc ADD ESP,0x14 */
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
    {   /* 0056e0cf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e0d1u; recomp_jump(c, 0x56e0e0u); return; }  /* 0056e0d1 JE 0x56e0e0 */
    c->eip = 0x56e0d1u; recomp_jump(c, 0x56e0d3u); return;
}
__attribute__((noinline)) void fn_0056e0d3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x64u))) & 0xffu);  /* 0056e0d3 MOV CL,byte ptr [EAX + 0x64] */
    {   /* 0056e0d6 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e0d8u; recomp_jump(c, 0x56e0e0u); return; }  /* 0056e0d8 JE 0x56e0e0 */
    c->eip = 0x56e0d8u; recomp_jump(c, 0x56e0dau); return;
}
__attribute__((noinline)) void fn_0056e0da(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056e0da MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e0df RET */
}
__attribute__((noinline)) void fn_0056e0e0(X86 *RECOMP_CTX c) {
    {   /* 0056e0e0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e0e2 RET */
}
__attribute__((noinline)) void fn_0056e0e3(X86 *RECOMP_CTX c) {
    {   /* 0056e0e3 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e0e5 RET */
}
__attribute__((noinline)) void fn_0056e0f0(X86 *RECOMP_CTX c) {
    {   /* 0056e0f0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e0f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e0f4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e0f9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e0f4u; recomp_jump(c, 0x56e0f9u); return;
}
__attribute__((noinline)) void fn_0056e0f9(X86 *RECOMP_CTX c) {
    {   /* 0056e0f9 ADD ESP,0x8 */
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
    {   /* 0056e0fc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e0feu; recomp_jump(c, 0x56e187u); return; }  /* 0056e0fe JE 0x56e187 */
    c->eip = 0x56e0feu; recomp_jump(c, 0x56e104u); return;
}
__attribute__((noinline)) void fn_0056e104(X86 *RECOMP_CTX c) {
    {   /* 0056e104 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e106 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e108 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e10du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e108u; recomp_jump(c, 0x56e10du); return;
}
__attribute__((noinline)) void fn_0056e10d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e10d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e110 ADD ESP,0x8 */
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
    {   /* 0056e113 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e115u; recomp_jump(c, 0x56e187u); return; }  /* 0056e115 JE 0x56e187 */
    c->eip = 0x56e115u; recomp_jump(c, 0x56e117u); return;
}
__attribute__((noinline)) void fn_0056e117(X86 *RECOMP_CTX c) {
    {   /* 0056e117 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e119 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e11b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e120u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e11bu; recomp_jump(c, 0x56e120u); return;
}
__attribute__((noinline)) void fn_0056e120(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e120 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e123 ADD ESP,0x8 */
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
    {   /* 0056e126 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e128u; recomp_jump(c, 0x56e187u); return; }  /* 0056e128 JE 0x56e187 */
    c->eip = 0x56e128u; recomp_jump(c, 0x56e12au); return;
}
__attribute__((noinline)) void fn_0056e12a(X86 *RECOMP_CTX c) {
    {   /* 0056e12a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e12c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e12e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e133u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e12eu; recomp_jump(c, 0x56e133u); return;
}
__attribute__((noinline)) void fn_0056e133(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e133 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e136 ADD ESP,0x8 */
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
    {   /* 0056e139 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e13e MOV ECX,EAX */
    {   /* 0056e140 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e145u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e140u; recomp_jump(c, 0x56e145u); return;
}
__attribute__((noinline)) void fn_0056e145(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e145 FLD float ptr [0x9f5b50] */
    {   /* 0056e14b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e14d FNSTSW AX */
    {   /* 0056e14f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e152u; recomp_jump(c, 0x56e187u); return; }  /* 0056e152 JP 0x56e187 */
    c->eip = 0x56e152u; recomp_jump(c, 0x56e154u); return;
}
__attribute__((noinline)) void fn_0056e154(X86 *RECOMP_CTX c) {
    {   /* 0056e154 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e156 PUSH 0xab5a40 */
        uint32_t v_ = 0xab5a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e15b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e160 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e162 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e167 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e16cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e167u; recomp_jump(c, 0x56e16cu); return;
}
__attribute__((noinline)) void fn_0056e16c(X86 *RECOMP_CTX c) {
    {   /* 0056e16c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e16f MOV ECX,EAX */
    {   /* 0056e171 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e176u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e171u; recomp_jump(c, 0x56e176u); return;
}
__attribute__((noinline)) void fn_0056e176(X86 *RECOMP_CTX c) {
    {   /* 0056e176 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e177 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e17cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e177u; recomp_jump(c, 0x56e17cu); return;
}
__attribute__((noinline)) void fn_0056e17c(X86 *RECOMP_CTX c) {
    {   /* 0056e17c ADD ESP,0x14 */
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
    {   /* 0056e17f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e181u; recomp_jump(c, 0x56e187u); return; }  /* 0056e181 JE 0x56e187 */
    c->eip = 0x56e181u; recomp_jump(c, 0x56e183u); return;
}
__attribute__((noinline)) void fn_0056e183(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056e183 MOV EAX,dword ptr [EAX + 0x60] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e186 RET */
}
__attribute__((noinline)) void fn_0056e187(X86 *RECOMP_CTX c) {
    {   /* 0056e187 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e189 RET */
}
__attribute__((noinline)) void fn_0056e190(X86 *RECOMP_CTX c) {
    {   /* 0056e190 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0056e191 FLD float ptr [ESP + 0x14] */
    wr32(c->r[4], (uint32_t)(0x0u));  /* 0056e195 MOV dword ptr [ESP],0x0 */
    {   /* 0056e19c FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e1a2 FNSTSW AX */
    {   /* 0056e1a4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56e1a7u; recomp_jump(c, 0x56e1b0u); return; }  /* 0056e1a7 JNE 0x56e1b0 */
    c->eip = 0x56e1a7u; recomp_jump(c, 0x56e1a9u); return;
}
__attribute__((noinline)) void fn_0056e1a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0056e1a9 MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0056e1ad MOV dword ptr [ESP],EAX */
    c->eip = 0x56e1adu; recomp_jump(c, 0x56e1b0u); return;
}
__attribute__((noinline)) void fn_0056e1b0(X86 *RECOMP_CTX c) {
    {   /* 0056e1b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e1b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e1b4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e1b9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e1b4u; recomp_jump(c, 0x56e1b9u); return;
}
__attribute__((noinline)) void fn_0056e1b9(X86 *RECOMP_CTX c) {
    {   /* 0056e1b9 ADD ESP,0x8 */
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
    {   /* 0056e1bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e1beu; recomp_jump(c, 0x56e294u); return; }  /* 0056e1be JE 0x56e294 */
    c->eip = 0x56e1beu; recomp_jump(c, 0x56e1c4u); return;
}
__attribute__((noinline)) void fn_0056e1c4(X86 *RECOMP_CTX c) {
    {   /* 0056e1c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e1c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e1c8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e1cdu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e1c8u; recomp_jump(c, 0x56e1cdu); return;
}
__attribute__((noinline)) void fn_0056e1cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e1cd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e1d0 ADD ESP,0x8 */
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
    {   /* 0056e1d3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e1d5u; recomp_jump(c, 0x56e294u); return; }  /* 0056e1d5 JE 0x56e294 */
    c->eip = 0x56e1d5u; recomp_jump(c, 0x56e1dbu); return;
}
__attribute__((noinline)) void fn_0056e1db(X86 *RECOMP_CTX c) {
    {   /* 0056e1db PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e1dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e1df CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e1e4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e1dfu; recomp_jump(c, 0x56e1e4u); return;
}
__attribute__((noinline)) void fn_0056e1e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e1e4 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e1e7 ADD ESP,0x8 */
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
    {   /* 0056e1ea TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e1ecu; recomp_jump(c, 0x56e294u); return; }  /* 0056e1ec JE 0x56e294 */
    c->eip = 0x56e1ecu; recomp_jump(c, 0x56e1f2u); return;
}
__attribute__((noinline)) void fn_0056e1f2(X86 *RECOMP_CTX c) {
    {   /* 0056e1f2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e1f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e1f6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e1fbu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e1f6u; recomp_jump(c, 0x56e1fbu); return;
}
__attribute__((noinline)) void fn_0056e1fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e1fb MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e1fe ADD ESP,0x8 */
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
    {   /* 0056e201 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e206 MOV ECX,EAX */
    {   /* 0056e208 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e20du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e208u; recomp_jump(c, 0x56e20du); return;
}
__attribute__((noinline)) void fn_0056e20d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e20d FLD float ptr [0x9f5b50] */
    {   /* 0056e213 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e215 FNSTSW AX */
    {   /* 0056e217 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e21au; recomp_jump(c, 0x56e294u); return; }  /* 0056e21a JP 0x56e294 */
    c->eip = 0x56e21au; recomp_jump(c, 0x56e21cu); return;
}
__attribute__((noinline)) void fn_0056e21c(X86 *RECOMP_CTX c) {
    {   /* 0056e21c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e21e PUSH 0xabe870 */
        uint32_t v_ = 0xabe870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e223 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e228 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e22a PUSH 0x3f2 */
        uint32_t v_ = 0x3f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e22f CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e234u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e22fu; recomp_jump(c, 0x56e234u); return;
}
__attribute__((noinline)) void fn_0056e234(X86 *RECOMP_CTX c) {
    {   /* 0056e234 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e237 MOV ECX,EAX */
    {   /* 0056e239 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e23eu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e239u; recomp_jump(c, 0x56e23eu); return;
}
__attribute__((noinline)) void fn_0056e23e(X86 *RECOMP_CTX c) {
    {   /* 0056e23e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e23f CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e244u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e23fu; recomp_jump(c, 0x56e244u); return;
}
__attribute__((noinline)) void fn_0056e244(X86 *RECOMP_CTX c) {
    {   /* 0056e244 ADD ESP,0x14 */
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
    {   /* 0056e247 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56e249u; recomp_jump(c, 0x56e270u); return; }  /* 0056e249 JNE 0x56e270 */
    c->eip = 0x56e249u; recomp_jump(c, 0x56e24bu); return;
}
__attribute__((noinline)) void fn_0056e24b(X86 *RECOMP_CTX c) {
    {   /* 0056e24b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e24c PUSH 0xabe870 */
        uint32_t v_ = 0xabe870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e251 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e256 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e257 CALL 0x59b320 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e25cu);
        recomp_call(c, 0x59b320u);
    }
    c->eip = 0x56e257u; recomp_jump(c, 0x56e25cu); return;
}
__attribute__((noinline)) void fn_0056e25c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056e25c MOV ECX,EAX */
    {   /* 0056e25e CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e263u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e25eu; recomp_jump(c, 0x56e263u); return;
}
__attribute__((noinline)) void fn_0056e263(X86 *RECOMP_CTX c) {
    {   /* 0056e263 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e264 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e269u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e264u; recomp_jump(c, 0x56e269u); return;
}
__attribute__((noinline)) void fn_0056e269(X86 *RECOMP_CTX c) {
    {   /* 0056e269 ADD ESP,0x14 */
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
    {   /* 0056e26c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e26eu; recomp_jump(c, 0x56e294u); return; }  /* 0056e26e JE 0x56e294 */
    c->eip = 0x56e26eu; recomp_jump(c, 0x56e270u); return;
}
__attribute__((noinline)) void fn_0056e270(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0056e270 MOV ECX,dword ptr [ESP] */
    {   /* 0056e273 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0056e274 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0056e278 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056e27a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0056e27c MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0056e280 SETNE DL */
    {   /* 0056e283 INC EDX */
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
    {   /* 0056e284 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0056e285 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0056e289 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e28a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e28b MOV ECX,EAX */
    {   /* 0056e28d CALL 0x59bc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e292u);
        recomp_call(c, 0x59bc70u);
    }
    c->eip = 0x56e28du; recomp_jump(c, 0x56e292u); return;
}
__attribute__((noinline)) void fn_0056e292(X86 *RECOMP_CTX c) {
    {   /* 0056e292 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e293 RET */
}
__attribute__((noinline)) void fn_0056e294(X86 *RECOMP_CTX c) {
    {   /* 0056e294 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056e296 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e297 RET */
}
__attribute__((noinline)) void fn_0056e2a0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0056e2a0 FLD float ptr [ESP + 0x8] */
    {   /* 0056e2a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e2a5 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0056e2ab MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e2af FNSTSW AX */
    {   /* 0056e2b1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e2b4u; recomp_jump(c, 0x56e301u); return; }  /* 0056e2b4 JP 0x56e301 */
    c->eip = 0x56e2b4u; recomp_jump(c, 0x56e2b6u); return;
}
__attribute__((noinline)) void fn_0056e2b6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0056e2b6 MOV EAX,ESI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0056e2b8 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x56e2bbu; recomp_jump(c, 0x56e2c0u); return;  /* 0056e2bb JMP 0x56e2c0 */
}
__attribute__((noinline)) void fn_0056e2c0(X86 *RECOMP_CTX c) {
L_0056e2c0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0056e2c0 MOV CL,byte ptr [EAX] */
    {   /* 0056e2c2 INC EAX */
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
    {   /* 0056e2c3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0056e2c0u); }  /* 0056e2c5 JNE 0x56e2c0 */
    c->eip = 0x56e2c5u; recomp_jump(c, 0x56e2c7u); return;
}
__attribute__((noinline)) void fn_0056e2c7(X86 *RECOMP_CTX c) {
    {   /* 0056e2c7 SUB EAX,EDX */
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
    {   /* 0056e2c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0056e2cb MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0056e2cf FILD dword ptr [ESP + 0xc] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x56e2d3u; recomp_jump(c, 0x56e2dbu); return; }  /* 0056e2d3 JGE 0x56e2db */
    c->eip = 0x56e2d3u; recomp_jump(c, 0x56e2d5u); return;
}
__attribute__((noinline)) void fn_0056e2d5(X86 *RECOMP_CTX c) {
    {   /* 0056e2d5 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x56e2d5u; recomp_jump(c, 0x56e2dbu); return;
}
__attribute__((noinline)) void fn_0056e2db(X86 *RECOMP_CTX c) {
    {   /* 0056e2db FMUL float ptr [0xadea50] */
        double v_ = (double)rdf32(0xadea50u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xadf840u));  /* 0056e2e1 FCOM float ptr [0xadf840] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e2e7 FNSTSW AX */
    {   /* 0056e2e9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56e2ecu; recomp_jump(c, 0x56e2f4u); return; }  /* 0056e2ec JNE 0x56e2f4 */
    c->eip = 0x56e2ecu; recomp_jump(c, 0x56e2eeu); return;
}
__attribute__((noinline)) void fn_0056e2ee(X86 *RECOMP_CTX c) {
    {   /* 0056e2ee FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x56e2f2u; recomp_jump(c, 0x56e309u); return;  /* 0056e2f2 JMP 0x56e309 */
}
__attribute__((noinline)) void fn_0056e2f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf840u);  /* 0056e2f4 MOV EAX,dword ptr [0xadf840] */
    fdrop(c);  /* 0056e2f9 FSTP ST0 */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0056e2fb MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x56e2ffu; recomp_jump(c, 0x56e309u); return;  /* 0056e2ff JMP 0x56e309 */
}
__attribute__((noinline)) void fn_0056e301(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0056e301 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0056e305 MOV dword ptr [ESP + 0xc],ECX */
    c->eip = 0x56e305u; recomp_jump(c, 0x56e309u); return;
}
__attribute__((noinline)) void fn_0056e309(X86 *RECOMP_CTX c) {
    {   /* 0056e309 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e30b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e30d CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e312u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e30du; recomp_jump(c, 0x56e312u); return;
}
__attribute__((noinline)) void fn_0056e312(X86 *RECOMP_CTX c) {
    {   /* 0056e312 ADD ESP,0x8 */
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
    {   /* 0056e315 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e317u; recomp_jump(c, 0x56e3e2u); return; }  /* 0056e317 JE 0x56e3e2 */
    c->eip = 0x56e317u; recomp_jump(c, 0x56e31du); return;
}
__attribute__((noinline)) void fn_0056e31d(X86 *RECOMP_CTX c) {
    {   /* 0056e31d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e31f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e321 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e326u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e321u; recomp_jump(c, 0x56e326u); return;
}
__attribute__((noinline)) void fn_0056e326(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e326 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e329 ADD ESP,0x8 */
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
    {   /* 0056e32c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e32eu; recomp_jump(c, 0x56e3e2u); return; }  /* 0056e32e JE 0x56e3e2 */
    c->eip = 0x56e32eu; recomp_jump(c, 0x56e334u); return;
}
__attribute__((noinline)) void fn_0056e334(X86 *RECOMP_CTX c) {
    {   /* 0056e334 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e336 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e338 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e33du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e338u; recomp_jump(c, 0x56e33du); return;
}
__attribute__((noinline)) void fn_0056e33d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e33d MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e340 ADD ESP,0x8 */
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
    {   /* 0056e343 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e345u; recomp_jump(c, 0x56e3e2u); return; }  /* 0056e345 JE 0x56e3e2 */
    c->eip = 0x56e345u; recomp_jump(c, 0x56e34bu); return;
}
__attribute__((noinline)) void fn_0056e34b(X86 *RECOMP_CTX c) {
    {   /* 0056e34b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e34d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e34f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e354u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e34fu; recomp_jump(c, 0x56e354u); return;
}
__attribute__((noinline)) void fn_0056e354(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e354 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e357 ADD ESP,0x8 */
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
    {   /* 0056e35a PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e35f MOV ECX,EAX */
    {   /* 0056e361 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e366u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e361u; recomp_jump(c, 0x56e366u); return;
}
__attribute__((noinline)) void fn_0056e366(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e366 FLD float ptr [0x9f5b50] */
    {   /* 0056e36c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e36e FNSTSW AX */
    {   /* 0056e370 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e373u; recomp_jump(c, 0x56e3e2u); return; }  /* 0056e373 JP 0x56e3e2 */
    c->eip = 0x56e373u; recomp_jump(c, 0x56e375u); return;
}
__attribute__((noinline)) void fn_0056e375(X86 *RECOMP_CTX c) {
    {   /* 0056e375 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e377 PUSH 0xabe870 */
        uint32_t v_ = 0xabe870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e37c PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e381 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e383 PUSH 0x3f2 */
        uint32_t v_ = 0x3f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e388 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e38du);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e388u; recomp_jump(c, 0x56e38du); return;
}
__attribute__((noinline)) void fn_0056e38d(X86 *RECOMP_CTX c) {
    {   /* 0056e38d ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e390 MOV ECX,EAX */
    {   /* 0056e392 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e397u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e392u; recomp_jump(c, 0x56e397u); return;
}
__attribute__((noinline)) void fn_0056e397(X86 *RECOMP_CTX c) {
    {   /* 0056e397 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e398 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e39du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e398u; recomp_jump(c, 0x56e39du); return;
}
__attribute__((noinline)) void fn_0056e39d(X86 *RECOMP_CTX c) {
    {   /* 0056e39d ADD ESP,0x14 */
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
    {   /* 0056e3a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56e3a2u; recomp_jump(c, 0x56e3c9u); return; }  /* 0056e3a2 JNE 0x56e3c9 */
    c->eip = 0x56e3a2u; recomp_jump(c, 0x56e3a4u); return;
}
__attribute__((noinline)) void fn_0056e3a4(X86 *RECOMP_CTX c) {
    {   /* 0056e3a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3a5 PUSH 0xabe870 */
        uint32_t v_ = 0xabe870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3aa PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3b0 CALL 0x59b320 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e3b5u);
        recomp_call(c, 0x59b320u);
    }
    c->eip = 0x56e3b0u; recomp_jump(c, 0x56e3b5u); return;
}
__attribute__((noinline)) void fn_0056e3b5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056e3b5 MOV ECX,EAX */
    {   /* 0056e3b7 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e3bcu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e3b7u; recomp_jump(c, 0x56e3bcu); return;
}
__attribute__((noinline)) void fn_0056e3bc(X86 *RECOMP_CTX c) {
    {   /* 0056e3bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3bd CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e3c2u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e3bdu; recomp_jump(c, 0x56e3c2u); return;
}
__attribute__((noinline)) void fn_0056e3c2(X86 *RECOMP_CTX c) {
    {   /* 0056e3c2 ADD ESP,0x14 */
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
    {   /* 0056e3c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e3c7u; recomp_jump(c, 0x56e3e2u); return; }  /* 0056e3c7 JE 0x56e3e2 */
    c->eip = 0x56e3c7u; recomp_jump(c, 0x56e3c9u); return;
}
__attribute__((noinline)) void fn_0056e3c9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0056e3c9 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0056e3cd MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0056e3d1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0056e3d2 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0056e3d6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3d7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3d8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e3d9 MOV ECX,EAX */
    {   /* 0056e3db CALL 0x59b490 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e3e0u);
        recomp_call(c, 0x59b490u);
    }
    c->eip = 0x56e3dbu; recomp_jump(c, 0x56e3e0u); return;
}
__attribute__((noinline)) void fn_0056e3e0(X86 *RECOMP_CTX c) {
    {   /* 0056e3e0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e3e1 RET */
}
__attribute__((noinline)) void fn_0056e3e2(X86 *RECOMP_CTX c) {
    {   /* 0056e3e2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056e3e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e3e5 RET */
}
__attribute__((noinline)) void fn_0056e3f0(X86 *RECOMP_CTX c) {
    {   /* 0056e3f0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e3f4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e3f9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e3f4u; recomp_jump(c, 0x56e3f9u); return;
}
__attribute__((noinline)) void fn_0056e3f9(X86 *RECOMP_CTX c) {
    {   /* 0056e3f9 ADD ESP,0x8 */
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
    {   /* 0056e3fc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e3feu; recomp_jump(c, 0x56e48au); return; }  /* 0056e3fe JE 0x56e48a */
    c->eip = 0x56e3feu; recomp_jump(c, 0x56e404u); return;
}
__attribute__((noinline)) void fn_0056e404(X86 *RECOMP_CTX c) {
    {   /* 0056e404 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e406 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e408 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e40du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e408u; recomp_jump(c, 0x56e40du); return;
}
__attribute__((noinline)) void fn_0056e40d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e40d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e410 ADD ESP,0x8 */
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
    {   /* 0056e413 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e415u; recomp_jump(c, 0x56e48au); return; }  /* 0056e415 JE 0x56e48a */
    c->eip = 0x56e415u; recomp_jump(c, 0x56e417u); return;
}
__attribute__((noinline)) void fn_0056e417(X86 *RECOMP_CTX c) {
    {   /* 0056e417 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e419 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e41b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e420u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e41bu; recomp_jump(c, 0x56e420u); return;
}
__attribute__((noinline)) void fn_0056e420(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e420 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e423 ADD ESP,0x8 */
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
    {   /* 0056e426 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e428u; recomp_jump(c, 0x56e48au); return; }  /* 0056e428 JE 0x56e48a */
    c->eip = 0x56e428u; recomp_jump(c, 0x56e42au); return;
}
__attribute__((noinline)) void fn_0056e42a(X86 *RECOMP_CTX c) {
    {   /* 0056e42a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e42c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e42e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e433u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e42eu; recomp_jump(c, 0x56e433u); return;
}
__attribute__((noinline)) void fn_0056e433(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e433 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e436 ADD ESP,0x8 */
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
    {   /* 0056e439 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e43e MOV ECX,EAX */
    {   /* 0056e440 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e445u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e440u; recomp_jump(c, 0x56e445u); return;
}
__attribute__((noinline)) void fn_0056e445(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e445 FLD float ptr [0x9f5b50] */
    {   /* 0056e44b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e44d FNSTSW AX */
    {   /* 0056e44f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e452u; recomp_jump(c, 0x56e48au); return; }  /* 0056e452 JP 0x56e48a */
    c->eip = 0x56e452u; recomp_jump(c, 0x56e454u); return;
}
__attribute__((noinline)) void fn_0056e454(X86 *RECOMP_CTX c) {
    {   /* 0056e454 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e456 PUSH 0xabe870 */
        uint32_t v_ = 0xabe870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e45b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e460 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e462 PUSH 0x3f2 */
        uint32_t v_ = 0x3f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e467 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e46cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e467u; recomp_jump(c, 0x56e46cu); return;
}
__attribute__((noinline)) void fn_0056e46c(X86 *RECOMP_CTX c) {
    {   /* 0056e46c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e46f MOV ECX,EAX */
    {   /* 0056e471 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e476u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e471u; recomp_jump(c, 0x56e476u); return;
}
__attribute__((noinline)) void fn_0056e476(X86 *RECOMP_CTX c) {
    {   /* 0056e476 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e477 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e47cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e477u; recomp_jump(c, 0x56e47cu); return;
}
__attribute__((noinline)) void fn_0056e47c(X86 *RECOMP_CTX c) {
    {   /* 0056e47c ADD ESP,0x14 */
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
    {   /* 0056e47f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e481u; recomp_jump(c, 0x56e48au); return; }  /* 0056e481 JE 0x56e48a */
    c->eip = 0x56e481u; recomp_jump(c, 0x56e483u); return;
}
__attribute__((noinline)) void fn_0056e483(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056e483 MOV ECX,EAX */
    c->eip = 0x56e485u; recomp_jump(c, 0x59b1c0u); return;  /* 0056e485 JMP 0x59b1c0 */
}
__attribute__((noinline)) void fn_0056e48a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e48a RET */
}
__attribute__((noinline)) void fn_0056e490(X86 *RECOMP_CTX c) {
    {   /* 0056e490 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e492 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e494 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e499u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e494u; recomp_jump(c, 0x56e499u); return;
}
__attribute__((noinline)) void fn_0056e499(X86 *RECOMP_CTX c) {
    {   /* 0056e499 ADD ESP,0x8 */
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
    {   /* 0056e49c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e49eu; recomp_jump(c, 0x56e52au); return; }  /* 0056e49e JE 0x56e52a */
    c->eip = 0x56e49eu; recomp_jump(c, 0x56e4a4u); return;
}
__attribute__((noinline)) void fn_0056e4a4(X86 *RECOMP_CTX c) {
    {   /* 0056e4a4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e4a6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e4a8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e4adu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e4a8u; recomp_jump(c, 0x56e4adu); return;
}
__attribute__((noinline)) void fn_0056e4ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e4ad MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e4b0 ADD ESP,0x8 */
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
    {   /* 0056e4b3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e4b5u; recomp_jump(c, 0x56e52au); return; }  /* 0056e4b5 JE 0x56e52a */
    c->eip = 0x56e4b5u; recomp_jump(c, 0x56e4b7u); return;
}
__attribute__((noinline)) void fn_0056e4b7(X86 *RECOMP_CTX c) {
    {   /* 0056e4b7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e4b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e4bb CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e4c0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e4bbu; recomp_jump(c, 0x56e4c0u); return;
}
__attribute__((noinline)) void fn_0056e4c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e4c0 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e4c3 ADD ESP,0x8 */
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
    {   /* 0056e4c6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e4c8u; recomp_jump(c, 0x56e52au); return; }  /* 0056e4c8 JE 0x56e52a */
    c->eip = 0x56e4c8u; recomp_jump(c, 0x56e4cau); return;
}
__attribute__((noinline)) void fn_0056e4ca(X86 *RECOMP_CTX c) {
    {   /* 0056e4ca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e4cc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e4ce CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e4d3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e4ceu; recomp_jump(c, 0x56e4d3u); return;
}
__attribute__((noinline)) void fn_0056e4d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e4d3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e4d6 ADD ESP,0x8 */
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
    {   /* 0056e4d9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e4de MOV ECX,EAX */
    {   /* 0056e4e0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e4e5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e4e0u; recomp_jump(c, 0x56e4e5u); return;
}
__attribute__((noinline)) void fn_0056e4e5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e4e5 FLD float ptr [0x9f5b50] */
    {   /* 0056e4eb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e4ed FNSTSW AX */
    {   /* 0056e4ef TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e4f2u; recomp_jump(c, 0x56e52au); return; }  /* 0056e4f2 JP 0x56e52a */
    c->eip = 0x56e4f2u; recomp_jump(c, 0x56e4f4u); return;
}
__attribute__((noinline)) void fn_0056e4f4(X86 *RECOMP_CTX c) {
    {   /* 0056e4f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e4f6 PUSH 0xabe870 */
        uint32_t v_ = 0xabe870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e4fb PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e500 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e502 PUSH 0x3f2 */
        uint32_t v_ = 0x3f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e507 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e50cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e507u; recomp_jump(c, 0x56e50cu); return;
}
__attribute__((noinline)) void fn_0056e50c(X86 *RECOMP_CTX c) {
    {   /* 0056e50c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e50f MOV ECX,EAX */
    {   /* 0056e511 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e516u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e511u; recomp_jump(c, 0x56e516u); return;
}
__attribute__((noinline)) void fn_0056e516(X86 *RECOMP_CTX c) {
    {   /* 0056e516 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e517 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e51cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e517u; recomp_jump(c, 0x56e51cu); return;
}
__attribute__((noinline)) void fn_0056e51c(X86 *RECOMP_CTX c) {
    {   /* 0056e51c ADD ESP,0x14 */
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
    {   /* 0056e51f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e521u; recomp_jump(c, 0x56e52au); return; }  /* 0056e521 JE 0x56e52a */
    c->eip = 0x56e521u; recomp_jump(c, 0x56e523u); return;
}
__attribute__((noinline)) void fn_0056e523(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056e523 MOV ECX,EAX */
    c->eip = 0x56e525u; recomp_jump(c, 0x59b9a0u); return;  /* 0056e525 JMP 0x59b9a0 */
}
__attribute__((noinline)) void fn_0056e52a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e52a RET */
}
__attribute__((noinline)) void fn_0056e530(X86 *RECOMP_CTX c) {
    {   /* 0056e530 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e532 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e534 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e539u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e534u; recomp_jump(c, 0x56e539u); return;
}
__attribute__((noinline)) void fn_0056e539(X86 *RECOMP_CTX c) {
    {   /* 0056e539 ADD ESP,0x8 */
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
    {   /* 0056e53c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e53eu; recomp_jump(c, 0x56e5d0u); return; }  /* 0056e53e JE 0x56e5d0 */
    c->eip = 0x56e53eu; recomp_jump(c, 0x56e544u); return;
}
__attribute__((noinline)) void fn_0056e544(X86 *RECOMP_CTX c) {
    {   /* 0056e544 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e546 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e548 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e54du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e548u; recomp_jump(c, 0x56e54du); return;
}
__attribute__((noinline)) void fn_0056e54d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e54d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e550 ADD ESP,0x8 */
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
    {   /* 0056e553 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e555u; recomp_jump(c, 0x56e5d0u); return; }  /* 0056e555 JE 0x56e5d0 */
    c->eip = 0x56e555u; recomp_jump(c, 0x56e557u); return;
}
__attribute__((noinline)) void fn_0056e557(X86 *RECOMP_CTX c) {
    {   /* 0056e557 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e559 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e55b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e560u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e55bu; recomp_jump(c, 0x56e560u); return;
}
__attribute__((noinline)) void fn_0056e560(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e560 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e563 ADD ESP,0x8 */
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
    {   /* 0056e566 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e568u; recomp_jump(c, 0x56e5d0u); return; }  /* 0056e568 JE 0x56e5d0 */
    c->eip = 0x56e568u; recomp_jump(c, 0x56e56au); return;
}
__attribute__((noinline)) void fn_0056e56a(X86 *RECOMP_CTX c) {
    {   /* 0056e56a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e56c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e56e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e573u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e56eu; recomp_jump(c, 0x56e573u); return;
}
__attribute__((noinline)) void fn_0056e573(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e573 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e576 ADD ESP,0x8 */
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
    {   /* 0056e579 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e57e MOV ECX,EAX */
    {   /* 0056e580 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e585u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e580u; recomp_jump(c, 0x56e585u); return;
}
__attribute__((noinline)) void fn_0056e585(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e585 FLD float ptr [0x9f5b50] */
    {   /* 0056e58b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e58d FNSTSW AX */
    {   /* 0056e58f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e592u; recomp_jump(c, 0x56e5d0u); return; }  /* 0056e592 JP 0x56e5d0 */
    c->eip = 0x56e592u; recomp_jump(c, 0x56e594u); return;
}
__attribute__((noinline)) void fn_0056e594(X86 *RECOMP_CTX c) {
    {   /* 0056e594 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e596 PUSH 0xabe870 */
        uint32_t v_ = 0xabe870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e59b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e5a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e5a2 PUSH 0x3f2 */
        uint32_t v_ = 0x3f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e5a7 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e5acu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e5a7u; recomp_jump(c, 0x56e5acu); return;
}
__attribute__((noinline)) void fn_0056e5ac(X86 *RECOMP_CTX c) {
    {   /* 0056e5ac ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e5af MOV ECX,EAX */
    {   /* 0056e5b1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e5b6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e5b1u; recomp_jump(c, 0x56e5b6u); return;
}
__attribute__((noinline)) void fn_0056e5b6(X86 *RECOMP_CTX c) {
    {   /* 0056e5b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e5b7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e5bcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e5b7u; recomp_jump(c, 0x56e5bcu); return;
}
__attribute__((noinline)) void fn_0056e5bc(X86 *RECOMP_CTX c) {
    {   /* 0056e5bc ADD ESP,0x14 */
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
    {   /* 0056e5bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e5c1u; recomp_jump(c, 0x56e5d0u); return; }  /* 0056e5c1 JE 0x56e5d0 */
    c->eip = 0x56e5c1u; recomp_jump(c, 0x56e5c3u); return;
}
__attribute__((noinline)) void fn_0056e5c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0056e5c3 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0056e5c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e5c8 MOV ECX,EAX */
    {   /* 0056e5ca CALL 0x59b210 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e5cfu);
        recomp_call(c, 0x59b210u);
    }
    c->eip = 0x56e5cau; recomp_jump(c, 0x56e5cfu); return;
}
__attribute__((noinline)) void fn_0056e5cf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e5cf RET */
}
__attribute__((noinline)) void fn_0056e5d0(X86 *RECOMP_CTX c) {
    {   /* 0056e5d0 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e5d2 RET */
}
__attribute__((noinline)) void fn_0056e5e0(X86 *RECOMP_CTX c) {
    {   /* 0056e5e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e5e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e5e4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e5e9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e5e4u; recomp_jump(c, 0x56e5e9u); return;
}
__attribute__((noinline)) void fn_0056e5e9(X86 *RECOMP_CTX c) {
    {   /* 0056e5e9 ADD ESP,0x8 */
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
    {   /* 0056e5ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e5eeu; recomp_jump(c, 0x56e67fu); return; }  /* 0056e5ee JE 0x56e67f */
    c->eip = 0x56e5eeu; recomp_jump(c, 0x56e5f4u); return;
}
__attribute__((noinline)) void fn_0056e5f4(X86 *RECOMP_CTX c) {
    {   /* 0056e5f4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e5f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e5f8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e5fdu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e5f8u; recomp_jump(c, 0x56e5fdu); return;
}
__attribute__((noinline)) void fn_0056e5fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e5fd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e600 ADD ESP,0x8 */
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
    {   /* 0056e603 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e605u; recomp_jump(c, 0x56e67fu); return; }  /* 0056e605 JE 0x56e67f */
    c->eip = 0x56e605u; recomp_jump(c, 0x56e607u); return;
}
__attribute__((noinline)) void fn_0056e607(X86 *RECOMP_CTX c) {
    {   /* 0056e607 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e609 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e60b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e610u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e60bu; recomp_jump(c, 0x56e610u); return;
}
__attribute__((noinline)) void fn_0056e610(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e610 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e613 ADD ESP,0x8 */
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
    {   /* 0056e616 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e618u; recomp_jump(c, 0x56e67fu); return; }  /* 0056e618 JE 0x56e67f */
    c->eip = 0x56e618u; recomp_jump(c, 0x56e61au); return;
}
__attribute__((noinline)) void fn_0056e61a(X86 *RECOMP_CTX c) {
    {   /* 0056e61a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e61c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e61e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e623u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e61eu; recomp_jump(c, 0x56e623u); return;
}
__attribute__((noinline)) void fn_0056e623(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e623 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e626 ADD ESP,0x8 */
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
    {   /* 0056e629 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e62e MOV ECX,EAX */
    {   /* 0056e630 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e635u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e630u; recomp_jump(c, 0x56e635u); return;
}
__attribute__((noinline)) void fn_0056e635(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e635 FLD float ptr [0x9f5b50] */
    {   /* 0056e63b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e63d FNSTSW AX */
    {   /* 0056e63f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e642u; recomp_jump(c, 0x56e67fu); return; }  /* 0056e642 JP 0x56e67f */
    c->eip = 0x56e642u; recomp_jump(c, 0x56e644u); return;
}
__attribute__((noinline)) void fn_0056e644(X86 *RECOMP_CTX c) {
    {   /* 0056e644 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e646 PUSH 0xabe870 */
        uint32_t v_ = 0xabe870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e64b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e650 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e652 PUSH 0x3f2 */
        uint32_t v_ = 0x3f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e657 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e65cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e657u; recomp_jump(c, 0x56e65cu); return;
}
__attribute__((noinline)) void fn_0056e65c(X86 *RECOMP_CTX c) {
    {   /* 0056e65c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e65f MOV ECX,EAX */
    {   /* 0056e661 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e666u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e661u; recomp_jump(c, 0x56e666u); return;
}
__attribute__((noinline)) void fn_0056e666(X86 *RECOMP_CTX c) {
    {   /* 0056e666 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e667 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e66cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e667u; recomp_jump(c, 0x56e66cu); return;
}
__attribute__((noinline)) void fn_0056e66c(X86 *RECOMP_CTX c) {
    {   /* 0056e66c ADD ESP,0x14 */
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
    {   /* 0056e66f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e671u; recomp_jump(c, 0x56e67fu); return; }  /* 0056e671 JE 0x56e67f */
    c->eip = 0x56e671u; recomp_jump(c, 0x56e673u); return;
}
__attribute__((noinline)) void fn_0056e673(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0056e673 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0056e677 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e678 MOV ECX,EAX */
    {   /* 0056e67a CALL 0x5116d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e67fu);
        recomp_call(c, 0x5116d0u);
    }
    c->eip = 0x56e67au; recomp_jump(c, 0x56e67fu); return;
}
__attribute__((noinline)) void fn_0056e67f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e67f RET */
}
__attribute__((noinline)) void fn_0056e680(X86 *RECOMP_CTX c) {
    {   /* 0056e680 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e682 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e684 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e689u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e684u; recomp_jump(c, 0x56e689u); return;
}
__attribute__((noinline)) void fn_0056e689(X86 *RECOMP_CTX c) {
    {   /* 0056e689 ADD ESP,0x8 */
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
    {   /* 0056e68c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e68eu; recomp_jump(c, 0x56e71fu); return; }  /* 0056e68e JE 0x56e71f */
    c->eip = 0x56e68eu; recomp_jump(c, 0x56e694u); return;
}
__attribute__((noinline)) void fn_0056e694(X86 *RECOMP_CTX c) {
    {   /* 0056e694 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e696 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e698 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e69du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e698u; recomp_jump(c, 0x56e69du); return;
}
__attribute__((noinline)) void fn_0056e69d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e69d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e6a0 ADD ESP,0x8 */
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
    {   /* 0056e6a3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e6a5u; recomp_jump(c, 0x56e71fu); return; }  /* 0056e6a5 JE 0x56e71f */
    c->eip = 0x56e6a5u; recomp_jump(c, 0x56e6a7u); return;
}
__attribute__((noinline)) void fn_0056e6a7(X86 *RECOMP_CTX c) {
    {   /* 0056e6a7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6ab CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e6b0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e6abu; recomp_jump(c, 0x56e6b0u); return;
}
__attribute__((noinline)) void fn_0056e6b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e6b0 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e6b3 ADD ESP,0x8 */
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
    {   /* 0056e6b6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e6b8u; recomp_jump(c, 0x56e71fu); return; }  /* 0056e6b8 JE 0x56e71f */
    c->eip = 0x56e6b8u; recomp_jump(c, 0x56e6bau); return;
}
__attribute__((noinline)) void fn_0056e6ba(X86 *RECOMP_CTX c) {
    {   /* 0056e6ba PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6bc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6be CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e6c3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e6beu; recomp_jump(c, 0x56e6c3u); return;
}
__attribute__((noinline)) void fn_0056e6c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e6c3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e6c6 ADD ESP,0x8 */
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
    {   /* 0056e6c9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e6ce MOV ECX,EAX */
    {   /* 0056e6d0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e6d5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e6d0u; recomp_jump(c, 0x56e6d5u); return;
}
__attribute__((noinline)) void fn_0056e6d5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e6d5 FLD float ptr [0x9f5b50] */
    {   /* 0056e6db FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e6dd FNSTSW AX */
    {   /* 0056e6df TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e6e2u; recomp_jump(c, 0x56e71fu); return; }  /* 0056e6e2 JP 0x56e71f */
    c->eip = 0x56e6e2u; recomp_jump(c, 0x56e6e4u); return;
}
__attribute__((noinline)) void fn_0056e6e4(X86 *RECOMP_CTX c) {
    {   /* 0056e6e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6e6 PUSH 0xab5a78 */
        uint32_t v_ = 0xab5a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6eb PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6f2 PUSH 0x3ec */
        uint32_t v_ = 0x3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e6f7 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e6fcu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e6f7u; recomp_jump(c, 0x56e6fcu); return;
}
__attribute__((noinline)) void fn_0056e6fc(X86 *RECOMP_CTX c) {
    {   /* 0056e6fc ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e6ff MOV ECX,EAX */
    {   /* 0056e701 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e706u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e701u; recomp_jump(c, 0x56e706u); return;
}
__attribute__((noinline)) void fn_0056e706(X86 *RECOMP_CTX c) {
    {   /* 0056e706 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e707 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e70cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e707u; recomp_jump(c, 0x56e70cu); return;
}
__attribute__((noinline)) void fn_0056e70c(X86 *RECOMP_CTX c) {
    {   /* 0056e70c ADD ESP,0x14 */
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
    {   /* 0056e70f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e711u; recomp_jump(c, 0x56e71fu); return; }  /* 0056e711 JE 0x56e71f */
    c->eip = 0x56e711u; recomp_jump(c, 0x56e713u); return;
}
__attribute__((noinline)) void fn_0056e713(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0056e713 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0056e717 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e718 MOV ECX,EAX */
    {   /* 0056e71a CALL 0x598d40 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e71fu);
        recomp_call(c, 0x598d40u);
    }
    c->eip = 0x56e71au; recomp_jump(c, 0x56e71fu); return;
}
__attribute__((noinline)) void fn_0056e71f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e71f RET */
}
__attribute__((noinline)) void fn_0056e720(X86 *RECOMP_CTX c) {
    {   /* 0056e720 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e722 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e724 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e729u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e724u; recomp_jump(c, 0x56e729u); return;
}
__attribute__((noinline)) void fn_0056e729(X86 *RECOMP_CTX c) {
    {   /* 0056e729 ADD ESP,0x8 */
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
    {   /* 0056e72c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e72eu; recomp_jump(c, 0x56e7bcu); return; }  /* 0056e72e JE 0x56e7bc */
    c->eip = 0x56e72eu; recomp_jump(c, 0x56e734u); return;
}
__attribute__((noinline)) void fn_0056e734(X86 *RECOMP_CTX c) {
    {   /* 0056e734 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e736 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e738 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e73du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e738u; recomp_jump(c, 0x56e73du); return;
}
__attribute__((noinline)) void fn_0056e73d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e73d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e740 ADD ESP,0x8 */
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
    {   /* 0056e743 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e745u; recomp_jump(c, 0x56e7bcu); return; }  /* 0056e745 JE 0x56e7bc */
    c->eip = 0x56e745u; recomp_jump(c, 0x56e747u); return;
}
__attribute__((noinline)) void fn_0056e747(X86 *RECOMP_CTX c) {
    {   /* 0056e747 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e749 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e74b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e750u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e74bu; recomp_jump(c, 0x56e750u); return;
}
__attribute__((noinline)) void fn_0056e750(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e750 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e753 ADD ESP,0x8 */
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
    {   /* 0056e756 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e758u; recomp_jump(c, 0x56e7bcu); return; }  /* 0056e758 JE 0x56e7bc */
    c->eip = 0x56e758u; recomp_jump(c, 0x56e75au); return;
}
__attribute__((noinline)) void fn_0056e75a(X86 *RECOMP_CTX c) {
    {   /* 0056e75a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e75c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e75e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e763u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e75eu; recomp_jump(c, 0x56e763u); return;
}
__attribute__((noinline)) void fn_0056e763(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e763 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e766 ADD ESP,0x8 */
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
    {   /* 0056e769 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e76e MOV ECX,EAX */
    {   /* 0056e770 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e775u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e770u; recomp_jump(c, 0x56e775u); return;
}
__attribute__((noinline)) void fn_0056e775(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e775 FLD float ptr [0x9f5b50] */
    {   /* 0056e77b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e77d FNSTSW AX */
    {   /* 0056e77f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e782u; recomp_jump(c, 0x56e7bcu); return; }  /* 0056e782 JP 0x56e7bc */
    c->eip = 0x56e782u; recomp_jump(c, 0x56e784u); return;
}
__attribute__((noinline)) void fn_0056e784(X86 *RECOMP_CTX c) {
    {   /* 0056e784 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e786 PUSH 0xab5a78 */
        uint32_t v_ = 0xab5a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e78b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e790 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e792 PUSH 0x3ec */
        uint32_t v_ = 0x3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e797 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e79cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e797u; recomp_jump(c, 0x56e79cu); return;
}
__attribute__((noinline)) void fn_0056e79c(X86 *RECOMP_CTX c) {
    {   /* 0056e79c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e79f MOV ECX,EAX */
    {   /* 0056e7a1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e7a6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e7a1u; recomp_jump(c, 0x56e7a6u); return;
}
__attribute__((noinline)) void fn_0056e7a6(X86 *RECOMP_CTX c) {
    {   /* 0056e7a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7a7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e7acu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e7a7u; recomp_jump(c, 0x56e7acu); return;
}
__attribute__((noinline)) void fn_0056e7ac(X86 *RECOMP_CTX c) {
    {   /* 0056e7ac ADD ESP,0x14 */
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
    {   /* 0056e7af TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e7b1u; recomp_jump(c, 0x56e7bcu); return; }  /* 0056e7b1 JE 0x56e7bc */
    c->eip = 0x56e7b1u; recomp_jump(c, 0x56e7b3u); return;
}
__attribute__((noinline)) void fn_0056e7b3(X86 *RECOMP_CTX c) {
    {   /* 0056e7b3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e7b5 MOV ECX,EAX */
    {   /* 0056e7b7 CALL 0x5986b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e7bcu);
        recomp_call(c, 0x5986b0u);
    }
    c->eip = 0x56e7b7u; recomp_jump(c, 0x56e7bcu); return;
}
__attribute__((noinline)) void fn_0056e7bc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e7bc RET */
}
__attribute__((noinline)) void fn_0056e7c0(X86 *RECOMP_CTX c) {
    {   /* 0056e7c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7c2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7c4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e7c9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e7c4u; recomp_jump(c, 0x56e7c9u); return;
}
__attribute__((noinline)) void fn_0056e7c9(X86 *RECOMP_CTX c) {
    {   /* 0056e7c9 ADD ESP,0x8 */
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
    {   /* 0056e7cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e7ceu; recomp_jump(c, 0x56e85fu); return; }  /* 0056e7ce JE 0x56e85f */
    c->eip = 0x56e7ceu; recomp_jump(c, 0x56e7d4u); return;
}
__attribute__((noinline)) void fn_0056e7d4(X86 *RECOMP_CTX c) {
    {   /* 0056e7d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7d8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e7ddu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e7d8u; recomp_jump(c, 0x56e7ddu); return;
}
__attribute__((noinline)) void fn_0056e7dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e7dd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e7e0 ADD ESP,0x8 */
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
    {   /* 0056e7e3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e7e5u; recomp_jump(c, 0x56e85fu); return; }  /* 0056e7e5 JE 0x56e85f */
    c->eip = 0x56e7e5u; recomp_jump(c, 0x56e7e7u); return;
}
__attribute__((noinline)) void fn_0056e7e7(X86 *RECOMP_CTX c) {
    {   /* 0056e7e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7eb CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e7f0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e7ebu; recomp_jump(c, 0x56e7f0u); return;
}
__attribute__((noinline)) void fn_0056e7f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e7f0 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e7f3 ADD ESP,0x8 */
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
    {   /* 0056e7f6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e7f8u; recomp_jump(c, 0x56e85fu); return; }  /* 0056e7f8 JE 0x56e85f */
    c->eip = 0x56e7f8u; recomp_jump(c, 0x56e7fau); return;
}
__attribute__((noinline)) void fn_0056e7fa(X86 *RECOMP_CTX c) {
    {   /* 0056e7fa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e7fe CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e803u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e7feu; recomp_jump(c, 0x56e803u); return;
}
__attribute__((noinline)) void fn_0056e803(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e803 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e806 ADD ESP,0x8 */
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
    {   /* 0056e809 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e80e MOV ECX,EAX */
    {   /* 0056e810 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e815u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e810u; recomp_jump(c, 0x56e815u); return;
}
__attribute__((noinline)) void fn_0056e815(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e815 FLD float ptr [0x9f5b50] */
    {   /* 0056e81b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e81d FNSTSW AX */
    {   /* 0056e81f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e822u; recomp_jump(c, 0x56e85fu); return; }  /* 0056e822 JP 0x56e85f */
    c->eip = 0x56e822u; recomp_jump(c, 0x56e824u); return;
}
__attribute__((noinline)) void fn_0056e824(X86 *RECOMP_CTX c) {
    {   /* 0056e824 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e826 PUSH 0xab5a78 */
        uint32_t v_ = 0xab5a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e82b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e830 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e832 PUSH 0x3ec */
        uint32_t v_ = 0x3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e837 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e83cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e837u; recomp_jump(c, 0x56e83cu); return;
}
__attribute__((noinline)) void fn_0056e83c(X86 *RECOMP_CTX c) {
    {   /* 0056e83c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e83f MOV ECX,EAX */
    {   /* 0056e841 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e846u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e841u; recomp_jump(c, 0x56e846u); return;
}
__attribute__((noinline)) void fn_0056e846(X86 *RECOMP_CTX c) {
    {   /* 0056e846 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e847 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e84cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e847u; recomp_jump(c, 0x56e84cu); return;
}
__attribute__((noinline)) void fn_0056e84c(X86 *RECOMP_CTX c) {
    {   /* 0056e84c ADD ESP,0x14 */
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
    {   /* 0056e84f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e851u; recomp_jump(c, 0x56e85fu); return; }  /* 0056e851 JE 0x56e85f */
    c->eip = 0x56e851u; recomp_jump(c, 0x56e853u); return;
}
__attribute__((noinline)) void fn_0056e853(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0056e853 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0056e857 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e858 MOV ECX,EAX */
    {   /* 0056e85a CALL 0x598740 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e85fu);
        recomp_call(c, 0x598740u);
    }
    c->eip = 0x56e85au; recomp_jump(c, 0x56e85fu); return;
}
__attribute__((noinline)) void fn_0056e85f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e85f RET */
}
__attribute__((noinline)) void fn_0056e860(X86 *RECOMP_CTX c) {
    {   /* 0056e860 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e861 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e863 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e865 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e86au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e865u; recomp_jump(c, 0x56e86au); return;
}
__attribute__((noinline)) void fn_0056e86a(X86 *RECOMP_CTX c) {
    {   /* 0056e86a ADD ESP,0x8 */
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
    {   /* 0056e86d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e86fu; recomp_jump(c, 0x56e8f0u); return; }  /* 0056e86f JE 0x56e8f0 */
    c->eip = 0x56e86fu; recomp_jump(c, 0x56e871u); return;
}
__attribute__((noinline)) void fn_0056e871(X86 *RECOMP_CTX c) {
    {   /* 0056e871 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e873 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e875 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e87au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e875u; recomp_jump(c, 0x56e87au); return;
}
__attribute__((noinline)) void fn_0056e87a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e87a MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e87d ADD ESP,0x8 */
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
    {   /* 0056e880 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e882u; recomp_jump(c, 0x56e8f0u); return; }  /* 0056e882 JE 0x56e8f0 */
    c->eip = 0x56e882u; recomp_jump(c, 0x56e884u); return;
}
__attribute__((noinline)) void fn_0056e884(X86 *RECOMP_CTX c) {
    {   /* 0056e884 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e886 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e888 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e88du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e888u; recomp_jump(c, 0x56e88du); return;
}
__attribute__((noinline)) void fn_0056e88d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e88d MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e890 ADD ESP,0x8 */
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
    {   /* 0056e893 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e895u; recomp_jump(c, 0x56e8f0u); return; }  /* 0056e895 JE 0x56e8f0 */
    c->eip = 0x56e895u; recomp_jump(c, 0x56e897u); return;
}
__attribute__((noinline)) void fn_0056e897(X86 *RECOMP_CTX c) {
    {   /* 0056e897 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e899 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e89b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e8a0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e89bu; recomp_jump(c, 0x56e8a0u); return;
}
__attribute__((noinline)) void fn_0056e8a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e8a0 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e8a3 ADD ESP,0x8 */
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
    {   /* 0056e8a6 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e8ab MOV ECX,EAX */
    {   /* 0056e8ad CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e8b2u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e8adu; recomp_jump(c, 0x56e8b2u); return;
}
__attribute__((noinline)) void fn_0056e8b2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e8b2 FLD float ptr [0x9f5b50] */
    {   /* 0056e8b8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e8ba FNSTSW AX */
    {   /* 0056e8bc TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e8bfu; recomp_jump(c, 0x56e8f0u); return; }  /* 0056e8bf JP 0x56e8f0 */
    c->eip = 0x56e8bfu; recomp_jump(c, 0x56e8c1u); return;
}
__attribute__((noinline)) void fn_0056e8c1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0056e8c1 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 0056e8c5 LEA ECX,dword ptr [ESP] */
    {   /* 0056e8c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0056e8c9 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0056e8cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0056e8ce MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x24u);  /* 0056e8d2 LEA EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0056e8d6 MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0056e8da MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0056e8de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0056e8df MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0056e8e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e8e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e8e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e8e6 CALL 0x596850 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e8ebu);
        recomp_call(c, 0x596850u);
    }
    c->eip = 0x56e8e6u; recomp_jump(c, 0x56e8ebu); return;
}
__attribute__((noinline)) void fn_0056e8eb(X86 *RECOMP_CTX c) {
    {   /* 0056e8eb ADD ESP,0x18 */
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
    {   /* 0056e8ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e8ef RET */
}
__attribute__((noinline)) void fn_0056e8f0(X86 *RECOMP_CTX c) {
    {   /* 0056e8f0 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056e8f2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e8f3 RET */
}
__attribute__((noinline)) void fn_0056e900(X86 *RECOMP_CTX c) {
    c->eip = 0x56e900u; recomp_jump(c, 0x596d70u); return;  /* 0056e900 JMP 0x596d70 */
}
__attribute__((noinline)) void fn_0056e910(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae29dcu);  /* 0056e910 MOV EAX,dword ptr [0xae29dc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e915 RET */
}
__attribute__((noinline)) void fn_0056e920(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae29d8u);  /* 0056e920 MOV EAX,dword ptr [0xae29d8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e925 RET */
}
__attribute__((noinline)) void fn_0056e930(X86 *RECOMP_CTX c) {
    {   /* 0056e930 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e932 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e934 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e939u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e934u; recomp_jump(c, 0x56e939u); return;
}
__attribute__((noinline)) void fn_0056e939(X86 *RECOMP_CTX c) {
    {   /* 0056e939 ADD ESP,0x8 */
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
    {   /* 0056e93c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e93eu; recomp_jump(c, 0x56e9d0u); return; }  /* 0056e93e JE 0x56e9d0 */
    c->eip = 0x56e93eu; recomp_jump(c, 0x56e944u); return;
}
__attribute__((noinline)) void fn_0056e944(X86 *RECOMP_CTX c) {
    {   /* 0056e944 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e946 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e948 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e94du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e948u; recomp_jump(c, 0x56e94du); return;
}
__attribute__((noinline)) void fn_0056e94d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e94d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056e950 ADD ESP,0x8 */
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
    {   /* 0056e953 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e955u; recomp_jump(c, 0x56e9d0u); return; }  /* 0056e955 JE 0x56e9d0 */
    c->eip = 0x56e955u; recomp_jump(c, 0x56e957u); return;
}
__attribute__((noinline)) void fn_0056e957(X86 *RECOMP_CTX c) {
    {   /* 0056e957 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e959 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e95b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e960u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e95bu; recomp_jump(c, 0x56e960u); return;
}
__attribute__((noinline)) void fn_0056e960(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056e960 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056e963 ADD ESP,0x8 */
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
    {   /* 0056e966 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e968u; recomp_jump(c, 0x56e9d0u); return; }  /* 0056e968 JE 0x56e9d0 */
    c->eip = 0x56e968u; recomp_jump(c, 0x56e96au); return;
}
__attribute__((noinline)) void fn_0056e96a(X86 *RECOMP_CTX c) {
    {   /* 0056e96a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e96c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e96e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e973u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e96eu; recomp_jump(c, 0x56e973u); return;
}
__attribute__((noinline)) void fn_0056e973(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056e973 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056e976 ADD ESP,0x8 */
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
    {   /* 0056e979 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e97e MOV ECX,EAX */
    {   /* 0056e980 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e985u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56e980u; recomp_jump(c, 0x56e985u); return;
}
__attribute__((noinline)) void fn_0056e985(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056e985 FLD float ptr [0x9f5b50] */
    {   /* 0056e98b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056e98d FNSTSW AX */
    {   /* 0056e98f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56e992u; recomp_jump(c, 0x56e9d0u); return; }  /* 0056e992 JP 0x56e9d0 */
    c->eip = 0x56e992u; recomp_jump(c, 0x56e994u); return;
}
__attribute__((noinline)) void fn_0056e994(X86 *RECOMP_CTX c) {
    {   /* 0056e994 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e996 PUSH 0xabe890 */
        uint32_t v_ = 0xabe890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e99b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e9a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e9a2 PUSH 0x3f4 */
        uint32_t v_ = 0x3f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e9a7 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e9acu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56e9a7u; recomp_jump(c, 0x56e9acu); return;
}
__attribute__((noinline)) void fn_0056e9ac(X86 *RECOMP_CTX c) {
    {   /* 0056e9ac ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056e9af MOV ECX,EAX */
    {   /* 0056e9b1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e9b6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56e9b1u; recomp_jump(c, 0x56e9b6u); return;
}
__attribute__((noinline)) void fn_0056e9b6(X86 *RECOMP_CTX c) {
    {   /* 0056e9b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e9b7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56e9bcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56e9b7u; recomp_jump(c, 0x56e9bcu); return;
}
__attribute__((noinline)) void fn_0056e9bc(X86 *RECOMP_CTX c) {
    {   /* 0056e9bc ADD ESP,0x14 */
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
    {   /* 0056e9bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e9c1u; recomp_jump(c, 0x56e9cbu); return; }  /* 0056e9c1 JE 0x56e9cb */
    c->eip = 0x56e9c1u; recomp_jump(c, 0x56e9c3u); return;
}
__attribute__((noinline)) void fn_0056e9c3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0056e9c3 MOV EDX,dword ptr [EAX] */
    {   /* 0056e9c5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056e9c7 MOV ECX,EAX */
    {   /* 0056e9c9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x56e9cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56e9c9u; recomp_jump(c, 0x56e9cbu); return;
}
__attribute__((noinline)) void fn_0056e9cb(X86 *RECOMP_CTX c) {
    c->eip = 0x56e9cbu; recomp_jump(c, 0x5c77b0u); return;  /* 0056e9cb JMP 0x5c77b0 */
}
__attribute__((noinline)) void fn_0056e9d0(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056e9d0 RET */
}
__attribute__((noinline)) void fn_0056e9e0(X86 *RECOMP_CTX c) {
    {   /* 0056e9e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e9e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e9e4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e9e9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e9e4u; recomp_jump(c, 0x56e9e9u); return;
}
__attribute__((noinline)) void fn_0056e9e9(X86 *RECOMP_CTX c) {
    {   /* 0056e9e9 ADD ESP,0x8 */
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
    {   /* 0056e9ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56e9eeu; recomp_jump(c, 0x56ea78u); return; }  /* 0056e9ee JE 0x56ea78 */
    c->eip = 0x56e9eeu; recomp_jump(c, 0x56e9f4u); return;
}
__attribute__((noinline)) void fn_0056e9f4(X86 *RECOMP_CTX c) {
    {   /* 0056e9f4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e9f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056e9f8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56e9fdu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56e9f8u; recomp_jump(c, 0x56e9fdu); return;
}
__attribute__((noinline)) void fn_0056e9fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056e9fd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056ea00 ADD ESP,0x8 */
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
    {   /* 0056ea03 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ea05u; recomp_jump(c, 0x56ea78u); return; }  /* 0056ea05 JE 0x56ea78 */
    c->eip = 0x56ea05u; recomp_jump(c, 0x56ea07u); return;
}
__attribute__((noinline)) void fn_0056ea07(X86 *RECOMP_CTX c) {
    {   /* 0056ea07 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea09 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea0b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ea10u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ea0bu; recomp_jump(c, 0x56ea10u); return;
}
__attribute__((noinline)) void fn_0056ea10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056ea10 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056ea13 ADD ESP,0x8 */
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
    {   /* 0056ea16 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ea18u; recomp_jump(c, 0x56ea78u); return; }  /* 0056ea18 JE 0x56ea78 */
    c->eip = 0x56ea18u; recomp_jump(c, 0x56ea1au); return;
}
__attribute__((noinline)) void fn_0056ea1a(X86 *RECOMP_CTX c) {
    {   /* 0056ea1a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea1c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea1e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ea23u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ea1eu; recomp_jump(c, 0x56ea23u); return;
}
__attribute__((noinline)) void fn_0056ea23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056ea23 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056ea26 ADD ESP,0x8 */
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
    {   /* 0056ea29 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ea2e MOV ECX,EAX */
    {   /* 0056ea30 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ea35u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56ea30u; recomp_jump(c, 0x56ea35u); return;
}
__attribute__((noinline)) void fn_0056ea35(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ea35 FLD float ptr [0x9f5b50] */
    {   /* 0056ea3b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056ea3d FNSTSW AX */
    {   /* 0056ea3f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56ea42u; recomp_jump(c, 0x56ea78u); return; }  /* 0056ea42 JP 0x56ea78 */
    c->eip = 0x56ea42u; recomp_jump(c, 0x56ea44u); return;
}
__attribute__((noinline)) void fn_0056ea44(X86 *RECOMP_CTX c) {
    {   /* 0056ea44 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea46 PUSH 0xabe890 */
        uint32_t v_ = 0xabe890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea4b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea52 PUSH 0x3f4 */
        uint32_t v_ = 0x3f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea57 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ea5cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56ea57u; recomp_jump(c, 0x56ea5cu); return;
}
__attribute__((noinline)) void fn_0056ea5c(X86 *RECOMP_CTX c) {
    {   /* 0056ea5c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056ea5f MOV ECX,EAX */
    {   /* 0056ea61 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ea66u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56ea61u; recomp_jump(c, 0x56ea66u); return;
}
__attribute__((noinline)) void fn_0056ea66(X86 *RECOMP_CTX c) {
    {   /* 0056ea66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea67 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56ea6cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56ea67u; recomp_jump(c, 0x56ea6cu); return;
}
__attribute__((noinline)) void fn_0056ea6c(X86 *RECOMP_CTX c) {
    {   /* 0056ea6c ADD ESP,0x14 */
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
    {   /* 0056ea6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ea71u; recomp_jump(c, 0x56ea78u); return; }  /* 0056ea71 JE 0x56ea78 */
    c->eip = 0x56ea71u; recomp_jump(c, 0x56ea73u); return;
}
__attribute__((noinline)) void fn_0056ea73(X86 *RECOMP_CTX c) {
    c->eip = 0x56ea73u; recomp_jump(c, 0x5c7330u); return;  /* 0056ea73 JMP 0x5c7330 */
}
__attribute__((noinline)) void fn_0056ea78(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056ea78 RET */
}
__attribute__((noinline)) void fn_0056ea80(X86 *RECOMP_CTX c) {
    {   /* 0056ea80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea84 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ea89u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ea84u; recomp_jump(c, 0x56ea89u); return;
}
__attribute__((noinline)) void fn_0056ea89(X86 *RECOMP_CTX c) {
    {   /* 0056ea89 ADD ESP,0x8 */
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
    {   /* 0056ea8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ea8eu; recomp_jump(c, 0x56eb18u); return; }  /* 0056ea8e JE 0x56eb18 */
    c->eip = 0x56ea8eu; recomp_jump(c, 0x56ea94u); return;
}
__attribute__((noinline)) void fn_0056ea94(X86 *RECOMP_CTX c) {
    {   /* 0056ea94 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea96 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ea98 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ea9du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ea98u; recomp_jump(c, 0x56ea9du); return;
}
__attribute__((noinline)) void fn_0056ea9d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056ea9d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056eaa0 ADD ESP,0x8 */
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
    {   /* 0056eaa3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eaa5u; recomp_jump(c, 0x56eb18u); return; }  /* 0056eaa5 JE 0x56eb18 */
    c->eip = 0x56eaa5u; recomp_jump(c, 0x56eaa7u); return;
}
__attribute__((noinline)) void fn_0056eaa7(X86 *RECOMP_CTX c) {
    {   /* 0056eaa7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eaa9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eaab CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eab0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56eaabu; recomp_jump(c, 0x56eab0u); return;
}
__attribute__((noinline)) void fn_0056eab0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056eab0 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056eab3 ADD ESP,0x8 */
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
    {   /* 0056eab6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eab8u; recomp_jump(c, 0x56eb18u); return; }  /* 0056eab8 JE 0x56eb18 */
    c->eip = 0x56eab8u; recomp_jump(c, 0x56eabau); return;
}
__attribute__((noinline)) void fn_0056eaba(X86 *RECOMP_CTX c) {
    {   /* 0056eaba PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eabc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eabe CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eac3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56eabeu; recomp_jump(c, 0x56eac3u); return;
}
__attribute__((noinline)) void fn_0056eac3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056eac3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056eac6 ADD ESP,0x8 */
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
    {   /* 0056eac9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056eace MOV ECX,EAX */
    {   /* 0056ead0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ead5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56ead0u; recomp_jump(c, 0x56ead5u); return;
}
__attribute__((noinline)) void fn_0056ead5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ead5 FLD float ptr [0x9f5b50] */
    {   /* 0056eadb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056eadd FNSTSW AX */
    {   /* 0056eadf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56eae2u; recomp_jump(c, 0x56eb18u); return; }  /* 0056eae2 JP 0x56eb18 */
    c->eip = 0x56eae2u; recomp_jump(c, 0x56eae4u); return;
}
__attribute__((noinline)) void fn_0056eae4(X86 *RECOMP_CTX c) {
    {   /* 0056eae4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eae6 PUSH 0xabe8ac */
        uint32_t v_ = 0xabe8acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eaeb PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eaf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eaf2 PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eaf7 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eafcu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56eaf7u; recomp_jump(c, 0x56eafcu); return;
}
__attribute__((noinline)) void fn_0056eafc(X86 *RECOMP_CTX c) {
    {   /* 0056eafc ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056eaff MOV ECX,EAX */
    {   /* 0056eb01 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eb06u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56eb01u; recomp_jump(c, 0x56eb06u); return;
}
__attribute__((noinline)) void fn_0056eb06(X86 *RECOMP_CTX c) {
    {   /* 0056eb06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb07 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56eb0cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56eb07u; recomp_jump(c, 0x56eb0cu); return;
}
__attribute__((noinline)) void fn_0056eb0c(X86 *RECOMP_CTX c) {
    {   /* 0056eb0c ADD ESP,0x14 */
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
    {   /* 0056eb0f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56eb11u; recomp_jump(c, 0x56eb18u); return; }  /* 0056eb11 JNE 0x56eb18 */
    c->eip = 0x56eb11u; recomp_jump(c, 0x56eb13u); return;
}
__attribute__((noinline)) void fn_0056eb13(X86 *RECOMP_CTX c) {
    c->eip = 0x56eb13u; recomp_jump(c, 0x5af400u); return;  /* 0056eb13 JMP 0x5af400 */
}
__attribute__((noinline)) void fn_0056eb18(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056eb18 RET */
}
__attribute__((noinline)) void fn_0056eb20(X86 *RECOMP_CTX c) {
    {   /* 0056eb20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb24 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eb29u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56eb24u; recomp_jump(c, 0x56eb29u); return;
}
__attribute__((noinline)) void fn_0056eb29(X86 *RECOMP_CTX c) {
    {   /* 0056eb29 ADD ESP,0x8 */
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
    {   /* 0056eb2c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eb2eu; recomp_jump(c, 0x56ebb8u); return; }  /* 0056eb2e JE 0x56ebb8 */
    c->eip = 0x56eb2eu; recomp_jump(c, 0x56eb34u); return;
}
__attribute__((noinline)) void fn_0056eb34(X86 *RECOMP_CTX c) {
    {   /* 0056eb34 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb38 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eb3du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56eb38u; recomp_jump(c, 0x56eb3du); return;
}
__attribute__((noinline)) void fn_0056eb3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056eb3d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056eb40 ADD ESP,0x8 */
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
    {   /* 0056eb43 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eb45u; recomp_jump(c, 0x56ebb8u); return; }  /* 0056eb45 JE 0x56ebb8 */
    c->eip = 0x56eb45u; recomp_jump(c, 0x56eb47u); return;
}
__attribute__((noinline)) void fn_0056eb47(X86 *RECOMP_CTX c) {
    {   /* 0056eb47 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb49 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb4b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eb50u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56eb4bu; recomp_jump(c, 0x56eb50u); return;
}
__attribute__((noinline)) void fn_0056eb50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056eb50 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056eb53 ADD ESP,0x8 */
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
    {   /* 0056eb56 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eb58u; recomp_jump(c, 0x56ebb8u); return; }  /* 0056eb58 JE 0x56ebb8 */
    c->eip = 0x56eb58u; recomp_jump(c, 0x56eb5au); return;
}
__attribute__((noinline)) void fn_0056eb5a(X86 *RECOMP_CTX c) {
    {   /* 0056eb5a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb5c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb5e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eb63u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56eb5eu; recomp_jump(c, 0x56eb63u); return;
}
__attribute__((noinline)) void fn_0056eb63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056eb63 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056eb66 ADD ESP,0x8 */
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
    {   /* 0056eb69 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056eb6e MOV ECX,EAX */
    {   /* 0056eb70 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eb75u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56eb70u; recomp_jump(c, 0x56eb75u); return;
}
__attribute__((noinline)) void fn_0056eb75(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056eb75 FLD float ptr [0x9f5b50] */
    {   /* 0056eb7b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056eb7d FNSTSW AX */
    {   /* 0056eb7f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56eb82u; recomp_jump(c, 0x56ebb8u); return; }  /* 0056eb82 JP 0x56ebb8 */
    c->eip = 0x56eb82u; recomp_jump(c, 0x56eb84u); return;
}
__attribute__((noinline)) void fn_0056eb84(X86 *RECOMP_CTX c) {
    {   /* 0056eb84 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb86 PUSH 0xabe8ac */
        uint32_t v_ = 0xabe8acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb8b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb92 PUSH 0x3f5 */
        uint32_t v_ = 0x3f5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eb97 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eb9cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56eb97u; recomp_jump(c, 0x56eb9cu); return;
}
__attribute__((noinline)) void fn_0056eb9c(X86 *RECOMP_CTX c) {
    {   /* 0056eb9c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056eb9f MOV ECX,EAX */
    {   /* 0056eba1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eba6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56eba1u; recomp_jump(c, 0x56eba6u); return;
}
__attribute__((noinline)) void fn_0056eba6(X86 *RECOMP_CTX c) {
    {   /* 0056eba6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eba7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56ebacu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56eba7u; recomp_jump(c, 0x56ebacu); return;
}
__attribute__((noinline)) void fn_0056ebac(X86 *RECOMP_CTX c) {
    {   /* 0056ebac ADD ESP,0x14 */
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
    {   /* 0056ebaf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56ebb1u; recomp_jump(c, 0x56ebb8u); return; }  /* 0056ebb1 JNE 0x56ebb8 */
    c->eip = 0x56ebb1u; recomp_jump(c, 0x56ebb3u); return;
}
__attribute__((noinline)) void fn_0056ebb3(X86 *RECOMP_CTX c) {
    c->eip = 0x56ebb3u; recomp_jump(c, 0x5af110u); return;  /* 0056ebb3 JMP 0x5af110 */
}
__attribute__((noinline)) void fn_0056ebb8(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056ebb8 RET */
}
__attribute__((noinline)) void fn_0056ebc0(X86 *RECOMP_CTX c) {
    {   /* 0056ebc0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ebc2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ebc4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ebc9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ebc4u; recomp_jump(c, 0x56ebc9u); return;
}
__attribute__((noinline)) void fn_0056ebc9(X86 *RECOMP_CTX c) {
    {   /* 0056ebc9 ADD ESP,0x8 */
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
    {   /* 0056ebcc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ebceu; recomp_jump(c, 0x56ec60u); return; }  /* 0056ebce JE 0x56ec60 */
    c->eip = 0x56ebceu; recomp_jump(c, 0x56ebd4u); return;
}
__attribute__((noinline)) void fn_0056ebd4(X86 *RECOMP_CTX c) {
    {   /* 0056ebd4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ebd6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ebd8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ebddu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ebd8u; recomp_jump(c, 0x56ebddu); return;
}
__attribute__((noinline)) void fn_0056ebdd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056ebdd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056ebe0 ADD ESP,0x8 */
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
    {   /* 0056ebe3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ebe5u; recomp_jump(c, 0x56ec60u); return; }  /* 0056ebe5 JE 0x56ec60 */
    c->eip = 0x56ebe5u; recomp_jump(c, 0x56ebe7u); return;
}
__attribute__((noinline)) void fn_0056ebe7(X86 *RECOMP_CTX c) {
    {   /* 0056ebe7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ebe9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ebeb CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ebf0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ebebu; recomp_jump(c, 0x56ebf0u); return;
}
__attribute__((noinline)) void fn_0056ebf0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056ebf0 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056ebf3 ADD ESP,0x8 */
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
    {   /* 0056ebf6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ebf8u; recomp_jump(c, 0x56ec60u); return; }  /* 0056ebf8 JE 0x56ec60 */
    c->eip = 0x56ebf8u; recomp_jump(c, 0x56ebfau); return;
}
__attribute__((noinline)) void fn_0056ebfa(X86 *RECOMP_CTX c) {
    {   /* 0056ebfa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ebfc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ebfe CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ec03u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ebfeu; recomp_jump(c, 0x56ec03u); return;
}
__attribute__((noinline)) void fn_0056ec03(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056ec03 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056ec06 ADD ESP,0x8 */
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
    {   /* 0056ec09 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ec0e MOV ECX,EAX */
    {   /* 0056ec10 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ec15u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56ec10u; recomp_jump(c, 0x56ec15u); return;
}
__attribute__((noinline)) void fn_0056ec15(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ec15 FLD float ptr [0x9f5b50] */
    {   /* 0056ec1b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056ec1d FNSTSW AX */
    {   /* 0056ec1f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56ec22u; recomp_jump(c, 0x56ec60u); return; }  /* 0056ec22 JP 0x56ec60 */
    c->eip = 0x56ec22u; recomp_jump(c, 0x56ec24u); return;
}
__attribute__((noinline)) void fn_0056ec24(X86 *RECOMP_CTX c) {
    {   /* 0056ec24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec26 PUSH 0xabe8c4 */
        uint32_t v_ = 0xabe8c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec2b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec32 PUSH 0x3f6 */
        uint32_t v_ = 0x3f6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec37 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ec3cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56ec37u; recomp_jump(c, 0x56ec3cu); return;
}
__attribute__((noinline)) void fn_0056ec3c(X86 *RECOMP_CTX c) {
    {   /* 0056ec3c ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056ec3f MOV ECX,EAX */
    {   /* 0056ec41 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ec46u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56ec41u; recomp_jump(c, 0x56ec46u); return;
}
__attribute__((noinline)) void fn_0056ec46(X86 *RECOMP_CTX c) {
    {   /* 0056ec46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec47 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56ec4cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56ec47u; recomp_jump(c, 0x56ec4cu); return;
}
__attribute__((noinline)) void fn_0056ec4c(X86 *RECOMP_CTX c) {
    {   /* 0056ec4c ADD ESP,0x14 */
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
    {   /* 0056ec4f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ec51u; recomp_jump(c, 0x56ec5bu); return; }  /* 0056ec51 JE 0x56ec5b */
    c->eip = 0x56ec51u; recomp_jump(c, 0x56ec53u); return;
}
__attribute__((noinline)) void fn_0056ec53(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0056ec53 MOV EDX,dword ptr [EAX] */
    {   /* 0056ec55 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ec57 MOV ECX,EAX */
    {   /* 0056ec59 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x56ec5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56ec59u; recomp_jump(c, 0x56ec5bu); return;
}
__attribute__((noinline)) void fn_0056ec5b(X86 *RECOMP_CTX c) {
    c->eip = 0x56ec5bu; recomp_jump(c, 0x5a1dd0u); return;  /* 0056ec5b JMP 0x5a1dd0 */
}
__attribute__((noinline)) void fn_0056ec60(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056ec60 RET */
}
__attribute__((noinline)) void fn_0056ec70(X86 *RECOMP_CTX c) {
    {   /* 0056ec70 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec72 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec74 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ec79u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ec74u; recomp_jump(c, 0x56ec79u); return;
}
__attribute__((noinline)) void fn_0056ec79(X86 *RECOMP_CTX c) {
    {   /* 0056ec79 ADD ESP,0x8 */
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
    {   /* 0056ec7c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ec7eu; recomp_jump(c, 0x56ed10u); return; }  /* 0056ec7e JE 0x56ed10 */
    c->eip = 0x56ec7eu; recomp_jump(c, 0x56ec84u); return;
}
__attribute__((noinline)) void fn_0056ec84(X86 *RECOMP_CTX c) {
    {   /* 0056ec84 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec86 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec88 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ec8du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ec88u; recomp_jump(c, 0x56ec8du); return;
}
__attribute__((noinline)) void fn_0056ec8d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056ec8d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056ec90 ADD ESP,0x8 */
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
    {   /* 0056ec93 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ec95u; recomp_jump(c, 0x56ed10u); return; }  /* 0056ec95 JE 0x56ed10 */
    c->eip = 0x56ec95u; recomp_jump(c, 0x56ec97u); return;
}
__attribute__((noinline)) void fn_0056ec97(X86 *RECOMP_CTX c) {
    {   /* 0056ec97 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ec9b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eca0u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ec9bu; recomp_jump(c, 0x56eca0u); return;
}
__attribute__((noinline)) void fn_0056eca0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056eca0 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056eca3 ADD ESP,0x8 */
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
    {   /* 0056eca6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eca8u; recomp_jump(c, 0x56ed10u); return; }  /* 0056eca8 JE 0x56ed10 */
    c->eip = 0x56eca8u; recomp_jump(c, 0x56ecaau); return;
}
__attribute__((noinline)) void fn_0056ecaa(X86 *RECOMP_CTX c) {
    {   /* 0056ecaa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ecac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ecae CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ecb3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ecaeu; recomp_jump(c, 0x56ecb3u); return;
}
__attribute__((noinline)) void fn_0056ecb3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056ecb3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056ecb6 ADD ESP,0x8 */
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
    {   /* 0056ecb9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ecbe MOV ECX,EAX */
    {   /* 0056ecc0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ecc5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56ecc0u; recomp_jump(c, 0x56ecc5u); return;
}
__attribute__((noinline)) void fn_0056ecc5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ecc5 FLD float ptr [0x9f5b50] */
    {   /* 0056eccb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056eccd FNSTSW AX */
    {   /* 0056eccf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56ecd2u; recomp_jump(c, 0x56ed10u); return; }  /* 0056ecd2 JP 0x56ed10 */
    c->eip = 0x56ecd2u; recomp_jump(c, 0x56ecd4u); return;
}
__attribute__((noinline)) void fn_0056ecd4(X86 *RECOMP_CTX c) {
    {   /* 0056ecd4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ecd6 PUSH 0xabe8e0 */
        uint32_t v_ = 0xabe8e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ecdb PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ece0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ece2 PUSH 0x402 */
        uint32_t v_ = 0x402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ece7 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ececu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56ece7u; recomp_jump(c, 0x56ececu); return;
}
__attribute__((noinline)) void fn_0056ecec(X86 *RECOMP_CTX c) {
    {   /* 0056ecec ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056ecef MOV ECX,EAX */
    {   /* 0056ecf1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ecf6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56ecf1u; recomp_jump(c, 0x56ecf6u); return;
}
__attribute__((noinline)) void fn_0056ecf6(X86 *RECOMP_CTX c) {
    {   /* 0056ecf6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ecf7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56ecfcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56ecf7u; recomp_jump(c, 0x56ecfcu); return;
}
__attribute__((noinline)) void fn_0056ecfc(X86 *RECOMP_CTX c) {
    {   /* 0056ecfc ADD ESP,0x14 */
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
    {   /* 0056ecff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ed01u; recomp_jump(c, 0x56ed0bu); return; }  /* 0056ed01 JE 0x56ed0b */
    c->eip = 0x56ed01u; recomp_jump(c, 0x56ed03u); return;
}
__attribute__((noinline)) void fn_0056ed03(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0056ed03 MOV EDX,dword ptr [EAX] */
    {   /* 0056ed05 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ed07 MOV ECX,EAX */
    {   /* 0056ed09 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x56ed0bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56ed09u; recomp_jump(c, 0x56ed0bu); return;
}
__attribute__((noinline)) void fn_0056ed0b(X86 *RECOMP_CTX c) {
    c->eip = 0x56ed0bu; recomp_jump(c, 0x5891d0u); return;  /* 0056ed0b JMP 0x5891d0 */
}
__attribute__((noinline)) void fn_0056ed10(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056ed10 RET */
}
__attribute__((noinline)) void fn_0056ed20(X86 *RECOMP_CTX c) {
    {   /* 0056ed20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ed22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ed24 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ed29u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ed24u; recomp_jump(c, 0x56ed29u); return;
}
__attribute__((noinline)) void fn_0056ed29(X86 *RECOMP_CTX c) {
    {   /* 0056ed29 ADD ESP,0x8 */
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
    {   /* 0056ed2c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ed2eu; recomp_jump(c, 0x56ee1du); return; }  /* 0056ed2e JE 0x56ee1d */
    c->eip = 0x56ed2eu; recomp_jump(c, 0x56ed34u); return;
}
__attribute__((noinline)) void fn_0056ed34(X86 *RECOMP_CTX c) {
    {   /* 0056ed34 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ed36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ed38 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ed3du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ed38u; recomp_jump(c, 0x56ed3du); return;
}
__attribute__((noinline)) void fn_0056ed3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056ed3d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056ed40 ADD ESP,0x8 */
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
    {   /* 0056ed43 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ed45u; recomp_jump(c, 0x56ee1du); return; }  /* 0056ed45 JE 0x56ee1d */
    c->eip = 0x56ed45u; recomp_jump(c, 0x56ed4bu); return;
}
__attribute__((noinline)) void fn_0056ed4b(X86 *RECOMP_CTX c) {
    {   /* 0056ed4b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ed4d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ed4f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ed54u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ed4fu; recomp_jump(c, 0x56ed54u); return;
}
__attribute__((noinline)) void fn_0056ed54(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056ed54 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056ed57 ADD ESP,0x8 */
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
    {   /* 0056ed5a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ed5cu; recomp_jump(c, 0x56ee1du); return; }  /* 0056ed5c JE 0x56ee1d */
    c->eip = 0x56ed5cu; recomp_jump(c, 0x56ed62u); return;
}
__attribute__((noinline)) void fn_0056ed62(X86 *RECOMP_CTX c) {
    {   /* 0056ed62 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ed64 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ed66 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ed6bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ed66u; recomp_jump(c, 0x56ed6bu); return;
}
__attribute__((noinline)) void fn_0056ed6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056ed6b MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056ed6e ADD ESP,0x8 */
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
    {   /* 0056ed71 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ed76 MOV ECX,EAX */
    {   /* 0056ed78 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ed7du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56ed78u; recomp_jump(c, 0x56ed7du); return;
}
__attribute__((noinline)) void fn_0056ed7d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ed7d FLD float ptr [0x9f5b50] */
    {   /* 0056ed83 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056ed85 FNSTSW AX */
    {   /* 0056ed87 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56ed8au; recomp_jump(c, 0x56ee1du); return; }  /* 0056ed8a JP 0x56ee1d */
    c->eip = 0x56ed8au; recomp_jump(c, 0x56ed90u); return;
}
__attribute__((noinline)) void fn_0056ed90(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0056ed90 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0056ed96 ADD ECX,0x68 */
        uint32_t a_ = c->r[1], b_ = 0x68u;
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
    {   /* 0056ed99 CALL 0x68a8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ed9eu);
        recomp_call(c, 0x68a8f0u);
    }
    c->eip = 0x56ed99u; recomp_jump(c, 0x56ed9eu); return;
}
__attribute__((noinline)) void fn_0056ed9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0056ed9e MOV ECX,dword ptr [0xad51d4] */
    {   /* 0056eda4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eda6 ADD ECX,0x68 */
        uint32_t a_ = c->r[1], b_ = 0x68u;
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
    {   /* 0056eda9 CALL 0x68a990 */
        c->r[4] -= 4; wr32(c->r[4], 0x56edaeu);
        recomp_call(c, 0x68a990u);
    }
    c->eip = 0x56eda9u; recomp_jump(c, 0x56edaeu); return;
}
__attribute__((noinline)) void fn_0056edae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0056edae MOV EAX,dword ptr [0xad51d4] */
    {   /* 0056edb3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0056edb4 MOV ECX,0xae4c60 */
    {   /* 0056edb9 CALL 0x663800 */
        c->r[4] -= 4; wr32(c->r[4], 0x56edbeu);
        recomp_call(c, 0x663800u);
    }
    c->eip = 0x56edb9u; recomp_jump(c, 0x56edbeu); return;
}
__attribute__((noinline)) void fn_0056edbe(X86 *RECOMP_CTX c) {
    {   /* 0056edbe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0056edc0 MOV ECX,0xae4c60 */
    {   /* 0056edc5 CALL 0x664ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56edcau);
        recomp_call(c, 0x664ec0u);
    }
    c->eip = 0x56edc5u; recomp_jump(c, 0x56edcau); return;
}
__attribute__((noinline)) void fn_0056edca(X86 *RECOMP_CTX c) {
    {   /* 0056edca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056edcc PUSH 0xabe8f8 */
        uint32_t v_ = 0xabe8f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056edd1 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056edd6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056edd8 PUSH 0x40c */
        uint32_t v_ = 0x40cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb52a24u, (uint32_t)(0x0u));  /* 0056eddd MOV dword ptr [0xb52a24],0x0 */
    wr32(0xb52a20u, (uint32_t)(0x0u));  /* 0056ede7 MOV dword ptr [0xb52a20],0x0 */
    {   /* 0056edf1 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56edf6u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56edf1u; recomp_jump(c, 0x56edf6u); return;
}
__attribute__((noinline)) void fn_0056edf6(X86 *RECOMP_CTX c) {
    {   /* 0056edf6 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056edf9 MOV ECX,EAX */
    {   /* 0056edfb CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee00u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56edfbu; recomp_jump(c, 0x56ee00u); return;
}
__attribute__((noinline)) void fn_0056ee00(X86 *RECOMP_CTX c) {
    {   /* 0056ee00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee01 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee06u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56ee01u; recomp_jump(c, 0x56ee06u); return;
}
__attribute__((noinline)) void fn_0056ee06(X86 *RECOMP_CTX c) {
    {   /* 0056ee06 ADD ESP,0x14 */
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
    {   /* 0056ee09 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ee0bu; recomp_jump(c, 0x56ee15u); return; }  /* 0056ee0b JE 0x56ee15 */
    c->eip = 0x56ee0bu; recomp_jump(c, 0x56ee0du); return;
}
__attribute__((noinline)) void fn_0056ee0d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0056ee0d MOV EDX,dword ptr [EAX] */
    {   /* 0056ee0f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ee11 MOV ECX,EAX */
    {   /* 0056ee13 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x56ee15u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56ee13u; recomp_jump(c, 0x56ee15u); return;
}
__attribute__((noinline)) void fn_0056ee15(X86 *RECOMP_CTX c) {
    {   /* 0056ee15 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee17 CALL 0x5bb5e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee1cu);
        recomp_call(c, 0x5bb5e0u);
    }
    c->eip = 0x56ee17u; recomp_jump(c, 0x56ee1cu); return;
}
__attribute__((noinline)) void fn_0056ee1c(X86 *RECOMP_CTX c) {
    {   /* 0056ee1c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x56ee1cu; recomp_jump(c, 0x56ee1du); return;
}
__attribute__((noinline)) void fn_0056ee1d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056ee1d RET */
}
__attribute__((noinline)) void fn_0056ee20(X86 *RECOMP_CTX c) {
    {   /* 0056ee20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee24 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee29u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ee24u; recomp_jump(c, 0x56ee29u); return;
}
__attribute__((noinline)) void fn_0056ee29(X86 *RECOMP_CTX c) {
    {   /* 0056ee29 ADD ESP,0x8 */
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
    {   /* 0056ee2c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ee2eu; recomp_jump(c, 0x56ee75u); return; }  /* 0056ee2e JE 0x56ee75 */
    c->eip = 0x56ee2eu; recomp_jump(c, 0x56ee30u); return;
}
__attribute__((noinline)) void fn_0056ee30(X86 *RECOMP_CTX c) {
    {   /* 0056ee30 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee32 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee34 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee39u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ee34u; recomp_jump(c, 0x56ee39u); return;
}
__attribute__((noinline)) void fn_0056ee39(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056ee39 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056ee3c ADD ESP,0x8 */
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
    {   /* 0056ee3f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ee41u; recomp_jump(c, 0x56ee75u); return; }  /* 0056ee41 JE 0x56ee75 */
    c->eip = 0x56ee41u; recomp_jump(c, 0x56ee43u); return;
}
__attribute__((noinline)) void fn_0056ee43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0056ee43 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0056ee47 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0056ee4b MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0056ee4f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee51 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0056ee57 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0056ee5b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0056ee5c MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0056ee60 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee62 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee63 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee65 CALL 0x565430 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee6au);
        recomp_call(c, 0x565430u);
    }
    c->eip = 0x56ee65u; recomp_jump(c, 0x56ee6au); return;
}
__attribute__((noinline)) void fn_0056ee6a(X86 *RECOMP_CTX c) {
    {   /* 0056ee6a ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0056ee6d MOV ECX,EAX */
    {   /* 0056ee6f CALL 0x565880 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee74u);
        recomp_call(c, 0x565880u);
    }
    c->eip = 0x56ee6fu; recomp_jump(c, 0x56ee74u); return;
}
__attribute__((noinline)) void fn_0056ee74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056ee74 RET */
}
__attribute__((noinline)) void fn_0056ee75(X86 *RECOMP_CTX c) {
    {   /* 0056ee75 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056ee77 RET */
}
__attribute__((noinline)) void fn_0056ee80(X86 *RECOMP_CTX c) {
    {   /* 0056ee80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee84 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee89u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ee84u; recomp_jump(c, 0x56ee89u); return;
}
__attribute__((noinline)) void fn_0056ee89(X86 *RECOMP_CTX c) {
    {   /* 0056ee89 ADD ESP,0x8 */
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
    {   /* 0056ee8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ee8eu; recomp_jump(c, 0x56eea8u); return; }  /* 0056ee8e JE 0x56eea8 */
    c->eip = 0x56ee8eu; recomp_jump(c, 0x56ee90u); return;
}
__attribute__((noinline)) void fn_0056ee90(X86 *RECOMP_CTX c) {
    {   /* 0056ee90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ee94 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ee99u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ee94u; recomp_jump(c, 0x56ee99u); return;
}
__attribute__((noinline)) void fn_0056ee99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056ee99 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056ee9c ADD ESP,0x8 */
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
    {   /* 0056ee9f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eea1u; recomp_jump(c, 0x56eea8u); return; }  /* 0056eea1 JE 0x56eea8 */
    c->eip = 0x56eea1u; recomp_jump(c, 0x56eea3u); return;
}
__attribute__((noinline)) void fn_0056eea3(X86 *RECOMP_CTX c) {
    c->eip = 0x56eea3u; recomp_jump(c, 0x59fdf0u); return;  /* 0056eea3 JMP 0x59fdf0 */
}
__attribute__((noinline)) void fn_0056eea8(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056eea8 RET */
}
__attribute__((noinline)) void fn_0056eeb0(X86 *RECOMP_CTX c) {
    {   /* 0056eeb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eeb2 CALL 0x59f8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eeb7u);
        recomp_call(c, 0x59f8e0u);
    }
    c->eip = 0x56eeb2u; recomp_jump(c, 0x56eeb7u); return;
}
__attribute__((noinline)) void fn_0056eeb7(X86 *RECOMP_CTX c) {
    {   /* 0056eeb7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056eeb8 RET */
}
__attribute__((noinline)) void fn_0056eec0(X86 *RECOMP_CTX c) {
    {   /* 0056eec0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eec2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eec4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eec9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56eec4u; recomp_jump(c, 0x56eec9u); return;
}
__attribute__((noinline)) void fn_0056eec9(X86 *RECOMP_CTX c) {
    {   /* 0056eec9 ADD ESP,0x8 */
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
    {   /* 0056eecc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eeceu; recomp_jump(c, 0x56efe4u); return; }  /* 0056eece JE 0x56efe4 */
    c->eip = 0x56eeceu; recomp_jump(c, 0x56eed4u); return;
}
__attribute__((noinline)) void fn_0056eed4(X86 *RECOMP_CTX c) {
    {   /* 0056eed4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eed6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eed8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56eeddu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56eed8u; recomp_jump(c, 0x56eeddu); return;
}
__attribute__((noinline)) void fn_0056eedd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056eedd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056eee0 ADD ESP,0x8 */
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
    {   /* 0056eee3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56eee5u; recomp_jump(c, 0x56efe4u); return; }  /* 0056eee5 JE 0x56efe4 */
    c->eip = 0x56eee5u; recomp_jump(c, 0x56eeebu); return;
}
__attribute__((noinline)) void fn_0056eeeb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0056eeeb MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0056eeef CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x56eef1u; recomp_jump(c, 0x56ef02u); return; }  /* 0056eef1 JL 0x56ef02 */
    c->eip = 0x56eef1u; recomp_jump(c, 0x56eef3u); return;
}
__attribute__((noinline)) void fn_0056eef3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0056eef3 MOVSX EAX,AL */
    {   /* 0056eef6 CMP EAX,0x5 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x56eef9u; recomp_jump(c, 0x56ef07u); return; }  /* 0056eef9 JLE 0x56ef07 */
    c->eip = 0x56eef9u; recomp_jump(c, 0x56eefbu); return;
}
__attribute__((noinline)) void fn_0056eefb(X86 *RECOMP_CTX c) {
    c->r[0] = 0x5u;  /* 0056eefb MOV EAX,0x5 */
    c->eip = 0x56ef00u; recomp_jump(c, 0x56ef07u); return;  /* 0056ef00 JMP 0x56ef07 */
}
__attribute__((noinline)) void fn_0056ef02(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056ef02 MOV EAX,0x1 */
    c->eip = 0x56ef02u; recomp_jump(c, 0x56ef07u); return;
}
__attribute__((noinline)) void fn_0056ef07(X86 *RECOMP_CTX c) {
    {   /* 0056ef07 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef08 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef0a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef0c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ef11u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ef0cu; recomp_jump(c, 0x56ef11u); return;
}
__attribute__((noinline)) void fn_0056ef11(X86 *RECOMP_CTX c) {
    {   /* 0056ef11 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056ef14 MOV ECX,EAX */
    {   /* 0056ef16 CALL 0x570500 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ef1bu);
        recomp_call(c, 0x570500u);
    }
    c->eip = 0x56ef16u; recomp_jump(c, 0x56ef1bu); return;
}
__attribute__((noinline)) void fn_0056ef1b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 0056ef1b MOV AL,byte ptr [ESP + 0x8] */
    {   /* 0056ef1f CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x56ef21u; recomp_jump(c, 0x56ef32u); return; }  /* 0056ef21 JL 0x56ef32 */
    c->eip = 0x56ef21u; recomp_jump(c, 0x56ef23u); return;
}
__attribute__((noinline)) void fn_0056ef23(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0056ef23 MOVSX EAX,AL */
    {   /* 0056ef26 CMP EAX,0x5 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x56ef29u; recomp_jump(c, 0x56ef37u); return; }  /* 0056ef29 JLE 0x56ef37 */
    c->eip = 0x56ef29u; recomp_jump(c, 0x56ef2bu); return;
}
__attribute__((noinline)) void fn_0056ef2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x5u;  /* 0056ef2b MOV EAX,0x5 */
    c->eip = 0x56ef30u; recomp_jump(c, 0x56ef37u); return;  /* 0056ef30 JMP 0x56ef37 */
}
__attribute__((noinline)) void fn_0056ef32(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056ef32 MOV EAX,0x1 */
    c->eip = 0x56ef32u; recomp_jump(c, 0x56ef37u); return;
}
__attribute__((noinline)) void fn_0056ef37(X86 *RECOMP_CTX c) {
    {   /* 0056ef37 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef38 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef3a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef3c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ef41u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ef3cu; recomp_jump(c, 0x56ef41u); return;
}
__attribute__((noinline)) void fn_0056ef41(X86 *RECOMP_CTX c) {
    {   /* 0056ef41 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056ef44 MOV ECX,EAX */
    {   /* 0056ef46 CALL 0x570540 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ef4bu);
        recomp_call(c, 0x570540u);
    }
    c->eip = 0x56ef46u; recomp_jump(c, 0x56ef4bu); return;
}
__attribute__((noinline)) void fn_0056ef4b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0056ef4b MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0056ef4f CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x56ef51u; recomp_jump(c, 0x56ef62u); return; }  /* 0056ef51 JL 0x56ef62 */
    c->eip = 0x56ef51u; recomp_jump(c, 0x56ef53u); return;
}
__attribute__((noinline)) void fn_0056ef53(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0056ef53 MOVSX EAX,AL */
    {   /* 0056ef56 CMP EAX,0x5 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x56ef59u; recomp_jump(c, 0x56ef67u); return; }  /* 0056ef59 JLE 0x56ef67 */
    c->eip = 0x56ef59u; recomp_jump(c, 0x56ef5bu); return;
}
__attribute__((noinline)) void fn_0056ef5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x5u;  /* 0056ef5b MOV EAX,0x5 */
    c->eip = 0x56ef60u; recomp_jump(c, 0x56ef67u); return;  /* 0056ef60 JMP 0x56ef67 */
}
__attribute__((noinline)) void fn_0056ef62(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056ef62 MOV EAX,0x1 */
    c->eip = 0x56ef62u; recomp_jump(c, 0x56ef67u); return;
}
__attribute__((noinline)) void fn_0056ef67(X86 *RECOMP_CTX c) {
    {   /* 0056ef67 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef68 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef6a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef6c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ef71u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ef6cu; recomp_jump(c, 0x56ef71u); return;
}
__attribute__((noinline)) void fn_0056ef71(X86 *RECOMP_CTX c) {
    {   /* 0056ef71 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056ef74 MOV ECX,EAX */
    {   /* 0056ef76 CALL 0x570580 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ef7bu);
        recomp_call(c, 0x570580u);
    }
    c->eip = 0x56ef76u; recomp_jump(c, 0x56ef7bu); return;
}
__attribute__((noinline)) void fn_0056ef7b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0056ef7b MOV AL,byte ptr [ESP + 0x10] */
    {   /* 0056ef7f CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x56ef81u; recomp_jump(c, 0x56ef92u); return; }  /* 0056ef81 JL 0x56ef92 */
    c->eip = 0x56ef81u; recomp_jump(c, 0x56ef83u); return;
}
__attribute__((noinline)) void fn_0056ef83(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0056ef83 MOVSX EAX,AL */
    {   /* 0056ef86 CMP EAX,0x5 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x56ef89u; recomp_jump(c, 0x56ef97u); return; }  /* 0056ef89 JLE 0x56ef97 */
    c->eip = 0x56ef89u; recomp_jump(c, 0x56ef8bu); return;
}
__attribute__((noinline)) void fn_0056ef8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x5u;  /* 0056ef8b MOV EAX,0x5 */
    c->eip = 0x56ef90u; recomp_jump(c, 0x56ef97u); return;  /* 0056ef90 JMP 0x56ef97 */
}
__attribute__((noinline)) void fn_0056ef92(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056ef92 MOV EAX,0x1 */
    c->eip = 0x56ef92u; recomp_jump(c, 0x56ef97u); return;
}
__attribute__((noinline)) void fn_0056ef97(X86 *RECOMP_CTX c) {
    {   /* 0056ef97 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef98 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ef9c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56efa1u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ef9cu; recomp_jump(c, 0x56efa1u); return;
}
__attribute__((noinline)) void fn_0056efa1(X86 *RECOMP_CTX c) {
    {   /* 0056efa1 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056efa4 MOV ECX,EAX */
    {   /* 0056efa6 CALL 0x5705c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56efabu);
        recomp_call(c, 0x5705c0u);
    }
    c->eip = 0x56efa6u; recomp_jump(c, 0x56efabu); return;
}
__attribute__((noinline)) void fn_0056efab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0056efab MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0056efaf CMP EAX,0x3eb */
        uint32_t a_ = c->r[0], b_ = 0x3ebu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56efb4u; recomp_jump(c, 0x56efd0u); return; }  /* 0056efb4 JE 0x56efd0 */
    c->eip = 0x56efb4u; recomp_jump(c, 0x56efb6u); return;
}
__attribute__((noinline)) void fn_0056efb6(X86 *RECOMP_CTX c) {
    {   /* 0056efb6 CMP EAX,0x3ea */
        uint32_t a_ = c->r[0], b_ = 0x3eau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56efbbu; recomp_jump(c, 0x56efd0u); return; }  /* 0056efbb JE 0x56efd0 */
    c->eip = 0x56efbbu; recomp_jump(c, 0x56efbdu); return;
}
__attribute__((noinline)) void fn_0056efbd(X86 *RECOMP_CTX c) {
    {   /* 0056efbd CMP EAX,0x3fe */
        uint32_t a_ = c->r[0], b_ = 0x3feu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56efc2u; recomp_jump(c, 0x56efd0u); return; }  /* 0056efc2 JE 0x56efd0 */
    c->eip = 0x56efc2u; recomp_jump(c, 0x56efc4u); return;
}
__attribute__((noinline)) void fn_0056efc4(X86 *RECOMP_CTX c) {
    {   /* 0056efc4 CMP EAX,0x3ff */
        uint32_t a_ = c->r[0], b_ = 0x3ffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56efc9u; recomp_jump(c, 0x56efd0u); return; }  /* 0056efc9 JE 0x56efd0 */
    c->eip = 0x56efc9u; recomp_jump(c, 0x56efcbu); return;
}
__attribute__((noinline)) void fn_0056efcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3ebu;  /* 0056efcb MOV EAX,0x3eb */
    c->eip = 0x56efcbu; recomp_jump(c, 0x56efd0u); return;
}
__attribute__((noinline)) void fn_0056efd0(X86 *RECOMP_CTX c) {
    {   /* 0056efd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056efd1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056efd3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056efd5 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56efdau);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56efd5u; recomp_jump(c, 0x56efdau); return;
}
__attribute__((noinline)) void fn_0056efda(X86 *RECOMP_CTX c) {
    {   /* 0056efda ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056efdd MOV ECX,EAX */
    {   /* 0056efdf CALL 0x570600 */
        c->r[4] -= 4; wr32(c->r[4], 0x56efe4u);
        recomp_call(c, 0x570600u);
    }
    c->eip = 0x56efdfu; recomp_jump(c, 0x56efe4u); return;
}
__attribute__((noinline)) void fn_0056efe4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056efe4 RET */
}
__attribute__((noinline)) void fn_0056eff0(X86 *RECOMP_CTX c) {
    {   /* 0056eff0 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056eff5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56effau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56eff5u; recomp_jump(c, 0x56effau); return;
}
__attribute__((noinline)) void fn_0056effa(X86 *RECOMP_CTX c) {
    {   /* 0056effa ADD ESP,0x4 */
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
    {   /* 0056effd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56efffu; recomp_jump(c, 0x56f006u); return; }  /* 0056efff JNE 0x56f006 */
    c->eip = 0x56efffu; recomp_jump(c, 0x56f001u); return;
}
__attribute__((noinline)) void fn_0056f001(X86 *RECOMP_CTX c) {
    c->eip = 0x56f001u; recomp_jump(c, 0x59fc20u); return;  /* 0056f001 JMP 0x59fc20 */
}
__attribute__((noinline)) void fn_0056f006(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f006 RET */
}
__attribute__((noinline)) void fn_0056f010(X86 *RECOMP_CTX c) {
    {   /* 0056f010 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f015 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f01au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f015u; recomp_jump(c, 0x56f01au); return;
}
__attribute__((noinline)) void fn_0056f01a(X86 *RECOMP_CTX c) {
    {   /* 0056f01a ADD ESP,0x4 */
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
    {   /* 0056f01d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f01fu; recomp_jump(c, 0x56f069u); return; }  /* 0056f01f JE 0x56f069 */
    c->eip = 0x56f01fu; recomp_jump(c, 0x56f021u); return;
}
__attribute__((noinline)) void fn_0056f021(X86 *RECOMP_CTX c) {
    {   /* 0056f021 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f022 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f024 PUSH 0xabe914 */
        uint32_t v_ = 0xabe914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f029 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f02e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056f030 MOV ECX,EAX */
    {   /* 0056f032 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f037u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f032u; recomp_jump(c, 0x56f037u); return;
}
__attribute__((noinline)) void fn_0056f037(X86 *RECOMP_CTX c) {
    {   /* 0056f037 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f038 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56f03du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56f038u; recomp_jump(c, 0x56f03du); return;
}
__attribute__((noinline)) void fn_0056f03d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f03d MOV ESI,EAX */
    {   /* 0056f03f ADD ESP,0x14 */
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
    {   /* 0056f042 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f044u; recomp_jump(c, 0x56f068u); return; }  /* 0056f044 JE 0x56f068 */
    c->eip = 0x56f044u; recomp_jump(c, 0x56f046u); return;
}
__attribute__((noinline)) void fn_0056f046(X86 *RECOMP_CTX c) {
    {   /* 0056f046 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f048 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f04d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f04f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f051 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f056u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f051u; recomp_jump(c, 0x56f056u); return;
}
__attribute__((noinline)) void fn_0056f056(X86 *RECOMP_CTX c) {
    {   /* 0056f056 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056f059 MOV ECX,EAX */
    {   /* 0056f05b CALL 0x5708e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f060u);
        recomp_call(c, 0x5708e0u);
    }
    c->eip = 0x56f05bu; recomp_jump(c, 0x56f060u); return;
}
__attribute__((noinline)) void fn_0056f060(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0056f060 MOV EAX,dword ptr [ESI] */
    {   /* 0056f062 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0056f064 MOV ECX,ESI */
    {   /* 0056f066 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x56f068u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56f066u; recomp_jump(c, 0x56f068u); return;
}
__attribute__((noinline)) void fn_0056f068(X86 *RECOMP_CTX c) {
    {   /* 0056f068 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x56f068u; recomp_jump(c, 0x56f069u); return;
}
__attribute__((noinline)) void fn_0056f069(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f069 RET */
}
__attribute__((noinline)) void fn_0056f070(X86 *RECOMP_CTX c) {
    {   /* 0056f070 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f075 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f07au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f075u; recomp_jump(c, 0x56f07au); return;
}
__attribute__((noinline)) void fn_0056f07a(X86 *RECOMP_CTX c) {
    {   /* 0056f07a ADD ESP,0x4 */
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
    {   /* 0056f07d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f07fu; recomp_jump(c, 0x56f0afu); return; }  /* 0056f07f JE 0x56f0af */
    c->eip = 0x56f07fu; recomp_jump(c, 0x56f081u); return;
}
__attribute__((noinline)) void fn_0056f081(X86 *RECOMP_CTX c) {
    {   /* 0056f081 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f083 PUSH 0xabe914 */
        uint32_t v_ = 0xabe914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f088 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f08d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056f08f MOV ECX,EAX */
    {   /* 0056f091 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f096u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f091u; recomp_jump(c, 0x56f096u); return;
}
__attribute__((noinline)) void fn_0056f096(X86 *RECOMP_CTX c) {
    {   /* 0056f096 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f097 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56f09cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56f097u; recomp_jump(c, 0x56f09cu); return;
}
__attribute__((noinline)) void fn_0056f09c(X86 *RECOMP_CTX c) {
    {   /* 0056f09c ADD ESP,0x14 */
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
    {   /* 0056f09f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f0a1u; recomp_jump(c, 0x56f0afu); return; }  /* 0056f0a1 JE 0x56f0af */
    c->eip = 0x56f0a1u; recomp_jump(c, 0x56f0a3u); return;
}
__attribute__((noinline)) void fn_0056f0a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0056f0a3 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0056f0a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056f0a8 MOV ECX,EAX */
    {   /* 0056f0aa CALL 0x59f120 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f0afu);
        recomp_call(c, 0x59f120u);
    }
    c->eip = 0x56f0aau; recomp_jump(c, 0x56f0afu); return;
}
__attribute__((noinline)) void fn_0056f0af(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f0af RET */
}
__attribute__((noinline)) void fn_0056f0b0(X86 *RECOMP_CTX c) {
    {   /* 0056f0b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f0b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f0b4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f0b9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f0b4u; recomp_jump(c, 0x56f0b9u); return;
}
__attribute__((noinline)) void fn_0056f0b9(X86 *RECOMP_CTX c) {
    {   /* 0056f0b9 ADD ESP,0x8 */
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
    {   /* 0056f0bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f0beu; recomp_jump(c, 0x56f108u); return; }  /* 0056f0be JE 0x56f108 */
    c->eip = 0x56f0beu; recomp_jump(c, 0x56f0c0u); return;
}
__attribute__((noinline)) void fn_0056f0c0(X86 *RECOMP_CTX c) {
    {   /* 0056f0c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f0c2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f0c4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f0c9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f0c4u; recomp_jump(c, 0x56f0c9u); return;
}
__attribute__((noinline)) void fn_0056f0c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f0c9 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f0cc ADD ESP,0x8 */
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
    {   /* 0056f0cf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f0d1u; recomp_jump(c, 0x56f108u); return; }  /* 0056f0d1 JE 0x56f108 */
    c->eip = 0x56f0d1u; recomp_jump(c, 0x56f0d3u); return;
}
__attribute__((noinline)) void fn_0056f0d3(X86 *RECOMP_CTX c) {
    {   /* 0056f0d3 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f0d8 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f0ddu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f0d8u; recomp_jump(c, 0x56f0ddu); return;
}
__attribute__((noinline)) void fn_0056f0dd(X86 *RECOMP_CTX c) {
    {   /* 0056f0dd ADD ESP,0x4 */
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
    {   /* 0056f0e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f0e2u; recomp_jump(c, 0x56f105u); return; }  /* 0056f0e2 JE 0x56f105 */
    c->eip = 0x56f0e2u; recomp_jump(c, 0x56f0e4u); return;
}
__attribute__((noinline)) void fn_0056f0e4(X86 *RECOMP_CTX c) {
    {   /* 0056f0e4 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056f0e9 MOV ECX,EAX */
    {   /* 0056f0eb CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f0f0u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56f0ebu; recomp_jump(c, 0x56f0f0u); return;
}
__attribute__((noinline)) void fn_0056f0f0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0056f0f0 FLD float ptr [0x9eb4e0] */
    {   /* 0056f0f6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056f0f8 FNSTSW AX */
    {   /* 0056f0fa TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x56f0fdu; recomp_jump(c, 0x56f105u); return; }  /* 0056f0fd JNP 0x56f105 */
    c->eip = 0x56f0fdu; recomp_jump(c, 0x56f0ffu); return;
}
__attribute__((noinline)) void fn_0056f0ff(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0056f0ff MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f104 RET */
}
__attribute__((noinline)) void fn_0056f105(X86 *RECOMP_CTX c) {
    {   /* 0056f105 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f107 RET */
}
__attribute__((noinline)) void fn_0056f108(X86 *RECOMP_CTX c) {
    {   /* 0056f108 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f10a RET */
}
__attribute__((noinline)) void fn_0056f110(X86 *RECOMP_CTX c) {
    {   /* 0056f110 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f111 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f112 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f114 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f116 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f11bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f116u; recomp_jump(c, 0x56f11bu); return;
}
__attribute__((noinline)) void fn_0056f11b(X86 *RECOMP_CTX c) {
    {   /* 0056f11b ADD ESP,0x8 */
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
    {   /* 0056f11e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f120u; recomp_jump(c, 0x56f1c9u); return; }  /* 0056f120 JE 0x56f1c9 */
    c->eip = 0x56f120u; recomp_jump(c, 0x56f126u); return;
}
__attribute__((noinline)) void fn_0056f126(X86 *RECOMP_CTX c) {
    {   /* 0056f126 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f128 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f12a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f12fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f12au; recomp_jump(c, 0x56f12fu); return;
}
__attribute__((noinline)) void fn_0056f12f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f12f MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f132 ADD ESP,0x8 */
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
    {   /* 0056f135 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f137u; recomp_jump(c, 0x56f1c9u); return; }  /* 0056f137 JE 0x56f1c9 */
    c->eip = 0x56f137u; recomp_jump(c, 0x56f13du); return;
}
__attribute__((noinline)) void fn_0056f13d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0056f13d MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0056f141 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f143u; recomp_jump(c, 0x56f1c9u); return; }  /* 0056f143 JE 0x56f1c9 */
    c->eip = 0x56f143u; recomp_jump(c, 0x56f149u); return;
}
__attribute__((noinline)) void fn_0056f149(X86 *RECOMP_CTX c) {
    {   /* 0056f149 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f14e CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f153u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f14eu; recomp_jump(c, 0x56f153u); return;
}
__attribute__((noinline)) void fn_0056f153(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f153 MOV ESI,EAX */
    {   /* 0056f155 ADD ESP,0x4 */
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
    {   /* 0056f158 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56f15au; recomp_jump(c, 0x56f167u); return; }  /* 0056f15a JNE 0x56f167 */
    c->eip = 0x56f15au; recomp_jump(c, 0x56f15cu); return;
}
__attribute__((noinline)) void fn_0056f15c(X86 *RECOMP_CTX c) {
    {   /* 0056f15c CALL 0x5a5e30 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f161u);
        recomp_call(c, 0x5a5e30u);
    }
    c->eip = 0x56f15cu; recomp_jump(c, 0x56f161u); return;
}
__attribute__((noinline)) void fn_0056f161(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f161 MOV ESI,EAX */
    {   /* 0056f163 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f165u; recomp_jump(c, 0x56f1c9u); return; }  /* 0056f165 JE 0x56f1c9 */
    c->eip = 0x56f165u; recomp_jump(c, 0x56f167u); return;
}
__attribute__((noinline)) void fn_0056f167(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056f167 MOV ECX,ESI */
    {   /* 0056f169 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f16eu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f169u; recomp_jump(c, 0x56f16eu); return;
}
__attribute__((noinline)) void fn_0056f16e(X86 *RECOMP_CTX c) {
    {   /* 0056f16e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f170u; recomp_jump(c, 0x56f1c9u); return; }  /* 0056f170 JE 0x56f1c9 */
    c->eip = 0x56f170u; recomp_jump(c, 0x56f172u); return;
}
__attribute__((noinline)) void fn_0056f172(X86 *RECOMP_CTX c) {
    {   /* 0056f172 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f174 PUSH 0xabe930 */
        uint32_t v_ = 0xabe930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f179 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f17e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0056f180 MOV ECX,ESI */
    {   /* 0056f182 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f187u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f182u; recomp_jump(c, 0x56f187u); return;
}
__attribute__((noinline)) void fn_0056f187(X86 *RECOMP_CTX c) {
    {   /* 0056f187 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f188 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56f18du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56f188u; recomp_jump(c, 0x56f18du); return;
}
__attribute__((noinline)) void fn_0056f18d(X86 *RECOMP_CTX c) {
    {   /* 0056f18d ADD ESP,0x14 */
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
    {   /* 0056f190 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f192u; recomp_jump(c, 0x56f1c9u); return; }  /* 0056f192 JE 0x56f1c9 */
    c->eip = 0x56f192u; recomp_jump(c, 0x56f194u); return;
}
__attribute__((noinline)) void fn_0056f194(X86 *RECOMP_CTX c) {
    {   /* 0056f194 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f196 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0056f19b MOV ECX,ESI */
    {   /* 0056f19d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f1a2u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x56f19du; recomp_jump(c, 0x56f1a2u); return;
}
__attribute__((noinline)) void fn_0056f1a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0056f1a2 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0056f1a6 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0056f1aa MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0056f1ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0056f1af MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0056f1b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0056f1b4 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0056f1b8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1ba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1bb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1bc CALL 0x5a5fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f1c1u);
        recomp_call(c, 0x5a5fa0u);
    }
    c->eip = 0x56f1bcu; recomp_jump(c, 0x56f1c1u); return;
}
__attribute__((noinline)) void fn_0056f1c1(X86 *RECOMP_CTX c) {
    {   /* 0056f1c1 ADD ESP,0x18 */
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
    {   /* 0056f1c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0056f1c5 MOV AL,0x1 */
    {   /* 0056f1c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f1c8 RET */
}
__attribute__((noinline)) void fn_0056f1c9(X86 *RECOMP_CTX c) {
    {   /* 0056f1c9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0056f1ca XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056f1cc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f1cd RET */
}
__attribute__((noinline)) void fn_0056f1d0(X86 *RECOMP_CTX c) {
    {   /* 0056f1d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1d2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1d6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f1dbu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f1d6u; recomp_jump(c, 0x56f1dbu); return;
}
__attribute__((noinline)) void fn_0056f1db(X86 *RECOMP_CTX c) {
    {   /* 0056f1db ADD ESP,0x8 */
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
    {   /* 0056f1de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f1e0u; recomp_jump(c, 0x56f280u); return; }  /* 0056f1e0 JE 0x56f280 */
    c->eip = 0x56f1e0u; recomp_jump(c, 0x56f1e6u); return;
}
__attribute__((noinline)) void fn_0056f1e6(X86 *RECOMP_CTX c) {
    {   /* 0056f1e6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1e8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f1ea CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f1efu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f1eau; recomp_jump(c, 0x56f1efu); return;
}
__attribute__((noinline)) void fn_0056f1ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f1ef MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f1f2 ADD ESP,0x8 */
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
    {   /* 0056f1f5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f1f7u; recomp_jump(c, 0x56f280u); return; }  /* 0056f1f7 JE 0x56f280 */
    c->eip = 0x56f1f7u; recomp_jump(c, 0x56f1fdu); return;
}
__attribute__((noinline)) void fn_0056f1fd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0056f1fd MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0056f201 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f203u; recomp_jump(c, 0x56f280u); return; }  /* 0056f203 JE 0x56f280 */
    c->eip = 0x56f203u; recomp_jump(c, 0x56f205u); return;
}
__attribute__((noinline)) void fn_0056f205(X86 *RECOMP_CTX c) {
    {   /* 0056f205 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f20a CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f20fu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f20au; recomp_jump(c, 0x56f20fu); return;
}
__attribute__((noinline)) void fn_0056f20f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f20f MOV ESI,EAX */
    {   /* 0056f211 ADD ESP,0x4 */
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
    {   /* 0056f214 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56f216u; recomp_jump(c, 0x56f223u); return; }  /* 0056f216 JNE 0x56f223 */
    c->eip = 0x56f216u; recomp_jump(c, 0x56f218u); return;
}
__attribute__((noinline)) void fn_0056f218(X86 *RECOMP_CTX c) {
    {   /* 0056f218 CALL 0x5a5e30 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f21du);
        recomp_call(c, 0x5a5e30u);
    }
    c->eip = 0x56f218u; recomp_jump(c, 0x56f21du); return;
}
__attribute__((noinline)) void fn_0056f21d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f21d MOV ESI,EAX */
    {   /* 0056f21f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f221u; recomp_jump(c, 0x56f280u); return; }  /* 0056f221 JE 0x56f280 */
    c->eip = 0x56f221u; recomp_jump(c, 0x56f223u); return;
}
__attribute__((noinline)) void fn_0056f223(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056f223 MOV ECX,ESI */
    {   /* 0056f225 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f22au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f225u; recomp_jump(c, 0x56f22au); return;
}
__attribute__((noinline)) void fn_0056f22a(X86 *RECOMP_CTX c) {
    {   /* 0056f22a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f22cu; recomp_jump(c, 0x56f280u); return; }  /* 0056f22c JE 0x56f280 */
    c->eip = 0x56f22cu; recomp_jump(c, 0x56f22eu); return;
}
__attribute__((noinline)) void fn_0056f22e(X86 *RECOMP_CTX c) {
    {   /* 0056f22e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f230 PUSH 0xabe930 */
        uint32_t v_ = 0xabe930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f235 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f23a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0056f23c MOV ECX,ESI */
    {   /* 0056f23e CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f243u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f23eu; recomp_jump(c, 0x56f243u); return;
}
__attribute__((noinline)) void fn_0056f243(X86 *RECOMP_CTX c) {
    {   /* 0056f243 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f244 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56f249u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56f244u; recomp_jump(c, 0x56f249u); return;
}
__attribute__((noinline)) void fn_0056f249(X86 *RECOMP_CTX c) {
    {   /* 0056f249 ADD ESP,0x14 */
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
    {   /* 0056f24c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f24eu; recomp_jump(c, 0x56f280u); return; }  /* 0056f24e JE 0x56f280 */
    c->eip = 0x56f24eu; recomp_jump(c, 0x56f250u); return;
}
__attribute__((noinline)) void fn_0056f250(X86 *RECOMP_CTX c) {
    {   /* 0056f250 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f252 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0056f257 MOV ECX,ESI */
    {   /* 0056f259 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f25eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x56f259u; recomp_jump(c, 0x56f25eu); return;
}
__attribute__((noinline)) void fn_0056f25e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0056f25e MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0056f262 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0056f266 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0056f26a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0056f26b MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0056f26f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f270 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f271 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f272 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f273 CALL 0x5a6730 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f278u);
        recomp_call(c, 0x5a6730u);
    }
    c->eip = 0x56f273u; recomp_jump(c, 0x56f278u); return;
}
__attribute__((noinline)) void fn_0056f278(X86 *RECOMP_CTX c) {
    {   /* 0056f278 ADD ESP,0x14 */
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
    {   /* 0056f27b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0056f27c MOV AL,0x1 */
    {   /* 0056f27e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f27f RET */
}
__attribute__((noinline)) void fn_0056f280(X86 *RECOMP_CTX c) {
    {   /* 0056f280 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0056f281 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056f283 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f284 RET */
}
__attribute__((noinline)) void fn_0056f290(X86 *RECOMP_CTX c) {
    {   /* 0056f290 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f291 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f293 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f295 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f29au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f295u; recomp_jump(c, 0x56f29au); return;
}
__attribute__((noinline)) void fn_0056f29a(X86 *RECOMP_CTX c) {
    {   /* 0056f29a ADD ESP,0x8 */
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
    {   /* 0056f29d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f29fu; recomp_jump(c, 0x56f336u); return; }  /* 0056f29f JE 0x56f336 */
    c->eip = 0x56f29fu; recomp_jump(c, 0x56f2a5u); return;
}
__attribute__((noinline)) void fn_0056f2a5(X86 *RECOMP_CTX c) {
    {   /* 0056f2a5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f2a7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f2a9 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f2aeu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f2a9u; recomp_jump(c, 0x56f2aeu); return;
}
__attribute__((noinline)) void fn_0056f2ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f2ae MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f2b1 ADD ESP,0x8 */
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
    {   /* 0056f2b4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f2b6u; recomp_jump(c, 0x56f336u); return; }  /* 0056f2b6 JE 0x56f336 */
    c->eip = 0x56f2b6u; recomp_jump(c, 0x56f2b8u); return;
}
__attribute__((noinline)) void fn_0056f2b8(X86 *RECOMP_CTX c) {
    {   /* 0056f2b8 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f2bd CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f2c2u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f2bdu; recomp_jump(c, 0x56f2c2u); return;
}
__attribute__((noinline)) void fn_0056f2c2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f2c2 MOV ESI,EAX */
    {   /* 0056f2c4 ADD ESP,0x4 */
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
    {   /* 0056f2c7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56f2c9u; recomp_jump(c, 0x56f2d6u); return; }  /* 0056f2c9 JNE 0x56f2d6 */
    c->eip = 0x56f2c9u; recomp_jump(c, 0x56f2cbu); return;
}
__attribute__((noinline)) void fn_0056f2cb(X86 *RECOMP_CTX c) {
    {   /* 0056f2cb CALL 0x5a5e30 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f2d0u);
        recomp_call(c, 0x5a5e30u);
    }
    c->eip = 0x56f2cbu; recomp_jump(c, 0x56f2d0u); return;
}
__attribute__((noinline)) void fn_0056f2d0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f2d0 MOV ESI,EAX */
    {   /* 0056f2d2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f2d4u; recomp_jump(c, 0x56f336u); return; }  /* 0056f2d4 JE 0x56f336 */
    c->eip = 0x56f2d4u; recomp_jump(c, 0x56f2d6u); return;
}
__attribute__((noinline)) void fn_0056f2d6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056f2d6 MOV ECX,ESI */
    {   /* 0056f2d8 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f2ddu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f2d8u; recomp_jump(c, 0x56f2ddu); return;
}
__attribute__((noinline)) void fn_0056f2dd(X86 *RECOMP_CTX c) {
    {   /* 0056f2dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f2dfu; recomp_jump(c, 0x56f336u); return; }  /* 0056f2df JE 0x56f336 */
    c->eip = 0x56f2dfu; recomp_jump(c, 0x56f2e1u); return;
}
__attribute__((noinline)) void fn_0056f2e1(X86 *RECOMP_CTX c) {
    {   /* 0056f2e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f2e3 PUSH 0xabe930 */
        uint32_t v_ = 0xabe930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f2e8 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f2ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0056f2ef MOV ECX,ESI */
    {   /* 0056f2f1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f2f6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f2f1u; recomp_jump(c, 0x56f2f6u); return;
}
__attribute__((noinline)) void fn_0056f2f6(X86 *RECOMP_CTX c) {
    {   /* 0056f2f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f2f7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56f2fcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56f2f7u; recomp_jump(c, 0x56f2fcu); return;
}
__attribute__((noinline)) void fn_0056f2fc(X86 *RECOMP_CTX c) {
    {   /* 0056f2fc ADD ESP,0x14 */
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
    {   /* 0056f2ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f301u; recomp_jump(c, 0x56f336u); return; }  /* 0056f301 JE 0x56f336 */
    c->eip = 0x56f301u; recomp_jump(c, 0x56f303u); return;
}
__attribute__((noinline)) void fn_0056f303(X86 *RECOMP_CTX c) {
    {   /* 0056f303 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f305 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0056f30a MOV ECX,ESI */
    {   /* 0056f30c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f311u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x56f30cu; recomp_jump(c, 0x56f311u); return;
}
__attribute__((noinline)) void fn_0056f311(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0056f311 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0056f315 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0056f319 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0056f31d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0056f31e MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0056f322 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0056f323 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0056f327 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f328 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f329 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f32a CALL 0x5a6a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f32fu);
        recomp_call(c, 0x5a6a90u);
    }
    c->eip = 0x56f32au; recomp_jump(c, 0x56f32fu); return;
}
__attribute__((noinline)) void fn_0056f32f(X86 *RECOMP_CTX c) {
    {   /* 0056f32f ADD ESP,0x14 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0056f332 MOV AL,0x1 */
    {   /* 0056f334 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f335 RET */
}
__attribute__((noinline)) void fn_0056f336(X86 *RECOMP_CTX c) {
    {   /* 0056f336 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056f338 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f339 RET */
}
__attribute__((noinline)) void fn_0056f340(X86 *RECOMP_CTX c) {
    {   /* 0056f340 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f342 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f344 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f349u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f344u; recomp_jump(c, 0x56f349u); return;
}
__attribute__((noinline)) void fn_0056f349(X86 *RECOMP_CTX c) {
    {   /* 0056f349 ADD ESP,0x8 */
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
    {   /* 0056f34c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f34eu; recomp_jump(c, 0x56f368u); return; }  /* 0056f34e JE 0x56f368 */
    c->eip = 0x56f34eu; recomp_jump(c, 0x56f350u); return;
}
__attribute__((noinline)) void fn_0056f350(X86 *RECOMP_CTX c) {
    {   /* 0056f350 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f352 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f354 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f359u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f354u; recomp_jump(c, 0x56f359u); return;
}
__attribute__((noinline)) void fn_0056f359(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f359 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f35c ADD ESP,0x8 */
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
    {   /* 0056f35f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f361u; recomp_jump(c, 0x56f368u); return; }  /* 0056f361 JE 0x56f368 */
    c->eip = 0x56f361u; recomp_jump(c, 0x56f363u); return;
}
__attribute__((noinline)) void fn_0056f363(X86 *RECOMP_CTX c) {
    c->eip = 0x56f363u; recomp_jump(c, 0x5a5d50u); return;  /* 0056f363 JMP 0x5a5d50 */
}
__attribute__((noinline)) void fn_0056f368(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f368 RET */
}
__attribute__((noinline)) void fn_0056f370(X86 *RECOMP_CTX c) {
    {   /* 0056f370 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f372 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f374 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f379u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f374u; recomp_jump(c, 0x56f379u); return;
}
__attribute__((noinline)) void fn_0056f379(X86 *RECOMP_CTX c) {
    {   /* 0056f379 ADD ESP,0x8 */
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
    {   /* 0056f37c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f37eu; recomp_jump(c, 0x56f398u); return; }  /* 0056f37e JE 0x56f398 */
    c->eip = 0x56f37eu; recomp_jump(c, 0x56f380u); return;
}
__attribute__((noinline)) void fn_0056f380(X86 *RECOMP_CTX c) {
    {   /* 0056f380 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f382 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f384 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f389u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f384u; recomp_jump(c, 0x56f389u); return;
}
__attribute__((noinline)) void fn_0056f389(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f389 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f38c ADD ESP,0x8 */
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
    {   /* 0056f38f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f391u; recomp_jump(c, 0x56f398u); return; }  /* 0056f391 JE 0x56f398 */
    c->eip = 0x56f391u; recomp_jump(c, 0x56f393u); return;
}
__attribute__((noinline)) void fn_0056f393(X86 *RECOMP_CTX c) {
    c->eip = 0x56f393u; recomp_jump(c, 0x5a5dc0u); return;  /* 0056f393 JMP 0x5a5dc0 */
}
__attribute__((noinline)) void fn_0056f398(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f398 RET */
}
__attribute__((noinline)) void fn_0056f3a0(X86 *RECOMP_CTX c) {
    {   /* 0056f3a0 PUSH 0x40a */
        uint32_t v_ = 0x40au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f3a5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f3aau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f3a5u; recomp_jump(c, 0x56f3aau); return;
}
__attribute__((noinline)) void fn_0056f3aa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056f3aa MOV ECX,EAX */
    {   /* 0056f3ac ADD ESP,0x4 */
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
    {   /* 0056f3af XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056f3b1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f3b3u; recomp_jump(c, 0x56f3cfu); return; }  /* 0056f3b3 JE 0x56f3cf */
    c->eip = 0x56f3b3u; recomp_jump(c, 0x56f3b5u); return;
}
__attribute__((noinline)) void fn_0056f3b5(X86 *RECOMP_CTX c) {
    {   /* 0056f3b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f3b6 PUSH 0xabe950 */
        uint32_t v_ = 0xabe950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f3bb PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f3c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f3c1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f3c6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f3c1u; recomp_jump(c, 0x56f3c6u); return;
}
__attribute__((noinline)) void fn_0056f3c6(X86 *RECOMP_CTX c) {
    {   /* 0056f3c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f3c7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x56f3ccu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x56f3c7u; recomp_jump(c, 0x56f3ccu); return;
}
__attribute__((noinline)) void fn_0056f3cc(X86 *RECOMP_CTX c) {
    {   /* 0056f3cc ADD ESP,0x14 */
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
    c->eip = 0x56f3ccu; recomp_jump(c, 0x56f3cfu); return;
}
__attribute__((noinline)) void fn_0056f3cf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f3cf RET */
}
__attribute__((noinline)) void fn_0056f3d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f3d0 MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f3d6 CMP byte ptr [ECX + 0x80],0x5d */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x5du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x8u;  /* 0056f3dd MOV EAX,0x8 */
    if (c->eflags_cf) { c->eip = 0x56f3e2u; recomp_jump(c, 0x56f3e9u); return; }  /* 0056f3e2 JB 0x56f3e9 */
    c->eip = 0x56f3e2u; recomp_jump(c, 0x56f3e4u); return;
}
__attribute__((noinline)) void fn_0056f3e4(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9u;  /* 0056f3e4 MOV EAX,0x9 */
    c->eip = 0x56f3e4u; recomp_jump(c, 0x56f3e9u); return;
}
__attribute__((noinline)) void fn_0056f3e9(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f3e9 RET */
}
__attribute__((noinline)) void fn_0056f3f0(X86 *RECOMP_CTX c) {
    {   /* 0056f3f0 SUB ESP,0x8 */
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
    {   /* 0056f3f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x1u;  /* 0056f3f4 MOV EBX,0x1 */
    {   /* 0056f3f9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f3fa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f3fc CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f401u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f3fcu; recomp_jump(c, 0x56f401u); return;
}
__attribute__((noinline)) void fn_0056f401(X86 *RECOMP_CTX c) {
    {   /* 0056f401 ADD ESP,0x8 */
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
    {   /* 0056f404 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f406u; recomp_jump(c, 0x56f42au); return; }  /* 0056f406 JE 0x56f42a */
    c->eip = 0x56f406u; recomp_jump(c, 0x56f408u); return;
}
__attribute__((noinline)) void fn_0056f408(X86 *RECOMP_CTX c) {
    {   /* 0056f408 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f409 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f40b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f410u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f40bu; recomp_jump(c, 0x56f410u); return;
}
__attribute__((noinline)) void fn_0056f410(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f410 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f413 ADD ESP,0x8 */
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
    {   /* 0056f416 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f418u; recomp_jump(c, 0x56f42au); return; }  /* 0056f418 JE 0x56f42a */
    c->eip = 0x56f418u; recomp_jump(c, 0x56f41au); return;
}
__attribute__((noinline)) void fn_0056f41a(X86 *RECOMP_CTX c) {
    {   /* 0056f41a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f41b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f41d CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f422u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f41du; recomp_jump(c, 0x56f422u); return;
}
__attribute__((noinline)) void fn_0056f422(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xau))) & 0xffu);  /* 0056f422 MOV AL,byte ptr [EAX + 0xa] */
    {   /* 0056f425 ADD ESP,0x8 */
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
    c->eip = 0x56f428u; recomp_jump(c, 0x56f42cu); return;  /* 0056f428 JMP 0x56f42c */
}
__attribute__((noinline)) void fn_0056f42a(X86 *RECOMP_CTX c) {
    {   /* 0056f42a OR AL,0xff */
        uint32_t r_ = ((uint8_t)c->r[0] | 0xffu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x56f42au; recomp_jump(c, 0x56f42cu); return;
}
__attribute__((noinline)) void fn_0056f42c(X86 *RECOMP_CTX c) {
    {   /* 0056f42c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f42d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 0056f42f MOV byte ptr [ESP + 0xc],AL */
    {   /* 0056f433 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f438u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f433u; recomp_jump(c, 0x56f438u); return;
}
__attribute__((noinline)) void fn_0056f438(X86 *RECOMP_CTX c) {
    {   /* 0056f438 ADD ESP,0x8 */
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
    {   /* 0056f43b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f43du; recomp_jump(c, 0x56f461u); return; }  /* 0056f43d JE 0x56f461 */
    c->eip = 0x56f43du; recomp_jump(c, 0x56f43fu); return;
}
__attribute__((noinline)) void fn_0056f43f(X86 *RECOMP_CTX c) {
    {   /* 0056f43f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f440 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f442 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f447u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f442u; recomp_jump(c, 0x56f447u); return;
}
__attribute__((noinline)) void fn_0056f447(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f447 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f44a ADD ESP,0x8 */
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
    {   /* 0056f44d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f44fu; recomp_jump(c, 0x56f461u); return; }  /* 0056f44f JE 0x56f461 */
    c->eip = 0x56f44fu; recomp_jump(c, 0x56f451u); return;
}
__attribute__((noinline)) void fn_0056f451(X86 *RECOMP_CTX c) {
    {   /* 0056f451 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f452 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f454 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f459u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f454u; recomp_jump(c, 0x56f459u); return;
}
__attribute__((noinline)) void fn_0056f459(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xbu))) & 0xffu);  /* 0056f459 MOV AL,byte ptr [EAX + 0xb] */
    {   /* 0056f45c ADD ESP,0x8 */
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
    c->eip = 0x56f45fu; recomp_jump(c, 0x56f463u); return;  /* 0056f45f JMP 0x56f463 */
}
__attribute__((noinline)) void fn_0056f461(X86 *RECOMP_CTX c) {
    {   /* 0056f461 OR AL,0xff */
        uint32_t r_ = ((uint8_t)c->r[0] | 0xffu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x56f461u; recomp_jump(c, 0x56f463u); return;
}
__attribute__((noinline)) void fn_0056f463(X86 *RECOMP_CTX c) {
    {   /* 0056f463 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f464 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)c->r[0]));  /* 0056f466 MOV byte ptr [ESP + 0xd],AL */
    {   /* 0056f46a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f46fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f46au; recomp_jump(c, 0x56f46fu); return;
}
__attribute__((noinline)) void fn_0056f46f(X86 *RECOMP_CTX c) {
    {   /* 0056f46f ADD ESP,0x8 */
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
    {   /* 0056f472 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f474u; recomp_jump(c, 0x56f498u); return; }  /* 0056f474 JE 0x56f498 */
    c->eip = 0x56f474u; recomp_jump(c, 0x56f476u); return;
}
__attribute__((noinline)) void fn_0056f476(X86 *RECOMP_CTX c) {
    {   /* 0056f476 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f477 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f479 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f47eu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f479u; recomp_jump(c, 0x56f47eu); return;
}
__attribute__((noinline)) void fn_0056f47e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f47e MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f481 ADD ESP,0x8 */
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
    {   /* 0056f484 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f486u; recomp_jump(c, 0x56f498u); return; }  /* 0056f486 JE 0x56f498 */
    c->eip = 0x56f486u; recomp_jump(c, 0x56f488u); return;
}
__attribute__((noinline)) void fn_0056f488(X86 *RECOMP_CTX c) {
    {   /* 0056f488 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f489 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f48b CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f490u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f48bu; recomp_jump(c, 0x56f490u); return;
}
__attribute__((noinline)) void fn_0056f490(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xcu))) & 0xffu);  /* 0056f490 MOV AL,byte ptr [EAX + 0xc] */
    {   /* 0056f493 ADD ESP,0x8 */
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
    c->eip = 0x56f496u; recomp_jump(c, 0x56f49au); return;  /* 0056f496 JMP 0x56f49a */
}
__attribute__((noinline)) void fn_0056f498(X86 *RECOMP_CTX c) {
    {   /* 0056f498 OR AL,0xff */
        uint32_t r_ = ((uint8_t)c->r[0] | 0xffu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x56f498u; recomp_jump(c, 0x56f49au); return;
}
__attribute__((noinline)) void fn_0056f49a(X86 *RECOMP_CTX c) {
    {   /* 0056f49a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f49b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 0056f49d MOV byte ptr [ESP + 0xe],AL */
    {   /* 0056f4a1 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f4a6u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f4a1u; recomp_jump(c, 0x56f4a6u); return;
}
__attribute__((noinline)) void fn_0056f4a6(X86 *RECOMP_CTX c) {
    {   /* 0056f4a6 ADD ESP,0x8 */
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
    {   /* 0056f4a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f4abu; recomp_jump(c, 0x56f4cfu); return; }  /* 0056f4ab JE 0x56f4cf */
    c->eip = 0x56f4abu; recomp_jump(c, 0x56f4adu); return;
}
__attribute__((noinline)) void fn_0056f4ad(X86 *RECOMP_CTX c) {
    {   /* 0056f4ad PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4ae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4b0 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f4b5u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f4b0u; recomp_jump(c, 0x56f4b5u); return;
}
__attribute__((noinline)) void fn_0056f4b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f4b5 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f4b8 ADD ESP,0x8 */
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
    {   /* 0056f4bb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f4bdu; recomp_jump(c, 0x56f4cfu); return; }  /* 0056f4bd JE 0x56f4cf */
    c->eip = 0x56f4bdu; recomp_jump(c, 0x56f4bfu); return;
}
__attribute__((noinline)) void fn_0056f4bf(X86 *RECOMP_CTX c) {
    {   /* 0056f4bf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4c2 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f4c7u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f4c2u; recomp_jump(c, 0x56f4c7u); return;
}
__attribute__((noinline)) void fn_0056f4c7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xdu))) & 0xffu);  /* 0056f4c7 MOV AL,byte ptr [EAX + 0xd] */
    {   /* 0056f4ca ADD ESP,0x8 */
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
    c->eip = 0x56f4cdu; recomp_jump(c, 0x56f4d1u); return;  /* 0056f4cd JMP 0x56f4d1 */
}
__attribute__((noinline)) void fn_0056f4cf(X86 *RECOMP_CTX c) {
    {   /* 0056f4cf OR AL,0xff */
        uint32_t r_ = ((uint8_t)c->r[0] | 0xffu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x56f4cfu; recomp_jump(c, 0x56f4d1u); return;
}
__attribute__((noinline)) void fn_0056f4d1(X86 *RECOMP_CTX c) {
    {   /* 0056f4d1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4d2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[0]));  /* 0056f4d4 MOV byte ptr [ESP + 0xf],AL */
    {   /* 0056f4d8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f4ddu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f4d8u; recomp_jump(c, 0x56f4ddu); return;
}
__attribute__((noinline)) void fn_0056f4dd(X86 *RECOMP_CTX c) {
    {   /* 0056f4dd ADD ESP,0x8 */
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
    {   /* 0056f4e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f4e2u; recomp_jump(c, 0x56f515u); return; }  /* 0056f4e2 JE 0x56f515 */
    c->eip = 0x56f4e2u; recomp_jump(c, 0x56f4e4u); return;
}
__attribute__((noinline)) void fn_0056f4e4(X86 *RECOMP_CTX c) {
    {   /* 0056f4e4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4e5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4e7 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f4ecu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f4e7u; recomp_jump(c, 0x56f4ecu); return;
}
__attribute__((noinline)) void fn_0056f4ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f4ec MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f4ef ADD ESP,0x8 */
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
    {   /* 0056f4f2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f4f4u; recomp_jump(c, 0x56f515u); return; }  /* 0056f4f4 JE 0x56f515 */
    c->eip = 0x56f4f4u; recomp_jump(c, 0x56f4f6u); return;
}
__attribute__((noinline)) void fn_0056f4f6(X86 *RECOMP_CTX c) {
    {   /* 0056f4f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f4f9 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f4feu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f4f9u; recomp_jump(c, 0x56f4feu); return;
}
__attribute__((noinline)) void fn_0056f4fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056f4fe MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056f501 ADD ESP,0x8 */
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
    {   /* 0056f504 PUSH 0x1771 */
        uint32_t v_ = 0x1771u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f509 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f50eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56f509u; recomp_jump(c, 0x56f50eu); return;
}
__attribute__((noinline)) void fn_0056f50e(X86 *RECOMP_CTX c) {
    {   /* 0056f50e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f513u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x56f50eu; recomp_jump(c, 0x56f513u); return;
}
__attribute__((noinline)) void fn_0056f513(X86 *RECOMP_CTX c) {
    c->eip = 0x56f513u; recomp_jump(c, 0x56f518u); return;  /* 0056f513 JMP 0x56f518 */
}
__attribute__((noinline)) void fn_0056f515(X86 *RECOMP_CTX c) {
    {   /* 0056f515 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x56f515u; recomp_jump(c, 0x56f518u); return;
}
__attribute__((noinline)) void fn_0056f518(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0056f518 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0056f51c CMP byte ptr [ESP + 0x4],BL */
        uint32_t ad_ = (c->r[4] + 0x4u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x56f520u; recomp_jump(c, 0x56f526u); return; }  /* 0056f520 JGE 0x56f526 */
    c->eip = 0x56f520u; recomp_jump(c, 0x56f522u); return;
}
__attribute__((noinline)) void fn_0056f522(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0056f522 MOV byte ptr [ESP + 0x4],BL */
    c->eip = 0x56f522u; recomp_jump(c, 0x56f526u); return;
}
__attribute__((noinline)) void fn_0056f526(X86 *RECOMP_CTX c) {
    {   /* 0056f526 CMP byte ptr [ESP + 0x5],BL */
        uint32_t ad_ = (c->r[4] + 0x5u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x56f52au; recomp_jump(c, 0x56f530u); return; }  /* 0056f52a JGE 0x56f530 */
    c->eip = 0x56f52au; recomp_jump(c, 0x56f52cu); return;
}
__attribute__((noinline)) void fn_0056f52c(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x5u), (uint8_t)((uint8_t)c->r[3]));  /* 0056f52c MOV byte ptr [ESP + 0x5],BL */
    c->eip = 0x56f52cu; recomp_jump(c, 0x56f530u); return;
}
__attribute__((noinline)) void fn_0056f530(X86 *RECOMP_CTX c) {
    {   /* 0056f530 CMP byte ptr [ESP + 0x6],BL */
        uint32_t ad_ = (c->r[4] + 0x6u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x56f534u; recomp_jump(c, 0x56f53au); return; }  /* 0056f534 JGE 0x56f53a */
    c->eip = 0x56f534u; recomp_jump(c, 0x56f536u); return;
}
__attribute__((noinline)) void fn_0056f536(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x6u), (uint8_t)((uint8_t)c->r[3]));  /* 0056f536 MOV byte ptr [ESP + 0x6],BL */
    c->eip = 0x56f536u; recomp_jump(c, 0x56f53au); return;
}
__attribute__((noinline)) void fn_0056f53a(X86 *RECOMP_CTX c) {
    {   /* 0056f53a CMP byte ptr [ESP + 0x7],BL */
        uint32_t ad_ = (c->r[4] + 0x7u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x56f53eu; recomp_jump(c, 0x56f544u); return; }  /* 0056f53e JGE 0x56f544 */
    c->eip = 0x56f53eu; recomp_jump(c, 0x56f540u); return;
}
__attribute__((noinline)) void fn_0056f540(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x7u), (uint8_t)((uint8_t)c->r[3]));  /* 0056f540 MOV byte ptr [ESP + 0x7],BL */
    c->eip = 0x56f540u; recomp_jump(c, 0x56f544u); return;
}
__attribute__((noinline)) void fn_0056f544(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f544 MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f54a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 0056f54b LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0056f54f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f550 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f555u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x56f550u; recomp_jump(c, 0x56f555u); return;
}
__attribute__((noinline)) void fn_0056f555(X86 *RECOMP_CTX c) {
    {   /* 0056f555 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x9u);  /* 0056f556 LEA ECX,dword ptr [ESP + 0x9] */
    {   /* 0056f55a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0056f55b MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f561 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f566u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x56f561u; recomp_jump(c, 0x56f566u); return;
}
__attribute__((noinline)) void fn_0056f566(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f566 MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f56c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xau);  /* 0056f56d LEA EDX,dword ptr [ESP + 0xa] */
    {   /* 0056f571 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f572 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f577u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x56f572u; recomp_jump(c, 0x56f577u); return;
}
__attribute__((noinline)) void fn_0056f577(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f577 MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f57d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xbu);  /* 0056f57e LEA EAX,dword ptr [ESP + 0xb] */
    {   /* 0056f582 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f583 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f588u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x56f583u; recomp_jump(c, 0x56f588u); return;
}
__attribute__((noinline)) void fn_0056f588(X86 *RECOMP_CTX c) {
    {   /* 0056f588 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0056f58a LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0056f58e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0056f58f MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f595 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f59au);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x56f595u; recomp_jump(c, 0x56f59au); return;
}
__attribute__((noinline)) void fn_0056f59a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f59a MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f5a0 CMP byte ptr [ECX + 0x80],0x5d */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x5du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x56f5a7u; recomp_jump(c, 0x56f5b4u); return; }  /* 0056f5a7 JB 0x56f5b4 */
    c->eip = 0x56f5a7u; recomp_jump(c, 0x56f5a9u); return;
}
__attribute__((noinline)) void fn_0056f5a9(X86 *RECOMP_CTX c) {
    {   /* 0056f5a9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f5aa PUSH 0xabf940 */
        uint32_t v_ = 0xabf940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f5af CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f5b4u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x56f5afu; recomp_jump(c, 0x56f5b4u); return;
}
__attribute__((noinline)) void fn_0056f5b4(X86 *RECOMP_CTX c) {
    {   /* 0056f5b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0056f5b5 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f5b8 RET */
}
__attribute__((noinline)) void fn_0056f5c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f5c0 MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f5c6 SUB ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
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
    {   /* 0056f5c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0056f5cb LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0056f5cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f5d0 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f5d5u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x56f5d0u; recomp_jump(c, 0x56f5d5u); return;
}
__attribute__((noinline)) void fn_0056f5d5(X86 *RECOMP_CTX c) {
    {   /* 0056f5d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0056f5d7 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0056f5db PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0056f5dc MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f5e2 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f5e7u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x56f5e2u; recomp_jump(c, 0x56f5e7u); return;
}
__attribute__((noinline)) void fn_0056f5e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f5e7 MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f5ed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0056f5ef LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0056f5f3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f5f4 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f5f9u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x56f5f4u; recomp_jump(c, 0x56f5f9u); return;
}
__attribute__((noinline)) void fn_0056f5f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f5f9 MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f5ff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 0056f601 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0056f605 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f606 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f60bu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x56f606u; recomp_jump(c, 0x56f60bu); return;
}
__attribute__((noinline)) void fn_0056f60b(X86 *RECOMP_CTX c) {
    {   /* 0056f60b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x4u);  /* 0056f60d LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0056f611 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0056f612 MOV ECX,dword ptr [0xad7800] */
    {   /* 0056f618 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f61du);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x56f618u; recomp_jump(c, 0x56f61du); return;
}
__attribute__((noinline)) void fn_0056f61d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[4]);  /* 0056f61d MOV EDX,dword ptr [ESP] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0056f620 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0056f624 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0056f628 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0056f629 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0056f62d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0056f62e MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0056f632 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f633 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f634 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f635 CALL 0x56eec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f63au);
        recomp_call(c, 0x56eec0u);
    }
    c->eip = 0x56f635u; recomp_jump(c, 0x56f63au); return;
}
__attribute__((noinline)) void fn_0056f63a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0056f63a MOV ECX,dword ptr [0xad7800] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x80u))) & 0xffu);  /* 0056f640 MOV AL,byte ptr [ECX + 0x80] */
    {   /* 0056f646 ADD ESP,0x14 */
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
    {   /* 0056f649 CMP AL,0x5d */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x5du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x56f64bu; recomp_jump(c, 0x56f659u); return; }  /* 0056f64b JB 0x56f659 */
    c->eip = 0x56f64bu; recomp_jump(c, 0x56f64du); return;
}
__attribute__((noinline)) void fn_0056f64d(X86 *RECOMP_CTX c) {
    {   /* 0056f64d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f64f PUSH 0xabf940 */
        uint32_t v_ = 0xabf940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f654 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f659u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x56f654u; recomp_jump(c, 0x56f659u); return;
}
__attribute__((noinline)) void fn_0056f659(X86 *RECOMP_CTX c) {
    {   /* 0056f659 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f65c RET */
}
__attribute__((noinline)) void fn_0056f660(X86 *RECOMP_CTX c) {
    {   /* 0056f660 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f662 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f664 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f669u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f664u; recomp_jump(c, 0x56f669u); return;
}
__attribute__((noinline)) void fn_0056f669(X86 *RECOMP_CTX c) {
    {   /* 0056f669 ADD ESP,0x8 */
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
    {   /* 0056f66c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f66eu; recomp_jump(c, 0x56f6efu); return; }  /* 0056f66e JE 0x56f6ef */
    c->eip = 0x56f66eu; recomp_jump(c, 0x56f670u); return;
}
__attribute__((noinline)) void fn_0056f670(X86 *RECOMP_CTX c) {
    {   /* 0056f670 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f672 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f674 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f679u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f674u; recomp_jump(c, 0x56f679u); return;
}
__attribute__((noinline)) void fn_0056f679(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f679 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f67c ADD ESP,0x8 */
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
    {   /* 0056f67f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f681u; recomp_jump(c, 0x56f6efu); return; }  /* 0056f681 JE 0x56f6ef */
    c->eip = 0x56f681u; recomp_jump(c, 0x56f683u); return;
}
__attribute__((noinline)) void fn_0056f683(X86 *RECOMP_CTX c) {
    {   /* 0056f683 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f685 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f687 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f689 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f68eu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f689u; recomp_jump(c, 0x56f68eu); return;
}
__attribute__((noinline)) void fn_0056f68e(X86 *RECOMP_CTX c) {
    {   /* 0056f68e ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056f691 MOV ECX,EAX */
    {   /* 0056f693 CALL 0x570500 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f698u);
        recomp_call(c, 0x570500u);
    }
    c->eip = 0x56f693u; recomp_jump(c, 0x56f698u); return;
}
__attribute__((noinline)) void fn_0056f698(X86 *RECOMP_CTX c) {
    {   /* 0056f698 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f69a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f69c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f69e CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f6a3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f69eu; recomp_jump(c, 0x56f6a3u); return;
}
__attribute__((noinline)) void fn_0056f6a3(X86 *RECOMP_CTX c) {
    {   /* 0056f6a3 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056f6a6 MOV ECX,EAX */
    {   /* 0056f6a8 CALL 0x570540 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f6adu);
        recomp_call(c, 0x570540u);
    }
    c->eip = 0x56f6a8u; recomp_jump(c, 0x56f6adu); return;
}
__attribute__((noinline)) void fn_0056f6ad(X86 *RECOMP_CTX c) {
    {   /* 0056f6ad PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6af PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6b1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6b3 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f6b8u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f6b3u; recomp_jump(c, 0x56f6b8u); return;
}
__attribute__((noinline)) void fn_0056f6b8(X86 *RECOMP_CTX c) {
    {   /* 0056f6b8 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056f6bb MOV ECX,EAX */
    {   /* 0056f6bd CALL 0x570580 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f6c2u);
        recomp_call(c, 0x570580u);
    }
    c->eip = 0x56f6bdu; recomp_jump(c, 0x56f6c2u); return;
}
__attribute__((noinline)) void fn_0056f6c2(X86 *RECOMP_CTX c) {
    {   /* 0056f6c2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6c8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f6cdu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f6c8u; recomp_jump(c, 0x56f6cdu); return;
}
__attribute__((noinline)) void fn_0056f6cd(X86 *RECOMP_CTX c) {
    {   /* 0056f6cd ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056f6d0 MOV ECX,EAX */
    {   /* 0056f6d2 CALL 0x5705c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f6d7u);
        recomp_call(c, 0x5705c0u);
    }
    c->eip = 0x56f6d2u; recomp_jump(c, 0x56f6d7u); return;
}
__attribute__((noinline)) void fn_0056f6d7(X86 *RECOMP_CTX c) {
    {   /* 0056f6d7 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6dc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f6e0 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f6e5u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f6e0u; recomp_jump(c, 0x56f6e5u); return;
}
__attribute__((noinline)) void fn_0056f6e5(X86 *RECOMP_CTX c) {
    {   /* 0056f6e5 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056f6e8 MOV ECX,EAX */
    {   /* 0056f6ea CALL 0x570600 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f6efu);
        recomp_call(c, 0x570600u);
    }
    c->eip = 0x56f6eau; recomp_jump(c, 0x56f6efu); return;
}
__attribute__((noinline)) void fn_0056f6ef(X86 *RECOMP_CTX c) {
    wr8(0xabf940u, (uint8_t)(0x1u));  /* 0056f6ef MOV byte ptr [0xabf940],0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f6f6 RET */
}
__attribute__((noinline)) void fn_0056f700(X86 *RECOMP_CTX c) {
    {   /* 0056f700 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f702 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f704 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f709u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f704u; recomp_jump(c, 0x56f709u); return;
}
__attribute__((noinline)) void fn_0056f709(X86 *RECOMP_CTX c) {
    {   /* 0056f709 ADD ESP,0x8 */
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
    {   /* 0056f70c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f70eu; recomp_jump(c, 0x56f7bau); return; }  /* 0056f70e JE 0x56f7ba */
    c->eip = 0x56f70eu; recomp_jump(c, 0x56f714u); return;
}
__attribute__((noinline)) void fn_0056f714(X86 *RECOMP_CTX c) {
    {   /* 0056f714 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f716 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f718 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f71du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f718u; recomp_jump(c, 0x56f71du); return;
}
__attribute__((noinline)) void fn_0056f71d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f71d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f720 ADD ESP,0x8 */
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
    {   /* 0056f723 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f725u; recomp_jump(c, 0x56f7bau); return; }  /* 0056f725 JE 0x56f7ba */
    c->eip = 0x56f725u; recomp_jump(c, 0x56f72bu); return;
}
__attribute__((noinline)) void fn_0056f72b(X86 *RECOMP_CTX c) {
    {   /* 0056f72b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f72d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f72f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f734u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f72fu; recomp_jump(c, 0x56f734u); return;
}
__attribute__((noinline)) void fn_0056f734(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056f734 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056f737 ADD ESP,0x8 */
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
    {   /* 0056f73a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f73cu; recomp_jump(c, 0x56f7bau); return; }  /* 0056f73c JE 0x56f7ba */
    c->eip = 0x56f73cu; recomp_jump(c, 0x56f73eu); return;
}
__attribute__((noinline)) void fn_0056f73e(X86 *RECOMP_CTX c) {
    {   /* 0056f73e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f740 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f742 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f747u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f742u; recomp_jump(c, 0x56f747u); return;
}
__attribute__((noinline)) void fn_0056f747(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056f747 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056f74a ADD ESP,0x8 */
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
    {   /* 0056f74d PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056f752 MOV ECX,EAX */
    {   /* 0056f754 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f759u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56f754u; recomp_jump(c, 0x56f759u); return;
}
__attribute__((noinline)) void fn_0056f759(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056f759 FLD float ptr [0x9f5b50] */
    {   /* 0056f75f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056f761 FNSTSW AX */
    {   /* 0056f763 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56f766u; recomp_jump(c, 0x56f7bau); return; }  /* 0056f766 JP 0x56f7ba */
    c->eip = 0x56f766u; recomp_jump(c, 0x56f768u); return;
}
__attribute__((noinline)) void fn_0056f768(X86 *RECOMP_CTX c) {
    {   /* 0056f768 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f76a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f76c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f771u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f76cu; recomp_jump(c, 0x56f771u); return;
}
__attribute__((noinline)) void fn_0056f771(X86 *RECOMP_CTX c) {
    {   /* 0056f771 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056f774 MOV ECX,EAX */
    {   /* 0056f776 CALL 0x570860 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f77bu);
        recomp_call(c, 0x570860u);
    }
    c->eip = 0x56f776u; recomp_jump(c, 0x56f77bu); return;
}
__attribute__((noinline)) void fn_0056f77b(X86 *RECOMP_CTX c) {
    {   /* 0056f77b CMP EAX,0x1 */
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
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0056f77e MOV ECX,dword ptr [ESP + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x56f782u; recomp_jump(c, 0x56f7b0u); return; }  /* 0056f782 JNE 0x56f7b0 */
    c->eip = 0x56f782u; recomp_jump(c, 0x56f784u); return;
}
__attribute__((noinline)) void fn_0056f784(X86 *RECOMP_CTX c) {
    {   /* 0056f784 CMP ECX,0x3eb */
        uint32_t a_ = c->r[1], b_ = 0x3ebu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f78au; recomp_jump(c, 0x56f7a4u); return; }  /* 0056f78a JE 0x56f7a4 */
    c->eip = 0x56f78au; recomp_jump(c, 0x56f78cu); return;
}
__attribute__((noinline)) void fn_0056f78c(X86 *RECOMP_CTX c) {
    {   /* 0056f78c CMP ECX,0x3ea */
        uint32_t a_ = c->r[1], b_ = 0x3eau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f792u; recomp_jump(c, 0x56f7a4u); return; }  /* 0056f792 JE 0x56f7a4 */
    c->eip = 0x56f792u; recomp_jump(c, 0x56f794u); return;
}
__attribute__((noinline)) void fn_0056f794(X86 *RECOMP_CTX c) {
    {   /* 0056f794 CMP ECX,0x3fe */
        uint32_t a_ = c->r[1], b_ = 0x3feu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f79au; recomp_jump(c, 0x56f7a4u); return; }  /* 0056f79a JE 0x56f7a4 */
    c->eip = 0x56f79au; recomp_jump(c, 0x56f79cu); return;
}
__attribute__((noinline)) void fn_0056f79c(X86 *RECOMP_CTX c) {
    {   /* 0056f79c CMP ECX,0x3ff */
        uint32_t a_ = c->r[1], b_ = 0x3ffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56f7a2u; recomp_jump(c, 0x56f7b0u); return; }  /* 0056f7a2 JNE 0x56f7b0 */
    c->eip = 0x56f7a2u; recomp_jump(c, 0x56f7a4u); return;
}
__attribute__((noinline)) void fn_0056f7a4(X86 *RECOMP_CTX c) {
    {   /* 0056f7a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f7a6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f7a7 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f7acu);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x56f7a7u; recomp_jump(c, 0x56f7acu); return;
}
__attribute__((noinline)) void fn_0056f7ac(X86 *RECOMP_CTX c) {
    {   /* 0056f7ac ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f7af RET */
}
__attribute__((noinline)) void fn_0056f7b0(X86 *RECOMP_CTX c) {
    {   /* 0056f7b0 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056f7b2 CMP EAX,ECX */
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0056f7b4 SETE DL */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[2]) & 0xffu);  /* 0056f7b7 MOV AL,DL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f7b9 RET */
}
__attribute__((noinline)) void fn_0056f7ba(X86 *RECOMP_CTX c) {
    {   /* 0056f7ba XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f7bc RET */
}
__attribute__((noinline)) void fn_0056f800(X86 *RECOMP_CTX c) {
    {   /* 0056f800 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f802 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f804 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f809u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f804u; recomp_jump(c, 0x56f809u); return;
}
__attribute__((noinline)) void fn_0056f809(X86 *RECOMP_CTX c) {
    {   /* 0056f809 ADD ESP,0x8 */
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
    {   /* 0056f80c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f80eu; recomp_jump(c, 0x56f9c7u); return; }  /* 0056f80e JE 0x56f9c7 */
    c->eip = 0x56f80eu; recomp_jump(c, 0x56f814u); return;
}
__attribute__((noinline)) void fn_0056f814(X86 *RECOMP_CTX c) {
    {   /* 0056f814 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f816 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f818 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f81du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f818u; recomp_jump(c, 0x56f81du); return;
}
__attribute__((noinline)) void fn_0056f81d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f81d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f820 ADD ESP,0x8 */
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
    {   /* 0056f823 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f825u; recomp_jump(c, 0x56f9c7u); return; }  /* 0056f825 JE 0x56f9c7 */
    c->eip = 0x56f825u; recomp_jump(c, 0x56f82bu); return;
}
__attribute__((noinline)) void fn_0056f82b(X86 *RECOMP_CTX c) {
    {   /* 0056f82b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f82d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f82f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f834u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f82fu; recomp_jump(c, 0x56f834u); return;
}
__attribute__((noinline)) void fn_0056f834(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056f834 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056f837 ADD ESP,0x8 */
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
    {   /* 0056f83a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f83cu; recomp_jump(c, 0x56f9c7u); return; }  /* 0056f83c JE 0x56f9c7 */
    c->eip = 0x56f83cu; recomp_jump(c, 0x56f842u); return;
}
__attribute__((noinline)) void fn_0056f842(X86 *RECOMP_CTX c) {
    {   /* 0056f842 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f844 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f846 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f84bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f846u; recomp_jump(c, 0x56f84bu); return;
}
__attribute__((noinline)) void fn_0056f84b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056f84b MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056f84e ADD ESP,0x8 */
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
    {   /* 0056f851 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056f856 MOV ECX,EAX */
    {   /* 0056f858 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f85du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56f858u; recomp_jump(c, 0x56f85du); return;
}
__attribute__((noinline)) void fn_0056f85d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056f85d FLD float ptr [0x9f5b50] */
    {   /* 0056f863 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056f865 FNSTSW AX */
    {   /* 0056f867 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56f86au; recomp_jump(c, 0x56f9c7u); return; }  /* 0056f86a JP 0x56f9c7 */
    c->eip = 0x56f86au; recomp_jump(c, 0x56f870u); return;
}
__attribute__((noinline)) void fn_0056f870(X86 *RECOMP_CTX c) {
    {   /* 0056f870 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f871 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f872 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f873 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f874 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f879 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f87eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f879u; recomp_jump(c, 0x56f87eu); return;
}
__attribute__((noinline)) void fn_0056f87e(X86 *RECOMP_CTX c) {
    {   /* 0056f87e PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0056f883 MOV EDI,EAX */
    {   /* 0056f885 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f88au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f885u; recomp_jump(c, 0x56f88au); return;
}
__attribute__((noinline)) void fn_0056f88a(X86 *RECOMP_CTX c) {
    {   /* 0056f88a PUSH 0x3fe */
        uint32_t v_ = 0x3feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 0056f88f MOV EBP,EAX */
    {   /* 0056f891 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f896u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f891u; recomp_jump(c, 0x56f896u); return;
}
__attribute__((noinline)) void fn_0056f896(X86 *RECOMP_CTX c) {
    {   /* 0056f896 PUSH 0x3ff */
        uint32_t v_ = 0x3ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0056f89b MOV EBX,EAX */
    {   /* 0056f89d CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f8a2u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56f89du; recomp_jump(c, 0x56f8a2u); return;
}
__attribute__((noinline)) void fn_0056f8a2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f8a2 MOV ESI,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 0056f8a4 MOV AL,byte ptr [ESP + 0x28] */
    {   /* 0056f8a8 NEG AL */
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
    {   /* 0056f8aa SBB EAX,EAX */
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
    {   /* 0056f8ac AND EAX,0xb */
        uint32_t r_ = (c->r[0] & 0xbu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056f8af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f8b0 PUSH 0x3ff */
        uint32_t v_ = 0x3ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f8b5 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f8bau);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x56f8b5u; recomp_jump(c, 0x56f8bau); return;
}
__attribute__((noinline)) void fn_0056f8ba(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0056f8ba MOV CL,byte ptr [ESP + 0x2c] */
    {   /* 0056f8be ADD ESP,0x18 */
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
    {   /* 0056f8c1 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f8c3u; recomp_jump(c, 0x56f968u); return; }  /* 0056f8c3 JE 0x56f968 */
    c->eip = 0x56f8c3u; recomp_jump(c, 0x56f8c9u); return;
}
__attribute__((noinline)) void fn_0056f8c9(X86 *RECOMP_CTX c) {
    {   /* 0056f8c9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56f8cbu; recomp_jump(c, 0x56f9abu); return; }  /* 0056f8cb JNE 0x56f9ab */
    c->eip = 0x56f8cbu; recomp_jump(c, 0x56f8d1u); return;
}
__attribute__((noinline)) void fn_0056f8d1(X86 *RECOMP_CTX c) {
    {   /* 0056f8d1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f8d3u; recomp_jump(c, 0x56f8e3u); return; }  /* 0056f8d3 JE 0x56f8e3 */
    c->eip = 0x56f8d3u; recomp_jump(c, 0x56f8d5u); return;
}
__attribute__((noinline)) void fn_0056f8d5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0056f8d5 MOV ECX,EDI */
    {   /* 0056f8d7 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f8dcu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f8d7u; recomp_jump(c, 0x56f8dcu); return;
}
__attribute__((noinline)) void fn_0056f8dc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056f8dc MOV ECX,EAX */
    {   /* 0056f8de CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f8e3u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56f8deu; recomp_jump(c, 0x56f8e3u); return;
}
__attribute__((noinline)) void fn_0056f8e3(X86 *RECOMP_CTX c) {
    {   /* 0056f8e3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f8e5u; recomp_jump(c, 0x56f8f5u); return; }  /* 0056f8e5 JE 0x56f8f5 */
    c->eip = 0x56f8e5u; recomp_jump(c, 0x56f8e7u); return;
}
__attribute__((noinline)) void fn_0056f8e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0056f8e7 MOV ECX,EBX */
    {   /* 0056f8e9 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f8eeu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f8e9u; recomp_jump(c, 0x56f8eeu); return;
}
__attribute__((noinline)) void fn_0056f8ee(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056f8ee MOV ECX,EAX */
    {   /* 0056f8f0 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f8f5u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56f8f0u; recomp_jump(c, 0x56f8f5u); return;
}
__attribute__((noinline)) void fn_0056f8f5(X86 *RECOMP_CTX c) {
    {   /* 0056f8f5 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f8f7u; recomp_jump(c, 0x56f907u); return; }  /* 0056f8f7 JE 0x56f907 */
    c->eip = 0x56f8f7u; recomp_jump(c, 0x56f8f9u); return;
}
__attribute__((noinline)) void fn_0056f8f9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0056f8f9 MOV ECX,EBP */
    {   /* 0056f8fb CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f900u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f8fbu; recomp_jump(c, 0x56f900u); return;
}
__attribute__((noinline)) void fn_0056f900(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056f900 MOV ECX,EAX */
    {   /* 0056f902 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f907u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56f902u; recomp_jump(c, 0x56f907u); return;
}
__attribute__((noinline)) void fn_0056f907(X86 *RECOMP_CTX c) {
    {   /* 0056f907 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56f909u; recomp_jump(c, 0x56f916u); return; }  /* 0056f909 JNE 0x56f916 */
    c->eip = 0x56f909u; recomp_jump(c, 0x56f90bu); return;
}
__attribute__((noinline)) void fn_0056f90b(X86 *RECOMP_CTX c) {
    {   /* 0056f90b CALL 0x56d420 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f910u);
        recomp_call(c, 0x56d420u);
    }
    c->eip = 0x56f90bu; recomp_jump(c, 0x56f910u); return;
}
__attribute__((noinline)) void fn_0056f910(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056f910 MOV ESI,EAX */
    {   /* 0056f912 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f914u; recomp_jump(c, 0x56f934u); return; }  /* 0056f914 JE 0x56f934 */
    c->eip = 0x56f914u; recomp_jump(c, 0x56f916u); return;
}
__attribute__((noinline)) void fn_0056f916(X86 *RECOMP_CTX c) {
    {   /* 0056f916 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f918 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f91a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f91fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f91au; recomp_jump(c, 0x56f91fu); return;
}
__attribute__((noinline)) void fn_0056f91f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056f91f MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056f922 ADD ESP,0x8 */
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
    {   /* 0056f925 PUSH 0x447fc000 */
        uint32_t v_ = 0x447fc000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f92a PUSH 0x1771 */
        uint32_t v_ = 0x1771u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f92f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f934u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x56f92fu; recomp_jump(c, 0x56f934u); return;
}
__attribute__((noinline)) void fn_0056f934(X86 *RECOMP_CTX c) {
    {   /* 0056f934 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f936 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f938 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f93du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f938u; recomp_jump(c, 0x56f93du); return;
}
__attribute__((noinline)) void fn_0056f93d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056f93d MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0056f940 AND byte ptr [EAX + 0x100],0xfe */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056f947 ADD ESP,0x8 */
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
    {   /* 0056f94a CALL 0x5a5d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f94fu);
        recomp_call(c, 0x5a5d90u);
    }
    c->eip = 0x56f94au; recomp_jump(c, 0x56f94fu); return;
}
__attribute__((noinline)) void fn_0056f94f(X86 *RECOMP_CTX c) {
    {   /* 0056f94f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f951u; recomp_jump(c, 0x56f961u); return; }  /* 0056f951 JE 0x56f961 */
    c->eip = 0x56f951u; recomp_jump(c, 0x56f953u); return;
}
__attribute__((noinline)) void fn_0056f953(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056f953 MOV ECX,ESI */
    {   /* 0056f955 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f95au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f955u; recomp_jump(c, 0x56f95au); return;
}
__attribute__((noinline)) void fn_0056f95a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056f95a MOV ECX,EAX */
    {   /* 0056f95c CALL 0x577af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f961u);
        recomp_call(c, 0x577af0u);
    }
    c->eip = 0x56f95cu; recomp_jump(c, 0x56f961u); return;
}
__attribute__((noinline)) void fn_0056f961(X86 *RECOMP_CTX c) {
    {   /* 0056f961 CALL 0x56d500 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f966u);
        recomp_call(c, 0x56d500u);
    }
    c->eip = 0x56f961u; recomp_jump(c, 0x56f966u); return;
}
__attribute__((noinline)) void fn_0056f966(X86 *RECOMP_CTX c) {
    c->eip = 0x56f966u; recomp_jump(c, 0x56f9abu); return;  /* 0056f966 JMP 0x56f9ab */
}
__attribute__((noinline)) void fn_0056f968(X86 *RECOMP_CTX c) {
    {   /* 0056f968 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f96au; recomp_jump(c, 0x56f9abu); return; }  /* 0056f96a JE 0x56f9ab */
    c->eip = 0x56f96au; recomp_jump(c, 0x56f96cu); return;
}
__attribute__((noinline)) void fn_0056f96c(X86 *RECOMP_CTX c) {
    {   /* 0056f96c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f96eu; recomp_jump(c, 0x56f9abu); return; }  /* 0056f96e JE 0x56f9ab */
    c->eip = 0x56f96eu; recomp_jump(c, 0x56f970u); return;
}
__attribute__((noinline)) void fn_0056f970(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056f970 MOV ECX,ESI */
    {   /* 0056f972 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f977u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f972u; recomp_jump(c, 0x56f977u); return;
}
__attribute__((noinline)) void fn_0056f977(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056f977 MOV ECX,EAX */
    {   /* 0056f979 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f97eu);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56f979u; recomp_jump(c, 0x56f97eu); return;
}
__attribute__((noinline)) void fn_0056f97e(X86 *RECOMP_CTX c) {
    {   /* 0056f97e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f980 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f982 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f987u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f982u; recomp_jump(c, 0x56f987u); return;
}
__attribute__((noinline)) void fn_0056f987(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056f987 MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0056f98a OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056f991 ADD ESP,0x8 */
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
    c->r[1] = c->r[6];  /* 0056f994 MOV ECX,ESI */
    {   /* 0056f996 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f99bu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56f996u; recomp_jump(c, 0x56f99bu); return;
}
__attribute__((noinline)) void fn_0056f99b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0056f99b MOV EDX,dword ptr [EAX] */
    {   /* 0056f99d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f99f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056f9a1 MOV ECX,EAX */
    {   /* 0056f9a3 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x56f9a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x56f9a3u; recomp_jump(c, 0x56f9a6u); return;
}
__attribute__((noinline)) void fn_0056f9a6(X86 *RECOMP_CTX c) {
    {   /* 0056f9a6 CALL 0x5a5d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f9abu);
        recomp_call(c, 0x5a5d90u);
    }
    c->eip = 0x56f9a6u; recomp_jump(c, 0x56f9abu); return;
}
__attribute__((noinline)) void fn_0056f9ab(X86 *RECOMP_CTX c) {
    {   /* 0056f9ab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9ad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9af CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f9b4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f9afu; recomp_jump(c, 0x56f9b4u); return;
}
__attribute__((noinline)) void fn_0056f9b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0056f9b4 MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0056f9b7 ADD ESP,0x8 */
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
    {   /* 0056f9ba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9bc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9be CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f9c3u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x56f9beu; recomp_jump(c, 0x56f9c3u); return;
}
__attribute__((noinline)) void fn_0056f9c3(X86 *RECOMP_CTX c) {
    {   /* 0056f9c3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0056f9c4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0056f9c5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0056f9c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x56f9c6u; recomp_jump(c, 0x56f9c7u); return;
}
__attribute__((noinline)) void fn_0056f9c7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056f9c7 RET */
}
__attribute__((noinline)) void fn_0056f9d0(X86 *RECOMP_CTX c) {
    {   /* 0056f9d0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9d2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9d4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f9d9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f9d4u; recomp_jump(c, 0x56f9d9u); return;
}
__attribute__((noinline)) void fn_0056f9d9(X86 *RECOMP_CTX c) {
    {   /* 0056f9d9 ADD ESP,0x8 */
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
    {   /* 0056f9dc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f9deu; recomp_jump(c, 0x56fb98u); return; }  /* 0056f9de JE 0x56fb98 */
    c->eip = 0x56f9deu; recomp_jump(c, 0x56f9e4u); return;
}
__attribute__((noinline)) void fn_0056f9e4(X86 *RECOMP_CTX c) {
    {   /* 0056f9e4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9e8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56f9edu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f9e8u; recomp_jump(c, 0x56f9edu); return;
}
__attribute__((noinline)) void fn_0056f9ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056f9ed MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056f9f0 ADD ESP,0x8 */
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
    {   /* 0056f9f3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56f9f5u; recomp_jump(c, 0x56fb98u); return; }  /* 0056f9f5 JE 0x56fb98 */
    c->eip = 0x56f9f5u; recomp_jump(c, 0x56f9fbu); return;
}
__attribute__((noinline)) void fn_0056f9fb(X86 *RECOMP_CTX c) {
    {   /* 0056f9fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056f9ff CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fa04u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56f9ffu; recomp_jump(c, 0x56fa04u); return;
}
__attribute__((noinline)) void fn_0056fa04(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056fa04 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056fa07 ADD ESP,0x8 */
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
    {   /* 0056fa0a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fa0cu; recomp_jump(c, 0x56fb98u); return; }  /* 0056fa0c JE 0x56fb98 */
    c->eip = 0x56fa0cu; recomp_jump(c, 0x56fa12u); return;
}
__attribute__((noinline)) void fn_0056fa12(X86 *RECOMP_CTX c) {
    {   /* 0056fa12 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa14 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa16 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fa1bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fa16u; recomp_jump(c, 0x56fa1bu); return;
}
__attribute__((noinline)) void fn_0056fa1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056fa1b MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056fa1e ADD ESP,0x8 */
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
    {   /* 0056fa21 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056fa26 MOV ECX,EAX */
    {   /* 0056fa28 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fa2du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56fa28u; recomp_jump(c, 0x56fa2du); return;
}
__attribute__((noinline)) void fn_0056fa2d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056fa2d FLD float ptr [0x9f5b50] */
    {   /* 0056fa33 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056fa35 FNSTSW AX */
    {   /* 0056fa37 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56fa3au; recomp_jump(c, 0x56fb98u); return; }  /* 0056fa3a JP 0x56fb98 */
    c->eip = 0x56fa3au; recomp_jump(c, 0x56fa40u); return;
}
__attribute__((noinline)) void fn_0056fa40(X86 *RECOMP_CTX c) {
    {   /* 0056fa40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa41 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa42 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa43 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa44 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa49 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fa4eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56fa49u; recomp_jump(c, 0x56fa4eu); return;
}
__attribute__((noinline)) void fn_0056fa4e(X86 *RECOMP_CTX c) {
    {   /* 0056fa4e PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0056fa53 MOV EDI,EAX */
    {   /* 0056fa55 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fa5au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56fa55u; recomp_jump(c, 0x56fa5au); return;
}
__attribute__((noinline)) void fn_0056fa5a(X86 *RECOMP_CTX c) {
    {   /* 0056fa5a PUSH 0x3fe */
        uint32_t v_ = 0x3feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0056fa5f MOV EBX,EAX */
    {   /* 0056fa61 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fa66u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56fa61u; recomp_jump(c, 0x56fa66u); return;
}
__attribute__((noinline)) void fn_0056fa66(X86 *RECOMP_CTX c) {
    {   /* 0056fa66 PUSH 0x3ff */
        uint32_t v_ = 0x3ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0056fa6b MOV ESI,EAX */
    {   /* 0056fa6d CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fa72u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56fa6du; recomp_jump(c, 0x56fa72u); return;
}
__attribute__((noinline)) void fn_0056fa72(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0056fa72 MOV EBP,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 0056fa74 MOV AL,byte ptr [ESP + 0x28] */
    {   /* 0056fa78 NEG AL */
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
    {   /* 0056fa7a SBB EAX,EAX */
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
    {   /* 0056fa7c AND EAX,0xb */
        uint32_t r_ = (c->r[0] & 0xbu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056fa7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa80 PUSH 0x3fe */
        uint32_t v_ = 0x3feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fa85 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fa8au);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x56fa85u; recomp_jump(c, 0x56fa8au); return;
}
__attribute__((noinline)) void fn_0056fa8a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0056fa8a MOV CL,byte ptr [ESP + 0x2c] */
    {   /* 0056fa8e ADD ESP,0x18 */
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
    {   /* 0056fa91 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fa93u; recomp_jump(c, 0x56fb4bu); return; }  /* 0056fa93 JE 0x56fb4b */
    c->eip = 0x56fa93u; recomp_jump(c, 0x56fa99u); return;
}
__attribute__((noinline)) void fn_0056fa99(X86 *RECOMP_CTX c) {
    {   /* 0056fa99 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56fa9bu; recomp_jump(c, 0x56fb7cu); return; }  /* 0056fa9b JNE 0x56fb7c */
    c->eip = 0x56fa9bu; recomp_jump(c, 0x56faa1u); return;
}
__attribute__((noinline)) void fn_0056faa1(X86 *RECOMP_CTX c) {
    {   /* 0056faa1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56faa3u; recomp_jump(c, 0x56fab3u); return; }  /* 0056faa3 JE 0x56fab3 */
    c->eip = 0x56faa3u; recomp_jump(c, 0x56faa5u); return;
}
__attribute__((noinline)) void fn_0056faa5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0056faa5 MOV ECX,EDI */
    {   /* 0056faa7 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56faacu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56faa7u; recomp_jump(c, 0x56faacu); return;
}
__attribute__((noinline)) void fn_0056faac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056faac MOV ECX,EAX */
    {   /* 0056faae CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fab3u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56faaeu; recomp_jump(c, 0x56fab3u); return;
}
__attribute__((noinline)) void fn_0056fab3(X86 *RECOMP_CTX c) {
    {   /* 0056fab3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fab5u; recomp_jump(c, 0x56fac5u); return; }  /* 0056fab5 JE 0x56fac5 */
    c->eip = 0x56fab5u; recomp_jump(c, 0x56fab7u); return;
}
__attribute__((noinline)) void fn_0056fab7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0056fab7 MOV ECX,EBX */
    {   /* 0056fab9 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fabeu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fab9u; recomp_jump(c, 0x56fabeu); return;
}
__attribute__((noinline)) void fn_0056fabe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fabe MOV ECX,EAX */
    {   /* 0056fac0 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fac5u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56fac0u; recomp_jump(c, 0x56fac5u); return;
}
__attribute__((noinline)) void fn_0056fac5(X86 *RECOMP_CTX c) {
    {   /* 0056fac5 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fac7u; recomp_jump(c, 0x56fad7u); return; }  /* 0056fac7 JE 0x56fad7 */
    c->eip = 0x56fac7u; recomp_jump(c, 0x56fac9u); return;
}
__attribute__((noinline)) void fn_0056fac9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0056fac9 MOV ECX,EBP */
    {   /* 0056facb CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fad0u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56facbu; recomp_jump(c, 0x56fad0u); return;
}
__attribute__((noinline)) void fn_0056fad0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fad0 MOV ECX,EAX */
    {   /* 0056fad2 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fad7u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56fad2u; recomp_jump(c, 0x56fad7u); return;
}
__attribute__((noinline)) void fn_0056fad7(X86 *RECOMP_CTX c) {
    {   /* 0056fad7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56fad9u; recomp_jump(c, 0x56fae6u); return; }  /* 0056fad9 JNE 0x56fae6 */
    c->eip = 0x56fad9u; recomp_jump(c, 0x56fadbu); return;
}
__attribute__((noinline)) void fn_0056fadb(X86 *RECOMP_CTX c) {
    {   /* 0056fadb CALL 0x56d620 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fae0u);
        recomp_call(c, 0x56d620u);
    }
    c->eip = 0x56fadbu; recomp_jump(c, 0x56fae0u); return;
}
__attribute__((noinline)) void fn_0056fae0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056fae0 MOV ESI,EAX */
    {   /* 0056fae2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fae4u; recomp_jump(c, 0x56fb04u); return; }  /* 0056fae4 JE 0x56fb04 */
    c->eip = 0x56fae4u; recomp_jump(c, 0x56fae6u); return;
}
__attribute__((noinline)) void fn_0056fae6(X86 *RECOMP_CTX c) {
    {   /* 0056fae6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fae8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056faea CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56faefu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56faeau; recomp_jump(c, 0x56faefu); return;
}
__attribute__((noinline)) void fn_0056faef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056faef MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056faf2 ADD ESP,0x8 */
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
    {   /* 0056faf5 PUSH 0x447f8000 */
        uint32_t v_ = 0x447f8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fafa PUSH 0x1771 */
        uint32_t v_ = 0x1771u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056faff CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb04u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x56faffu; recomp_jump(c, 0x56fb04u); return;
}
__attribute__((noinline)) void fn_0056fb04(X86 *RECOMP_CTX c) {
    {   /* 0056fb04 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fb06 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fb08 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb0du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fb08u; recomp_jump(c, 0x56fb0du); return;
}
__attribute__((noinline)) void fn_0056fb0d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056fb0d MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0056fb10 AND byte ptr [EAX + 0x100],0xfe */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056fb17 ADD ESP,0x8 */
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
    {   /* 0056fb1a CALL 0x5a5d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb1fu);
        recomp_call(c, 0x5a5d90u);
    }
    c->eip = 0x56fb1au; recomp_jump(c, 0x56fb1fu); return;
}
__attribute__((noinline)) void fn_0056fb1f(X86 *RECOMP_CTX c) {
    {   /* 0056fb1f CALL 0x56d700 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb24u);
        recomp_call(c, 0x56d700u);
    }
    c->eip = 0x56fb1fu; recomp_jump(c, 0x56fb24u); return;
}
__attribute__((noinline)) void fn_0056fb24(X86 *RECOMP_CTX c) {
    {   /* 0056fb24 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fb26u; recomp_jump(c, 0x56fb7cu); return; }  /* 0056fb26 JE 0x56fb7c */
    c->eip = 0x56fb26u; recomp_jump(c, 0x56fb28u); return;
}
__attribute__((noinline)) void fn_0056fb28(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056fb28 MOV ECX,ESI */
    {   /* 0056fb2a CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb2fu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fb2au; recomp_jump(c, 0x56fb2fu); return;
}
__attribute__((noinline)) void fn_0056fb2f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4cu));  /* 0056fb2f MOV ECX,dword ptr [EAX + 0x4c] */
    {   /* 0056fb32 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fb34u; recomp_jump(c, 0x56fb3bu); return; }  /* 0056fb34 JE 0x56fb3b */
    c->eip = 0x56fb34u; recomp_jump(c, 0x56fb36u); return;
}
__attribute__((noinline)) void fn_0056fb36(X86 *RECOMP_CTX c) {
    {   /* 0056fb36 CALL 0x580ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb3bu);
        recomp_call(c, 0x580ba0u);
    }
    c->eip = 0x56fb36u; recomp_jump(c, 0x56fb3bu); return;
}
__attribute__((noinline)) void fn_0056fb3b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056fb3b MOV ECX,ESI */
    {   /* 0056fb3d CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb42u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fb3du; recomp_jump(c, 0x56fb42u); return;
}
__attribute__((noinline)) void fn_0056fb42(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fb42 MOV ECX,EAX */
    {   /* 0056fb44 CALL 0x577af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb49u);
        recomp_call(c, 0x577af0u);
    }
    c->eip = 0x56fb44u; recomp_jump(c, 0x56fb49u); return;
}
__attribute__((noinline)) void fn_0056fb49(X86 *RECOMP_CTX c) {
    c->eip = 0x56fb49u; recomp_jump(c, 0x56fb7cu); return;  /* 0056fb49 JMP 0x56fb7c */
}
__attribute__((noinline)) void fn_0056fb4b(X86 *RECOMP_CTX c) {
    {   /* 0056fb4b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fb4du; recomp_jump(c, 0x56fb7cu); return; }  /* 0056fb4d JE 0x56fb7c */
    c->eip = 0x56fb4du; recomp_jump(c, 0x56fb4fu); return;
}
__attribute__((noinline)) void fn_0056fb4f(X86 *RECOMP_CTX c) {
    {   /* 0056fb4f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fb51u; recomp_jump(c, 0x56fb7cu); return; }  /* 0056fb51 JE 0x56fb7c */
    c->eip = 0x56fb51u; recomp_jump(c, 0x56fb53u); return;
}
__attribute__((noinline)) void fn_0056fb53(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056fb53 MOV ECX,ESI */
    {   /* 0056fb55 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb5au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fb55u; recomp_jump(c, 0x56fb5au); return;
}
__attribute__((noinline)) void fn_0056fb5a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fb5a MOV ECX,EAX */
    {   /* 0056fb5c CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb61u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56fb5cu; recomp_jump(c, 0x56fb61u); return;
}
__attribute__((noinline)) void fn_0056fb61(X86 *RECOMP_CTX c) {
    {   /* 0056fb61 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fb63 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fb65 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb6au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fb65u; recomp_jump(c, 0x56fb6au); return;
}
__attribute__((noinline)) void fn_0056fb6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056fb6a MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0056fb6d OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056fb74 ADD ESP,0x8 */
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
    {   /* 0056fb77 CALL 0x5a5d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb7cu);
        recomp_call(c, 0x5a5d90u);
    }
    c->eip = 0x56fb77u; recomp_jump(c, 0x56fb7cu); return;
}
__attribute__((noinline)) void fn_0056fb7c(X86 *RECOMP_CTX c) {
    {   /* 0056fb7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fb7e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fb80 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb85u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fb80u; recomp_jump(c, 0x56fb85u); return;
}
__attribute__((noinline)) void fn_0056fb85(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0056fb85 MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0056fb88 ADD ESP,0x8 */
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
    {   /* 0056fb8b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fb8d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fb8f CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fb94u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x56fb8fu; recomp_jump(c, 0x56fb94u); return;
}
__attribute__((noinline)) void fn_0056fb94(X86 *RECOMP_CTX c) {
    {   /* 0056fb94 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0056fb95 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0056fb96 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0056fb97 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x56fb97u; recomp_jump(c, 0x56fb98u); return;
}
__attribute__((noinline)) void fn_0056fb98(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056fb98 RET */
}
__attribute__((noinline)) void fn_0056fba0(X86 *RECOMP_CTX c) {
    {   /* 0056fba0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fba2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fba4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fba9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fba4u; recomp_jump(c, 0x56fba9u); return;
}
__attribute__((noinline)) void fn_0056fba9(X86 *RECOMP_CTX c) {
    {   /* 0056fba9 ADD ESP,0x8 */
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
    {   /* 0056fbac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fbaeu; recomp_jump(c, 0x56fd5cu); return; }  /* 0056fbae JE 0x56fd5c */
    c->eip = 0x56fbaeu; recomp_jump(c, 0x56fbb4u); return;
}
__attribute__((noinline)) void fn_0056fbb4(X86 *RECOMP_CTX c) {
    {   /* 0056fbb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fbb6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fbb8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fbbdu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fbb8u; recomp_jump(c, 0x56fbbdu); return;
}
__attribute__((noinline)) void fn_0056fbbd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056fbbd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056fbc0 ADD ESP,0x8 */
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
    {   /* 0056fbc3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fbc5u; recomp_jump(c, 0x56fd5cu); return; }  /* 0056fbc5 JE 0x56fd5c */
    c->eip = 0x56fbc5u; recomp_jump(c, 0x56fbcbu); return;
}
__attribute__((noinline)) void fn_0056fbcb(X86 *RECOMP_CTX c) {
    {   /* 0056fbcb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fbcd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fbcf CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fbd4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fbcfu; recomp_jump(c, 0x56fbd4u); return;
}
__attribute__((noinline)) void fn_0056fbd4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056fbd4 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056fbd7 ADD ESP,0x8 */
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
    {   /* 0056fbda TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fbdcu; recomp_jump(c, 0x56fd5cu); return; }  /* 0056fbdc JE 0x56fd5c */
    c->eip = 0x56fbdcu; recomp_jump(c, 0x56fbe2u); return;
}
__attribute__((noinline)) void fn_0056fbe2(X86 *RECOMP_CTX c) {
    {   /* 0056fbe2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fbe4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fbe6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fbebu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fbe6u; recomp_jump(c, 0x56fbebu); return;
}
__attribute__((noinline)) void fn_0056fbeb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056fbeb MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056fbee ADD ESP,0x8 */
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
    {   /* 0056fbf1 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056fbf6 MOV ECX,EAX */
    {   /* 0056fbf8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fbfdu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56fbf8u; recomp_jump(c, 0x56fbfdu); return;
}
__attribute__((noinline)) void fn_0056fbfd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056fbfd FLD float ptr [0x9f5b50] */
    {   /* 0056fc03 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056fc05 FNSTSW AX */
    {   /* 0056fc07 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56fc0au; recomp_jump(c, 0x56fd5cu); return; }  /* 0056fc0a JP 0x56fd5c */
    c->eip = 0x56fc0au; recomp_jump(c, 0x56fc10u); return;
}
__attribute__((noinline)) void fn_0056fc10(X86 *RECOMP_CTX c) {
    {   /* 0056fc10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fc11 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fc12 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fc13 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fc14 PUSH 0x3eb */
        uint32_t v_ = 0x3ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fc19 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc1eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56fc19u; recomp_jump(c, 0x56fc1eu); return;
}
__attribute__((noinline)) void fn_0056fc1e(X86 *RECOMP_CTX c) {
    {   /* 0056fc1e PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0056fc23 MOV EDI,EAX */
    {   /* 0056fc25 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc2au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56fc25u; recomp_jump(c, 0x56fc2au); return;
}
__attribute__((noinline)) void fn_0056fc2a(X86 *RECOMP_CTX c) {
    {   /* 0056fc2a PUSH 0x3fe */
        uint32_t v_ = 0x3feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0056fc2f MOV ESI,EAX */
    {   /* 0056fc31 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc36u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56fc31u; recomp_jump(c, 0x56fc36u); return;
}
__attribute__((noinline)) void fn_0056fc36(X86 *RECOMP_CTX c) {
    {   /* 0056fc36 PUSH 0x3ff */
        uint32_t v_ = 0x3ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0056fc3b MOV EBX,EAX */
    {   /* 0056fc3d CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc42u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x56fc3du; recomp_jump(c, 0x56fc42u); return;
}
__attribute__((noinline)) void fn_0056fc42(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0056fc42 MOV EBP,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 0056fc44 MOV AL,byte ptr [ESP + 0x28] */
    {   /* 0056fc48 NEG AL */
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
    {   /* 0056fc4a SBB EAX,EAX */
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
    {   /* 0056fc4c AND EAX,0xb */
        uint32_t r_ = (c->r[0] & 0xbu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056fc4f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fc50 PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fc55 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc5au);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x56fc55u; recomp_jump(c, 0x56fc5au); return;
}
__attribute__((noinline)) void fn_0056fc5a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0056fc5a MOV CL,byte ptr [ESP + 0x2c] */
    {   /* 0056fc5e ADD ESP,0x18 */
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
    {   /* 0056fc61 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fc63u; recomp_jump(c, 0x56fd0fu); return; }  /* 0056fc63 JE 0x56fd0f */
    c->eip = 0x56fc63u; recomp_jump(c, 0x56fc69u); return;
}
__attribute__((noinline)) void fn_0056fc69(X86 *RECOMP_CTX c) {
    {   /* 0056fc69 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56fc6bu; recomp_jump(c, 0x56fd40u); return; }  /* 0056fc6b JNE 0x56fd40 */
    c->eip = 0x56fc6bu; recomp_jump(c, 0x56fc71u); return;
}
__attribute__((noinline)) void fn_0056fc71(X86 *RECOMP_CTX c) {
    {   /* 0056fc71 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fc73u; recomp_jump(c, 0x56fc83u); return; }  /* 0056fc73 JE 0x56fc83 */
    c->eip = 0x56fc73u; recomp_jump(c, 0x56fc75u); return;
}
__attribute__((noinline)) void fn_0056fc75(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0056fc75 MOV ECX,EDI */
    {   /* 0056fc77 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc7cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fc77u; recomp_jump(c, 0x56fc7cu); return;
}
__attribute__((noinline)) void fn_0056fc7c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fc7c MOV ECX,EAX */
    {   /* 0056fc7e CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc83u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56fc7eu; recomp_jump(c, 0x56fc83u); return;
}
__attribute__((noinline)) void fn_0056fc83(X86 *RECOMP_CTX c) {
    {   /* 0056fc83 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fc85u; recomp_jump(c, 0x56fc95u); return; }  /* 0056fc85 JE 0x56fc95 */
    c->eip = 0x56fc85u; recomp_jump(c, 0x56fc87u); return;
}
__attribute__((noinline)) void fn_0056fc87(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0056fc87 MOV ECX,EBX */
    {   /* 0056fc89 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc8eu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fc89u; recomp_jump(c, 0x56fc8eu); return;
}
__attribute__((noinline)) void fn_0056fc8e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fc8e MOV ECX,EAX */
    {   /* 0056fc90 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fc95u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56fc90u; recomp_jump(c, 0x56fc95u); return;
}
__attribute__((noinline)) void fn_0056fc95(X86 *RECOMP_CTX c) {
    {   /* 0056fc95 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fc97u; recomp_jump(c, 0x56fca7u); return; }  /* 0056fc97 JE 0x56fca7 */
    c->eip = 0x56fc97u; recomp_jump(c, 0x56fc99u); return;
}
__attribute__((noinline)) void fn_0056fc99(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0056fc99 MOV ECX,EBP */
    {   /* 0056fc9b CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fca0u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fc9bu; recomp_jump(c, 0x56fca0u); return;
}
__attribute__((noinline)) void fn_0056fca0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fca0 MOV ECX,EAX */
    {   /* 0056fca2 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fca7u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56fca2u; recomp_jump(c, 0x56fca7u); return;
}
__attribute__((noinline)) void fn_0056fca7(X86 *RECOMP_CTX c) {
    {   /* 0056fca7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56fca9u; recomp_jump(c, 0x56fcb4u); return; }  /* 0056fca9 JNE 0x56fcb4 */
    c->eip = 0x56fca9u; recomp_jump(c, 0x56fcabu); return;
}
__attribute__((noinline)) void fn_0056fcab(X86 *RECOMP_CTX c) {
    {   /* 0056fcab CALL 0x56d770 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fcb0u);
        recomp_call(c, 0x56d770u);
    }
    c->eip = 0x56fcabu; recomp_jump(c, 0x56fcb0u); return;
}
__attribute__((noinline)) void fn_0056fcb0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056fcb0 MOV ESI,EAX */
    c->eip = 0x56fcb2u; recomp_jump(c, 0x56fcbeu); return;  /* 0056fcb2 JMP 0x56fcbe */
}
__attribute__((noinline)) void fn_0056fcb4(X86 *RECOMP_CTX c) {
    {   /* 0056fcb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fcb6 CALL 0x56d850 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fcbbu);
        recomp_call(c, 0x56d850u);
    }
    c->eip = 0x56fcb6u; recomp_jump(c, 0x56fcbbu); return;
}
__attribute__((noinline)) void fn_0056fcbb(X86 *RECOMP_CTX c) {
    {   /* 0056fcbb ADD ESP,0x4 */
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
    c->eip = 0x56fcbbu; recomp_jump(c, 0x56fcbeu); return;
}
__attribute__((noinline)) void fn_0056fcbe(X86 *RECOMP_CTX c) {
    {   /* 0056fcbe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fcc0u; recomp_jump(c, 0x56fce0u); return; }  /* 0056fcc0 JE 0x56fce0 */
    c->eip = 0x56fcc0u; recomp_jump(c, 0x56fcc2u); return;
}
__attribute__((noinline)) void fn_0056fcc2(X86 *RECOMP_CTX c) {
    {   /* 0056fcc2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fcc4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fcc6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fccbu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fcc6u; recomp_jump(c, 0x56fccbu); return;
}
__attribute__((noinline)) void fn_0056fccb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056fccb MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056fcce ADD ESP,0x8 */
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
    {   /* 0056fcd1 PUSH 0x447a8000 */
        uint32_t v_ = 0x447a8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fcd6 PUSH 0x1771 */
        uint32_t v_ = 0x1771u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fcdb CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fce0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x56fcdbu; recomp_jump(c, 0x56fce0u); return;
}
__attribute__((noinline)) void fn_0056fce0(X86 *RECOMP_CTX c) {
    {   /* 0056fce0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fce2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fce4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fce9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fce4u; recomp_jump(c, 0x56fce9u); return;
}
__attribute__((noinline)) void fn_0056fce9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056fce9 MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0056fcec AND byte ptr [EAX + 0x100],0xfe */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056fcf3 ADD ESP,0x8 */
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
    {   /* 0056fcf6 CALL 0x5a5d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fcfbu);
        recomp_call(c, 0x5a5d90u);
    }
    c->eip = 0x56fcf6u; recomp_jump(c, 0x56fcfbu); return;
}
__attribute__((noinline)) void fn_0056fcfb(X86 *RECOMP_CTX c) {
    {   /* 0056fcfb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fcfdu; recomp_jump(c, 0x56fd40u); return; }  /* 0056fcfd JE 0x56fd40 */
    c->eip = 0x56fcfdu; recomp_jump(c, 0x56fcffu); return;
}
__attribute__((noinline)) void fn_0056fcff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056fcff MOV ECX,ESI */
    {   /* 0056fd01 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd06u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fd01u; recomp_jump(c, 0x56fd06u); return;
}
__attribute__((noinline)) void fn_0056fd06(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fd06 MOV ECX,EAX */
    {   /* 0056fd08 CALL 0x577af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd0du);
        recomp_call(c, 0x577af0u);
    }
    c->eip = 0x56fd08u; recomp_jump(c, 0x56fd0du); return;
}
__attribute__((noinline)) void fn_0056fd0d(X86 *RECOMP_CTX c) {
    c->eip = 0x56fd0du; recomp_jump(c, 0x56fd40u); return;  /* 0056fd0d JMP 0x56fd40 */
}
__attribute__((noinline)) void fn_0056fd0f(X86 *RECOMP_CTX c) {
    {   /* 0056fd0f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fd11u; recomp_jump(c, 0x56fd40u); return; }  /* 0056fd11 JE 0x56fd40 */
    c->eip = 0x56fd11u; recomp_jump(c, 0x56fd13u); return;
}
__attribute__((noinline)) void fn_0056fd13(X86 *RECOMP_CTX c) {
    {   /* 0056fd13 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fd15u; recomp_jump(c, 0x56fd40u); return; }  /* 0056fd15 JE 0x56fd40 */
    c->eip = 0x56fd15u; recomp_jump(c, 0x56fd17u); return;
}
__attribute__((noinline)) void fn_0056fd17(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0056fd17 MOV ECX,ESI */
    {   /* 0056fd19 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd1eu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x56fd19u; recomp_jump(c, 0x56fd1eu); return;
}
__attribute__((noinline)) void fn_0056fd1e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0056fd1e MOV ECX,EAX */
    {   /* 0056fd20 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd25u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x56fd20u; recomp_jump(c, 0x56fd25u); return;
}
__attribute__((noinline)) void fn_0056fd25(X86 *RECOMP_CTX c) {
    {   /* 0056fd25 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd27 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd29 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd2eu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fd29u; recomp_jump(c, 0x56fd2eu); return;
}
__attribute__((noinline)) void fn_0056fd2e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0056fd2e MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0056fd31 OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0056fd38 ADD ESP,0x8 */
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
    {   /* 0056fd3b CALL 0x5a5d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd40u);
        recomp_call(c, 0x5a5d90u);
    }
    c->eip = 0x56fd3bu; recomp_jump(c, 0x56fd40u); return;
}
__attribute__((noinline)) void fn_0056fd40(X86 *RECOMP_CTX c) {
    {   /* 0056fd40 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd42 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd44 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd49u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fd44u; recomp_jump(c, 0x56fd49u); return;
}
__attribute__((noinline)) void fn_0056fd49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0056fd49 MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0056fd4c ADD ESP,0x8 */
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
    {   /* 0056fd4f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd51 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd53 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd58u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x56fd53u; recomp_jump(c, 0x56fd58u); return;
}
__attribute__((noinline)) void fn_0056fd58(X86 *RECOMP_CTX c) {
    {   /* 0056fd58 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0056fd59 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0056fd5a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0056fd5b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x56fd5bu; recomp_jump(c, 0x56fd5cu); return;
}
__attribute__((noinline)) void fn_0056fd5c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056fd5c RET */
}
__attribute__((noinline)) void fn_0056fd60(X86 *RECOMP_CTX c) {
    {   /* 0056fd60 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd62 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd64 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd69u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fd64u; recomp_jump(c, 0x56fd69u); return;
}
__attribute__((noinline)) void fn_0056fd69(X86 *RECOMP_CTX c) {
    {   /* 0056fd69 ADD ESP,0x8 */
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
    {   /* 0056fd6c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fd6eu; recomp_jump(c, 0x56fe77u); return; }  /* 0056fd6e JE 0x56fe77 */
    c->eip = 0x56fd6eu; recomp_jump(c, 0x56fd74u); return;
}
__attribute__((noinline)) void fn_0056fd74(X86 *RECOMP_CTX c) {
    {   /* 0056fd74 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd76 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd78 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd7du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fd78u; recomp_jump(c, 0x56fd7du); return;
}
__attribute__((noinline)) void fn_0056fd7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056fd7d MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056fd80 ADD ESP,0x8 */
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
    {   /* 0056fd83 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fd85u; recomp_jump(c, 0x56fe77u); return; }  /* 0056fd85 JE 0x56fe77 */
    c->eip = 0x56fd85u; recomp_jump(c, 0x56fd8bu); return;
}
__attribute__((noinline)) void fn_0056fd8b(X86 *RECOMP_CTX c) {
    {   /* 0056fd8b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd8d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fd8f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fd94u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fd8fu; recomp_jump(c, 0x56fd94u); return;
}
__attribute__((noinline)) void fn_0056fd94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056fd94 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056fd97 ADD ESP,0x8 */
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
    {   /* 0056fd9a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fd9cu; recomp_jump(c, 0x56fe77u); return; }  /* 0056fd9c JE 0x56fe77 */
    c->eip = 0x56fd9cu; recomp_jump(c, 0x56fda2u); return;
}
__attribute__((noinline)) void fn_0056fda2(X86 *RECOMP_CTX c) {
    {   /* 0056fda2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fda4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fda6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fdabu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fda6u; recomp_jump(c, 0x56fdabu); return;
}
__attribute__((noinline)) void fn_0056fdab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056fdab MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056fdae ADD ESP,0x8 */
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
    {   /* 0056fdb1 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056fdb6 MOV ECX,EAX */
    {   /* 0056fdb8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fdbdu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56fdb8u; recomp_jump(c, 0x56fdbdu); return;
}
__attribute__((noinline)) void fn_0056fdbd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056fdbd FLD float ptr [0x9f5b50] */
    {   /* 0056fdc3 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056fdc5 FNSTSW AX */
    {   /* 0056fdc7 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56fdcau; recomp_jump(c, 0x56fe77u); return; }  /* 0056fdca JP 0x56fe77 */
    c->eip = 0x56fdcau; recomp_jump(c, 0x56fdd0u); return;
}
__attribute__((noinline)) void fn_0056fdd0(X86 *RECOMP_CTX c) {
    {   /* 0056fdd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fdd1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fdd2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fdd4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fdd6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fddbu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fdd6u; recomp_jump(c, 0x56fddbu); return;
}
__attribute__((noinline)) void fn_0056fddb(X86 *RECOMP_CTX c) {
    {   /* 0056fddb ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 0056fdde MOV EDI,EAX */
    c->r[1] = rd32((c->r[7] + 0x68u));  /* 0056fde0 MOV ECX,dword ptr [EDI + 0x68] */
    {   /* 0056fde3 PUSH 0x1771 */
        uint32_t v_ = 0x1771u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fde8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fdedu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56fde8u; recomp_jump(c, 0x56fdedu); return;
}
__attribute__((noinline)) void fn_0056fded(X86 *RECOMP_CTX c) {
    {   /* 0056fded CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fdf2u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x56fdedu; recomp_jump(c, 0x56fdf2u); return;
}
__attribute__((noinline)) void fn_0056fdf2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0056fdf2 MOV ESI,EAX */
    {   /* 0056fdf4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x56fdf6u; recomp_jump(c, 0x56fe0fu); return; }  /* 0056fdf6 JNE 0x56fe0f */
    c->eip = 0x56fdf6u; recomp_jump(c, 0x56fdf8u); return;
}
__attribute__((noinline)) void fn_0056fdf8(X86 *RECOMP_CTX c) {
    {   /* 0056fdf8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fdfa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fdfb CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fe00u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fdfbu; recomp_jump(c, 0x56fe00u); return;
}
__attribute__((noinline)) void fn_0056fe00(X86 *RECOMP_CTX c) {
    {   /* 0056fe00 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0056fe03 MOV ECX,EAX */
    {   /* 0056fe05 CALL 0x570fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fe0au);
        recomp_call(c, 0x570fd0u);
    }
    c->eip = 0x56fe05u; recomp_jump(c, 0x56fe0au); return;
}
__attribute__((noinline)) void fn_0056fe0a(X86 *RECOMP_CTX c) {
    c->r[6] = 0x3ebu;  /* 0056fe0a MOV ESI,0x3eb */
    c->eip = 0x56fe0au; recomp_jump(c, 0x56fe0fu); return;
}
__attribute__((noinline)) void fn_0056fe0f(X86 *RECOMP_CTX c) {
    {   /* 0056fe0f PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe11 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fe16u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x56fe11u; recomp_jump(c, 0x56fe16u); return;
}
__attribute__((noinline)) void fn_0056fe16(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0xfffffc16u);  /* 0056fe16 LEA EAX,dword ptr [ESI + -0x3ea] */
    {   /* 0056fe1c ADD ESP,0x4 */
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
    {   /* 0056fe1f CMP EAX,0x15 */
        uint32_t a_ = c->r[0], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x56fe22u; recomp_jump(c, 0x56fe5fu); return; }  /* 0056fe22 JA 0x56fe5f */
    c->eip = 0x56fe22u; recomp_jump(c, 0x56fe24u); return;
}
__attribute__((noinline)) void fn_0056fe24(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x56fe8cu)));  /* 0056fe24 MOVZX EAX,byte ptr [EAX + 0x56fe8c] */
    {   /* 0056fe2b JMP dword ptr [EAX*0x4 + 0x56fe78] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x56fe78u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0056fe32(X86 *RECOMP_CTX c) {
    {   /* 0056fe32 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe34 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe36 CALL 0x56f800 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fe3bu);
        recomp_call(c, 0x56f800u);
    }
    c->eip = 0x56fe36u; recomp_jump(c, 0x56fe3bu); return;
}
__attribute__((noinline)) void fn_0056fe3b(X86 *RECOMP_CTX c) {
    c->eip = 0x56fe3bu; recomp_jump(c, 0x56fe5cu); return;  /* 0056fe3b JMP 0x56fe5c */
}
__attribute__((noinline)) void fn_0056fe3d(X86 *RECOMP_CTX c) {
    {   /* 0056fe3d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe3f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe41 CALL 0x56f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fe46u);
        recomp_call(c, 0x56f9d0u);
    }
    c->eip = 0x56fe41u; recomp_jump(c, 0x56fe46u); return;
}
__attribute__((noinline)) void fn_0056fe46(X86 *RECOMP_CTX c) {
    c->eip = 0x56fe46u; recomp_jump(c, 0x56fe5cu); return;  /* 0056fe46 JMP 0x56fe5c */
}
__attribute__((noinline)) void fn_0056fe48(X86 *RECOMP_CTX c) {
    {   /* 0056fe48 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe4a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe4c CALL 0x56fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fe51u);
        recomp_call(c, 0x56fba0u);
    }
    c->eip = 0x56fe4cu; recomp_jump(c, 0x56fe51u); return;
}
__attribute__((noinline)) void fn_0056fe51(X86 *RECOMP_CTX c) {
    c->eip = 0x56fe51u; recomp_jump(c, 0x56fe5cu); return;  /* 0056fe51 JMP 0x56fe5c */
}
__attribute__((noinline)) void fn_0056fe53(X86 *RECOMP_CTX c) {
    {   /* 0056fe53 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe55 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe57 CALL 0x56d920 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fe5cu);
        recomp_call(c, 0x56d920u);
    }
    c->eip = 0x56fe57u; recomp_jump(c, 0x56fe5cu); return;
}
__attribute__((noinline)) void fn_0056fe5c(X86 *RECOMP_CTX c) {
    {   /* 0056fe5c ADD ESP,0x8 */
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
    c->eip = 0x56fe5cu; recomp_jump(c, 0x56fe5fu); return;
}
__attribute__((noinline)) void fn_0056fe5f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0056fe5f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0056fe65 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe67 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fe69 CALL 0x5db140 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fe6eu);
        recomp_call(c, 0x5db140u);
    }
    c->eip = 0x56fe69u; recomp_jump(c, 0x56fe6eu); return;
}
__attribute__((noinline)) void fn_0056fe6e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0056fe6e MOV ECX,EDI */
    {   /* 0056fe70 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0056fe71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x56fe72u; recomp_jump(c, 0x570680u); return;  /* 0056fe72 JMP 0x570680 */
}
__attribute__((noinline)) void fn_0056fe77(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056fe77 RET */
}
__attribute__((noinline)) void fn_0056feb0(X86 *RECOMP_CTX c) {
    {   /* 0056feb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056feb2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056feb4 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56feb9u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56feb4u; recomp_jump(c, 0x56feb9u); return;
}
__attribute__((noinline)) void fn_0056feb9(X86 *RECOMP_CTX c) {
    {   /* 0056feb9 ADD ESP,0x8 */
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
    {   /* 0056febc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56febeu; recomp_jump(c, 0x56ff6cu); return; }  /* 0056febe JE 0x56ff6c */
    c->eip = 0x56febeu; recomp_jump(c, 0x56fec4u); return;
}
__attribute__((noinline)) void fn_0056fec4(X86 *RECOMP_CTX c) {
    {   /* 0056fec4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fec6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fec8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fecdu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fec8u; recomp_jump(c, 0x56fecdu); return;
}
__attribute__((noinline)) void fn_0056fecd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056fecd MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056fed0 ADD ESP,0x8 */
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
    {   /* 0056fed3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56fed5u; recomp_jump(c, 0x56ff6cu); return; }  /* 0056fed5 JE 0x56ff6c */
    c->eip = 0x56fed5u; recomp_jump(c, 0x56fedbu); return;
}
__attribute__((noinline)) void fn_0056fedb(X86 *RECOMP_CTX c) {
    {   /* 0056fedb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fedd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fedf CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fee4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fedfu; recomp_jump(c, 0x56fee4u); return;
}
__attribute__((noinline)) void fn_0056fee4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056fee4 MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056fee7 ADD ESP,0x8 */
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
    {   /* 0056feea TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56feecu; recomp_jump(c, 0x56ff6cu); return; }  /* 0056feec JE 0x56ff6c */
    c->eip = 0x56feecu; recomp_jump(c, 0x56feeeu); return;
}
__attribute__((noinline)) void fn_0056feee(X86 *RECOMP_CTX c) {
    {   /* 0056feee PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fef0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fef2 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56fef7u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56fef2u; recomp_jump(c, 0x56fef7u); return;
}
__attribute__((noinline)) void fn_0056fef7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056fef7 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056fefa ADD ESP,0x8 */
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
    {   /* 0056fefd PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ff02 MOV ECX,EAX */
    {   /* 0056ff04 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff09u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56ff04u; recomp_jump(c, 0x56ff09u); return;
}
__attribute__((noinline)) void fn_0056ff09(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ff09 FLD float ptr [0x9f5b50] */
    {   /* 0056ff0f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056ff11 FNSTSW AX */
    {   /* 0056ff13 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56ff16u; recomp_jump(c, 0x56ff6cu); return; }  /* 0056ff16 JP 0x56ff6c */
    c->eip = 0x56ff16u; recomp_jump(c, 0x56ff18u); return;
}
__attribute__((noinline)) void fn_0056ff18(X86 *RECOMP_CTX c) {
    {   /* 0056ff18 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff19 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff1b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff1d CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff22u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ff1du; recomp_jump(c, 0x56ff22u); return;
}
__attribute__((noinline)) void fn_0056ff22(X86 *RECOMP_CTX c) {
    {   /* 0056ff22 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0056ff26 MOV ESI,EAX */
    {   /* 0056ff28 CALL 0x56f800 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff2du);
        recomp_call(c, 0x56f800u);
    }
    c->eip = 0x56ff28u; recomp_jump(c, 0x56ff2du); return;
}
__attribute__((noinline)) void fn_0056ff2d(X86 *RECOMP_CTX c) {
    {   /* 0056ff2d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff2f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff31 CALL 0x56f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff36u);
        recomp_call(c, 0x56f9d0u);
    }
    c->eip = 0x56ff31u; recomp_jump(c, 0x56ff36u); return;
}
__attribute__((noinline)) void fn_0056ff36(X86 *RECOMP_CTX c) {
    {   /* 0056ff36 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff38 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff3a CALL 0x56fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff3fu);
        recomp_call(c, 0x56fba0u);
    }
    c->eip = 0x56ff3au; recomp_jump(c, 0x56ff3fu); return;
}
__attribute__((noinline)) void fn_0056ff3f(X86 *RECOMP_CTX c) {
    {   /* 0056ff3f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff41 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff43 CALL 0x56d920 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff48u);
        recomp_call(c, 0x56d920u);
    }
    c->eip = 0x56ff43u; recomp_jump(c, 0x56ff48u); return;
}
__attribute__((noinline)) void fn_0056ff48(X86 *RECOMP_CTX c) {
    {   /* 0056ff48 ADD ESP,0x28 */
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
    c->r[1] = c->r[6];  /* 0056ff4b MOV ECX,ESI */
    {   /* 0056ff4d CALL 0x571a50 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff52u);
        recomp_call(c, 0x571a50u);
    }
    c->eip = 0x56ff4du; recomp_jump(c, 0x56ff52u); return;
}
__attribute__((noinline)) void fn_0056ff52(X86 *RECOMP_CTX c) {
    {   /* 0056ff52 CALL 0x56df60 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff57u);
        recomp_call(c, 0x56df60u);
    }
    c->eip = 0x56ff52u; recomp_jump(c, 0x56ff57u); return;
}
__attribute__((noinline)) void fn_0056ff57(X86 *RECOMP_CTX c) {
    {   /* 0056ff57 CALL 0x56eb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff5cu);
        recomp_call(c, 0x56eb20u);
    }
    c->eip = 0x56ff57u; recomp_jump(c, 0x56ff5cu); return;
}
__attribute__((noinline)) void fn_0056ff5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0056ff5c MOV ECX,dword ptr [0xad51d4] */
    {   /* 0056ff62 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff64 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff66 CALL 0x5db140 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff6bu);
        recomp_call(c, 0x5db140u);
    }
    c->eip = 0x56ff66u; recomp_jump(c, 0x56ff6bu); return;
}
__attribute__((noinline)) void fn_0056ff6b(X86 *RECOMP_CTX c) {
    {   /* 0056ff6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x56ff6bu; recomp_jump(c, 0x56ff6cu); return;
}
__attribute__((noinline)) void fn_0056ff6c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0056ff6c RET */
}
__attribute__((noinline)) void fn_0056ff70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0056ff70 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0056ff76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff78 PUSH 0x981408 */
        uint32_t v_ = 0x981408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0056ff7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0056ff85 SUB ESP,0xc */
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
    {   /* 0056ff88 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff8a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff8c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ff91u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ff8cu; recomp_jump(c, 0x56ff91u); return;
}
__attribute__((noinline)) void fn_0056ff91(X86 *RECOMP_CTX c) {
    {   /* 0056ff91 ADD ESP,0x8 */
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
    {   /* 0056ff94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ff96u; recomp_jump(c, 0x57008du); return; }  /* 0056ff96 JE 0x57008d */
    c->eip = 0x56ff96u; recomp_jump(c, 0x56ff9cu); return;
}
__attribute__((noinline)) void fn_0056ff9c(X86 *RECOMP_CTX c) {
    {   /* 0056ff9c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ff9e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ffa0 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ffa5u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ffa0u; recomp_jump(c, 0x56ffa5u); return;
}
__attribute__((noinline)) void fn_0056ffa5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0056ffa5 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0056ffa8 ADD ESP,0x8 */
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
    {   /* 0056ffab TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ffadu; recomp_jump(c, 0x57008du); return; }  /* 0056ffad JE 0x57008d */
    c->eip = 0x56ffadu; recomp_jump(c, 0x56ffb3u); return;
}
__attribute__((noinline)) void fn_0056ffb3(X86 *RECOMP_CTX c) {
    {   /* 0056ffb3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ffb5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ffb7 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ffbcu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ffb7u; recomp_jump(c, 0x56ffbcu); return;
}
__attribute__((noinline)) void fn_0056ffbc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0056ffbc MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0056ffbf ADD ESP,0x8 */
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
    {   /* 0056ffc2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x56ffc4u; recomp_jump(c, 0x57008du); return; }  /* 0056ffc4 JE 0x57008d */
    c->eip = 0x56ffc4u; recomp_jump(c, 0x56ffcau); return;
}
__attribute__((noinline)) void fn_0056ffca(X86 *RECOMP_CTX c) {
    {   /* 0056ffca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ffcc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056ffce CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ffd3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x56ffceu; recomp_jump(c, 0x56ffd3u); return;
}
__attribute__((noinline)) void fn_0056ffd3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x68u));  /* 0056ffd3 MOV EAX,dword ptr [EAX + 0x68] */
    {   /* 0056ffd6 ADD ESP,0x8 */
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
    {   /* 0056ffd9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0056ffde MOV ECX,EAX */
    {   /* 0056ffe0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x56ffe5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x56ffe0u; recomp_jump(c, 0x56ffe5u); return;
}
__attribute__((noinline)) void fn_0056ffe5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0056ffe5 FLD float ptr [0x9f5b50] */
    {   /* 0056ffeb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0056ffed FNSTSW AX */
    {   /* 0056ffef TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x56fff2u; recomp_jump(c, 0x57008du); return; }  /* 0056fff2 JP 0x57008d */
    c->eip = 0x56fff2u; recomp_jump(c, 0x56fff8u); return;
}
__attribute__((noinline)) void fn_0056fff8(X86 *RECOMP_CTX c) {
    {   /* 0056fff8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fff9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0056fffa XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0056fffc MOV dword ptr [ESP + 0xc],EDI */
    wr16((c->r[4] + 0x10u), (uint16_t)((uint16_t)c->r[7]));  /* 00570000 MOV word ptr [ESP + 0x10],DI */
    wr16((c->r[4] + 0x12u), (uint16_t)((uint16_t)c->r[7]));  /* 00570005 MOV word ptr [ESP + 0x12],DI */
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0057000a MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 0057000e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 00570010 MOV dword ptr [ESP + 0x1c],EDI */
    if (c->eflags_zf) { c->eip = 0x570014u; recomp_jump(c, 0x57006eu); return; }  /* 00570014 JE 0x57006e */
    c->eip = 0x570014u; recomp_jump(c, 0x570016u); return;
}
bool unit_0056cef0(X86* c, uint32_t va) {
    switch (va) {
    case 0x56cef0: fn_0056cef0(c); return true;
    case 0x56cef9: fn_0056cef9(c); return true;
    case 0x56cf00: fn_0056cf00(c); return true;
    case 0x56cf09: fn_0056cf09(c); return true;
    case 0x56cf13: fn_0056cf13(c); return true;
    case 0x56cf1c: fn_0056cf1c(c); return true;
    case 0x56cf2b: fn_0056cf2b(c); return true;
    case 0x56cf30: fn_0056cf30(c); return true;
    case 0x56cf39: fn_0056cf39(c); return true;
    case 0x56cf40: fn_0056cf40(c); return true;
    case 0x56cf49: fn_0056cf49(c); return true;
    case 0x56cf53: fn_0056cf53(c); return true;
    case 0x56cf5c: fn_0056cf5c(c); return true;
    case 0x56cf66: fn_0056cf66(c); return true;
    case 0x56cf70: fn_0056cf70(c); return true;
    case 0x56cf79: fn_0056cf79(c); return true;
    case 0x56cf80: fn_0056cf80(c); return true;
    case 0x56cf89: fn_0056cf89(c); return true;
    case 0x56cf93: fn_0056cf93(c); return true;
    case 0x56cf9a: fn_0056cf9a(c); return true;
    case 0x56cfa4: fn_0056cfa4(c); return true;
    case 0x56cfad: fn_0056cfad(c); return true;
    case 0x56cfbe: fn_0056cfbe(c); return true;
    case 0x56cfc8: fn_0056cfc8(c); return true;
    case 0x56cfd0: fn_0056cfd0(c); return true;
    case 0x56cfd9: fn_0056cfd9(c); return true;
    case 0x56cfe0: fn_0056cfe0(c); return true;
    case 0x56cfe9: fn_0056cfe9(c); return true;
    case 0x56cff3: fn_0056cff3(c); return true;
    case 0x56cffa: fn_0056cffa(c); return true;
    case 0x56d001: fn_0056d001(c); return true;
    case 0x56d008: fn_0056d008(c); return true;
    case 0x56d018: fn_0056d018(c); return true;
    case 0x56d020: fn_0056d020(c); return true;
    case 0x56d02a: fn_0056d02a(c); return true;
    case 0x56d035: fn_0056d035(c); return true;
    case 0x56d03e: fn_0056d03e(c); return true;
    case 0x56d04c: fn_0056d04c(c); return true;
    case 0x56d05d: fn_0056d05d(c); return true;
    case 0x56d064: fn_0056d064(c); return true;
    case 0x56d06d: fn_0056d06d(c); return true;
    case 0x56d077: fn_0056d077(c); return true;
    case 0x56d080: fn_0056d080(c); return true;
    case 0x56d08a: fn_0056d08a(c); return true;
    case 0x56d093: fn_0056d093(c); return true;
    case 0x56d0a5: fn_0056d0a5(c); return true;
    case 0x56d0b4: fn_0056d0b4(c); return true;
    case 0x56d0d1: fn_0056d0d1(c); return true;
    case 0x56d0d6: fn_0056d0d6(c); return true;
    case 0x56d0f3: fn_0056d0f3(c); return true;
    case 0x56d0f8: fn_0056d0f8(c); return true;
    case 0x56d100: fn_0056d100(c); return true;
    case 0x56d10a: fn_0056d10a(c); return true;
    case 0x56d119: fn_0056d119(c); return true;
    case 0x56d130: fn_0056d130(c); return true;
    case 0x56d13a: fn_0056d13a(c); return true;
    case 0x56d141: fn_0056d141(c); return true;
    case 0x56d149: fn_0056d149(c); return true;
    case 0x56d180: fn_0056d180(c); return true;
    case 0x56d199: fn_0056d199(c); return true;
    case 0x56d1a2: fn_0056d1a2(c); return true;
    case 0x56d1ad: fn_0056d1ad(c); return true;
    case 0x56d1b6: fn_0056d1b6(c); return true;
    case 0x56d1c4: fn_0056d1c4(c); return true;
    case 0x56d1d5: fn_0056d1d5(c); return true;
    case 0x56d1dc: fn_0056d1dc(c); return true;
    case 0x56d1e5: fn_0056d1e5(c); return true;
    case 0x56d1ef: fn_0056d1ef(c); return true;
    case 0x56d1f8: fn_0056d1f8(c); return true;
    case 0x56d202: fn_0056d202(c); return true;
    case 0x56d20b: fn_0056d20b(c); return true;
    case 0x56d21d: fn_0056d21d(c); return true;
    case 0x56d22c: fn_0056d22c(c); return true;
    case 0x56d249: fn_0056d249(c); return true;
    case 0x56d24b: fn_0056d24b(c); return true;
    case 0x56d268: fn_0056d268(c); return true;
    case 0x56d273: fn_0056d273(c); return true;
    case 0x56d280: fn_0056d280(c); return true;
    case 0x56d295: fn_0056d295(c); return true;
    case 0x56d2bf: fn_0056d2bf(c); return true;
    case 0x56d2c3: fn_0056d2c3(c); return true;
    case 0x56d2ca: fn_0056d2ca(c); return true;
    case 0x56d2d1: fn_0056d2d1(c); return true;
    case 0x56d2e0: fn_0056d2e0(c); return true;
    case 0x56d2e4: fn_0056d2e4(c); return true;
    case 0x56d2f2: fn_0056d2f2(c); return true;
    case 0x56d2fb: fn_0056d2fb(c); return true;
    case 0x56d302: fn_0056d302(c); return true;
    case 0x56d30b: fn_0056d30b(c); return true;
    case 0x56d315: fn_0056d315(c); return true;
    case 0x56d31e: fn_0056d31e(c); return true;
    case 0x56d328: fn_0056d328(c); return true;
    case 0x56d331: fn_0056d331(c); return true;
    case 0x56d338: fn_0056d338(c); return true;
    case 0x56d341: fn_0056d341(c); return true;
    case 0x56d34b: fn_0056d34b(c); return true;
    case 0x56d354: fn_0056d354(c); return true;
    case 0x56d35e: fn_0056d35e(c); return true;
    case 0x56d367: fn_0056d367(c); return true;
    case 0x56d36e: fn_0056d36e(c); return true;
    case 0x56d377: fn_0056d377(c); return true;
    case 0x56d381: fn_0056d381(c); return true;
    case 0x56d38a: fn_0056d38a(c); return true;
    case 0x56d394: fn_0056d394(c); return true;
    case 0x56d39d: fn_0056d39d(c); return true;
    case 0x56d3a4: fn_0056d3a4(c); return true;
    case 0x56d3ad: fn_0056d3ad(c); return true;
    case 0x56d3b7: fn_0056d3b7(c); return true;
    case 0x56d3bc: fn_0056d3bc(c); return true;
    case 0x56d3c0: fn_0056d3c0(c); return true;
    case 0x56d3cb: fn_0056d3cb(c); return true;
    case 0x56d3d5: fn_0056d3d5(c); return true;
    case 0x56d3de: fn_0056d3de(c); return true;
    case 0x56d3e5: fn_0056d3e5(c); return true;
    case 0x56d3ee: fn_0056d3ee(c); return true;
    case 0x56d3f8: fn_0056d3f8(c); return true;
    case 0x56d3fd: fn_0056d3fd(c); return true;
    case 0x56d40a: fn_0056d40a(c); return true;
    case 0x56d411: fn_0056d411(c); return true;
    case 0x56d413: fn_0056d413(c); return true;
    case 0x56d420: fn_0056d420(c); return true;
    case 0x56d429: fn_0056d429(c); return true;
    case 0x56d430: fn_0056d430(c); return true;
    case 0x56d439: fn_0056d439(c); return true;
    case 0x56d443: fn_0056d443(c); return true;
    case 0x56d44c: fn_0056d44c(c); return true;
    case 0x56d456: fn_0056d456(c); return true;
    case 0x56d45b: fn_0056d45b(c); return true;
    case 0x56d460: fn_0056d460(c); return true;
    case 0x56d469: fn_0056d469(c); return true;
    case 0x56d474: fn_0056d474(c); return true;
    case 0x56d47d: fn_0056d47d(c); return true;
    case 0x56d487: fn_0056d487(c); return true;
    case 0x56d490: fn_0056d490(c); return true;
    case 0x56d49a: fn_0056d49a(c); return true;
    case 0x56d4a3: fn_0056d4a3(c); return true;
    case 0x56d4b5: fn_0056d4b5(c); return true;
    case 0x56d4c4: fn_0056d4c4(c); return true;
    case 0x56d4ce: fn_0056d4ce(c); return true;
    case 0x56d4d5: fn_0056d4d5(c); return true;
    case 0x56d4e1: fn_0056d4e1(c); return true;
    case 0x56d4f0: fn_0056d4f0(c); return true;
    case 0x56d4f6: fn_0056d4f6(c); return true;
    case 0x56d4f9: fn_0056d4f9(c); return true;
    case 0x56d500: fn_0056d500(c); return true;
    case 0x56d509: fn_0056d509(c); return true;
    case 0x56d510: fn_0056d510(c); return true;
    case 0x56d519: fn_0056d519(c); return true;
    case 0x56d523: fn_0056d523(c); return true;
    case 0x56d52c: fn_0056d52c(c); return true;
    case 0x56d536: fn_0056d536(c); return true;
    case 0x56d53f: fn_0056d53f(c); return true;
    case 0x56d551: fn_0056d551(c); return true;
    case 0x56d560: fn_0056d560(c); return true;
    case 0x56d565: fn_0056d565(c); return true;
    case 0x56d570: fn_0056d570(c); return true;
    case 0x56d579: fn_0056d579(c); return true;
    case 0x56d584: fn_0056d584(c); return true;
    case 0x56d58d: fn_0056d58d(c); return true;
    case 0x56d597: fn_0056d597(c); return true;
    case 0x56d5a0: fn_0056d5a0(c); return true;
    case 0x56d5aa: fn_0056d5aa(c); return true;
    case 0x56d5b3: fn_0056d5b3(c); return true;
    case 0x56d5c5: fn_0056d5c5(c); return true;
    case 0x56d5d4: fn_0056d5d4(c); return true;
    case 0x56d5de: fn_0056d5de(c); return true;
    case 0x56d5e5: fn_0056d5e5(c); return true;
    case 0x56d5ec: fn_0056d5ec(c); return true;
    case 0x56d5f0: fn_0056d5f0(c); return true;
    case 0x56d5f5: fn_0056d5f5(c); return true;
    case 0x56d5f9: fn_0056d5f9(c); return true;
    case 0x56d609: fn_0056d609(c); return true;
    case 0x56d613: fn_0056d613(c); return true;
    case 0x56d620: fn_0056d620(c); return true;
    case 0x56d629: fn_0056d629(c); return true;
    case 0x56d630: fn_0056d630(c); return true;
    case 0x56d639: fn_0056d639(c); return true;
    case 0x56d643: fn_0056d643(c); return true;
    case 0x56d64c: fn_0056d64c(c); return true;
    case 0x56d656: fn_0056d656(c); return true;
    case 0x56d65b: fn_0056d65b(c); return true;
    case 0x56d660: fn_0056d660(c); return true;
    case 0x56d669: fn_0056d669(c); return true;
    case 0x56d674: fn_0056d674(c); return true;
    case 0x56d67d: fn_0056d67d(c); return true;
    case 0x56d687: fn_0056d687(c); return true;
    case 0x56d690: fn_0056d690(c); return true;
    case 0x56d69a: fn_0056d69a(c); return true;
    case 0x56d6a3: fn_0056d6a3(c); return true;
    case 0x56d6b5: fn_0056d6b5(c); return true;
    case 0x56d6c4: fn_0056d6c4(c); return true;
    case 0x56d6ce: fn_0056d6ce(c); return true;
    case 0x56d6d5: fn_0056d6d5(c); return true;
    case 0x56d6e1: fn_0056d6e1(c); return true;
    case 0x56d6f0: fn_0056d6f0(c); return true;
    case 0x56d6f6: fn_0056d6f6(c); return true;
    case 0x56d6f9: fn_0056d6f9(c); return true;
    case 0x56d700: fn_0056d700(c); return true;
    case 0x56d709: fn_0056d709(c); return true;
    case 0x56d710: fn_0056d710(c); return true;
    case 0x56d719: fn_0056d719(c); return true;
    case 0x56d723: fn_0056d723(c); return true;
    case 0x56d72c: fn_0056d72c(c); return true;
    case 0x56d736: fn_0056d736(c); return true;
    case 0x56d73f: fn_0056d73f(c); return true;
    case 0x56d751: fn_0056d751(c); return true;
    case 0x56d760: fn_0056d760(c); return true;
    case 0x56d765: fn_0056d765(c); return true;
    case 0x56d770: fn_0056d770(c); return true;
    case 0x56d779: fn_0056d779(c); return true;
    case 0x56d780: fn_0056d780(c); return true;
    case 0x56d789: fn_0056d789(c); return true;
    case 0x56d793: fn_0056d793(c); return true;
    case 0x56d79c: fn_0056d79c(c); return true;
    case 0x56d7a6: fn_0056d7a6(c); return true;
    case 0x56d7ab: fn_0056d7ab(c); return true;
    case 0x56d7b0: fn_0056d7b0(c); return true;
    case 0x56d7b9: fn_0056d7b9(c); return true;
    case 0x56d7c4: fn_0056d7c4(c); return true;
    case 0x56d7cd: fn_0056d7cd(c); return true;
    case 0x56d7d7: fn_0056d7d7(c); return true;
    case 0x56d7e0: fn_0056d7e0(c); return true;
    case 0x56d7ea: fn_0056d7ea(c); return true;
    case 0x56d7f3: fn_0056d7f3(c); return true;
    case 0x56d805: fn_0056d805(c); return true;
    case 0x56d814: fn_0056d814(c); return true;
    case 0x56d81e: fn_0056d81e(c); return true;
    case 0x56d825: fn_0056d825(c); return true;
    case 0x56d831: fn_0056d831(c); return true;
    case 0x56d840: fn_0056d840(c); return true;
    case 0x56d846: fn_0056d846(c); return true;
    case 0x56d849: fn_0056d849(c); return true;
    case 0x56d850: fn_0056d850(c); return true;
    case 0x56d859: fn_0056d859(c); return true;
    case 0x56d860: fn_0056d860(c); return true;
    case 0x56d869: fn_0056d869(c); return true;
    case 0x56d873: fn_0056d873(c); return true;
    case 0x56d87c: fn_0056d87c(c); return true;
    case 0x56d886: fn_0056d886(c); return true;
    case 0x56d88f: fn_0056d88f(c); return true;
    case 0x56d8a1: fn_0056d8a1(c); return true;
    case 0x56d8b0: fn_0056d8b0(c); return true;
    case 0x56d8ba: fn_0056d8ba(c); return true;
    case 0x56d8c1: fn_0056d8c1(c); return true;
    case 0x56d8c9: fn_0056d8c9(c); return true;
    case 0x56d8d0: fn_0056d8d0(c); return true;
    case 0x56d8d4: fn_0056d8d4(c); return true;
    case 0x56d8d9: fn_0056d8d9(c); return true;
    case 0x56d8e0: fn_0056d8e0(c); return true;
    case 0x56d8e9: fn_0056d8e9(c); return true;
    case 0x56d8f0: fn_0056d8f0(c); return true;
    case 0x56d8f9: fn_0056d8f9(c); return true;
    case 0x56d903: fn_0056d903(c); return true;
    case 0x56d90c: fn_0056d90c(c); return true;
    case 0x56d916: fn_0056d916(c); return true;
    case 0x56d91b: fn_0056d91b(c); return true;
    case 0x56d920: fn_0056d920(c); return true;
    case 0x56d929: fn_0056d929(c); return true;
    case 0x56d934: fn_0056d934(c); return true;
    case 0x56d93d: fn_0056d93d(c); return true;
    case 0x56d94b: fn_0056d94b(c); return true;
    case 0x56d954: fn_0056d954(c); return true;
    case 0x56d962: fn_0056d962(c); return true;
    case 0x56d96b: fn_0056d96b(c); return true;
    case 0x56d97d: fn_0056d97d(c); return true;
    case 0x56d990: fn_0056d990(c); return true;
    case 0x56d99e: fn_0056d99e(c); return true;
    case 0x56d9aa: fn_0056d9aa(c); return true;
    case 0x56d9b6: fn_0056d9b6(c); return true;
    case 0x56d9c2: fn_0056d9c2(c); return true;
    case 0x56d9da: fn_0056d9da(c); return true;
    case 0x56d9e9: fn_0056d9e9(c); return true;
    case 0x56d9f1: fn_0056d9f1(c); return true;
    case 0x56d9f5: fn_0056d9f5(c); return true;
    case 0x56d9fc: fn_0056d9fc(c); return true;
    case 0x56da03: fn_0056da03(c); return true;
    case 0x56da07: fn_0056da07(c); return true;
    case 0x56da0e: fn_0056da0e(c); return true;
    case 0x56da15: fn_0056da15(c); return true;
    case 0x56da19: fn_0056da19(c); return true;
    case 0x56da20: fn_0056da20(c); return true;
    case 0x56da27: fn_0056da27(c); return true;
    case 0x56da2b: fn_0056da2b(c); return true;
    case 0x56da30: fn_0056da30(c); return true;
    case 0x56da36: fn_0056da36(c); return true;
    case 0x56da3f: fn_0056da3f(c); return true;
    case 0x56da54: fn_0056da54(c); return true;
    case 0x56da5d: fn_0056da5d(c); return true;
    case 0x56da6f: fn_0056da6f(c); return true;
    case 0x56da73: fn_0056da73(c); return true;
    case 0x56da7a: fn_0056da7a(c); return true;
    case 0x56da81: fn_0056da81(c); return true;
    case 0x56da8a: fn_0056da8a(c); return true;
    case 0x56da91: fn_0056da91(c); return true;
    case 0x56da98: fn_0056da98(c); return true;
    case 0x56da9a: fn_0056da9a(c); return true;
    case 0x56da9e: fn_0056da9e(c); return true;
    case 0x56daa2: fn_0056daa2(c); return true;
    case 0x56daa9: fn_0056daa9(c); return true;
    case 0x56dab0: fn_0056dab0(c); return true;
    case 0x56dab9: fn_0056dab9(c); return true;
    case 0x56dacb: fn_0056dacb(c); return true;
    case 0x56dad4: fn_0056dad4(c); return true;
    case 0x56dae3: fn_0056dae3(c); return true;
    case 0x56dae7: fn_0056dae7(c); return true;
    case 0x56daf0: fn_0056daf0(c); return true;
    case 0x56daf9: fn_0056daf9(c); return true;
    case 0x56db04: fn_0056db04(c); return true;
    case 0x56db0d: fn_0056db0d(c); return true;
    case 0x56db17: fn_0056db17(c); return true;
    case 0x56db20: fn_0056db20(c); return true;
    case 0x56db2a: fn_0056db2a(c); return true;
    case 0x56db33: fn_0056db33(c); return true;
    case 0x56db45: fn_0056db45(c); return true;
    case 0x56db54: fn_0056db54(c); return true;
    case 0x56db5e: fn_0056db5e(c); return true;
    case 0x56db65: fn_0056db65(c); return true;
    case 0x56db71: fn_0056db71(c); return true;
    case 0x56db80: fn_0056db80(c); return true;
    case 0x56db86: fn_0056db86(c); return true;
    case 0x56db89: fn_0056db89(c); return true;
    case 0x56db90: fn_0056db90(c); return true;
    case 0x56db99: fn_0056db99(c); return true;
    case 0x56dba4: fn_0056dba4(c); return true;
    case 0x56dbad: fn_0056dbad(c); return true;
    case 0x56dbbb: fn_0056dbbb(c); return true;
    case 0x56dbc4: fn_0056dbc4(c); return true;
    case 0x56dbd2: fn_0056dbd2(c); return true;
    case 0x56dbdb: fn_0056dbdb(c); return true;
    case 0x56dbed: fn_0056dbed(c); return true;
    case 0x56dbfc: fn_0056dbfc(c); return true;
    case 0x56dc15: fn_0056dc15(c); return true;
    case 0x56dc1f: fn_0056dc1f(c); return true;
    case 0x56dc25: fn_0056dc25(c); return true;
    case 0x56dc30: fn_0056dc30(c); return true;
    case 0x56dc38: fn_0056dc38(c); return true;
    case 0x56dc50: fn_0056dc50(c); return true;
    case 0x56dc5a: fn_0056dc5a(c); return true;
    case 0x56dc60: fn_0056dc60(c); return true;
    case 0x56dc67: fn_0056dc67(c); return true;
    case 0x56dc6f: fn_0056dc6f(c); return true;
    case 0x56dc70: fn_0056dc70(c); return true;
    case 0x56dc80: fn_0056dc80(c); return true;
    case 0x56dc89: fn_0056dc89(c); return true;
    case 0x56dc90: fn_0056dc90(c); return true;
    case 0x56dc99: fn_0056dc99(c); return true;
    case 0x56dca3: fn_0056dca3(c); return true;
    case 0x56dcac: fn_0056dcac(c); return true;
    case 0x56dcb6: fn_0056dcb6(c); return true;
    case 0x56dcbf: fn_0056dcbf(c); return true;
    case 0x56dcd1: fn_0056dcd1(c); return true;
    case 0x56dce0: fn_0056dce0(c); return true;
    case 0x56dcea: fn_0056dcea(c); return true;
    case 0x56dcf1: fn_0056dcf1(c); return true;
    case 0x56dcf8: fn_0056dcf8(c); return true;
    case 0x56dcfc: fn_0056dcfc(c); return true;
    case 0x56dd03: fn_0056dd03(c); return true;
    case 0x56dd10: fn_0056dd10(c); return true;
    case 0x56dd19: fn_0056dd19(c); return true;
    case 0x56dd20: fn_0056dd20(c); return true;
    case 0x56dd29: fn_0056dd29(c); return true;
    case 0x56dd33: fn_0056dd33(c); return true;
    case 0x56dd3c: fn_0056dd3c(c); return true;
    case 0x56dd46: fn_0056dd46(c); return true;
    case 0x56dd4f: fn_0056dd4f(c); return true;
    case 0x56dd61: fn_0056dd61(c); return true;
    case 0x56dd70: fn_0056dd70(c); return true;
    case 0x56dd7a: fn_0056dd7a(c); return true;
    case 0x56dd81: fn_0056dd81(c); return true;
    case 0x56dd88: fn_0056dd88(c); return true;
    case 0x56dd8c: fn_0056dd8c(c); return true;
    case 0x56dd93: fn_0056dd93(c); return true;
    case 0x56dda0: fn_0056dda0(c); return true;
    case 0x56dda9: fn_0056dda9(c); return true;
    case 0x56ddb0: fn_0056ddb0(c); return true;
    case 0x56ddb9: fn_0056ddb9(c); return true;
    case 0x56ddc3: fn_0056ddc3(c); return true;
    case 0x56ddcc: fn_0056ddcc(c); return true;
    case 0x56ddd6: fn_0056ddd6(c); return true;
    case 0x56dddf: fn_0056dddf(c); return true;
    case 0x56ddf1: fn_0056ddf1(c); return true;
    case 0x56de00: fn_0056de00(c); return true;
    case 0x56de05: fn_0056de05(c); return true;
    case 0x56de10: fn_0056de10(c); return true;
    case 0x56de19: fn_0056de19(c); return true;
    case 0x56de20: fn_0056de20(c); return true;
    case 0x56de29: fn_0056de29(c); return true;
    case 0x56de33: fn_0056de33(c); return true;
    case 0x56de3c: fn_0056de3c(c); return true;
    case 0x56de46: fn_0056de46(c); return true;
    case 0x56de4f: fn_0056de4f(c); return true;
    case 0x56de61: fn_0056de61(c); return true;
    case 0x56de70: fn_0056de70(c); return true;
    case 0x56de75: fn_0056de75(c); return true;
    case 0x56de80: fn_0056de80(c); return true;
    case 0x56de89: fn_0056de89(c); return true;
    case 0x56de90: fn_0056de90(c); return true;
    case 0x56de99: fn_0056de99(c); return true;
    case 0x56dea3: fn_0056dea3(c); return true;
    case 0x56deac: fn_0056deac(c); return true;
    case 0x56deb6: fn_0056deb6(c); return true;
    case 0x56debf: fn_0056debf(c); return true;
    case 0x56ded1: fn_0056ded1(c); return true;
    case 0x56dee0: fn_0056dee0(c); return true;
    case 0x56dee9: fn_0056dee9(c); return true;
    case 0x56deed: fn_0056deed(c); return true;
    case 0x56def0: fn_0056def0(c); return true;
    case 0x56def9: fn_0056def9(c); return true;
    case 0x56df00: fn_0056df00(c); return true;
    case 0x56df09: fn_0056df09(c); return true;
    case 0x56df13: fn_0056df13(c); return true;
    case 0x56df1c: fn_0056df1c(c); return true;
    case 0x56df26: fn_0056df26(c); return true;
    case 0x56df2f: fn_0056df2f(c); return true;
    case 0x56df41: fn_0056df41(c); return true;
    case 0x56df50: fn_0056df50(c); return true;
    case 0x56df55: fn_0056df55(c); return true;
    case 0x56df60: fn_0056df60(c); return true;
    case 0x56df69: fn_0056df69(c); return true;
    case 0x56df70: fn_0056df70(c); return true;
    case 0x56df79: fn_0056df79(c); return true;
    case 0x56df83: fn_0056df83(c); return true;
    case 0x56df8c: fn_0056df8c(c); return true;
    case 0x56df96: fn_0056df96(c); return true;
    case 0x56df9f: fn_0056df9f(c); return true;
    case 0x56dfb1: fn_0056dfb1(c); return true;
    case 0x56dfc0: fn_0056dfc0(c); return true;
    case 0x56dfc5: fn_0056dfc5(c); return true;
    case 0x56dfd0: fn_0056dfd0(c); return true;
    case 0x56dfd9: fn_0056dfd9(c); return true;
    case 0x56dfe0: fn_0056dfe0(c); return true;
    case 0x56dfe9: fn_0056dfe9(c); return true;
    case 0x56dff3: fn_0056dff3(c); return true;
    case 0x56dffc: fn_0056dffc(c); return true;
    case 0x56e006: fn_0056e006(c); return true;
    case 0x56e00f: fn_0056e00f(c); return true;
    case 0x56e021: fn_0056e021(c); return true;
    case 0x56e030: fn_0056e030(c); return true;
    case 0x56e035: fn_0056e035(c); return true;
    case 0x56e040: fn_0056e040(c); return true;
    case 0x56e049: fn_0056e049(c); return true;
    case 0x56e054: fn_0056e054(c); return true;
    case 0x56e05d: fn_0056e05d(c); return true;
    case 0x56e067: fn_0056e067(c); return true;
    case 0x56e070: fn_0056e070(c); return true;
    case 0x56e07a: fn_0056e07a(c); return true;
    case 0x56e083: fn_0056e083(c); return true;
    case 0x56e095: fn_0056e095(c); return true;
    case 0x56e0a4: fn_0056e0a4(c); return true;
    case 0x56e0bc: fn_0056e0bc(c); return true;
    case 0x56e0c6: fn_0056e0c6(c); return true;
    case 0x56e0cc: fn_0056e0cc(c); return true;
    case 0x56e0d3: fn_0056e0d3(c); return true;
    case 0x56e0da: fn_0056e0da(c); return true;
    case 0x56e0e0: fn_0056e0e0(c); return true;
    case 0x56e0e3: fn_0056e0e3(c); return true;
    case 0x56e0f0: fn_0056e0f0(c); return true;
    case 0x56e0f9: fn_0056e0f9(c); return true;
    case 0x56e104: fn_0056e104(c); return true;
    case 0x56e10d: fn_0056e10d(c); return true;
    case 0x56e117: fn_0056e117(c); return true;
    case 0x56e120: fn_0056e120(c); return true;
    case 0x56e12a: fn_0056e12a(c); return true;
    case 0x56e133: fn_0056e133(c); return true;
    case 0x56e145: fn_0056e145(c); return true;
    case 0x56e154: fn_0056e154(c); return true;
    case 0x56e16c: fn_0056e16c(c); return true;
    case 0x56e176: fn_0056e176(c); return true;
    case 0x56e17c: fn_0056e17c(c); return true;
    case 0x56e183: fn_0056e183(c); return true;
    case 0x56e187: fn_0056e187(c); return true;
    case 0x56e190: fn_0056e190(c); return true;
    case 0x56e1a9: fn_0056e1a9(c); return true;
    case 0x56e1b0: fn_0056e1b0(c); return true;
    case 0x56e1b9: fn_0056e1b9(c); return true;
    case 0x56e1c4: fn_0056e1c4(c); return true;
    case 0x56e1cd: fn_0056e1cd(c); return true;
    case 0x56e1db: fn_0056e1db(c); return true;
    case 0x56e1e4: fn_0056e1e4(c); return true;
    case 0x56e1f2: fn_0056e1f2(c); return true;
    case 0x56e1fb: fn_0056e1fb(c); return true;
    case 0x56e20d: fn_0056e20d(c); return true;
    case 0x56e21c: fn_0056e21c(c); return true;
    case 0x56e234: fn_0056e234(c); return true;
    case 0x56e23e: fn_0056e23e(c); return true;
    case 0x56e244: fn_0056e244(c); return true;
    case 0x56e24b: fn_0056e24b(c); return true;
    case 0x56e25c: fn_0056e25c(c); return true;
    case 0x56e263: fn_0056e263(c); return true;
    case 0x56e269: fn_0056e269(c); return true;
    case 0x56e270: fn_0056e270(c); return true;
    case 0x56e292: fn_0056e292(c); return true;
    case 0x56e294: fn_0056e294(c); return true;
    case 0x56e2a0: fn_0056e2a0(c); return true;
    case 0x56e2b6: fn_0056e2b6(c); return true;
    case 0x56e2c0: fn_0056e2c0(c); return true;
    case 0x56e2c7: fn_0056e2c7(c); return true;
    case 0x56e2d5: fn_0056e2d5(c); return true;
    case 0x56e2db: fn_0056e2db(c); return true;
    case 0x56e2ee: fn_0056e2ee(c); return true;
    case 0x56e2f4: fn_0056e2f4(c); return true;
    case 0x56e301: fn_0056e301(c); return true;
    case 0x56e309: fn_0056e309(c); return true;
    case 0x56e312: fn_0056e312(c); return true;
    case 0x56e31d: fn_0056e31d(c); return true;
    case 0x56e326: fn_0056e326(c); return true;
    case 0x56e334: fn_0056e334(c); return true;
    case 0x56e33d: fn_0056e33d(c); return true;
    case 0x56e34b: fn_0056e34b(c); return true;
    case 0x56e354: fn_0056e354(c); return true;
    case 0x56e366: fn_0056e366(c); return true;
    case 0x56e375: fn_0056e375(c); return true;
    case 0x56e38d: fn_0056e38d(c); return true;
    case 0x56e397: fn_0056e397(c); return true;
    case 0x56e39d: fn_0056e39d(c); return true;
    case 0x56e3a4: fn_0056e3a4(c); return true;
    case 0x56e3b5: fn_0056e3b5(c); return true;
    case 0x56e3bc: fn_0056e3bc(c); return true;
    case 0x56e3c2: fn_0056e3c2(c); return true;
    case 0x56e3c9: fn_0056e3c9(c); return true;
    case 0x56e3e0: fn_0056e3e0(c); return true;
    case 0x56e3e2: fn_0056e3e2(c); return true;
    case 0x56e3f0: fn_0056e3f0(c); return true;
    case 0x56e3f9: fn_0056e3f9(c); return true;
    case 0x56e404: fn_0056e404(c); return true;
    case 0x56e40d: fn_0056e40d(c); return true;
    case 0x56e417: fn_0056e417(c); return true;
    case 0x56e420: fn_0056e420(c); return true;
    case 0x56e42a: fn_0056e42a(c); return true;
    case 0x56e433: fn_0056e433(c); return true;
    case 0x56e445: fn_0056e445(c); return true;
    case 0x56e454: fn_0056e454(c); return true;
    case 0x56e46c: fn_0056e46c(c); return true;
    case 0x56e476: fn_0056e476(c); return true;
    case 0x56e47c: fn_0056e47c(c); return true;
    case 0x56e483: fn_0056e483(c); return true;
    case 0x56e48a: fn_0056e48a(c); return true;
    case 0x56e490: fn_0056e490(c); return true;
    case 0x56e499: fn_0056e499(c); return true;
    case 0x56e4a4: fn_0056e4a4(c); return true;
    case 0x56e4ad: fn_0056e4ad(c); return true;
    case 0x56e4b7: fn_0056e4b7(c); return true;
    case 0x56e4c0: fn_0056e4c0(c); return true;
    case 0x56e4ca: fn_0056e4ca(c); return true;
    case 0x56e4d3: fn_0056e4d3(c); return true;
    case 0x56e4e5: fn_0056e4e5(c); return true;
    case 0x56e4f4: fn_0056e4f4(c); return true;
    case 0x56e50c: fn_0056e50c(c); return true;
    case 0x56e516: fn_0056e516(c); return true;
    case 0x56e51c: fn_0056e51c(c); return true;
    case 0x56e523: fn_0056e523(c); return true;
    case 0x56e52a: fn_0056e52a(c); return true;
    case 0x56e530: fn_0056e530(c); return true;
    case 0x56e539: fn_0056e539(c); return true;
    case 0x56e544: fn_0056e544(c); return true;
    case 0x56e54d: fn_0056e54d(c); return true;
    case 0x56e557: fn_0056e557(c); return true;
    case 0x56e560: fn_0056e560(c); return true;
    case 0x56e56a: fn_0056e56a(c); return true;
    case 0x56e573: fn_0056e573(c); return true;
    case 0x56e585: fn_0056e585(c); return true;
    case 0x56e594: fn_0056e594(c); return true;
    case 0x56e5ac: fn_0056e5ac(c); return true;
    case 0x56e5b6: fn_0056e5b6(c); return true;
    case 0x56e5bc: fn_0056e5bc(c); return true;
    case 0x56e5c3: fn_0056e5c3(c); return true;
    case 0x56e5cf: fn_0056e5cf(c); return true;
    case 0x56e5d0: fn_0056e5d0(c); return true;
    case 0x56e5e0: fn_0056e5e0(c); return true;
    case 0x56e5e9: fn_0056e5e9(c); return true;
    case 0x56e5f4: fn_0056e5f4(c); return true;
    case 0x56e5fd: fn_0056e5fd(c); return true;
    case 0x56e607: fn_0056e607(c); return true;
    case 0x56e610: fn_0056e610(c); return true;
    case 0x56e61a: fn_0056e61a(c); return true;
    case 0x56e623: fn_0056e623(c); return true;
    case 0x56e635: fn_0056e635(c); return true;
    case 0x56e644: fn_0056e644(c); return true;
    case 0x56e65c: fn_0056e65c(c); return true;
    case 0x56e666: fn_0056e666(c); return true;
    case 0x56e66c: fn_0056e66c(c); return true;
    case 0x56e673: fn_0056e673(c); return true;
    case 0x56e67f: fn_0056e67f(c); return true;
    case 0x56e680: fn_0056e680(c); return true;
    case 0x56e689: fn_0056e689(c); return true;
    case 0x56e694: fn_0056e694(c); return true;
    case 0x56e69d: fn_0056e69d(c); return true;
    case 0x56e6a7: fn_0056e6a7(c); return true;
    case 0x56e6b0: fn_0056e6b0(c); return true;
    case 0x56e6ba: fn_0056e6ba(c); return true;
    case 0x56e6c3: fn_0056e6c3(c); return true;
    case 0x56e6d5: fn_0056e6d5(c); return true;
    case 0x56e6e4: fn_0056e6e4(c); return true;
    case 0x56e6fc: fn_0056e6fc(c); return true;
    case 0x56e706: fn_0056e706(c); return true;
    case 0x56e70c: fn_0056e70c(c); return true;
    case 0x56e713: fn_0056e713(c); return true;
    case 0x56e71f: fn_0056e71f(c); return true;
    case 0x56e720: fn_0056e720(c); return true;
    case 0x56e729: fn_0056e729(c); return true;
    case 0x56e734: fn_0056e734(c); return true;
    case 0x56e73d: fn_0056e73d(c); return true;
    case 0x56e747: fn_0056e747(c); return true;
    case 0x56e750: fn_0056e750(c); return true;
    case 0x56e75a: fn_0056e75a(c); return true;
    case 0x56e763: fn_0056e763(c); return true;
    case 0x56e775: fn_0056e775(c); return true;
    case 0x56e784: fn_0056e784(c); return true;
    case 0x56e79c: fn_0056e79c(c); return true;
    case 0x56e7a6: fn_0056e7a6(c); return true;
    case 0x56e7ac: fn_0056e7ac(c); return true;
    case 0x56e7b3: fn_0056e7b3(c); return true;
    case 0x56e7bc: fn_0056e7bc(c); return true;
    case 0x56e7c0: fn_0056e7c0(c); return true;
    case 0x56e7c9: fn_0056e7c9(c); return true;
    case 0x56e7d4: fn_0056e7d4(c); return true;
    case 0x56e7dd: fn_0056e7dd(c); return true;
    case 0x56e7e7: fn_0056e7e7(c); return true;
    case 0x56e7f0: fn_0056e7f0(c); return true;
    case 0x56e7fa: fn_0056e7fa(c); return true;
    case 0x56e803: fn_0056e803(c); return true;
    case 0x56e815: fn_0056e815(c); return true;
    case 0x56e824: fn_0056e824(c); return true;
    case 0x56e83c: fn_0056e83c(c); return true;
    case 0x56e846: fn_0056e846(c); return true;
    case 0x56e84c: fn_0056e84c(c); return true;
    case 0x56e853: fn_0056e853(c); return true;
    case 0x56e85f: fn_0056e85f(c); return true;
    case 0x56e860: fn_0056e860(c); return true;
    case 0x56e86a: fn_0056e86a(c); return true;
    case 0x56e871: fn_0056e871(c); return true;
    case 0x56e87a: fn_0056e87a(c); return true;
    case 0x56e884: fn_0056e884(c); return true;
    case 0x56e88d: fn_0056e88d(c); return true;
    case 0x56e897: fn_0056e897(c); return true;
    case 0x56e8a0: fn_0056e8a0(c); return true;
    case 0x56e8b2: fn_0056e8b2(c); return true;
    case 0x56e8c1: fn_0056e8c1(c); return true;
    case 0x56e8eb: fn_0056e8eb(c); return true;
    case 0x56e8f0: fn_0056e8f0(c); return true;
    case 0x56e900: fn_0056e900(c); return true;
    case 0x56e910: fn_0056e910(c); return true;
    case 0x56e920: fn_0056e920(c); return true;
    case 0x56e930: fn_0056e930(c); return true;
    case 0x56e939: fn_0056e939(c); return true;
    case 0x56e944: fn_0056e944(c); return true;
    case 0x56e94d: fn_0056e94d(c); return true;
    case 0x56e957: fn_0056e957(c); return true;
    case 0x56e960: fn_0056e960(c); return true;
    case 0x56e96a: fn_0056e96a(c); return true;
    case 0x56e973: fn_0056e973(c); return true;
    case 0x56e985: fn_0056e985(c); return true;
    case 0x56e994: fn_0056e994(c); return true;
    case 0x56e9ac: fn_0056e9ac(c); return true;
    case 0x56e9b6: fn_0056e9b6(c); return true;
    case 0x56e9bc: fn_0056e9bc(c); return true;
    case 0x56e9c3: fn_0056e9c3(c); return true;
    case 0x56e9cb: fn_0056e9cb(c); return true;
    case 0x56e9d0: fn_0056e9d0(c); return true;
    case 0x56e9e0: fn_0056e9e0(c); return true;
    case 0x56e9e9: fn_0056e9e9(c); return true;
    case 0x56e9f4: fn_0056e9f4(c); return true;
    case 0x56e9fd: fn_0056e9fd(c); return true;
    case 0x56ea07: fn_0056ea07(c); return true;
    case 0x56ea10: fn_0056ea10(c); return true;
    case 0x56ea1a: fn_0056ea1a(c); return true;
    case 0x56ea23: fn_0056ea23(c); return true;
    case 0x56ea35: fn_0056ea35(c); return true;
    case 0x56ea44: fn_0056ea44(c); return true;
    case 0x56ea5c: fn_0056ea5c(c); return true;
    case 0x56ea66: fn_0056ea66(c); return true;
    case 0x56ea6c: fn_0056ea6c(c); return true;
    case 0x56ea73: fn_0056ea73(c); return true;
    case 0x56ea78: fn_0056ea78(c); return true;
    case 0x56ea80: fn_0056ea80(c); return true;
    case 0x56ea89: fn_0056ea89(c); return true;
    case 0x56ea94: fn_0056ea94(c); return true;
    case 0x56ea9d: fn_0056ea9d(c); return true;
    case 0x56eaa7: fn_0056eaa7(c); return true;
    case 0x56eab0: fn_0056eab0(c); return true;
    case 0x56eaba: fn_0056eaba(c); return true;
    case 0x56eac3: fn_0056eac3(c); return true;
    case 0x56ead5: fn_0056ead5(c); return true;
    case 0x56eae4: fn_0056eae4(c); return true;
    case 0x56eafc: fn_0056eafc(c); return true;
    case 0x56eb06: fn_0056eb06(c); return true;
    case 0x56eb0c: fn_0056eb0c(c); return true;
    case 0x56eb13: fn_0056eb13(c); return true;
    case 0x56eb18: fn_0056eb18(c); return true;
    case 0x56eb20: fn_0056eb20(c); return true;
    case 0x56eb29: fn_0056eb29(c); return true;
    case 0x56eb34: fn_0056eb34(c); return true;
    case 0x56eb3d: fn_0056eb3d(c); return true;
    case 0x56eb47: fn_0056eb47(c); return true;
    case 0x56eb50: fn_0056eb50(c); return true;
    case 0x56eb5a: fn_0056eb5a(c); return true;
    case 0x56eb63: fn_0056eb63(c); return true;
    case 0x56eb75: fn_0056eb75(c); return true;
    case 0x56eb84: fn_0056eb84(c); return true;
    case 0x56eb9c: fn_0056eb9c(c); return true;
    case 0x56eba6: fn_0056eba6(c); return true;
    case 0x56ebac: fn_0056ebac(c); return true;
    case 0x56ebb3: fn_0056ebb3(c); return true;
    case 0x56ebb8: fn_0056ebb8(c); return true;
    case 0x56ebc0: fn_0056ebc0(c); return true;
    case 0x56ebc9: fn_0056ebc9(c); return true;
    case 0x56ebd4: fn_0056ebd4(c); return true;
    case 0x56ebdd: fn_0056ebdd(c); return true;
    case 0x56ebe7: fn_0056ebe7(c); return true;
    case 0x56ebf0: fn_0056ebf0(c); return true;
    case 0x56ebfa: fn_0056ebfa(c); return true;
    case 0x56ec03: fn_0056ec03(c); return true;
    case 0x56ec15: fn_0056ec15(c); return true;
    case 0x56ec24: fn_0056ec24(c); return true;
    case 0x56ec3c: fn_0056ec3c(c); return true;
    case 0x56ec46: fn_0056ec46(c); return true;
    case 0x56ec4c: fn_0056ec4c(c); return true;
    case 0x56ec53: fn_0056ec53(c); return true;
    case 0x56ec5b: fn_0056ec5b(c); return true;
    case 0x56ec60: fn_0056ec60(c); return true;
    case 0x56ec70: fn_0056ec70(c); return true;
    case 0x56ec79: fn_0056ec79(c); return true;
    case 0x56ec84: fn_0056ec84(c); return true;
    case 0x56ec8d: fn_0056ec8d(c); return true;
    case 0x56ec97: fn_0056ec97(c); return true;
    case 0x56eca0: fn_0056eca0(c); return true;
    case 0x56ecaa: fn_0056ecaa(c); return true;
    case 0x56ecb3: fn_0056ecb3(c); return true;
    case 0x56ecc5: fn_0056ecc5(c); return true;
    case 0x56ecd4: fn_0056ecd4(c); return true;
    case 0x56ecec: fn_0056ecec(c); return true;
    case 0x56ecf6: fn_0056ecf6(c); return true;
    case 0x56ecfc: fn_0056ecfc(c); return true;
    case 0x56ed03: fn_0056ed03(c); return true;
    case 0x56ed0b: fn_0056ed0b(c); return true;
    case 0x56ed10: fn_0056ed10(c); return true;
    case 0x56ed20: fn_0056ed20(c); return true;
    case 0x56ed29: fn_0056ed29(c); return true;
    case 0x56ed34: fn_0056ed34(c); return true;
    case 0x56ed3d: fn_0056ed3d(c); return true;
    case 0x56ed4b: fn_0056ed4b(c); return true;
    case 0x56ed54: fn_0056ed54(c); return true;
    case 0x56ed62: fn_0056ed62(c); return true;
    case 0x56ed6b: fn_0056ed6b(c); return true;
    case 0x56ed7d: fn_0056ed7d(c); return true;
    case 0x56ed90: fn_0056ed90(c); return true;
    case 0x56ed9e: fn_0056ed9e(c); return true;
    case 0x56edae: fn_0056edae(c); return true;
    case 0x56edbe: fn_0056edbe(c); return true;
    case 0x56edca: fn_0056edca(c); return true;
    case 0x56edf6: fn_0056edf6(c); return true;
    case 0x56ee00: fn_0056ee00(c); return true;
    case 0x56ee06: fn_0056ee06(c); return true;
    case 0x56ee0d: fn_0056ee0d(c); return true;
    case 0x56ee15: fn_0056ee15(c); return true;
    case 0x56ee1c: fn_0056ee1c(c); return true;
    case 0x56ee1d: fn_0056ee1d(c); return true;
    case 0x56ee20: fn_0056ee20(c); return true;
    case 0x56ee29: fn_0056ee29(c); return true;
    case 0x56ee30: fn_0056ee30(c); return true;
    case 0x56ee39: fn_0056ee39(c); return true;
    case 0x56ee43: fn_0056ee43(c); return true;
    case 0x56ee6a: fn_0056ee6a(c); return true;
    case 0x56ee74: fn_0056ee74(c); return true;
    case 0x56ee75: fn_0056ee75(c); return true;
    case 0x56ee80: fn_0056ee80(c); return true;
    case 0x56ee89: fn_0056ee89(c); return true;
    case 0x56ee90: fn_0056ee90(c); return true;
    case 0x56ee99: fn_0056ee99(c); return true;
    case 0x56eea3: fn_0056eea3(c); return true;
    case 0x56eea8: fn_0056eea8(c); return true;
    case 0x56eeb0: fn_0056eeb0(c); return true;
    case 0x56eeb7: fn_0056eeb7(c); return true;
    case 0x56eec0: fn_0056eec0(c); return true;
    case 0x56eec9: fn_0056eec9(c); return true;
    case 0x56eed4: fn_0056eed4(c); return true;
    case 0x56eedd: fn_0056eedd(c); return true;
    case 0x56eeeb: fn_0056eeeb(c); return true;
    case 0x56eef3: fn_0056eef3(c); return true;
    case 0x56eefb: fn_0056eefb(c); return true;
    case 0x56ef02: fn_0056ef02(c); return true;
    case 0x56ef07: fn_0056ef07(c); return true;
    case 0x56ef11: fn_0056ef11(c); return true;
    case 0x56ef1b: fn_0056ef1b(c); return true;
    case 0x56ef23: fn_0056ef23(c); return true;
    case 0x56ef2b: fn_0056ef2b(c); return true;
    case 0x56ef32: fn_0056ef32(c); return true;
    case 0x56ef37: fn_0056ef37(c); return true;
    case 0x56ef41: fn_0056ef41(c); return true;
    case 0x56ef4b: fn_0056ef4b(c); return true;
    case 0x56ef53: fn_0056ef53(c); return true;
    case 0x56ef5b: fn_0056ef5b(c); return true;
    case 0x56ef62: fn_0056ef62(c); return true;
    case 0x56ef67: fn_0056ef67(c); return true;
    case 0x56ef71: fn_0056ef71(c); return true;
    case 0x56ef7b: fn_0056ef7b(c); return true;
    case 0x56ef83: fn_0056ef83(c); return true;
    case 0x56ef8b: fn_0056ef8b(c); return true;
    case 0x56ef92: fn_0056ef92(c); return true;
    case 0x56ef97: fn_0056ef97(c); return true;
    case 0x56efa1: fn_0056efa1(c); return true;
    case 0x56efab: fn_0056efab(c); return true;
    case 0x56efb6: fn_0056efb6(c); return true;
    case 0x56efbd: fn_0056efbd(c); return true;
    case 0x56efc4: fn_0056efc4(c); return true;
    case 0x56efcb: fn_0056efcb(c); return true;
    case 0x56efd0: fn_0056efd0(c); return true;
    case 0x56efda: fn_0056efda(c); return true;
    case 0x56efe4: fn_0056efe4(c); return true;
    case 0x56eff0: fn_0056eff0(c); return true;
    case 0x56effa: fn_0056effa(c); return true;
    case 0x56f001: fn_0056f001(c); return true;
    case 0x56f006: fn_0056f006(c); return true;
    case 0x56f010: fn_0056f010(c); return true;
    case 0x56f01a: fn_0056f01a(c); return true;
    case 0x56f021: fn_0056f021(c); return true;
    case 0x56f037: fn_0056f037(c); return true;
    case 0x56f03d: fn_0056f03d(c); return true;
    case 0x56f046: fn_0056f046(c); return true;
    case 0x56f056: fn_0056f056(c); return true;
    case 0x56f060: fn_0056f060(c); return true;
    case 0x56f068: fn_0056f068(c); return true;
    case 0x56f069: fn_0056f069(c); return true;
    case 0x56f070: fn_0056f070(c); return true;
    case 0x56f07a: fn_0056f07a(c); return true;
    case 0x56f081: fn_0056f081(c); return true;
    case 0x56f096: fn_0056f096(c); return true;
    case 0x56f09c: fn_0056f09c(c); return true;
    case 0x56f0a3: fn_0056f0a3(c); return true;
    case 0x56f0af: fn_0056f0af(c); return true;
    case 0x56f0b0: fn_0056f0b0(c); return true;
    case 0x56f0b9: fn_0056f0b9(c); return true;
    case 0x56f0c0: fn_0056f0c0(c); return true;
    case 0x56f0c9: fn_0056f0c9(c); return true;
    case 0x56f0d3: fn_0056f0d3(c); return true;
    case 0x56f0dd: fn_0056f0dd(c); return true;
    case 0x56f0e4: fn_0056f0e4(c); return true;
    case 0x56f0f0: fn_0056f0f0(c); return true;
    case 0x56f0ff: fn_0056f0ff(c); return true;
    case 0x56f105: fn_0056f105(c); return true;
    case 0x56f108: fn_0056f108(c); return true;
    case 0x56f110: fn_0056f110(c); return true;
    case 0x56f11b: fn_0056f11b(c); return true;
    case 0x56f126: fn_0056f126(c); return true;
    case 0x56f12f: fn_0056f12f(c); return true;
    case 0x56f13d: fn_0056f13d(c); return true;
    case 0x56f149: fn_0056f149(c); return true;
    case 0x56f153: fn_0056f153(c); return true;
    case 0x56f15c: fn_0056f15c(c); return true;
    case 0x56f161: fn_0056f161(c); return true;
    case 0x56f167: fn_0056f167(c); return true;
    case 0x56f16e: fn_0056f16e(c); return true;
    case 0x56f172: fn_0056f172(c); return true;
    case 0x56f187: fn_0056f187(c); return true;
    case 0x56f18d: fn_0056f18d(c); return true;
    case 0x56f194: fn_0056f194(c); return true;
    case 0x56f1a2: fn_0056f1a2(c); return true;
    case 0x56f1c1: fn_0056f1c1(c); return true;
    case 0x56f1c9: fn_0056f1c9(c); return true;
    case 0x56f1d0: fn_0056f1d0(c); return true;
    case 0x56f1db: fn_0056f1db(c); return true;
    case 0x56f1e6: fn_0056f1e6(c); return true;
    case 0x56f1ef: fn_0056f1ef(c); return true;
    case 0x56f1fd: fn_0056f1fd(c); return true;
    case 0x56f205: fn_0056f205(c); return true;
    case 0x56f20f: fn_0056f20f(c); return true;
    case 0x56f218: fn_0056f218(c); return true;
    case 0x56f21d: fn_0056f21d(c); return true;
    case 0x56f223: fn_0056f223(c); return true;
    case 0x56f22a: fn_0056f22a(c); return true;
    case 0x56f22e: fn_0056f22e(c); return true;
    case 0x56f243: fn_0056f243(c); return true;
    case 0x56f249: fn_0056f249(c); return true;
    case 0x56f250: fn_0056f250(c); return true;
    case 0x56f25e: fn_0056f25e(c); return true;
    case 0x56f278: fn_0056f278(c); return true;
    case 0x56f280: fn_0056f280(c); return true;
    case 0x56f290: fn_0056f290(c); return true;
    case 0x56f29a: fn_0056f29a(c); return true;
    case 0x56f2a5: fn_0056f2a5(c); return true;
    case 0x56f2ae: fn_0056f2ae(c); return true;
    case 0x56f2b8: fn_0056f2b8(c); return true;
    case 0x56f2c2: fn_0056f2c2(c); return true;
    case 0x56f2cb: fn_0056f2cb(c); return true;
    case 0x56f2d0: fn_0056f2d0(c); return true;
    case 0x56f2d6: fn_0056f2d6(c); return true;
    case 0x56f2dd: fn_0056f2dd(c); return true;
    case 0x56f2e1: fn_0056f2e1(c); return true;
    case 0x56f2f6: fn_0056f2f6(c); return true;
    case 0x56f2fc: fn_0056f2fc(c); return true;
    case 0x56f303: fn_0056f303(c); return true;
    case 0x56f311: fn_0056f311(c); return true;
    case 0x56f32f: fn_0056f32f(c); return true;
    case 0x56f336: fn_0056f336(c); return true;
    case 0x56f340: fn_0056f340(c); return true;
    case 0x56f349: fn_0056f349(c); return true;
    case 0x56f350: fn_0056f350(c); return true;
    case 0x56f359: fn_0056f359(c); return true;
    case 0x56f363: fn_0056f363(c); return true;
    case 0x56f368: fn_0056f368(c); return true;
    case 0x56f370: fn_0056f370(c); return true;
    case 0x56f379: fn_0056f379(c); return true;
    case 0x56f380: fn_0056f380(c); return true;
    case 0x56f389: fn_0056f389(c); return true;
    case 0x56f393: fn_0056f393(c); return true;
    case 0x56f398: fn_0056f398(c); return true;
    case 0x56f3a0: fn_0056f3a0(c); return true;
    case 0x56f3aa: fn_0056f3aa(c); return true;
    case 0x56f3b5: fn_0056f3b5(c); return true;
    case 0x56f3c6: fn_0056f3c6(c); return true;
    case 0x56f3cc: fn_0056f3cc(c); return true;
    case 0x56f3cf: fn_0056f3cf(c); return true;
    case 0x56f3d0: fn_0056f3d0(c); return true;
    case 0x56f3e4: fn_0056f3e4(c); return true;
    case 0x56f3e9: fn_0056f3e9(c); return true;
    case 0x56f3f0: fn_0056f3f0(c); return true;
    case 0x56f401: fn_0056f401(c); return true;
    case 0x56f408: fn_0056f408(c); return true;
    case 0x56f410: fn_0056f410(c); return true;
    case 0x56f41a: fn_0056f41a(c); return true;
    case 0x56f422: fn_0056f422(c); return true;
    case 0x56f42a: fn_0056f42a(c); return true;
    case 0x56f42c: fn_0056f42c(c); return true;
    case 0x56f438: fn_0056f438(c); return true;
    case 0x56f43f: fn_0056f43f(c); return true;
    case 0x56f447: fn_0056f447(c); return true;
    case 0x56f451: fn_0056f451(c); return true;
    case 0x56f459: fn_0056f459(c); return true;
    case 0x56f461: fn_0056f461(c); return true;
    case 0x56f463: fn_0056f463(c); return true;
    case 0x56f46f: fn_0056f46f(c); return true;
    case 0x56f476: fn_0056f476(c); return true;
    case 0x56f47e: fn_0056f47e(c); return true;
    case 0x56f488: fn_0056f488(c); return true;
    case 0x56f490: fn_0056f490(c); return true;
    case 0x56f498: fn_0056f498(c); return true;
    case 0x56f49a: fn_0056f49a(c); return true;
    case 0x56f4a6: fn_0056f4a6(c); return true;
    case 0x56f4ad: fn_0056f4ad(c); return true;
    case 0x56f4b5: fn_0056f4b5(c); return true;
    case 0x56f4bf: fn_0056f4bf(c); return true;
    case 0x56f4c7: fn_0056f4c7(c); return true;
    case 0x56f4cf: fn_0056f4cf(c); return true;
    case 0x56f4d1: fn_0056f4d1(c); return true;
    case 0x56f4dd: fn_0056f4dd(c); return true;
    case 0x56f4e4: fn_0056f4e4(c); return true;
    case 0x56f4ec: fn_0056f4ec(c); return true;
    case 0x56f4f6: fn_0056f4f6(c); return true;
    case 0x56f4fe: fn_0056f4fe(c); return true;
    case 0x56f50e: fn_0056f50e(c); return true;
    case 0x56f513: fn_0056f513(c); return true;
    case 0x56f515: fn_0056f515(c); return true;
    case 0x56f518: fn_0056f518(c); return true;
    case 0x56f522: fn_0056f522(c); return true;
    case 0x56f526: fn_0056f526(c); return true;
    case 0x56f52c: fn_0056f52c(c); return true;
    case 0x56f530: fn_0056f530(c); return true;
    case 0x56f536: fn_0056f536(c); return true;
    case 0x56f53a: fn_0056f53a(c); return true;
    case 0x56f540: fn_0056f540(c); return true;
    case 0x56f544: fn_0056f544(c); return true;
    case 0x56f555: fn_0056f555(c); return true;
    case 0x56f566: fn_0056f566(c); return true;
    case 0x56f577: fn_0056f577(c); return true;
    case 0x56f588: fn_0056f588(c); return true;
    case 0x56f59a: fn_0056f59a(c); return true;
    case 0x56f5a9: fn_0056f5a9(c); return true;
    case 0x56f5b4: fn_0056f5b4(c); return true;
    case 0x56f5c0: fn_0056f5c0(c); return true;
    case 0x56f5d5: fn_0056f5d5(c); return true;
    case 0x56f5e7: fn_0056f5e7(c); return true;
    case 0x56f5f9: fn_0056f5f9(c); return true;
    case 0x56f60b: fn_0056f60b(c); return true;
    case 0x56f61d: fn_0056f61d(c); return true;
    case 0x56f63a: fn_0056f63a(c); return true;
    case 0x56f64d: fn_0056f64d(c); return true;
    case 0x56f659: fn_0056f659(c); return true;
    case 0x56f660: fn_0056f660(c); return true;
    case 0x56f669: fn_0056f669(c); return true;
    case 0x56f670: fn_0056f670(c); return true;
    case 0x56f679: fn_0056f679(c); return true;
    case 0x56f683: fn_0056f683(c); return true;
    case 0x56f68e: fn_0056f68e(c); return true;
    case 0x56f698: fn_0056f698(c); return true;
    case 0x56f6a3: fn_0056f6a3(c); return true;
    case 0x56f6ad: fn_0056f6ad(c); return true;
    case 0x56f6b8: fn_0056f6b8(c); return true;
    case 0x56f6c2: fn_0056f6c2(c); return true;
    case 0x56f6cd: fn_0056f6cd(c); return true;
    case 0x56f6d7: fn_0056f6d7(c); return true;
    case 0x56f6e5: fn_0056f6e5(c); return true;
    case 0x56f6ef: fn_0056f6ef(c); return true;
    case 0x56f700: fn_0056f700(c); return true;
    case 0x56f709: fn_0056f709(c); return true;
    case 0x56f714: fn_0056f714(c); return true;
    case 0x56f71d: fn_0056f71d(c); return true;
    case 0x56f72b: fn_0056f72b(c); return true;
    case 0x56f734: fn_0056f734(c); return true;
    case 0x56f73e: fn_0056f73e(c); return true;
    case 0x56f747: fn_0056f747(c); return true;
    case 0x56f759: fn_0056f759(c); return true;
    case 0x56f768: fn_0056f768(c); return true;
    case 0x56f771: fn_0056f771(c); return true;
    case 0x56f77b: fn_0056f77b(c); return true;
    case 0x56f784: fn_0056f784(c); return true;
    case 0x56f78c: fn_0056f78c(c); return true;
    case 0x56f794: fn_0056f794(c); return true;
    case 0x56f79c: fn_0056f79c(c); return true;
    case 0x56f7a4: fn_0056f7a4(c); return true;
    case 0x56f7ac: fn_0056f7ac(c); return true;
    case 0x56f7b0: fn_0056f7b0(c); return true;
    case 0x56f7ba: fn_0056f7ba(c); return true;
    case 0x56f800: fn_0056f800(c); return true;
    case 0x56f809: fn_0056f809(c); return true;
    case 0x56f814: fn_0056f814(c); return true;
    case 0x56f81d: fn_0056f81d(c); return true;
    case 0x56f82b: fn_0056f82b(c); return true;
    case 0x56f834: fn_0056f834(c); return true;
    case 0x56f842: fn_0056f842(c); return true;
    case 0x56f84b: fn_0056f84b(c); return true;
    case 0x56f85d: fn_0056f85d(c); return true;
    case 0x56f870: fn_0056f870(c); return true;
    case 0x56f87e: fn_0056f87e(c); return true;
    case 0x56f88a: fn_0056f88a(c); return true;
    case 0x56f896: fn_0056f896(c); return true;
    case 0x56f8a2: fn_0056f8a2(c); return true;
    case 0x56f8ba: fn_0056f8ba(c); return true;
    case 0x56f8c9: fn_0056f8c9(c); return true;
    case 0x56f8d1: fn_0056f8d1(c); return true;
    case 0x56f8d5: fn_0056f8d5(c); return true;
    case 0x56f8dc: fn_0056f8dc(c); return true;
    case 0x56f8e3: fn_0056f8e3(c); return true;
    case 0x56f8e7: fn_0056f8e7(c); return true;
    case 0x56f8ee: fn_0056f8ee(c); return true;
    case 0x56f8f5: fn_0056f8f5(c); return true;
    case 0x56f8f9: fn_0056f8f9(c); return true;
    case 0x56f900: fn_0056f900(c); return true;
    case 0x56f907: fn_0056f907(c); return true;
    case 0x56f90b: fn_0056f90b(c); return true;
    case 0x56f910: fn_0056f910(c); return true;
    case 0x56f916: fn_0056f916(c); return true;
    case 0x56f91f: fn_0056f91f(c); return true;
    case 0x56f934: fn_0056f934(c); return true;
    case 0x56f93d: fn_0056f93d(c); return true;
    case 0x56f94f: fn_0056f94f(c); return true;
    case 0x56f953: fn_0056f953(c); return true;
    case 0x56f95a: fn_0056f95a(c); return true;
    case 0x56f961: fn_0056f961(c); return true;
    case 0x56f966: fn_0056f966(c); return true;
    case 0x56f968: fn_0056f968(c); return true;
    case 0x56f96c: fn_0056f96c(c); return true;
    case 0x56f970: fn_0056f970(c); return true;
    case 0x56f977: fn_0056f977(c); return true;
    case 0x56f97e: fn_0056f97e(c); return true;
    case 0x56f987: fn_0056f987(c); return true;
    case 0x56f99b: fn_0056f99b(c); return true;
    case 0x56f9a6: fn_0056f9a6(c); return true;
    case 0x56f9ab: fn_0056f9ab(c); return true;
    case 0x56f9b4: fn_0056f9b4(c); return true;
    case 0x56f9c3: fn_0056f9c3(c); return true;
    case 0x56f9c7: fn_0056f9c7(c); return true;
    case 0x56f9d0: fn_0056f9d0(c); return true;
    case 0x56f9d9: fn_0056f9d9(c); return true;
    case 0x56f9e4: fn_0056f9e4(c); return true;
    case 0x56f9ed: fn_0056f9ed(c); return true;
    case 0x56f9fb: fn_0056f9fb(c); return true;
    case 0x56fa04: fn_0056fa04(c); return true;
    case 0x56fa12: fn_0056fa12(c); return true;
    case 0x56fa1b: fn_0056fa1b(c); return true;
    case 0x56fa2d: fn_0056fa2d(c); return true;
    case 0x56fa40: fn_0056fa40(c); return true;
    case 0x56fa4e: fn_0056fa4e(c); return true;
    case 0x56fa5a: fn_0056fa5a(c); return true;
    case 0x56fa66: fn_0056fa66(c); return true;
    case 0x56fa72: fn_0056fa72(c); return true;
    case 0x56fa8a: fn_0056fa8a(c); return true;
    case 0x56fa99: fn_0056fa99(c); return true;
    case 0x56faa1: fn_0056faa1(c); return true;
    case 0x56faa5: fn_0056faa5(c); return true;
    case 0x56faac: fn_0056faac(c); return true;
    case 0x56fab3: fn_0056fab3(c); return true;
    case 0x56fab7: fn_0056fab7(c); return true;
    case 0x56fabe: fn_0056fabe(c); return true;
    case 0x56fac5: fn_0056fac5(c); return true;
    case 0x56fac9: fn_0056fac9(c); return true;
    case 0x56fad0: fn_0056fad0(c); return true;
    case 0x56fad7: fn_0056fad7(c); return true;
    case 0x56fadb: fn_0056fadb(c); return true;
    case 0x56fae0: fn_0056fae0(c); return true;
    case 0x56fae6: fn_0056fae6(c); return true;
    case 0x56faef: fn_0056faef(c); return true;
    case 0x56fb04: fn_0056fb04(c); return true;
    case 0x56fb0d: fn_0056fb0d(c); return true;
    case 0x56fb1f: fn_0056fb1f(c); return true;
    case 0x56fb24: fn_0056fb24(c); return true;
    case 0x56fb28: fn_0056fb28(c); return true;
    case 0x56fb2f: fn_0056fb2f(c); return true;
    case 0x56fb36: fn_0056fb36(c); return true;
    case 0x56fb3b: fn_0056fb3b(c); return true;
    case 0x56fb42: fn_0056fb42(c); return true;
    case 0x56fb49: fn_0056fb49(c); return true;
    case 0x56fb4b: fn_0056fb4b(c); return true;
    case 0x56fb4f: fn_0056fb4f(c); return true;
    case 0x56fb53: fn_0056fb53(c); return true;
    case 0x56fb5a: fn_0056fb5a(c); return true;
    case 0x56fb61: fn_0056fb61(c); return true;
    case 0x56fb6a: fn_0056fb6a(c); return true;
    case 0x56fb7c: fn_0056fb7c(c); return true;
    case 0x56fb85: fn_0056fb85(c); return true;
    case 0x56fb94: fn_0056fb94(c); return true;
    case 0x56fb98: fn_0056fb98(c); return true;
    case 0x56fba0: fn_0056fba0(c); return true;
    case 0x56fba9: fn_0056fba9(c); return true;
    case 0x56fbb4: fn_0056fbb4(c); return true;
    case 0x56fbbd: fn_0056fbbd(c); return true;
    case 0x56fbcb: fn_0056fbcb(c); return true;
    case 0x56fbd4: fn_0056fbd4(c); return true;
    case 0x56fbe2: fn_0056fbe2(c); return true;
    case 0x56fbeb: fn_0056fbeb(c); return true;
    case 0x56fbfd: fn_0056fbfd(c); return true;
    case 0x56fc10: fn_0056fc10(c); return true;
    case 0x56fc1e: fn_0056fc1e(c); return true;
    case 0x56fc2a: fn_0056fc2a(c); return true;
    case 0x56fc36: fn_0056fc36(c); return true;
    case 0x56fc42: fn_0056fc42(c); return true;
    case 0x56fc5a: fn_0056fc5a(c); return true;
    case 0x56fc69: fn_0056fc69(c); return true;
    case 0x56fc71: fn_0056fc71(c); return true;
    case 0x56fc75: fn_0056fc75(c); return true;
    case 0x56fc7c: fn_0056fc7c(c); return true;
    case 0x56fc83: fn_0056fc83(c); return true;
    case 0x56fc87: fn_0056fc87(c); return true;
    case 0x56fc8e: fn_0056fc8e(c); return true;
    case 0x56fc95: fn_0056fc95(c); return true;
    case 0x56fc99: fn_0056fc99(c); return true;
    case 0x56fca0: fn_0056fca0(c); return true;
    case 0x56fca7: fn_0056fca7(c); return true;
    case 0x56fcab: fn_0056fcab(c); return true;
    case 0x56fcb0: fn_0056fcb0(c); return true;
    case 0x56fcb4: fn_0056fcb4(c); return true;
    case 0x56fcbb: fn_0056fcbb(c); return true;
    case 0x56fcbe: fn_0056fcbe(c); return true;
    case 0x56fcc2: fn_0056fcc2(c); return true;
    case 0x56fccb: fn_0056fccb(c); return true;
    case 0x56fce0: fn_0056fce0(c); return true;
    case 0x56fce9: fn_0056fce9(c); return true;
    case 0x56fcfb: fn_0056fcfb(c); return true;
    case 0x56fcff: fn_0056fcff(c); return true;
    case 0x56fd06: fn_0056fd06(c); return true;
    case 0x56fd0d: fn_0056fd0d(c); return true;
    case 0x56fd0f: fn_0056fd0f(c); return true;
    case 0x56fd13: fn_0056fd13(c); return true;
    case 0x56fd17: fn_0056fd17(c); return true;
    case 0x56fd1e: fn_0056fd1e(c); return true;
    case 0x56fd25: fn_0056fd25(c); return true;
    case 0x56fd2e: fn_0056fd2e(c); return true;
    case 0x56fd40: fn_0056fd40(c); return true;
    case 0x56fd49: fn_0056fd49(c); return true;
    case 0x56fd58: fn_0056fd58(c); return true;
    case 0x56fd5c: fn_0056fd5c(c); return true;
    case 0x56fd60: fn_0056fd60(c); return true;
    case 0x56fd69: fn_0056fd69(c); return true;
    case 0x56fd74: fn_0056fd74(c); return true;
    case 0x56fd7d: fn_0056fd7d(c); return true;
    case 0x56fd8b: fn_0056fd8b(c); return true;
    case 0x56fd94: fn_0056fd94(c); return true;
    case 0x56fda2: fn_0056fda2(c); return true;
    case 0x56fdab: fn_0056fdab(c); return true;
    case 0x56fdbd: fn_0056fdbd(c); return true;
    case 0x56fdd0: fn_0056fdd0(c); return true;
    case 0x56fddb: fn_0056fddb(c); return true;
    case 0x56fded: fn_0056fded(c); return true;
    case 0x56fdf2: fn_0056fdf2(c); return true;
    case 0x56fdf8: fn_0056fdf8(c); return true;
    case 0x56fe00: fn_0056fe00(c); return true;
    case 0x56fe0a: fn_0056fe0a(c); return true;
    case 0x56fe0f: fn_0056fe0f(c); return true;
    case 0x56fe16: fn_0056fe16(c); return true;
    case 0x56fe24: fn_0056fe24(c); return true;
    case 0x56fe32: fn_0056fe32(c); return true;
    case 0x56fe3b: fn_0056fe3b(c); return true;
    case 0x56fe3d: fn_0056fe3d(c); return true;
    case 0x56fe46: fn_0056fe46(c); return true;
    case 0x56fe48: fn_0056fe48(c); return true;
    case 0x56fe51: fn_0056fe51(c); return true;
    case 0x56fe53: fn_0056fe53(c); return true;
    case 0x56fe5c: fn_0056fe5c(c); return true;
    case 0x56fe5f: fn_0056fe5f(c); return true;
    case 0x56fe6e: fn_0056fe6e(c); return true;
    case 0x56fe77: fn_0056fe77(c); return true;
    case 0x56feb0: fn_0056feb0(c); return true;
    case 0x56feb9: fn_0056feb9(c); return true;
    case 0x56fec4: fn_0056fec4(c); return true;
    case 0x56fecd: fn_0056fecd(c); return true;
    case 0x56fedb: fn_0056fedb(c); return true;
    case 0x56fee4: fn_0056fee4(c); return true;
    case 0x56feee: fn_0056feee(c); return true;
    case 0x56fef7: fn_0056fef7(c); return true;
    case 0x56ff09: fn_0056ff09(c); return true;
    case 0x56ff18: fn_0056ff18(c); return true;
    case 0x56ff22: fn_0056ff22(c); return true;
    case 0x56ff2d: fn_0056ff2d(c); return true;
    case 0x56ff36: fn_0056ff36(c); return true;
    case 0x56ff3f: fn_0056ff3f(c); return true;
    case 0x56ff48: fn_0056ff48(c); return true;
    case 0x56ff52: fn_0056ff52(c); return true;
    case 0x56ff57: fn_0056ff57(c); return true;
    case 0x56ff5c: fn_0056ff5c(c); return true;
    case 0x56ff6b: fn_0056ff6b(c); return true;
    case 0x56ff6c: fn_0056ff6c(c); return true;
    case 0x56ff70: fn_0056ff70(c); return true;
    case 0x56ff91: fn_0056ff91(c); return true;
    case 0x56ff9c: fn_0056ff9c(c); return true;
    case 0x56ffa5: fn_0056ffa5(c); return true;
    case 0x56ffb3: fn_0056ffb3(c); return true;
    case 0x56ffbc: fn_0056ffbc(c); return true;
    case 0x56ffca: fn_0056ffca(c); return true;
    case 0x56ffd3: fn_0056ffd3(c); return true;
    case 0x56ffe5: fn_0056ffe5(c); return true;
    case 0x56fff8: fn_0056fff8(c); return true;
    default: return false;
    }
}
