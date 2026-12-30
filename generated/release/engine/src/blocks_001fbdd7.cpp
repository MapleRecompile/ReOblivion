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
__attribute__((noinline)) void fn_005fbdd7(X86 *RECOMP_CTX c) {
    {   /* 005fbdd7 ADD ESP,0x10 */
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
    {   /* 005fbdda CMP BX,AX */
        uint32_t a_ = (uint16_t)c->r[3], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbdddu; recomp_jump(c, 0x5fbe01u); return; }  /* 005fbddd JE 0x5fbe01 */
    c->eip = 0x5fbdddu; recomp_jump(c, 0x5fbddfu); return;
}
__attribute__((noinline)) void fn_005fbddf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbddf MOV EAX,dword ptr [ESI + 0x5c] */
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 005fbde2 MOV ECX,dword ptr [EAX + 0x28] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 005fbde5 MOV EAX,dword ptr [ECX + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 005fbde8 MOV EDX,dword ptr [ECX] */
    {   /* 005fbdea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbdeb CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbdf1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbdebu; recomp_jump(c, 0x5fbdf1u); return;
}
__attribute__((noinline)) void fn_005fbdf1(X86 *RECOMP_CTX c) {
    {   /* 005fbdf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbdf2 PUSH 0xa2bc14 */
        uint32_t v_ = 0xa2bc14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbdf7 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbdfcu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fbdf7u; recomp_jump(c, 0x5fbdfcu); return;
}
__attribute__((noinline)) void fn_005fbdfc(X86 *RECOMP_CTX c) {
    {   /* 005fbdfc ADD ESP,0xc */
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
    c->eip = 0x5fbdffu; recomp_jump(c, 0x5fbe32u); return;  /* 005fbdff JMP 0x5fbe32 */
}
__attribute__((noinline)) void fn_005fbe01(X86 *RECOMP_CTX c) {
    {   /* 005fbe01 CMP BP,-0x1 */
        uint32_t a_ = (uint16_t)c->r[5], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbe05u; recomp_jump(c, 0x5fbe32u); return; }  /* 005fbe05 JE 0x5fbe32 */
    c->eip = 0x5fbe05u; recomp_jump(c, 0x5fbe07u); return;
}
__attribute__((noinline)) void fn_005fbe07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbe07 MOV EAX,dword ptr [ESI + 0x5c] */
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 005fbe0a MOV ECX,dword ptr [EAX + 0x28] */
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 005fbe0d MOV EAX,dword ptr [ECX + 0x3c] */
    {   /* 005fbe10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbe12 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[5]);  /* 005fbe13 MOVSX EDX,BP */
    {   /* 005fbe16 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbe17 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbe18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbe19 CALL 0x479bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbe1eu);
        recomp_call(c, 0x479bc0u);
    }
    c->eip = 0x5fbe19u; recomp_jump(c, 0x5fbe1eu); return;
}
__attribute__((noinline)) void fn_005fbe1e(X86 *RECOMP_CTX c) {
    {   /* 005fbe1e ADD ESP,0x14 */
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
    {   /* 005fbe21 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbe23u; recomp_jump(c, 0x5fbe32u); return; }  /* 005fbe23 JE 0x5fbe32 */
    c->eip = 0x5fbe23u; recomp_jump(c, 0x5fbe25u); return;
}
__attribute__((noinline)) void fn_005fbe25(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fbe25 MOV ECX,EAX */
    {   /* 005fbe27 CALL 0x7ff190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbe2cu);
        recomp_call(c, 0x7ff190u);
    }
    c->eip = 0x5fbe27u; recomp_jump(c, 0x5fbe2cu); return;
}
__attribute__((noinline)) void fn_005fbe2c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005fbe2c MOV ECX,dword ptr [ESI + 0x5c] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[0]));  /* 005fbe2f MOV dword ptr [ECX + 0x2c],EAX */
    c->eip = 0x5fbe2fu; recomp_jump(c, 0x5fbe32u); return;
}
__attribute__((noinline)) void fn_005fbe32(X86 *RECOMP_CTX c) {
    {   /* 005fbe32 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x5fbe32u; recomp_jump(c, 0x5fbe33u); return;
}
__attribute__((noinline)) void fn_005fbe33(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad7800u);  /* 005fbe33 MOV EDX,dword ptr [0xad7800] */
    {   /* 005fbe39 CMP byte ptr [EDX + 0x80],0x20 */
        uint32_t ad_ = (c->r[2] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbe40 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_cf) { c->eip = 0x5fbe41u; recomp_jump(c, 0x5fbe77u); return; }  /* 005fbe41 JAE 0x5fbe77 */
    c->eip = 0x5fbe41u; recomp_jump(c, 0x5fbe43u); return;
}
__attribute__((noinline)) void fn_005fbe43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbe43 MOV EAX,dword ptr [ESI + 0x5c] */
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 005fbe46 MOV ECX,dword ptr [EAX + 0x28] */
    {   /* 005fbe49 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[0] + 0x2cu));  /* 005fbe4b MOV EDI,dword ptr [EAX + 0x2c] */
    if (c->eflags_zf) { c->eip = 0x5fbe4eu; recomp_jump(c, 0x5fbe65u); return; }  /* 005fbe4e JE 0x5fbe65 */
    c->eip = 0x5fbe4eu; recomp_jump(c, 0x5fbe50u); return;
}
__attribute__((noinline)) void fn_005fbe50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x3cu));  /* 005fbe50 MOV ECX,dword ptr [ECX + 0x3c] */
    {   /* 005fbe53 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbe54 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbe55 CALL 0x6f0e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbe5au);
        recomp_call(c, 0x6f0e90u);
    }
    c->eip = 0x5fbe55u; recomp_jump(c, 0x5fbe5au); return;
}
__attribute__((noinline)) void fn_005fbe5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005fbe5a MOV ECX,dword ptr [ESI + 0x5c] */
    {   /* 005fbe5d ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[0]));  /* 005fbe60 MOV dword ptr [ECX + 0x2c],EAX */
    c->eip = 0x5fbe63u; recomp_jump(c, 0x5fbe6cu); return;  /* 005fbe63 JMP 0x5fbe6c */
}
__attribute__((noinline)) void fn_005fbe65(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x2cu), (uint32_t)(0x0u));  /* 005fbe65 MOV dword ptr [EAX + 0x2c],0x0 */
    c->eip = 0x5fbe65u; recomp_jump(c, 0x5fbe6cu); return;
}
__attribute__((noinline)) void fn_005fbe6c(X86 *RECOMP_CTX c) {
    {   /* 005fbe6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 005fbe6d MOV ECX,0xaae940 */
    {   /* 005fbe72 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbe77u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x5fbe72u; recomp_jump(c, 0x5fbe77u); return;
}
__attribute__((noinline)) void fn_005fbe77(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbe77 MOV EAX,dword ptr [ESI + 0x5c] */
    c->r[1] = rd32((c->r[0] + 0x2cu));  /* 005fbe7a MOV ECX,dword ptr [EAX + 0x2c] */
    {   /* 005fbe7d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fbe7fu; recomp_jump(c, 0x5fbe87u); return; }  /* 005fbe7f JNE 0x5fbe87 */
    c->eip = 0x5fbe7fu; recomp_jump(c, 0x5fbe81u); return;
}
__attribute__((noinline)) void fn_005fbe81(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x3u));  /* 005fbe81 MOV dword ptr [EAX],0x3 */
    c->eip = 0x5fbe81u; recomp_jump(c, 0x5fbe87u); return;
}
__attribute__((noinline)) void fn_005fbe87(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fbe87 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fbe8d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbe8e CALL 0x455210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbe93u);
        recomp_call(c, 0x455210u);
    }
    c->eip = 0x5fbe8eu; recomp_jump(c, 0x5fbe93u); return;
}
__attribute__((noinline)) void fn_005fbe93(X86 *RECOMP_CTX c) {
    {   /* 005fbe93 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fbe94 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fbe95 RET 0x8 */
}
__attribute__((noinline)) void fn_005fbea0(X86 *RECOMP_CTX c) {
    {   /* 005fbea0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbea1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fbea2 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbea4 MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 005fbea7 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbea9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbeabu; recomp_jump(c, 0x5fbeedu); return; }  /* 005fbeab JE 0x5fbeed */
    c->eip = 0x5fbeabu; recomp_jump(c, 0x5fbeadu); return;
}
__attribute__((noinline)) void fn_005fbead(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fbead MOV EAX,dword ptr [ESI] */
    {   /* 005fbeaf CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbeb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbeafu; recomp_jump(c, 0x5fbeb5u); return;
}
__attribute__((noinline)) void fn_005fbeb5(X86 *RECOMP_CTX c) {
    {   /* 005fbeb5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbeb7u; recomp_jump(c, 0x5fbed0u); return; }  /* 005fbeb7 JE 0x5fbed0 */
    c->eip = 0x5fbeb7u; recomp_jump(c, 0x5fbeb9u); return;
}
__attribute__((noinline)) void fn_005fbeb9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fbeb9 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fbebb MOV ECX,ESI */
    {   /* 005fbebd CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbec3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbebdu; recomp_jump(c, 0x5fbec3u); return;
}
__attribute__((noinline)) void fn_005fbec3(X86 *RECOMP_CTX c) {
    {   /* 005fbec3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbec4 CALL 0x479090 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbec9u);
        recomp_call(c, 0x479090u);
    }
    c->eip = 0x5fbec4u; recomp_jump(c, 0x5fbec9u); return;
}
__attribute__((noinline)) void fn_005fbec9(X86 *RECOMP_CTX c) {
    {   /* 005fbec9 ADD ESP,0x4 */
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
    {   /* 005fbecc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fbeceu; recomp_jump(c, 0x5fbef2u); return; }  /* 005fbece JNE 0x5fbef2 */
    c->eip = 0x5fbeceu; recomp_jump(c, 0x5fbed0u); return;
}
__attribute__((noinline)) void fn_005fbed0(X86 *RECOMP_CTX c) {
    {   /* 005fbed0 PUSH 0xa2bc48 */
        uint32_t v_ = 0xa2bc48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbed5 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbedau);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fbed5u; recomp_jump(c, 0x5fbedau); return;
}
__attribute__((noinline)) void fn_005fbeda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbeda MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 005fbedd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbede CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbee3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fbedeu; recomp_jump(c, 0x5fbee3u); return;
}
__attribute__((noinline)) void fn_005fbee3(X86 *RECOMP_CTX c) {
    {   /* 005fbee3 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x5cu), (uint32_t)(0x0u));  /* 005fbee6 MOV dword ptr [ESI + 0x5c],0x0 */
    c->eip = 0x5fbee6u; recomp_jump(c, 0x5fbeedu); return;
}
__attribute__((noinline)) void fn_005fbeed(X86 *RECOMP_CTX c) {
    {   /* 005fbeed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fbeee XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbef0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fbef1 RET */
}
__attribute__((noinline)) void fn_005fbef2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005fbef2 MOV ECX,dword ptr [ESI + 0x5c] */
    c->r[1] = rd32(c->r[1]);  /* 005fbef5 MOV ECX,dword ptr [ECX] */
    {   /* 005fbef7 CMP ECX,0x4 */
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
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 005fbefa MOV EAX,dword ptr [EAX + 0x10] */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5fbefdu; recomp_jump(c, 0x5fbf3cu); return; }  /* 005fbefd JA 0x5fbf3c */
    c->eip = 0x5fbefdu; recomp_jump(c, 0x5fbeffu); return;
}
__attribute__((noinline)) void fn_005fbeff(X86 *RECOMP_CTX c) {
    {   /* 005fbeff JMP dword ptr [ECX*0x4 + 0x5fbf60] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x5fbf60u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005fbf06(X86 *RECOMP_CTX c) {
    {   /* 005fbf06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fbf07 MOV ECX,ESI */
    {   /* 005fbf09 CALL 0x5f8b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbf0eu);
        recomp_call(c, 0x5f8b10u);
    }
    c->eip = 0x5fbf09u; recomp_jump(c, 0x5fbf0eu); return;
}
__attribute__((noinline)) void fn_005fbf0e(X86 *RECOMP_CTX c) {
    c->eip = 0x5fbf0eu; recomp_jump(c, 0x5fbf36u); return;  /* 005fbf0e JMP 0x5fbf36 */
}
__attribute__((noinline)) void fn_005fbf10(X86 *RECOMP_CTX c) {
    {   /* 005fbf10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fbf11 MOV ECX,ESI */
    {   /* 005fbf13 CALL 0x5fbbd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbf18u);
        recomp_call(c, 0x5fbbd0u);
    }
    c->eip = 0x5fbf13u; recomp_jump(c, 0x5fbf18u); return;
}
__attribute__((noinline)) void fn_005fbf18(X86 *RECOMP_CTX c) {
    c->eip = 0x5fbf18u; recomp_jump(c, 0x5fbf36u); return;  /* 005fbf18 JMP 0x5fbf36 */
}
__attribute__((noinline)) void fn_005fbf1a(X86 *RECOMP_CTX c) {
    {   /* 005fbf1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fbf1b MOV ECX,ESI */
    {   /* 005fbf1d CALL 0x5f8e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbf22u);
        recomp_call(c, 0x5f8e70u);
    }
    c->eip = 0x5fbf1du; recomp_jump(c, 0x5fbf22u); return;
}
__attribute__((noinline)) void fn_005fbf22(X86 *RECOMP_CTX c) {
    c->eip = 0x5fbf22u; recomp_jump(c, 0x5fbf36u); return;  /* 005fbf22 JMP 0x5fbf36 */
}
__attribute__((noinline)) void fn_005fbf24(X86 *RECOMP_CTX c) {
    {   /* 005fbf24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fbf25 MOV ECX,ESI */
    {   /* 005fbf27 CALL 0x5f8f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbf2cu);
        recomp_call(c, 0x5f8f60u);
    }
    c->eip = 0x5fbf27u; recomp_jump(c, 0x5fbf2cu); return;
}
__attribute__((noinline)) void fn_005fbf2c(X86 *RECOMP_CTX c) {
    c->eip = 0x5fbf2cu; recomp_jump(c, 0x5fbf36u); return;  /* 005fbf2c JMP 0x5fbf36 */
}
__attribute__((noinline)) void fn_005fbf2e(X86 *RECOMP_CTX c) {
    {   /* 005fbf2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fbf2f MOV ECX,ESI */
    {   /* 005fbf31 CALL 0x5f9210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbf36u);
        recomp_call(c, 0x5f9210u);
    }
    c->eip = 0x5fbf31u; recomp_jump(c, 0x5fbf36u); return;
}
__attribute__((noinline)) void fn_005fbf36(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005fbf36 MOV BL,AL */
    {   /* 005fbf38 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fbf3au; recomp_jump(c, 0x5fbf5au); return; }  /* 005fbf3a JNE 0x5fbf5a */
    c->eip = 0x5fbf3au; recomp_jump(c, 0x5fbf3cu); return;
}
__attribute__((noinline)) void fn_005fbf3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005fbf3c MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 005fbf3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbf41u; recomp_jump(c, 0x5fbf53u); return; }  /* 005fbf41 JE 0x5fbf53 */
    c->eip = 0x5fbf41u; recomp_jump(c, 0x5fbf43u); return;
}
__attribute__((noinline)) void fn_005fbf43(X86 *RECOMP_CTX c) {
    {   /* 005fbf43 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbf44 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbf49u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fbf44u; recomp_jump(c, 0x5fbf49u); return;
}
__attribute__((noinline)) void fn_005fbf49(X86 *RECOMP_CTX c) {
    {   /* 005fbf49 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x5cu), (uint32_t)(0x0u));  /* 005fbf4c MOV dword ptr [ESI + 0x5c],0x0 */
    c->eip = 0x5fbf4cu; recomp_jump(c, 0x5fbf53u); return;
}
__attribute__((noinline)) void fn_005fbf53(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x60u), (uint32_t)(0x0u));  /* 005fbf53 MOV dword ptr [ESI + 0x60],0x0 */
    c->eip = 0x5fbf53u; recomp_jump(c, 0x5fbf5au); return;
}
__attribute__((noinline)) void fn_005fbf5a(X86 *RECOMP_CTX c) {
    {   /* 005fbf5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 005fbf5b MOV AL,BL */
    {   /* 005fbf5d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fbf5e RET */
}
__attribute__((noinline)) void fn_005fbf80(X86 *RECOMP_CTX c) {
    {   /* 005fbf80 SUB ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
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
    {   /* 005fbf83 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbf84 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 005fbf85 MOV EBP,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x94u))) & 0xffu);  /* 005fbf87 MOV AL,byte ptr [EBP + 0x94] */
    {   /* 005fbf8d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fbf8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbf90 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbf91u; recomp_jump(c, 0x5fbfd6u); return; }  /* 005fbf91 JE 0x5fbfd6 */
    c->eip = 0x5fbf91u; recomp_jump(c, 0x5fbf93u); return;
}
__attribute__((noinline)) void fn_005fbf93(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x5cu));  /* 005fbf93 MOV EAX,dword ptr [EBP + 0x5c] */
    {   /* 005fbf96 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbf98u; recomp_jump(c, 0x5fbfb3u); return; }  /* 005fbf98 JE 0x5fbfb3 */
    c->eip = 0x5fbf98u; recomp_jump(c, 0x5fbf9au); return;
}
__attribute__((noinline)) void fn_005fbf9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 005fbf9a MOV ECX,dword ptr [EAX] */
    {   /* 005fbf9c CMP ECX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x5fbf9fu; recomp_jump(c, 0x5fbfa5u); return; }  /* 005fbf9f JE 0x5fbfa5 */
    c->eip = 0x5fbf9fu; recomp_jump(c, 0x5fbfa1u); return;
}
__attribute__((noinline)) void fn_005fbfa1(X86 *RECOMP_CTX c) {
    {   /* 005fbfa1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fbfa3u; recomp_jump(c, 0x5fbfb3u); return; }  /* 005fbfa3 JNE 0x5fbfb3 */
    c->eip = 0x5fbfa3u; recomp_jump(c, 0x5fbfa5u); return;
}
__attribute__((noinline)) void fn_005fbfa5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 005fbfa5 MOV EAX,dword ptr [EAX + 0x28] */
    {   /* 005fbfa8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbfaau; recomp_jump(c, 0x5fbfb3u); return; }  /* 005fbfaa JE 0x5fbfb3 */
    c->eip = 0x5fbfaau; recomp_jump(c, 0x5fbfacu); return;
}
__attribute__((noinline)) void fn_005fbfac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 005fbfac MOV ECX,dword ptr [EAX + 0x3c] */
    {   /* 005fbfaf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fbfb1u; recomp_jump(c, 0x5fbfd6u); return; }  /* 005fbfb1 JE 0x5fbfd6 */
    c->eip = 0x5fbfb1u; recomp_jump(c, 0x5fbfb3u); return;
}
__attribute__((noinline)) void fn_005fbfb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x98u));  /* 005fbfb3 MOV ECX,dword ptr [EBP + 0x98] */
    c->r[0] = rd32(c->r[5]);  /* 005fbfb9 MOV EAX,dword ptr [EBP] */
    {   /* 005fbfbc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fbfbe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fbfbf MOV ECX,EBP */
    wr8((c->r[5] + 0x94u), (uint8_t)(0x0u));  /* 005fbfc1 MOV byte ptr [EBP + 0x94],0x0 */
    {   /* 005fbfc8 CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbfcbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbfc8u; recomp_jump(c, 0x5fbfcbu); return;
}
__attribute__((noinline)) void fn_005fbfcb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fbfcb MOV ECX,dword ptr [0xad7800] */
    {   /* 005fbfd1 CALL 0x455240 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fbfd6u);
        recomp_call(c, 0x455240u);
    }
    c->eip = 0x5fbfd1u; recomp_jump(c, 0x5fbfd6u); return;
}
__attribute__((noinline)) void fn_005fbfd6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 005fbfd6 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 005fbfd9 MOV ECX,EBP */
    {   /* 005fbfdb CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fbfe1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fbfdbu; recomp_jump(c, 0x5fbfe1u); return;
}
__attribute__((noinline)) void fn_005fbfe1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x78u)));  /* 005fbfe1 FLD float ptr [ESP + 0x78] */
    {   /* 005fbfe5 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[3] = c->r[0];  /* 005fbfeb MOV EBX,EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 005fbfed MOV dword ptr [ESP + 0x1c],EBX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fbff1 FNSTSW AX */
    {   /* 005fbff3 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fbff6u; recomp_jump(c, 0x5fc352u); return; }  /* 005fbff6 JNE 0x5fc352 */
    c->eip = 0x5fbff6u; recomp_jump(c, 0x5fbffcu); return;
}
__attribute__((noinline)) void fn_005fbffc(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0x68u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wrf32((c->r[5] + 0x68u), fto_float(c, ST(c, 0)));  /* 005fc003 FST float ptr [EBP + 0x68] */
    {   /* 005fc006 FCOMP float ptr [0xadd2ec] */
        fcom(c, ST(c, 0), (double)rdf32(0xadd2ecu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fc00c FNSTSW AX */
    {   /* 005fc00e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc011u; recomp_jump(c, 0x5fc01au); return; }  /* 005fc011 JNE 0x5fc01a */
    c->eip = 0x5fc011u; recomp_jump(c, 0x5fc013u); return;
}
__attribute__((noinline)) void fn_005fc013(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x60u), (uint32_t)(0x3u));  /* 005fc013 MOV dword ptr [EBP + 0x60],0x3 */
    c->eip = 0x5fc013u; recomp_jump(c, 0x5fc01au); return;
}
__attribute__((noinline)) void fn_005fc01a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 005fc01a MOV EAX,dword ptr [EBP + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 005fc01d SHR EAX,0x5 */
    {   /* 005fc020 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc022u; recomp_jump(c, 0x5fc364u); return; }  /* 005fc022 JNE 0x5fc364 */
    c->eip = 0x5fc022u; recomp_jump(c, 0x5fc028u); return;
}
__attribute__((noinline)) void fn_005fc028(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 005fc028 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 005fc02b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc02du; recomp_jump(c, 0x5fc260u); return; }  /* 005fc02d JNE 0x5fc260 */
    c->eip = 0x5fc02du; recomp_jump(c, 0x5fc033u); return;
}
__attribute__((noinline)) void fn_005fc033(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005fc033 MOV ECX,EBP */
    {   /* 005fc035 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc03au);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5fc035u; recomp_jump(c, 0x5fc03au); return;
}
__attribute__((noinline)) void fn_005fc03a(X86 *RECOMP_CTX c) {
    {   /* 005fc03a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc03cu; recomp_jump(c, 0x5fc260u); return; }  /* 005fc03c JE 0x5fc260 */
    c->eip = 0x5fc03cu; recomp_jump(c, 0x5fc042u); return;
}
__attribute__((noinline)) void fn_005fc042(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x78u)));  /* 005fc042 FLD float ptr [ESP + 0x78] */
    c->r[2] = rd32(c->r[5]);  /* 005fc046 MOV EDX,dword ptr [EBP] */
    {   /* 005fc049 FMUL float ptr [EBP + 0x6c] */
        double v_ = (double)rdf32((c->r[5] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = c->r[5];  /* 005fc04c MOV ECX,EBP */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 005fc04e MOV dword ptr [ESP + 0x44],0x0 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 005fc056 MOV dword ptr [ESP + 0x4c],0x0 */
    {   /* 005fc05e FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc062 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc068u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc062u; recomp_jump(c, 0x5fc068u); return;
}
__attribute__((noinline)) void fn_005fc068(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 005fc068 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005fc06a MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fc06d MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 005fc070 MOV dword ptr [ESP + 0x2c],ECX */
    c->r[1] = c->r[5];  /* 005fc074 MOV ECX,EBP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 005fc076 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 005fc07a MOV dword ptr [ESP + 0x34],EAX */
    {   /* 005fc07e CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc083u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5fc07eu; recomp_jump(c, 0x5fc083u); return;
}
__attribute__((noinline)) void fn_005fc083(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[0] + 0x318u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2e90u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = rd32(c->r[5]);  /* 005fc08f MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 005fc092 MOV ECX,EBP */
    {   /* 005fc094 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc098 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc09eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc098u; recomp_jump(c, 0x5fc09eu); return;
}
__attribute__((noinline)) void fn_005fc09e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 005fc09e FLD float ptr [ESP + 0x10] */
    {   /* 005fc0a2 FCOMP float ptr [EAX + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[0] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fc0a5 FNSTSW AX */
    {   /* 005fc0a7 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc0aau; recomp_jump(c, 0x5fc102u); return; }  /* 005fc0aa JNE 0x5fc102 */
    c->eip = 0x5fc0aau; recomp_jump(c, 0x5fc0acu); return;
}
__attribute__((noinline)) void fn_005fc0ac(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x74u)));  /* 005fc0ac FLD float ptr [EBP + 0x74] */
    c->r[1] = c->r[5];  /* 005fc0af MOV ECX,EBP */
    {   /* 005fc0b1 FSUB float ptr [ESP + 0x78] */
        double v_ = (double)rdf32((c->r[4] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005fc0b5 FDIV float ptr [EBP + 0x74] */
        double v_ = (double)rdf32((c->r[5] + 0x74u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 005fc0b8 FST float ptr [ESP + 0x10] */
    {   /* 005fc0bc FMUL float ptr [EBP + 0x6c] */
        double v_ = (double)rdf32((c->r[5] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fc0bf FSTP float ptr [EBP + 0x6c] */
        wrf32((c->r[5] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0x70u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005fc0c9 FSTP float ptr [EBP + 0x70] */
        wrf32((c->r[5] + 0x70u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc0cc CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc0d1u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5fc0ccu; recomp_jump(c, 0x5fc0d1u); return;
}
__attribute__((noinline)) void fn_005fc0d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005fc0d1 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[0] + 0x324u), (uint32_t)(c->r[1]));  /* 005fc0d5 MOV dword ptr [EAX + 0x324],ECX */
    fpush(c, (double)rdf32((c->r[5] + 0x74u)));  /* 005fc0db FLD float ptr [EBP + 0x74] */
    {   /* 005fc0de FSUB float ptr [ESP + 0x78] */
        double v_ = (double)rdf32((c->r[4] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32((c->r[5] + 0x74u), fto_float(c, ST(c, 0)));  /* 005fc0e2 FST float ptr [EBP + 0x74] */
    {   /* 005fc0e5 FCOMP float ptr [0x9eb534] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb534u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fc0eb FNSTSW AX */
    {   /* 005fc0ed TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5fc0f0u; recomp_jump(c, 0x5fc102u); return; }  /* 005fc0f0 JP 0x5fc102 */
    c->eip = 0x5fc0f0u; recomp_jump(c, 0x5fc0f2u); return;
}
__attribute__((noinline)) void fn_005fc0f2(X86 *RECOMP_CTX c) {
    {   /* 005fc0f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fc0f4 MOV ECX,EBP */
    {   /* 005fc0f6 CALL 0x5f7860 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc0fbu);
        recomp_call(c, 0x5f7860u);
    }
    c->eip = 0x5fc0f6u; recomp_jump(c, 0x5fc0fbu); return;
}
__attribute__((noinline)) void fn_005fc0fb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005fc0fb MOV ECX,EBP */
    {   /* 005fc0fd CALL 0x5fbea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc102u);
        recomp_call(c, 0x5fbea0u);
    }
    c->eip = 0x5fc0fdu; recomp_jump(c, 0x5fc102u); return;
}
__attribute__((noinline)) void fn_005fc102(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 005fc102 MOV ECX,dword ptr [ESP + 0x78] */
    c->r[2] = rd32(c->r[5]);  /* 005fc106 MOV EDX,dword ptr [EBP] */
    {   /* 005fc109 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x48u);  /* 005fc10b LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 005fc10f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc110 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fc111 MOV ECX,EBP */
    {   /* 005fc113 CALL dword ptr [EDX + 0x1b4] */
        uint32_t t_ = rd32((c->r[2] + 0x1b4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc119u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc113u; recomp_jump(c, 0x5fc119u); return;
}
__attribute__((noinline)) void fn_005fc119(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 005fc119 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 005fc11c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc11eu; recomp_jump(c, 0x5fc16bu); return; }  /* 005fc11e JE 0x5fc16b */
    c->eip = 0x5fc11eu; recomp_jump(c, 0x5fc120u); return;
}
__attribute__((noinline)) void fn_005fc120(X86 *RECOMP_CTX c) {
    {   /* 005fc120 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fc122 CMP EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005fc125 SETE DL */
    c->r[1] = c->r[5];  /* 005fc128 MOV ECX,EBP */
    {   /* 005fc12a ADD EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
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
    c->r[6] = c->r[2];  /* 005fc12d MOV ESI,EDX */
    {   /* 005fc12f CALL 0x5fbea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc134u);
        recomp_call(c, 0x5fbea0u);
    }
    c->eip = 0x5fc12fu; recomp_jump(c, 0x5fc134u); return;
}
__attribute__((noinline)) void fn_005fc134(X86 *RECOMP_CTX c) {
    {   /* 005fc134 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc136u; recomp_jump(c, 0x5fc16bu); return; }  /* 005fc136 JE 0x5fc16b */
    c->eip = 0x5fc136u; recomp_jump(c, 0x5fc138u); return;
}
__attribute__((noinline)) void fn_005fc138(X86 *RECOMP_CTX c) {
    {   /* 005fc138 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc13au; recomp_jump(c, 0x5fc15eu); return; }  /* 005fc13a JE 0x5fc15e */
    c->eip = 0x5fc13au; recomp_jump(c, 0x5fc13cu); return;
}
__attribute__((noinline)) void fn_005fc13c(X86 *RECOMP_CTX c) {
    {   /* 005fc13c ADD EBX,0x13c */
        uint32_t a_ = c->r[3], b_ = 0x13cu;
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
    c->r[1] = rd32(c->r[3]);  /* 005fc142 MOV ECX,dword ptr [EBX] */
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 005fc144 MOV EDX,dword ptr [EBX + 0x4] */
    {   /* 005fc147 SUB ESP,0xc */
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
    c->r[0] = c->r[4];  /* 005fc14a MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 005fc14c MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 005fc14e MOV ECX,dword ptr [EBX + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 005fc151 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 005fc154 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = c->r[5];  /* 005fc157 MOV ECX,EBP */
    {   /* 005fc159 CALL 0x4cee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc15eu);
        recomp_call(c, 0x4cee00u);
    }
    c->eip = 0x5fc159u; recomp_jump(c, 0x5fc15eu); return;
}
__attribute__((noinline)) void fn_005fc15e(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[6]));  /* 005fc15e MOV dword ptr [EBP + 0x60],ESI */
    {   /* 005fc161 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fc162 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fc163 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fc164 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fc165 ADD ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fc168 RET 0x4 */
}
__attribute__((noinline)) void fn_005fc16b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 005fc16b MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 005fc16e MOV ECX,EBP */
    {   /* 005fc170 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc176u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc170u; recomp_jump(c, 0x5fc176u); return;
}
__attribute__((noinline)) void fn_005fc176(X86 *RECOMP_CTX c) {
    {   /* 005fc176 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 005fc178 MOV ECX,EAX */
    c->r[2] = rd32(c->r[1]);  /* 005fc17a MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 005fc17c MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 005fc180 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 005fc183 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 005fc186 MOV dword ptr [ESP + 0x24],EDX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 005fc18a MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x5fc18eu; recomp_jump(c, 0x5fc364u); return; }  /* 005fc18e JE 0x5fc364 */
    c->eip = 0x5fc18eu; recomp_jump(c, 0x5fc194u); return;
}
__attribute__((noinline)) void fn_005fc194(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 005fc194 MOV ECX,dword ptr [EAX] */
    c->r[2] = (c->r[3] + 0x13cu);  /* 005fc196 LEA EDX,dword ptr [EBX + 0x13c] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 005fc19c MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 005fc19e MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 005fc1a1 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fc1a4 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 005fc1a7 ADD EBX,0x118 */
        uint32_t a_ = c->r[3], b_ = 0x118u;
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
    c->r[1] = 0x9u;  /* 005fc1ad MOV ECX,0x9 */
    c->r[6] = c->r[3];  /* 005fc1b2 MOV ESI,EBX */
    c->r[7] = (c->r[4] + 0x50u);  /* 005fc1b4 LEA EDI,dword ptr [ESP + 0x50] */
    rep_movsd(c);  /* 005fc1b8 MOVSD.REP */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 005fc1ba MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = (c->r[4] + 0x14u);  /* 005fc1bd LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 005fc1c1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 005fc1c2 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 005fc1c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 005fc1c7 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 005fc1cb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 005fc1cc LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005fc1d0 CALL 0x718010 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc1d5u);
        recomp_call(c, 0x718010u);
    }
    c->eip = 0x5fc1d0u; recomp_jump(c, 0x5fc1d5u); return;
}
__attribute__((noinline)) void fn_005fc1d5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x88u);  /* 005fc1d5 LEA ECX,dword ptr [EBP + 0x88] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 005fc1db FLD float ptr [ESP + 0x20] */
    c->r[2] = c->r[1];  /* 005fc1df MOV EDX,ECX */
    {   /* 005fc1e1 FSUB float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005fc1e5 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 005fc1e9 MOV EAX,dword ptr [ESP + 0x38] */
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 005fc1ed FLD float ptr [ESP + 0x24] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 005fc1f1 MOV dword ptr [EDX],EAX */
    {   /* 005fc1f3 FSUB float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005fc1f7 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 005fc1fb MOV EAX,dword ptr [ESP + 0x3c] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 005fc1ff FLD float ptr [ESP + 0x28] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 005fc203 MOV dword ptr [EDX + 0x4],EAX */
    {   /* 005fc206 FSUB float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005fc20a FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 005fc20e MOV EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 005fc212 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 005fc215 CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc21au);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x5fc215u; recomp_jump(c, 0x5fc21au); return;
}
__attribute__((noinline)) void fn_005fc21a(X86 *RECOMP_CTX c) {
    {   /* 005fc21a FDIVR float ptr [EBP + 0x90] */
        double v_ = (double)rdf32((c->r[5] + 0x90u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005fc220 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc221 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc224 CALL 0x4762e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc229u);
        recomp_call(c, 0x4762e0u);
    }
    c->eip = 0x5fc224u; recomp_jump(c, 0x5fc229u); return;
}
__attribute__((noinline)) void fn_005fc229(X86 *RECOMP_CTX c) {
    fset(c, 0, -(ST(c, 0)));  /* 005fc229 FCHS */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005fc22b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005fc22f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005fc233 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005fc237 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005fc23b ADD ESP,0x4 */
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
    {   /* 005fc23e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc23f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc240 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 005fc241 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005fc245 CALL 0x7183c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc24au);
        recomp_call(c, 0x7183c0u);
    }
    c->eip = 0x5fc245u; recomp_jump(c, 0x5fc24au); return;
}
__attribute__((noinline)) void fn_005fc24a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[3];  /* 005fc24a MOV EDI,EBX */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 005fc24c MOV EBX,dword ptr [ESP + 0x1c] */
    c->r[1] = 0x9u;  /* 005fc250 MOV ECX,0x9 */
    c->r[6] = (c->r[4] + 0x50u);  /* 005fc255 LEA ESI,dword ptr [ESP + 0x50] */
    rep_movsd(c);  /* 005fc259 MOVSD.REP */
    c->eip = 0x5fc25bu; recomp_jump(c, 0x5fc352u); return;  /* 005fc25b JMP 0x5fc352 */
}
__attribute__((noinline)) void fn_005fc260(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x60u));  /* 005fc260 MOV ECX,dword ptr [EBP + 0x60] */
    {   /* 005fc263 CMP ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc266u; recomp_jump(c, 0x5fc30bu); return; }  /* 005fc266 JNE 0x5fc30b */
    c->eip = 0x5fc266u; recomp_jump(c, 0x5fc26cu); return;
}
__attribute__((noinline)) void fn_005fc26c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x5cu));  /* 005fc26c MOV EAX,dword ptr [EBP + 0x5c] */
    {   /* 005fc26f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc271u; recomp_jump(c, 0x5fc30bu); return; }  /* 005fc271 JE 0x5fc30b */
    c->eip = 0x5fc271u; recomp_jump(c, 0x5fc277u); return;
}
__attribute__((noinline)) void fn_005fc277(X86 *RECOMP_CTX c) {
    {   /* 005fc277 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[0]);  /* 005fc279 MOV ECX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x5fc27bu; recomp_jump(c, 0x5fc364u); return; }  /* 005fc27b JE 0x5fc364 */
    c->eip = 0x5fc27bu; recomp_jump(c, 0x5fc281u); return;
}
__attribute__((noinline)) void fn_005fc281(X86 *RECOMP_CTX c) {
    {   /* 005fc281 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc283u; recomp_jump(c, 0x5fc2e9u); return; }  /* 005fc283 JNE 0x5fc2e9 */
    c->eip = 0x5fc283u; recomp_jump(c, 0x5fc285u); return;
}
__attribute__((noinline)) void fn_005fc285(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x170u);  /* 005fc285 LEA ECX,dword ptr [EBX + 0x170] */
    c->r[0] = rd32(c->r[1]);  /* 005fc28b MOV EAX,dword ptr [ECX] */
    {   /* 005fc28d SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 005fc290 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 005fc292 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 005fc294 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 005fc297 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 005fc29a MOV dword ptr [EDX + 0x4],EAX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 005fc29d MOV dword ptr [EDX + 0x8],ECX */
    c->r[1] = c->r[5];  /* 005fc2a0 MOV ECX,EBP */
    {   /* 005fc2a2 CALL 0x4cee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc2a7u);
        recomp_call(c, 0x4cee00u);
    }
    c->eip = 0x5fc2a2u; recomp_jump(c, 0x5fc2a7u); return;
}
__attribute__((noinline)) void fn_005fc2a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x5cu));  /* 005fc2a7 MOV EDX,dword ptr [EBP + 0x5c] */
    c->r[1] = rd32((c->r[2] + 0x28u));  /* 005fc2aa MOV ECX,dword ptr [EDX + 0x28] */
    {   /* 005fc2ad XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fc2af TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc2b1u; recomp_jump(c, 0x5fc2bau); return; }  /* 005fc2b1 JE 0x5fc2ba */
    c->eip = 0x5fc2b1u; recomp_jump(c, 0x5fc2b3u); return;
}
__attribute__((noinline)) void fn_005fc2b3(X86 *RECOMP_CTX c) {
    {   /* 005fc2b3 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc2b8u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fc2b3u; recomp_jump(c, 0x5fc2b8u); return;
}
__attribute__((noinline)) void fn_005fc2b8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fc2b8 MOV ESI,EAX */
    c->eip = 0x5fc2b8u; recomp_jump(c, 0x5fc2bau); return;
}
__attribute__((noinline)) void fn_005fc2ba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005fc2ba MOV ECX,EBP */
    {   /* 005fc2bc CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc2c1u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fc2bcu; recomp_jump(c, 0x5fc2c1u); return;
}
__attribute__((noinline)) void fn_005fc2c1(X86 *RECOMP_CTX c) {
    {   /* 005fc2c1 CMP ESI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x5fc2c3u; recomp_jump(c, 0x5fc352u); return; }  /* 005fc2c3 JE 0x5fc352 */
    c->eip = 0x5fc2c3u; recomp_jump(c, 0x5fc2c9u); return;
}
__attribute__((noinline)) void fn_005fc2c9(X86 *RECOMP_CTX c) {
    {   /* 005fc2c9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc2cbu; recomp_jump(c, 0x5fc2dcu); return; }  /* 005fc2cb JNE 0x5fc2dc */
    c->eip = 0x5fc2cbu; recomp_jump(c, 0x5fc2cdu); return;
}
__attribute__((noinline)) void fn_005fc2cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 005fc2cd MOV EAX,dword ptr [EBP] */
    {   /* 005fc2d0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fc2d2 MOV ECX,EBP */
    {   /* 005fc2d4 CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc2dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc2d4u; recomp_jump(c, 0x5fc2dau); return;
}
__attribute__((noinline)) void fn_005fc2da(X86 *RECOMP_CTX c) {
    c->eip = 0x5fc2dau; recomp_jump(c, 0x5fc352u); return;  /* 005fc2da JMP 0x5fc352 */
}
__attribute__((noinline)) void fn_005fc2dc(X86 *RECOMP_CTX c) {
    {   /* 005fc2dc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 005fc2dd MOV ECX,0xae4c60 */
    {   /* 005fc2e2 CALL 0x65f040 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc2e7u);
        recomp_call(c, 0x65f040u);
    }
    c->eip = 0x5fc2e2u; recomp_jump(c, 0x5fc2e7u); return;
}
__attribute__((noinline)) void fn_005fc2e7(X86 *RECOMP_CTX c) {
    c->eip = 0x5fc2e7u; recomp_jump(c, 0x5fc352u); return;  /* 005fc2e7 JMP 0x5fc352 */
}
__attribute__((noinline)) void fn_005fc2e9(X86 *RECOMP_CTX c) {
    {   /* 005fc2e9 CMP ECX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5fc2ecu; recomp_jump(c, 0x5fc352u); return; }  /* 005fc2ec JNE 0x5fc352 */
    c->eip = 0x5fc2ecu; recomp_jump(c, 0x5fc2eeu); return;
}
__attribute__((noinline)) void fn_005fc2ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 005fc2ee MOV EAX,dword ptr [EAX + 0x28] */
    {   /* 005fc2f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc2f3u; recomp_jump(c, 0x5fc2fcu); return; }  /* 005fc2f3 JE 0x5fc2fc */
    c->eip = 0x5fc2f3u; recomp_jump(c, 0x5fc2f5u); return;
}
__attribute__((noinline)) void fn_005fc2f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 005fc2f5 MOV ECX,dword ptr [EAX + 0x3c] */
    {   /* 005fc2f8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc2fau; recomp_jump(c, 0x5fc352u); return; }  /* 005fc2fa JNE 0x5fc352 */
    c->eip = 0x5fc2fau; recomp_jump(c, 0x5fc2fcu); return;
}
__attribute__((noinline)) void fn_005fc2fc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 005fc2fc MOV EDX,dword ptr [EBP] */
    {   /* 005fc2ff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fc301 MOV ECX,EBP */
    {   /* 005fc303 CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc309u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc303u; recomp_jump(c, 0x5fc309u); return;
}
__attribute__((noinline)) void fn_005fc309(X86 *RECOMP_CTX c) {
    c->eip = 0x5fc309u; recomp_jump(c, 0x5fc352u); return;  /* 005fc309 JMP 0x5fc352 */
}
__attribute__((noinline)) void fn_005fc30b(X86 *RECOMP_CTX c) {
    {   /* 005fc30b CMP ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc30eu; recomp_jump(c, 0x5fc352u); return; }  /* 005fc30e JNE 0x5fc352 */
    c->eip = 0x5fc30eu; recomp_jump(c, 0x5fc310u); return;
}
__attribute__((noinline)) void fn_005fc310(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ff028u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005fc31a FSUBR float ptr [EBP + 0x64] */
        double v_ = (double)rdf32((c->r[5] + 0x64u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    wrf32((c->r[5] + 0x64u), fto_float(c, ST(c, 0)));  /* 005fc31d FST float ptr [EBP + 0x64] */
    {   /* 005fc320 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fc326 FNSTSW AX */
    {   /* 005fc328 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5fc32bu; recomp_jump(c, 0x5fc341u); return; }  /* 005fc32b JP 0x5fc341 */
    c->eip = 0x5fc32bu; recomp_jump(c, 0x5fc32du); return;
}
__attribute__((noinline)) void fn_005fc32d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 005fc32d MOV EAX,dword ptr [EBP] */
    {   /* 005fc330 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fc332 MOV ECX,EBP */
    wr32((c->r[5] + 0x64u), (uint32_t)(0x0u));  /* 005fc334 MOV dword ptr [EBP + 0x64],0x0 */
    {   /* 005fc33b CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc341u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc33bu; recomp_jump(c, 0x5fc341u); return;
}
__attribute__((noinline)) void fn_005fc341(X86 *RECOMP_CTX c) {
    {   /* 005fc341 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc343u; recomp_jump(c, 0x5fc364u); return; }  /* 005fc343 JE 0x5fc364 */
    c->eip = 0x5fc343u; recomp_jump(c, 0x5fc345u); return;
}
__attribute__((noinline)) void fn_005fc345(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x64u));  /* 005fc345 MOV ECX,dword ptr [EBP + 0x64] */
    {   /* 005fc348 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc349 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc34a CALL 0x49b0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc34fu);
        recomp_call(c, 0x49b0c0u);
    }
    c->eip = 0x5fc34au; recomp_jump(c, 0x5fc34fu); return;
}
__attribute__((noinline)) void fn_005fc34f(X86 *RECOMP_CTX c) {
    {   /* 005fc34f ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fc34fu; recomp_jump(c, 0x5fc352u); return;
}
__attribute__((noinline)) void fn_005fc352(X86 *RECOMP_CTX c) {
    {   /* 005fc352 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc354u; recomp_jump(c, 0x5fc364u); return; }  /* 005fc354 JE 0x5fc364 */
    c->eip = 0x5fc354u; recomp_jump(c, 0x5fc356u); return;
}
__attribute__((noinline)) void fn_005fc356(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x78u));  /* 005fc356 MOV EDX,dword ptr [ESP + 0x78] */
    {   /* 005fc35a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc35c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fc35d MOV ECX,EBX */
    {   /* 005fc35f CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc364u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x5fc35fu; recomp_jump(c, 0x5fc364u); return;
}
__attribute__((noinline)) void fn_005fc364(X86 *RECOMP_CTX c) {
    {   /* 005fc364 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fc365 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fc366 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fc367 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fc368 ADD ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fc36b RET 0x4 */
}
__attribute__((noinline)) void fn_005fc370(X86 *RECOMP_CTX c) {
    {   /* 005fc370 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 005fc371 MOV EBP,ESP */
    {   /* 005fc373 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fc376 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc378 PUSH 0x9842db */
        uint32_t v_ = 0x9842dbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005fc37d MOV EAX,dword ptr FS:[0x0] */
    {   /* 005fc383 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005fc384 MOV dword ptr FS:[0x0],ESP */
    {   /* 005fc38b SUB ESP,0x2a8 */
        uint32_t a_ = c->r[4], b_ = 0x2a8u;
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
    {   /* 005fc391 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc392 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc393 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005fc394 MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 005fc396 MOV EAX,dword ptr [EDI] */
    {   /* 005fc398 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc39eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc398u; recomp_jump(c, 0x5fc39eu); return;
}
__attribute__((noinline)) void fn_005fc39e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x78u));  /* 005fc39e MOV ECX,dword ptr [EDI + 0x78] */
    {   /* 005fc3a1 CMP ECX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[1], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc3a7u; recomp_jump(c, 0x5fc6beu); return; }  /* 005fc3a7 JNE 0x5fc6be */
    c->eip = 0x5fc3a7u; recomp_jump(c, 0x5fc3adu); return;
}
__attribute__((noinline)) void fn_005fc3ad(X86 *RECOMP_CTX c) {
    {   /* 005fc3ad XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fc3af CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5fc3b1u; recomp_jump(c, 0x5fc6beu); return; }  /* 005fc3b1 JE 0x5fc6be */
    c->eip = 0x5fc3b1u; recomp_jump(c, 0x5fc3b7u); return;
}
__attribute__((noinline)) void fn_005fc3b7(X86 *RECOMP_CTX c) {
    {   /* 005fc3b7 MOVAPS XMM0,xmmword ptr [0xb48740] */
        uint32_t s0_ = rd32(0xb48740u + 0u);
        uint32_t s1_ = rd32(0xb48740u + 4u);
        uint32_t s2_ = rd32(0xb48740u + 8u);
        uint32_t s3_ = rd32(0xb48740u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = rd32(c->r[7]);  /* 005fc3be MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005fc3c0 MOV ECX,EDI */
    wr8((c->r[4] + 0xb0u), (uint8_t)((uint8_t)c->r[3]));  /* 005fc3c2 MOV byte ptr [ESP + 0xb0],BL */
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[3]));  /* 005fc3c9 MOV dword ptr [ESP + 0xb4],EBX */
    wr32((c->r[4] + 0xd4u), (uint32_t)(0x3f800000u));  /* 005fc3d0 MOV dword ptr [ESP + 0xd4],0x3f800000 */
    wr32((c->r[4] + 0xe0u), (uint32_t)(c->r[3]));  /* 005fc3db MOV dword ptr [ESP + 0xe0],EBX */
    wr32((c->r[4] + 0x100u), (uint32_t)(c->r[3]));  /* 005fc3e2 MOV dword ptr [ESP + 0x100],EBX */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[3]));  /* 005fc3e9 MOV dword ptr [ESP + 0x104],EBX */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[3]));  /* 005fc3f0 MOV dword ptr [ESP + 0x108],EBX */
    {   /* 005fc3f7 MOVAPS xmmword ptr [ESP + 0xf0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xf0u) + 0u, s0_);
        wr32((c->r[4] + 0xf0u) + 4u, s1_);
        wr32((c->r[4] + 0xf0u) + 8u, s2_);
        wr32((c->r[4] + 0xf0u) + 12u, s3_);
    }
    {   /* 005fc3ff CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc405u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc3ffu; recomp_jump(c, 0x5fc405u); return;
}
__attribute__((noinline)) void fn_005fc405(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 005fc405 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005fc407 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fc40a MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005fc40d MOV dword ptr [ESP + 0x24],ECX */
    c->r[1] = rd32(0xad51d4u);  /* 005fc411 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 005fc417 MOV dword ptr [ESP + 0x28],EDX */
    c->r[2] = rd32(c->r[1]);  /* 005fc41b MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 005fc41d MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 005fc421 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc427u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc421u; recomp_jump(c, 0x5fc427u); return;
}
__attribute__((noinline)) void fn_005fc427(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 005fc427 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005fc429 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fc42c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 005fc42f MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = rd32(0xad51d4u);  /* 005fc433 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 005fc439 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[1] + 0x5d4u));  /* 005fc43d MOV EDX,dword ptr [ECX + 0x5d4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 005fc443 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32(c->r[1]);  /* 005fc447 MOV EAX,dword ptr [ECX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 005fc449 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 005fc44d CALL dword ptr [EAX + 0xec] */
        uint32_t t_ = rd32((c->r[0] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc453u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc44du; recomp_jump(c, 0x5fc453u); return;
}
__attribute__((noinline)) void fn_005fc453(X86 *RECOMP_CTX c) {
    {   /* 005fc453 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fc457 FADD float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005fc45b FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 005fc45f FLD float ptr [ESP + 0x2c] */
    {   /* 005fc463 FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 005fc467 FLD float ptr [ESP + 0x28] */
    {   /* 005fc46b FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 005fc46f FLD float ptr [ESP + 0x24] */
    {   /* 005fc473 FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005fc477 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005fc47b MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005fc47f MOV dword ptr [ESP + 0x24],ECX */
    {   /* 005fc483 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 005fc487 MOV EDX,dword ptr [ESP + 0x34] */
    c->r[1] = c->r[7];  /* 005fc48b MOV ECX,EDI */
    {   /* 005fc48d FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 005fc491 MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 005fc495 MOV dword ptr [ESP + 0x28],EDX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 005fc499 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 005fc49d CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc4a2u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5fc49du; recomp_jump(c, 0x5fc4a2u); return;
}
__attribute__((noinline)) void fn_005fc4a2(X86 *RECOMP_CTX c) {
    {   /* 005fc4a2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5fc4a4u; recomp_jump(c, 0x5fc4b4u); return; }  /* 005fc4a4 JE 0x5fc4b4 */
    c->eip = 0x5fc4a4u; recomp_jump(c, 0x5fc4a6u); return;
}
__attribute__((noinline)) void fn_005fc4a6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x3cu);  /* 005fc4a6 LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 005fc4aa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fc4ab MOV ECX,EAX */
    {   /* 005fc4ad CALL 0x571200 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc4b2u);
        recomp_call(c, 0x571200u);
    }
    c->eip = 0x5fc4adu; recomp_jump(c, 0x5fc4b2u); return;
}
__attribute__((noinline)) void fn_005fc4b2(X86 *RECOMP_CTX c) {
    c->eip = 0x5fc4b2u; recomp_jump(c, 0x5fc4c4u); return;  /* 005fc4b2 JMP 0x5fc4c4 */
}
__attribute__((noinline)) void fn_005fc4b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005fc4b4 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = (c->r[4] + 0x3cu);  /* 005fc4ba LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 005fc4be PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc4bf CALL 0x646350 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc4c4u);
        recomp_call(c, 0x646350u);
    }
    c->eip = 0x5fc4bfu; recomp_jump(c, 0x5fc4c4u); return;
}
__attribute__((noinline)) void fn_005fc4c4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 005fc4c4 FLD float ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[0]);  /* 005fc4c8 MOV EAX,dword ptr [EAX] */
    {   /* 005fc4ca FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[0]));  /* 005fc4d0 MOV dword ptr [ESP + 0xb4],EAX */
    c->r[0] = (c->r[4] + 0x30u);  /* 005fc4d7 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 005fc4db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc4dc FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 005fc4e0 FLD float ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x94u);  /* 005fc4e4 LEA ECX,dword ptr [ESP + 0x94] */
    {   /* 005fc4eb FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fc4f1 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005fc4ff FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005fc503 FLD float ptr [ESP + 0x30] */
    {   /* 005fc507 MOVAPS XMM0,xmmword ptr [ESP + 0x44] */
        uint32_t s0_ = rd32((c->r[4] + 0x44u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x44u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x44u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x44u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 005fc50c FADD float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005fc510 MOVAPS xmmword ptr [ESP + 0x94],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x94u) + 0u, s0_);
        wr32((c->r[4] + 0x94u) + 4u, s1_);
        wr32((c->r[4] + 0x94u) + 8u, s2_);
        wr32((c->r[4] + 0x94u) + 12u, s3_);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 005fc528 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc52c FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc530 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc534 CALL 0x4ef210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc539u);
        recomp_call(c, 0x4ef210u);
    }
    c->eip = 0x5fc534u; recomp_jump(c, 0x5fc539u); return;
}
__attribute__((noinline)) void fn_005fc539(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x110u);  /* 005fc539 LEA ECX,dword ptr [ESP + 0x110] */
    {   /* 005fc540 CALL 0x52daf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc545u);
        recomp_call(c, 0x52daf0u);
    }
    c->eip = 0x5fc540u; recomp_jump(c, 0x5fc545u); return;
}
__attribute__((noinline)) void fn_005fc545(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x110u);  /* 005fc545 LEA ECX,dword ptr [ESP + 0x110] */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[1]));  /* 005fc54c MOV dword ptr [ESP + 0x108],ECX */
    c->r[1] = rd32(0xad51d4u);  /* 005fc553 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x2bcu), (uint32_t)(c->r[3]));  /* 005fc559 MOV dword ptr [ESP + 0x2bc],EBX */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[3]));  /* 005fc560 MOV dword ptr [ESP + 0x104],EBX */
    {   /* 005fc567 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc56cu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fc567u; recomp_jump(c, 0x5fc56cu); return;
}
__attribute__((noinline)) void fn_005fc56c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fc56c MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 005fc56e MOV ECX,ESI */
    {   /* 005fc570 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc575u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x5fc570u; recomp_jump(c, 0x5fc575u); return;
}
__attribute__((noinline)) void fn_005fc575(X86 *RECOMP_CTX c) {
    {   /* 005fc575 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc577u; recomp_jump(c, 0x5fc583u); return; }  /* 005fc577 JE 0x5fc583 */
    c->eip = 0x5fc577u; recomp_jump(c, 0x5fc579u); return;
}
__attribute__((noinline)) void fn_005fc579(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x28u);  /* 005fc579 LEA ECX,dword ptr [ESI + 0x28] */
    {   /* 005fc57c CALL 0x420ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc581u);
        recomp_call(c, 0x420ff0u);
    }
    c->eip = 0x5fc57cu; recomp_jump(c, 0x5fc581u); return;
}
__attribute__((noinline)) void fn_005fc581(X86 *RECOMP_CTX c) {
    c->eip = 0x5fc581u; recomp_jump(c, 0x5fc588u); return;  /* 005fc581 JMP 0x5fc588 */
}
__attribute__((noinline)) void fn_005fc583(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadb194u);  /* 005fc583 MOV EAX,dword ptr [0xadb194] */
    c->eip = 0x5fc583u; recomp_jump(c, 0x5fc588u); return;
}
__attribute__((noinline)) void fn_005fc588(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005fc588 MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[4] + 0x90u);  /* 005fc58a LEA ECX,dword ptr [ESP + 0x90] */
    {   /* 005fc591 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fc592 MOV ECX,EAX */
    {   /* 005fc594 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc59au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc594u; recomp_jump(c, 0x5fc59au); return;
}
__attribute__((noinline)) void fn_005fc59a(X86 *RECOMP_CTX c) {
    {   /* 005fc59a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc59cu; recomp_jump(c, 0x5fc6a7u); return; }  /* 005fc59c JE 0x5fc6a7 */
    c->eip = 0x5fc59cu; recomp_jump(c, 0x5fc5a2u); return;
}
__attribute__((noinline)) void fn_005fc5a2(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 005fc5a2 MOV byte ptr [ESP + 0x13],0x1 */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005fc5a7 MOV dword ptr [ESP + 0x14],EBX */
    {   /* 005fc5ab XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[1];  /* 005fc5ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x5fc5adu; recomp_jump(c, 0x5fc5b0u); return;
}
__attribute__((noinline)) void fn_005fc5b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005fc5b0 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 005fc5b4 CMP EDX,dword ptr [ESP + 0x124] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[4] + 0x124u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5fc5bbu; recomp_jump(c, 0x5fc6a7u); return; }  /* 005fc5bb JGE 0x5fc6a7 */
    c->eip = 0x5fc5bbu; recomp_jump(c, 0x5fc5c1u); return;
}
__attribute__((noinline)) void fn_005fc5c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x120u));  /* 005fc5c1 MOV EAX,dword ptr [ESP + 0x120] */
    {   /* 005fc5c8 MOVAPS XMM0,xmmword ptr [ESI + EAX*0x1] */
        uint32_t s0_ = rd32((c->r[6] + c->r[0]) + 0u);
        uint32_t s1_ = rd32((c->r[6] + c->r[0]) + 4u);
        uint32_t s2_ = rd32((c->r[6] + c->r[0]) + 8u);
        uint32_t s3_ = rd32((c->r[6] + c->r[0]) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 005fc5cc MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    c->r[1] = rd32((c->r[6] + c->r[0] + 0x10u));  /* 005fc5d1 MOV ECX,dword ptr [ESI + EAX*0x1 + 0x10] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 005fc5d5 MOV dword ptr [ESP + 0x60],ECX */
    fpush(c, (double)rdf32((c->r[6] + c->r[0] + 0x14u)));  /* 005fc5d9 FLD float ptr [ESI + EAX*0x1 + 0x14] */
    {   /* 005fc5dd FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[6] + c->r[0] + 0x20u));  /* 005fc5e1 MOV EAX,dword ptr [ESI + EAX*0x1 + 0x20] */
    {   /* 005fc5e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[0]));  /* 005fc5e6 MOV dword ptr [ESP + 0x74],EAX */
    {   /* 005fc5ea CALL 0x479420 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc5efu);
        recomp_call(c, 0x479420u);
    }
    c->eip = 0x5fc5eau; recomp_jump(c, 0x5fc5efu); return;
}
__attribute__((noinline)) void fn_005fc5ef(X86 *RECOMP_CTX c) {
    {   /* 005fc5ef ADD ESP,0x4 */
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
    {   /* 005fc5f2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5fc5f4u; recomp_jump(c, 0x5fc68fu); return; }  /* 005fc5f4 JE 0x5fc68f */
    c->eip = 0x5fc5f4u; recomp_jump(c, 0x5fc5fau); return;
}
__attribute__((noinline)) void fn_005fc5fa(X86 *RECOMP_CTX c) {
    {   /* 005fc5fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc5fb CALL 0x4d1b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc600u);
        recomp_call(c, 0x4d1b60u);
    }
    c->eip = 0x5fc5fbu; recomp_jump(c, 0x5fc600u); return;
}
__attribute__((noinline)) void fn_005fc600(X86 *RECOMP_CTX c) {
    {   /* 005fc600 ADD ESP,0x4 */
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
    {   /* 005fc603 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5fc605u; recomp_jump(c, 0x5fc68fu); return; }  /* 005fc605 JE 0x5fc68f */
    c->eip = 0x5fc605u; recomp_jump(c, 0x5fc60bu); return;
}
__attribute__((noinline)) void fn_005fc60b(X86 *RECOMP_CTX c) {
    {   /* 005fc60b CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc611u; recomp_jump(c, 0x5fc68fu); return; }  /* 005fc611 JE 0x5fc68f */
    c->eip = 0x5fc611u; recomp_jump(c, 0x5fc613u); return;
}
__attribute__((noinline)) void fn_005fc613(X86 *RECOMP_CTX c) {
    {   /* 005fc613 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x5fc615u; recomp_jump(c, 0x5fc68fu); return; }  /* 005fc615 JE 0x5fc68f */
    c->eip = 0x5fc615u; recomp_jump(c, 0x5fc617u); return;
}
__attribute__((noinline)) void fn_005fc617(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 005fc617 FLD float ptr [ESP + 0x2c] */
    c->r[2] = (c->r[4] + 0x30u);  /* 005fc61b LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 005fc61f FMUL float ptr [ESP + 0x64] */
        double v_ = (double)rdf32((c->r[4] + 0x64u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fc623 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 005fc624 FLD float ptr [ESP + 0x2c] */
    c->r[0] = (c->r[4] + 0x84u);  /* 005fc628 LEA EAX,dword ptr [ESP + 0x84] */
    {   /* 005fc62f FMUL float ptr [ESP + 0x68] */
        double v_ = (double)rdf32((c->r[4] + 0x68u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fc633 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc634 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x6cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005fc640 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc644 FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x44u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x48u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 005fc658 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc65c FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc660 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc664 CALL 0x44cd00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc669u);
        recomp_call(c, 0x44cd00u);
    }
    c->eip = 0x5fc664u; recomp_jump(c, 0x5fc669u); return;
}
__attribute__((noinline)) void fn_005fc669(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x78u));  /* 005fc669 MOV EAX,dword ptr [ESP + 0x78] */
    c->r[1] = (c->r[4] + 0x58u);  /* 005fc66d LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 005fc671 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x8cu);  /* 005fc672 LEA EDX,dword ptr [ESP + 0x8c] */
    {   /* 005fc679 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc67a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc67b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc67c CALL 0x5fd5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc681u);
        recomp_call(c, 0x5fd5f0u);
    }
    c->eip = 0x5fc67cu; recomp_jump(c, 0x5fc681u); return;
}
__attribute__((noinline)) void fn_005fc681(X86 *RECOMP_CTX c) {
    {   /* 005fc681 ADD ESP,0x18 */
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
    c->r[1] = c->r[7];  /* 005fc684 MOV ECX,EDI */
    {   /* 005fc686 CALL 0x5fbea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc68bu);
        recomp_call(c, 0x5fbea0u);
    }
    c->eip = 0x5fc686u; recomp_jump(c, 0x5fc68bu); return;
}
__attribute__((noinline)) void fn_005fc68b(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[3]));  /* 005fc68b MOV byte ptr [ESP + 0x13],BL */
    c->eip = 0x5fc68bu; recomp_jump(c, 0x5fc68fu); return;
}
__attribute__((noinline)) void fn_005fc68f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005fc68f MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 005fc693 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 005fc697 INC EDX */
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
    {   /* 005fc698 ADD ESI,0x30 */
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
    {   /* 005fc69b CMP AL,BL */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 005fc69d MOV dword ptr [ESP + 0x14],EDX */
    if (!c->eflags_zf) { c->eip = 0x5fc6a1u; recomp_jump(c, 0x5fc5b0u); return; }  /* 005fc6a1 JNE 0x5fc5b0 */
    c->eip = 0x5fc6a1u; recomp_jump(c, 0x5fc6a7u); return;
}
__attribute__((noinline)) void fn_005fc6a7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x110u);  /* 005fc6a7 LEA ECX,dword ptr [ESP + 0x110] */
    wr32((c->r[4] + 0x2bcu), (uint32_t)(0xffffffffu));  /* 005fc6ae MOV dword ptr [ESP + 0x2bc],0xffffffff */
    {   /* 005fc6b9 CALL 0x52db60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc6beu);
        recomp_call(c, 0x52db60u);
    }
    c->eip = 0x5fc6b9u; recomp_jump(c, 0x5fc6beu); return;
}
__attribute__((noinline)) void fn_005fc6be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2b4u));  /* 005fc6be MOV ECX,dword ptr [ESP + 0x2b4] */
    {   /* 005fc6c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fc6c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fc6c7 MOV dword ptr FS:[0x0],ECX */
    {   /* 005fc6ce POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005fc6cf MOV ESP,EBP */
    {   /* 005fc6d1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fc6d2 RET */
}
__attribute__((noinline)) void fn_005fc6e0(X86 *RECOMP_CTX c) {
    {   /* 005fc6e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 005fc6e1 MOV EBP,ESP */
    {   /* 005fc6e3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fc6e6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc6e8 PUSH 0x98430e */
        uint32_t v_ = 0x98430eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005fc6ed MOV EAX,dword ptr FS:[0x0] */
    {   /* 005fc6f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005fc6f4 MOV dword ptr FS:[0x0],ESP */
    {   /* 005fc6fb SUB ESP,0x28 */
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
    {   /* 005fc6fe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc6ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fc700 MOV ESI,ECX */
    {   /* 005fc702 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 005fc703 MOV dword ptr [ESP + 0x1c],ESI */
    {   /* 005fc707 CALL 0x645390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc70cu);
        recomp_call(c, 0x645390u);
    }
    c->eip = 0x5fc707u; recomp_jump(c, 0x5fc70cu); return;
}
__attribute__((noinline)) void fn_005fc70c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 005fc70c MOV ECX,dword ptr [EBP + 0x24] */
    {   /* 005fc70f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa2b8acu));  /* 005fc711 MOV dword ptr [ESI],0xa2b8ac */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa2b8a0u));  /* 005fc717 MOV dword ptr [ESI + 0x18],0xa2b8a0 */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 005fc71e MOV EDX,dword ptr [ECX + 0x8] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 005fc721 MOV EBX,dword ptr [EBP + 0x8] */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 005fc724 MOV dword ptr [ESI + 0x5c],EAX */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 005fc727 MOV dword ptr [ESI + 0x60],EAX */
    c->r[7] = 0x3f800000u;  /* 005fc72a MOV EDI,0x3f800000 */
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[7]));  /* 005fc72f MOV dword ptr [ESI + 0x64],EDI */
    { const uint32_t left_ = rd32((c->r[2] + 0x7cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xadd24cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 005fc73b MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = (c->r[6] + 0x88u);  /* 005fc73f LEA EDX,dword ptr [ESI + 0x88] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 005fc745 MOV dword ptr [ESP + 0x3c],EAX */
    wrf32((c->r[6] + 0x6cu), fto_float(c, ST(c, 0)));  /* 005fc749 FST float ptr [ESI + 0x6c] */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005fc74c FLD float ptr [0x9eb4e0] */
    {   /* 005fc752 FSUB float ptr [EBP + 0x20] */
        double v_ = (double)rdf32((c->r[5] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005fc755 FMUL float ptr [0xadd598] */
        double v_ = (double)rdf32(0xadd598u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[7]));  /* 005fc75b MOV dword ptr [ESI + 0x74],EDI */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[0]));  /* 005fc75e MOV dword ptr [ESI + 0x68],EAX */
    {   /* 005fc761 FADD float ptr [EBP + 0x20] */
        double v_ = (double)rdf32((c->r[5] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[3]));  /* 005fc764 MOV dword ptr [ESI + 0x78],EBX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 005fc767 FMUL ST1 */
    {   /* 005fc769 FSTP float ptr [ESI + 0x6c] */
        wrf32((c->r[6] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32(0xb482d0u);  /* 005fc76c MOV EDI,dword ptr [0xb482d0] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 005fc772 MOV dword ptr [EDX],EDI */
    c->r[7] = rd32(0xb482d4u);  /* 005fc774 MOV EDI,dword ptr [0xb482d4] */
    fdrop(c);  /* 005fc77a FSTP ST0 */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 005fc77c MOV dword ptr [EDX + 0x4],EDI */
    c->r[7] = rd32(0xb482d8u);  /* 005fc77f MOV EDI,dword ptr [0xb482d8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[7]));  /* 005fc785 MOV dword ptr [EDX + 0x8],EDI */
    c->r[7] = rd32((c->r[5] + 0x28u));  /* 005fc788 MOV EDI,dword ptr [EBP + 0x28] */
    {   /* 005fc78b CMP EDI,EAX */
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
    wr8((c->r[6] + 0x94u), (uint8_t)((uint8_t)c->r[0]));  /* 005fc78d MOV byte ptr [ESI + 0x94],AL */
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[0]));  /* 005fc793 MOV dword ptr [ESI + 0x98],EAX */
    wr8((c->r[6] + 0x95u), (uint8_t)((uint8_t)c->r[0]));  /* 005fc799 MOV byte ptr [ESI + 0x95],AL */
    wr8((c->r[6] + 0x96u), (uint8_t)((uint8_t)c->r[0]));  /* 005fc79f MOV byte ptr [ESI + 0x96],AL */
    wr8((c->r[6] + 0x97u), (uint8_t)((uint8_t)c->r[0]));  /* 005fc7a5 MOV byte ptr [ESI + 0x97],AL */
    if (c->eflags_zf) { c->eip = 0x5fc7abu; recomp_jump(c, 0x5fc964u); return; }  /* 005fc7ab JE 0x5fc964 */
    c->eip = 0x5fc7abu; recomp_jump(c, 0x5fc7b1u); return;
}
__attribute__((noinline)) void fn_005fc7b1(X86 *RECOMP_CTX c) {
    {   /* 005fc7b1 CMP EBX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x5fc7b3u; recomp_jump(c, 0x5fc964u); return; }  /* 005fc7b3 JE 0x5fc964 */
    c->eip = 0x5fc7b3u; recomp_jump(c, 0x5fc7b9u); return;
}
__attribute__((noinline)) void fn_005fc7b9(X86 *RECOMP_CTX c) {
    {   /* 005fc7b9 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc7be PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc7bf CALL 0x47df90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc7c4u);
        recomp_call(c, 0x47df90u);
    }
    c->eip = 0x5fc7bfu; recomp_jump(c, 0x5fc7c4u); return;
}
__attribute__((noinline)) void fn_005fc7c4(X86 *RECOMP_CTX c) {
    {   /* 005fc7c4 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc7c8 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc7cd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fc7ce MOV ECX,EDI */
    {   /* 005fc7d0 CALL 0x47df90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc7d5u);
        recomp_call(c, 0x47df90u);
    }
    c->eip = 0x5fc7d0u; recomp_jump(c, 0x5fc7d5u); return;
}
__attribute__((noinline)) void fn_005fc7d5(X86 *RECOMP_CTX c) {
    {   /* 005fc7d5 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = c->r[7];  /* 005fc7d9 MOV ECX,EDI */
    {   /* 005fc7db FMUL float ptr [EBP + 0x20] */
        double v_ = (double)rdf32((c->r[5] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fc7de FSTP float ptr [ESI + 0x70] */
        wrf32((c->r[6] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc7e1 CALL 0x47de00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc7e6u);
        recomp_call(c, 0x47de00u);
    }
    c->eip = 0x5fc7e1u; recomp_jump(c, 0x5fc7e6u); return;
}
__attribute__((noinline)) void fn_005fc7e6(X86 *RECOMP_CTX c) {
    {   /* 005fc7e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[0]));  /* 005fc7e8 MOV dword ptr [ESI + 0x84],EAX */
    if (c->eflags_zf) { c->eip = 0x5fc7eeu; recomp_jump(c, 0x5fc7f7u); return; }  /* 005fc7ee JE 0x5fc7f7 */
    c->eip = 0x5fc7eeu; recomp_jump(c, 0x5fc7f0u); return;
}
__attribute__((noinline)) void fn_005fc7f0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fc7f0 MOV ECX,EDI */
    {   /* 005fc7f2 CALL 0x47de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc7f7u);
        recomp_call(c, 0x47de60u);
    }
    c->eip = 0x5fc7f2u; recomp_jump(c, 0x5fc7f7u); return;
}
__attribute__((noinline)) void fn_005fc7f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005fc7f7 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[0] + 0x58u));  /* 005fc7fb MOV EAX,dword ptr [EAX + 0x58] */
    {   /* 005fc7fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc800 PUSH 0xaafcf8 */
        uint32_t v_ = 0xaafcf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc805 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[0]));  /* 005fc80a MOV dword ptr [ESI + 0x7c],EAX */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 005fc80d MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 005fc810 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc812 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc813 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc818u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fc813u; recomp_jump(c, 0x5fc818u); return;
}
__attribute__((noinline)) void fn_005fc818(X86 *RECOMP_CTX c) {
    {   /* 005fc818 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fc81a ADD ESP,0x14 */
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
    {   /* 005fc81d CMP EAX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x5fc81fu; recomp_jump(c, 0x5fc82cu); return; }  /* 005fc81f JE 0x5fc82c */
    c->eip = 0x5fc81fu; recomp_jump(c, 0x5fc821u); return;
}
__attribute__((noinline)) void fn_005fc821(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x9cu))) & 0xffu);  /* 005fc821 MOV CL,byte ptr [EAX + 0x9c] */
    {   /* 005fc827 AND CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fc82au; recomp_jump(c, 0x5fc82eu); return;  /* 005fc82a JMP 0x5fc82e */
}
__attribute__((noinline)) void fn_005fc82c(X86 *RECOMP_CTX c) {
    {   /* 005fc82c XOR CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] ^ (uint8_t)c->r[1]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fc82cu; recomp_jump(c, 0x5fc82eu); return;
}
__attribute__((noinline)) void fn_005fc82e(X86 *RECOMP_CTX c) {
    {   /* 005fc82e CMP EAX,EDX */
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
    wr8((c->r[6] + 0x96u), (uint8_t)((uint8_t)c->r[1]));  /* 005fc830 MOV byte ptr [ESI + 0x96],CL */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[2]));  /* 005fc836 MOV dword ptr [ESI + 0x80],EDX */
    if (c->eflags_zf) { c->eip = 0x5fc83cu; recomp_jump(c, 0x5fc847u); return; }  /* 005fc83c JE 0x5fc847 */
    c->eip = 0x5fc83cu; recomp_jump(c, 0x5fc83eu); return;
}
__attribute__((noinline)) void fn_005fc83e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x64u));  /* 005fc83e MOV ECX,dword ptr [EAX + 0x64] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 005fc841 MOV dword ptr [ESP + 0xc],ECX */
    c->eip = 0x5fc845u; recomp_jump(c, 0x5fc84bu); return;  /* 005fc845 JMP 0x5fc84b */
}
__attribute__((noinline)) void fn_005fc847(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 005fc847 MOV dword ptr [ESP + 0xc],EDX */
    c->eip = 0x5fc847u; recomp_jump(c, 0x5fc84bu); return;
}
__attribute__((noinline)) void fn_005fc84b(X86 *RECOMP_CTX c) {
    {   /* 005fc84b CMP dword ptr [ESP + 0xc],EDX */
        uint32_t ad_ = (c->r[4] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc84fu; recomp_jump(c, 0x5fc8eeu); return; }  /* 005fc84f JE 0x5fc8ee */
    c->eip = 0x5fc84fu; recomp_jump(c, 0x5fc855u); return;
}
__attribute__((noinline)) void fn_005fc855(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fc855 MOV ECX,EDI */
    {   /* 005fc857 CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc85cu);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5fc857u; recomp_jump(c, 0x5fc85cu); return;
}
__attribute__((noinline)) void fn_005fc85c(X86 *RECOMP_CTX c) {
    {   /* 005fc85c FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005fc860 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 005fc864 MOV EDX,dword ptr [ECX + 0x24] */
    {   /* 005fc867 ADD ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    {   /* 005fc86a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc86b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5fc86du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc86bu; recomp_jump(c, 0x5fc86du); return;
}
__attribute__((noinline)) void fn_005fc86d(X86 *RECOMP_CTX c) {
    {   /* 005fc86d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 005fc871 FLD float ptr [ESP + 0x10] */
    {   /* 005fc875 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fc879 FNSTSW AX */
    {   /* 005fc87b TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc87eu; recomp_jump(c, 0x5fc8e7u); return; }  /* 005fc87e JNE 0x5fc8e7 */
    c->eip = 0x5fc87eu; recomp_jump(c, 0x5fc880u); return;
}
__attribute__((noinline)) void fn_005fc880(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005fc880 MOV EAX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[0]);  /* 005fc882 MOV EAX,dword ptr [EAX] */
    {   /* 005fc884 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x44u);  /* 005fc885 LEA ECX,dword ptr [EBX + 0x44] */
    {   /* 005fc888 CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc88du);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5fc888u; recomp_jump(c, 0x5fc88du); return;
}
__attribute__((noinline)) void fn_005fc88d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 005fc88d FLD float ptr [ESP + 0x14] */
    {   /* 005fc891 FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005fc895 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc896 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fc897 MOV ECX,EDI */
    {   /* 005fc899 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fc89c CALL 0x485760 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc8a1u);
        recomp_call(c, 0x485760u);
    }
    c->eip = 0x5fc89cu; recomp_jump(c, 0x5fc8a1u); return;
}
__attribute__((noinline)) void fn_005fc8a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x58u));  /* 005fc8a1 MOV EAX,dword ptr [EBX + 0x58] */
    {   /* 005fc8a4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc8a6u; recomp_jump(c, 0x5fc8ddu); return; }  /* 005fc8a6 JE 0x5fc8dd */
    c->eip = 0x5fc8a6u; recomp_jump(c, 0x5fc8a8u); return;
}
__attribute__((noinline)) void fn_005fc8a8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fc8a8 MOV ECX,EDI */
    {   /* 005fc8aa CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc8afu);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5fc8aau; recomp_jump(c, 0x5fc8afu); return;
}
__attribute__((noinline)) void fn_005fc8af(X86 *RECOMP_CTX c) {
    {   /* 005fc8af FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005fc8b3 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 005fc8b7 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 005fc8ba ADD ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    {   /* 005fc8bd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc8be CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5fc8c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc8beu; recomp_jump(c, 0x5fc8c0u); return;
}
__attribute__((noinline)) void fn_005fc8c0(X86 *RECOMP_CTX c) {
    {   /* 005fc8c0 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fc8c4 FNSTSW AX */
    {   /* 005fc8c6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc8c9u; recomp_jump(c, 0x5fc8ddu); return; }  /* 005fc8c9 JNE 0x5fc8dd */
    c->eip = 0x5fc8c9u; recomp_jump(c, 0x5fc8cbu); return;
}
__attribute__((noinline)) void fn_005fc8cb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 005fc8cb MOV ECX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fc8ce MOV EDX,dword ptr [ECX] */
    {   /* 005fc8d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc8d2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc8d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc8d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc8d7 CALL dword ptr [EDX + 0x428] */
        uint32_t t_ = rd32((c->r[2] + 0x428u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc8ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc8d7u; recomp_jump(c, 0x5fc8ddu); return;
}
__attribute__((noinline)) void fn_005fc8dd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005fc8dd MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[0]));  /* 005fc8e1 MOV dword ptr [ESI + 0x80],EAX */
    c->eip = 0x5fc8e1u; recomp_jump(c, 0x5fc8e7u); return;
}
__attribute__((noinline)) void fn_005fc8e7(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x96u), (uint8_t)(0x1u));  /* 005fc8e7 MOV byte ptr [ESI + 0x96],0x1 */
    c->eip = 0x5fc8e7u; recomp_jump(c, 0x5fc8eeu); return;
}
__attribute__((noinline)) void fn_005fc8ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 005fc8ee MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 005fc8f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fc8f3u; recomp_jump(c, 0x5fc8ffu); return; }  /* 005fc8f3 JNE 0x5fc8ff */
    c->eip = 0x5fc8f3u; recomp_jump(c, 0x5fc8f5u); return;
}
__attribute__((noinline)) void fn_005fc8f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x80u));  /* 005fc8f5 MOV EAX,dword ptr [ESI + 0x80] */
    {   /* 005fc8fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc8fdu; recomp_jump(c, 0x5fc964u); return; }  /* 005fc8fd JE 0x5fc964 */
    c->eip = 0x5fc8fdu; recomp_jump(c, 0x5fc8ffu); return;
}
__attribute__((noinline)) void fn_005fc8ff(X86 *RECOMP_CTX c) {
    {   /* 005fc8ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x18u);  /* 005fc901 LEA ECX,dword ptr [EAX + 0x18] */
    {   /* 005fc904 CALL 0x418920 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc909u);
        recomp_call(c, 0x418920u);
    }
    c->eip = 0x5fc904u; recomp_jump(c, 0x5fc909u); return;
}
__attribute__((noinline)) void fn_005fc909(X86 *RECOMP_CTX c) {
    {   /* 005fc909 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc90bu; recomp_jump(c, 0x5fc964u); return; }  /* 005fc90b JE 0x5fc964 */
    c->eip = 0x5fc90bu; recomp_jump(c, 0x5fc90du); return;
}
__attribute__((noinline)) void fn_005fc90d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x7cu));  /* 005fc90d MOV EDI,dword ptr [EAX + 0x7c] */
    {   /* 005fc910 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc912u; recomp_jump(c, 0x5fc964u); return; }  /* 005fc912 JE 0x5fc964 */
    c->eip = 0x5fc912u; recomp_jump(c, 0x5fc914u); return;
}
__attribute__((noinline)) void fn_005fc914(X86 *RECOMP_CTX c) {
    {   /* 005fc914 PUSH 0x4c */
        uint32_t v_ = 0x4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc916 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc91bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fc916u; recomp_jump(c, 0x5fc91bu); return;
}
__attribute__((noinline)) void fn_005fc91b(X86 *RECOMP_CTX c) {
    {   /* 005fc91b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005fc91e MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005fc922 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x3cu), (uint8_t)(0x1u));  /* 005fc924 MOV byte ptr [ESP + 0x3c],0x1 */
    if (c->eflags_zf) { c->eip = 0x5fc929u; recomp_jump(c, 0x5fc93du); return; }  /* 005fc929 JE 0x5fc93d */
    c->eip = 0x5fc929u; recomp_jump(c, 0x5fc92bu); return;
}
__attribute__((noinline)) void fn_005fc92b(X86 *RECOMP_CTX c) {
    {   /* 005fc92b PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc930 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc931 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fc932 MOV ECX,EAX */
    {   /* 005fc934 CALL 0x6890b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc939u);
        recomp_call(c, 0x6890b0u);
    }
    c->eip = 0x5fc934u; recomp_jump(c, 0x5fc939u); return;
}
__attribute__((noinline)) void fn_005fc939(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fc939 MOV EDI,EAX */
    c->eip = 0x5fc93bu; recomp_jump(c, 0x5fc93fu); return;  /* 005fc93b JMP 0x5fc93f */
}
__attribute__((noinline)) void fn_005fc93d(X86 *RECOMP_CTX c) {
    {   /* 005fc93d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fc93du; recomp_jump(c, 0x5fc93fu); return;
}
__attribute__((noinline)) void fn_005fc93f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fc93f MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005fc941 MOV ECX,EDI */
    wr8((c->r[4] + 0x3cu), (uint8_t)(0x0u));  /* 005fc943 MOV byte ptr [ESP + 0x3c],0x0 */
    {   /* 005fc948 CALL dword ptr [EDX + 0x68] */
        uint32_t t_ = rd32((c->r[2] + 0x68u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fc94bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc948u; recomp_jump(c, 0x5fc94bu); return;
}
__attribute__((noinline)) void fn_005fc94b(X86 *RECOMP_CTX c) {
    {   /* 005fc94b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc94du; recomp_jump(c, 0x5fc95cu); return; }  /* 005fc94d JE 0x5fc95c */
    c->eip = 0x5fc94du; recomp_jump(c, 0x5fc94fu); return;
}
__attribute__((noinline)) void fn_005fc94f(X86 *RECOMP_CTX c) {
    {   /* 005fc94f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 005fc950 MOV ECX,0xae4c60 */
    {   /* 005fc955 CALL 0x6637a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc95au);
        recomp_call(c, 0x6637a0u);
    }
    c->eip = 0x5fc955u; recomp_jump(c, 0x5fc95au); return;
}
__attribute__((noinline)) void fn_005fc95a(X86 *RECOMP_CTX c) {
    c->eip = 0x5fc95au; recomp_jump(c, 0x5fc964u); return;  /* 005fc95a JMP 0x5fc964 */
}
__attribute__((noinline)) void fn_005fc95c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005fc95c MOV EAX,dword ptr [EDI] */
    {   /* 005fc95e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fc960 MOV ECX,EDI */
    {   /* 005fc962 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5fc964u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fc962u; recomp_jump(c, 0x5fc964u); return;
}
__attribute__((noinline)) void fn_005fc964(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 005fc964 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 005fc967 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 005fc96a SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 005fc96d MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 005fc96f MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 005fc971 MOV EDX,dword ptr [EBP + 0x14] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 005fc974 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 005fc977 MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = c->r[6];  /* 005fc97a MOV ECX,ESI */
    {   /* 005fc97c CALL 0x4cee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc981u);
        recomp_call(c, 0x4cee00u);
    }
    c->eip = 0x5fc97cu; recomp_jump(c, 0x5fc981u); return;
}
__attribute__((noinline)) void fn_005fc981(X86 *RECOMP_CTX c) {
    {   /* 005fc981 PUSH 0x2ec */
        uint32_t v_ = 0x2ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fc986 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc98bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fc986u; recomp_jump(c, 0x5fc98bu); return;
}
__attribute__((noinline)) void fn_005fc98b(X86 *RECOMP_CTX c) {
    {   /* 005fc98b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005fc98e MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005fc992 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x3cu), (uint8_t)(0x2u));  /* 005fc994 MOV byte ptr [ESP + 0x3c],0x2 */
    if (c->eflags_zf) { c->eip = 0x5fc999u; recomp_jump(c, 0x5fc9a4u); return; }  /* 005fc999 JE 0x5fc9a4 */
    c->eip = 0x5fc999u; recomp_jump(c, 0x5fc99bu); return;
}
__attribute__((noinline)) void fn_005fc99b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fc99b MOV ECX,EAX */
    {   /* 005fc99d CALL 0x61b7b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc9a2u);
        recomp_call(c, 0x61b7b0u);
    }
    c->eip = 0x5fc99du; recomp_jump(c, 0x5fc9a2u); return;
}
__attribute__((noinline)) void fn_005fc9a2(X86 *RECOMP_CTX c) {
    c->eip = 0x5fc9a2u; recomp_jump(c, 0x5fc9a6u); return;  /* 005fc9a2 JMP 0x5fc9a6 */
}
__attribute__((noinline)) void fn_005fc9a4(X86 *RECOMP_CTX c) {
    {   /* 005fc9a4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fc9a4u; recomp_jump(c, 0x5fc9a6u); return;
}
__attribute__((noinline)) void fn_005fc9a6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 005fc9a6 MOV dword ptr [ESI + 0x58],EAX */
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 005fc9a9 MOV EAX,dword ptr [EBP + 0x18] */
    {   /* 005fc9ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fc9ad MOV ECX,ESI */
    wr8((c->r[4] + 0x40u), (uint8_t)(0x0u));  /* 005fc9af MOV byte ptr [ESP + 0x40],0x0 */
    {   /* 005fc9b4 CALL 0x4cede0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc9b9u);
        recomp_call(c, 0x4cede0u);
    }
    c->eip = 0x5fc9b4u; recomp_jump(c, 0x5fc9b9u); return;
}
__attribute__((noinline)) void fn_005fc9b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 005fc9b9 MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 005fc9bc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fc9bd MOV ECX,ESI */
    {   /* 005fc9bf CALL 0x4ceda0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc9c4u);
        recomp_call(c, 0x4ceda0u);
    }
    c->eip = 0x5fc9bfu; recomp_jump(c, 0x5fc9c4u); return;
}
__attribute__((noinline)) void fn_005fc9c4(X86 *RECOMP_CTX c) {
    {   /* 005fc9c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fc9c6 MOV ECX,ESI */
    {   /* 005fc9c8 CALL 0x4cedc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc9cdu);
        recomp_call(c, 0x4cedc0u);
    }
    c->eip = 0x5fc9c8u; recomp_jump(c, 0x5fc9cdu); return;
}
__attribute__((noinline)) void fn_005fc9cd(X86 *RECOMP_CTX c) {
    {   /* 005fc9cd TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc9cfu; recomp_jump(c, 0x5fc9e0u); return; }  /* 005fc9cf JE 0x5fc9e0 */
    c->eip = 0x5fc9cfu; recomp_jump(c, 0x5fc9d1u); return;
}
__attribute__((noinline)) void fn_005fc9d1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005fc9d1 MOV ECX,EBX */
    {   /* 005fc9d3 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc9d8u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fc9d3u; recomp_jump(c, 0x5fc9d8u); return;
}
__attribute__((noinline)) void fn_005fc9d8(X86 *RECOMP_CTX c) {
    {   /* 005fc9d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fc9d9 MOV ECX,ESI */
    {   /* 005fc9db CALL 0x6461a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc9e0u);
        recomp_call(c, 0x6461a0u);
    }
    c->eip = 0x5fc9dbu; recomp_jump(c, 0x5fc9e0u); return;
}
__attribute__((noinline)) void fn_005fc9e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005fc9e0 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005fc9e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fc9e5 MOV ECX,ESI */
    {   /* 005fc9e7 CALL 0x66ac90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc9ecu);
        recomp_call(c, 0x66ac90u);
    }
    c->eip = 0x5fc9e7u; recomp_jump(c, 0x5fc9ecu); return;
}
__attribute__((noinline)) void fn_005fc9ec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fc9ec MOV ECX,ESI */
    {   /* 005fc9ee CALL 0x645e80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fc9f3u);
        recomp_call(c, 0x645e80u);
    }
    c->eip = 0x5fc9eeu; recomp_jump(c, 0x5fc9f3u); return;
}
__attribute__((noinline)) void fn_005fc9f3(X86 *RECOMP_CTX c) {
    {   /* 005fc9f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fc9f5u; recomp_jump(c, 0x5fca03u); return; }  /* 005fc9f5 JE 0x5fca03 */
    c->eip = 0x5fc9f5u; recomp_jump(c, 0x5fc9f7u); return;
}
__attribute__((noinline)) void fn_005fc9f7(X86 *RECOMP_CTX c) {
    {   /* 005fc9f7 PUSH 0x9f931c */
        uint32_t v_ = 0x9f931cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fc9fc MOV ECX,EAX */
    {   /* 005fc9fe CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca03u);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x5fc9feu; recomp_jump(c, 0x5fca03u); return;
}
__attribute__((noinline)) void fn_005fca03(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fca03 MOV ECX,ESI */
    {   /* 005fca05 CALL 0x5f8840 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca0au);
        recomp_call(c, 0x5f8840u);
    }
    c->eip = 0x5fca05u; recomp_jump(c, 0x5fca0au); return;
}
__attribute__((noinline)) void fn_005fca0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x20u));  /* 005fca0a MOV EAX,dword ptr [EBP + 0x20] */
    {   /* 005fca0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fca0e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fca0f MOV ECX,ESI */
    {   /* 005fca11 CALL 0x5fa230 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca16u);
        recomp_call(c, 0x5fa230u);
    }
    c->eip = 0x5fca11u; recomp_jump(c, 0x5fca16u); return;
}
__attribute__((noinline)) void fn_005fca16(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 005fca16 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 005fca1c FCHS */
    c->r[1] = c->r[6];  /* 005fca1e MOV ECX,ESI */
    {   /* 005fca20 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 005fca24 MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 005fca2c MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 005fca34 MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 005fca3c CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca41u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5fca3cu; recomp_jump(c, 0x5fca41u); return;
}
__attribute__((noinline)) void fn_005fca41(X86 *RECOMP_CTX c) {
    {   /* 005fca41 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fca43u; recomp_jump(c, 0x5fca58u); return; }  /* 005fca43 JE 0x5fca58 */
    c->eip = 0x5fca43u; recomp_jump(c, 0x5fca45u); return;
}
__attribute__((noinline)) void fn_005fca45(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fca45 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 005fca48 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fca4au; recomp_jump(c, 0x5fca58u); return; }  /* 005fca4a JE 0x5fca58 */
    c->eip = 0x5fca4au; recomp_jump(c, 0x5fca4cu); return;
}
__attribute__((noinline)) void fn_005fca4c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 005fca4c LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 005fca50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fca51 MOV ECX,EAX */
    {   /* 005fca53 CALL 0x753ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca58u);
        recomp_call(c, 0x753ac0u);
    }
    c->eip = 0x5fca53u; recomp_jump(c, 0x5fca58u); return;
}
__attribute__((noinline)) void fn_005fca58(X86 *RECOMP_CTX c) {
    {   /* 005fca58 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fca59 MOV ECX,ESI */
    {   /* 005fca5b CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca60u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fca5bu; recomp_jump(c, 0x5fca60u); return;
}
__attribute__((noinline)) void fn_005fca60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fca60 MOV ECX,EAX */
    {   /* 005fca62 CALL 0x4ca9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca67u);
        recomp_call(c, 0x4ca9b0u);
    }
    c->eip = 0x5fca62u; recomp_jump(c, 0x5fca67u); return;
}
__attribute__((noinline)) void fn_005fca67(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fca67 MOV ECX,ESI */
    {   /* 005fca69 CALL 0x5fc370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca6eu);
        recomp_call(c, 0x5fc370u);
    }
    c->eip = 0x5fca69u; recomp_jump(c, 0x5fca6eu); return;
}
__attribute__((noinline)) void fn_005fca6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae3ec0u);  /* 005fca6e MOV EAX,dword ptr [0xae3ec0] */
    c->r[1] = rd32(0xadd6a0u);  /* 005fca73 MOV ECX,dword ptr [0xadd6a0] */
    {   /* 005fca79 INC EAX */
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
    {   /* 005fca7a CMP EAX,ECX */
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
    wr32(0xae3ec0u, (uint32_t)(c->r[0]));  /* 005fca7c MOV dword ptr [0xae3ec0],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5fca81u; recomp_jump(c, 0x5fca8eu); return; }  /* 005fca81 JLE 0x5fca8e */
    c->eip = 0x5fca81u; recomp_jump(c, 0x5fca83u); return;
}
__attribute__((noinline)) void fn_005fca83(X86 *RECOMP_CTX c) {
    {   /* 005fca83 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fca85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fca86 CALL 0x5f98b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fca8bu);
        recomp_call(c, 0x5f98b0u);
    }
    c->eip = 0x5fca86u; recomp_jump(c, 0x5fca8bu); return;
}
__attribute__((noinline)) void fn_005fca8b(X86 *RECOMP_CTX c) {
    {   /* 005fca8b ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fca8bu; recomp_jump(c, 0x5fca8eu); return;
}
__attribute__((noinline)) void fn_005fca8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 005fca8e MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 005fca92 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 005fca93 MOV EAX,ESI */
    {   /* 005fca95 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fca96 MOV dword ptr FS:[0x0],ECX */
    {   /* 005fca9d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 005fca9e MOV ESP,EBP */
    {   /* 005fcaa0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 40u; recomp_return(c); return;  /* 005fcaa1 RET 0x24 */
}
__attribute__((noinline)) void fn_005fcab0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7ee4u);  /* 005fcab0 MOV EAX,dword ptr [0xad7ee4] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 005fcab5 MOV dword ptr [ESP + 0x4],EAX */
    c->eip = 0x5fcab9u; recomp_jump(c, 0x5fbf80u); return;  /* 005fcab9 JMP 0x5fbf80 */
}
__attribute__((noinline)) void fn_005fcac0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 005fcac0 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0xa2bc9cu));  /* 005fcac2 MOV dword ptr [EAX],0xa2bc9c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fcac8 RET */
}
__attribute__((noinline)) void fn_005fcad0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb482d0u);  /* 005fcad0 MOV EDX,dword ptr [0xb482d0] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005fcad6 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = c->r[0];  /* 005fcada MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 005fcadc MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb482d4u);  /* 005fcade MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 005fcae4 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb482d8u);  /* 005fcae7 MOV EDX,dword ptr [0xb482d8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 005fcaed MOV dword ptr [ECX + 0x8],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fcaf0 RET 0xc */
}
__attribute__((noinline)) void fn_005fcb00(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 005fcb00 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005fcb03 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 005fcb07 ADD EDX,EAX */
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
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 005fcb09 MOV dword ptr [ECX + 0x4],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fcb0c RET 0x8 */
}
__attribute__((noinline)) void fn_005fcb10(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005fcb10 FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fcb16 RET 0x8 */
}
__attribute__((noinline)) void fn_005fcb20(X86 *RECOMP_CTX c) {
    {   /* 005fcb20 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 005fcb22 RET 0x28 */
}
__attribute__((noinline)) void fn_005fcb30(X86 *RECOMP_CTX c) {
    {   /* 005fcb30 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fcb33 RET 0xc */
}
__attribute__((noinline)) void fn_005fcb40(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005fcb40 FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fcb46 RET 0xc */
}
__attribute__((noinline)) void fn_005fcb50(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9ec940u));  /* 005fcb50 FLD float ptr [0x9ec940] */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fcb56 RET 0x8 */
}
__attribute__((noinline)) void fn_005fcb60(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005fcb60 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 005fcb62 RET 0x18 */
}
__attribute__((noinline)) void fn_005fcb70(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005fcb70 FLD float ptr [0x9eb4e0] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fcb76 RET */
}
__attribute__((noinline)) void fn_005fcb80(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa2bc9cu));  /* 005fcb80 MOV dword ptr [ECX],0xa2bc9c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fcb86 RET */
}
__attribute__((noinline)) void fn_005fcb90(X86 *RECOMP_CTX c) {
    {   /* 005fcb90 SUB ESP,0xc */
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
    {   /* 005fcb93 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcb94 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 005fcb95 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 005fcb99 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 005fcb9b MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x5fcb9du; recomp_jump(c, 0x5fcd13u); return; }  /* 005fcb9d JE 0x5fcd13 */
    c->eip = 0x5fcb9du; recomp_jump(c, 0x5fcba3u); return;
}
__attribute__((noinline)) void fn_005fcba3(X86 *RECOMP_CTX c) {
    {   /* 005fcba3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcba4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcba5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcba7 PUSH 0xab1f5c */
        uint32_t v_ = 0xab1f5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbac PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbb1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbb3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbb4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcbb9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fcbb4u; recomp_jump(c, 0x5fcbb9u); return;
}
__attribute__((noinline)) void fn_005fcbb9(X86 *RECOMP_CTX c) {
    {   /* 005fcbb9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbbb PUSH 0xab58dc */
        uint32_t v_ = 0xab58dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbc0 PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbc5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbc7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 005fcbc8 MOV EBX,EAX */
    {   /* 005fcbca CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcbcfu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fcbcau; recomp_jump(c, 0x5fcbcfu); return;
}
__attribute__((noinline)) void fn_005fcbcf(X86 *RECOMP_CTX c) {
    {   /* 005fcbcf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbd1 PUSH 0xabfd0c */
        uint32_t v_ = 0xabfd0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbd6 PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbdb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbdd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 005fcbde MOV EBP,EAX */
    {   /* 005fcbe0 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcbe5u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fcbe0u; recomp_jump(c, 0x5fcbe5u); return;
}
__attribute__((noinline)) void fn_005fcbe5(X86 *RECOMP_CTX c) {
    {   /* 005fcbe5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbe7 PUSH 0xabfcf0 */
        uint32_t v_ = 0xabfcf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbec PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbf1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcbf3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 005fcbf4 MOV dword ptr [ESP + 0x64],EAX */
    {   /* 005fcbf8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcbfdu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fcbf8u; recomp_jump(c, 0x5fcbfdu); return;
}
__attribute__((noinline)) void fn_005fcbfd(X86 *RECOMP_CTX c) {
    {   /* 005fcbfd ADD ESP,0x50 */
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
    {   /* 005fcc00 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc02 PUSH 0xab1f5c */
        uint32_t v_ = 0xab1f5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc07 PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc0c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc0e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 005fcc0f MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 005fcc13 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcc18u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fcc13u; recomp_jump(c, 0x5fcc18u); return;
}
__attribute__((noinline)) void fn_005fcc18(X86 *RECOMP_CTX c) {
    {   /* 005fcc18 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc1a PUSH 0xab58dc */
        uint32_t v_ = 0xab58dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc1f PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005fcc27 MOV EDI,EAX */
    {   /* 005fcc29 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcc2eu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fcc29u; recomp_jump(c, 0x5fcc2eu); return;
}
__attribute__((noinline)) void fn_005fcc2e(X86 *RECOMP_CTX c) {
    {   /* 005fcc2e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc30 PUSH 0xabfd0c */
        uint32_t v_ = 0xabfd0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc35 PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc3a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc3c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 005fcc3d MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 005fcc41 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcc46u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fcc41u; recomp_jump(c, 0x5fcc46u); return;
}
__attribute__((noinline)) void fn_005fcc46(X86 *RECOMP_CTX c) {
    {   /* 005fcc46 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc48 PUSH 0xabfcf0 */
        uint32_t v_ = 0xabfcf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc4d PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc52 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcc54 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 005fcc55 MOV dword ptr [ESP + 0x60],EAX */
    {   /* 005fcc59 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcc5eu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fcc59u; recomp_jump(c, 0x5fcc5eu); return;
}
__attribute__((noinline)) void fn_005fcc5e(X86 *RECOMP_CTX c) {
    {   /* 005fcc5e ADD ESP,0x50 */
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
    {   /* 005fcc61 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 005fcc63 MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x5fcc65u; recomp_jump(c, 0x5fcc96u); return; }  /* 005fcc65 JE 0x5fcc96 */
    c->eip = 0x5fcc65u; recomp_jump(c, 0x5fcc67u); return;
}
__attribute__((noinline)) void fn_005fcc67(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fcc67 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fcc69 MOV ECX,EBX */
    {   /* 005fcc6b CALL dword ptr [EAX + 0x158] */
        uint32_t t_ = rd32((c->r[0] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fcc71u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fcc6bu; recomp_jump(c, 0x5fcc71u); return;
}
__attribute__((noinline)) void fn_005fcc71(X86 *RECOMP_CTX c) {
    {   /* 005fcc71 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fcc77 FNSTSW AX */
    {   /* 005fcc79 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fcc7cu; recomp_jump(c, 0x5fcc96u); return; }  /* 005fcc7c JNE 0x5fcc96 */
    c->eip = 0x5fcc7cu; recomp_jump(c, 0x5fcc7eu); return;
}
__attribute__((noinline)) void fn_005fcc7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fcc7e MOV EDX,dword ptr [EBX] */
    {   /* 005fcc80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fcc82 MOV ECX,EBX */
    {   /* 005fcc84 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fcc8au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fcc84u; recomp_jump(c, 0x5fcc8au); return;
}
__attribute__((noinline)) void fn_005fcc8a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fcc8a MOV EAX,dword ptr [EBX] */
    {   /* 005fcc8c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fcc8e MOV ECX,EBX */
    {   /* 005fcc90 CALL dword ptr [EAX + 0xcc] */
        uint32_t t_ = rd32((c->r[0] + 0xccu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fcc96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fcc90u; recomp_jump(c, 0x5fcc96u); return;
}
__attribute__((noinline)) void fn_005fcc96(X86 *RECOMP_CTX c) {
    {   /* 005fcc96 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcc98u; recomp_jump(c, 0x5fccd5u); return; }  /* 005fcc98 JE 0x5fccd5 */
    c->eip = 0x5fcc98u; recomp_jump(c, 0x5fcc9au); return;
}
__attribute__((noinline)) void fn_005fcc9a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fcc9a MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005fcc9c MOV ECX,EDI */
    {   /* 005fcc9e CALL dword ptr [EDX + 0x158] */
        uint32_t t_ = rd32((c->r[2] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fcca4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fcc9eu; recomp_jump(c, 0x5fcca4u); return;
}
__attribute__((noinline)) void fn_005fcca4(X86 *RECOMP_CTX c) {
    {   /* 005fcca4 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fccaa FNSTSW AX */
    {   /* 005fccac TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fccafu; recomp_jump(c, 0x5fccc9u); return; }  /* 005fccaf JNE 0x5fccc9 */
    c->eip = 0x5fccafu; recomp_jump(c, 0x5fccb1u); return;
}
__attribute__((noinline)) void fn_005fccb1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005fccb1 MOV EAX,dword ptr [EDI] */
    {   /* 005fccb3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fccb5 MOV ECX,EDI */
    {   /* 005fccb7 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fccbdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fccb7u; recomp_jump(c, 0x5fccbdu); return;
}
__attribute__((noinline)) void fn_005fccbd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fccbd MOV EDX,dword ptr [EDI] */
    {   /* 005fccbf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fccc1 MOV ECX,EDI */
    {   /* 005fccc3 CALL dword ptr [EDX + 0xcc] */
        uint32_t t_ = rd32((c->r[2] + 0xccu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fccc9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fccc3u; recomp_jump(c, 0x5fccc9u); return;
}
__attribute__((noinline)) void fn_005fccc9(X86 *RECOMP_CTX c) {
    {   /* 005fccc9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcccbu; recomp_jump(c, 0x5fccd5u); return; }  /* 005fcccb JE 0x5fccd5 */
    c->eip = 0x5fcccbu; recomp_jump(c, 0x5fcccdu); return;
}
__attribute__((noinline)) void fn_005fcccd(X86 *RECOMP_CTX c) {
    {   /* 005fcccd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fccce MOV ECX,EDI */
    {   /* 005fccd0 CALL 0x61c3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fccd5u);
        recomp_call(c, 0x61c3f0u);
    }
    c->eip = 0x5fccd0u; recomp_jump(c, 0x5fccd5u); return;
}
__attribute__((noinline)) void fn_005fccd5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005fccd5 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005fccd9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fccdbu; recomp_jump(c, 0x5fcce7u); return; }  /* 005fccdb JE 0x5fcce7 */
    c->eip = 0x5fccdbu; recomp_jump(c, 0x5fccddu); return;
}
__attribute__((noinline)) void fn_005fccdd(X86 *RECOMP_CTX c) {
    {   /* 005fccdd TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fccdfu; recomp_jump(c, 0x5fcce7u); return; }  /* 005fccdf JE 0x5fcce7 */
    c->eip = 0x5fccdfu; recomp_jump(c, 0x5fcce1u); return;
}
__attribute__((noinline)) void fn_005fcce1(X86 *RECOMP_CTX c) {
    {   /* 005fcce1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcce2 CALL 0x63a1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcce7u);
        recomp_call(c, 0x63a1e0u);
    }
    c->eip = 0x5fcce2u; recomp_jump(c, 0x5fcce7u); return;
}
__attribute__((noinline)) void fn_005fcce7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005fcce7 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005fcceb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fcced POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fccee POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x5fccefu; recomp_jump(c, 0x5fccffu); return; }  /* 005fccef JE 0x5fccff */
    c->eip = 0x5fccefu; recomp_jump(c, 0x5fccf1u); return;
}
__attribute__((noinline)) void fn_005fccf1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005fccf1 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005fccf5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fccf7u; recomp_jump(c, 0x5fccffu); return; }  /* 005fccf7 JE 0x5fccff */
    c->eip = 0x5fccf7u; recomp_jump(c, 0x5fccf9u); return;
}
__attribute__((noinline)) void fn_005fccf9(X86 *RECOMP_CTX c) {
    {   /* 005fccf9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fccfa CALL 0x644250 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fccffu);
        recomp_call(c, 0x644250u);
    }
    c->eip = 0x5fccfau; recomp_jump(c, 0x5fccffu); return;
}
__attribute__((noinline)) void fn_005fccff(X86 *RECOMP_CTX c) {
    {   /* 005fccff TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcd01u; recomp_jump(c, 0x5fcd13u); return; }  /* 005fcd01 JE 0x5fcd13 */
    c->eip = 0x5fcd01u; recomp_jump(c, 0x5fcd03u); return;
}
__attribute__((noinline)) void fn_005fcd03(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005fcd03 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005fcd07 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcd09u; recomp_jump(c, 0x5fcd13u); return; }  /* 005fcd09 JE 0x5fcd13 */
    c->eip = 0x5fcd09u; recomp_jump(c, 0x5fcd0bu); return;
}
__attribute__((noinline)) void fn_005fcd0b(X86 *RECOMP_CTX c) {
    {   /* 005fcd0b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fcd0c MOV ECX,ESI */
    {   /* 005fcd0e CALL 0x630080 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcd13u);
        recomp_call(c, 0x630080u);
    }
    c->eip = 0x5fcd0eu; recomp_jump(c, 0x5fcd13u); return;
}
__attribute__((noinline)) void fn_005fcd13(X86 *RECOMP_CTX c) {
    {   /* 005fcd13 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fcd14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fcd15 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fcd18 RET 0x4 */
}
__attribute__((noinline)) void fn_005fcd20(X86 *RECOMP_CTX c) {
    {   /* 005fcd20 XOR AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] ^ (uint16_t)c->r[0]) & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fcd23 RET */
}
__attribute__((noinline)) void fn_005fcd30(X86 *RECOMP_CTX c) {
    {   /* 005fcd30 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fcd33 RET */
}
__attribute__((noinline)) void fn_005fcd40(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb482d0u;  /* 005fcd40 MOV EAX,0xb482d0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fcd45 RET */
}
__attribute__((noinline)) void fn_005fcd50(X86 *RECOMP_CTX c) {
    {   /* 005fcd50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcd51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005fcd52 MOV EDI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 005fcd54 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fcd5a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fcd5c CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcd61u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x5fcd5cu; recomp_jump(c, 0x5fcd61u); return;
}
__attribute__((noinline)) void fn_005fcd61(X86 *RECOMP_CTX c) {
    {   /* 005fcd61 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcd63u; recomp_jump(c, 0x5fcd6au); return; }  /* 005fcd63 JE 0x5fcd6a */
    c->eip = 0x5fcd63u; recomp_jump(c, 0x5fcd65u); return;
}
__attribute__((noinline)) void fn_005fcd65(X86 *RECOMP_CTX c) {
    c->r[6] = 0x6u;  /* 005fcd65 MOV ESI,0x6 */
    c->eip = 0x5fcd65u; recomp_jump(c, 0x5fcd6au); return;
}
__attribute__((noinline)) void fn_005fcd6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 005fcd6a MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 005fcd6d ADD ESI,0x4 */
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
    {   /* 005fcd70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcd72u; recomp_jump(c, 0x5fcdaeu); return; }  /* 005fcd72 JE 0x5fcdae */
    c->eip = 0x5fcd72u; recomp_jump(c, 0x5fcd74u); return;
}
__attribute__((noinline)) void fn_005fcd74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 005fcd74 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 005fcd77 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 005fcd78 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 005fcd7c TEST EBX,0x20000 */
        uint32_t r_ = (c->r[3] & 0x20000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcd82u; recomp_jump(c, 0x5fcdaau); return; }  /* 005fcd82 JE 0x5fcdaa */
    c->eip = 0x5fcd82u; recomp_jump(c, 0x5fcd84u); return;
}
__attribute__((noinline)) void fn_005fcd84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005fcd84 MOV ECX,dword ptr [0xad76b4] */
    {   /* 005fcd8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcd8b CALL 0x4430c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcd90u);
        recomp_call(c, 0x4430c0u);
    }
    c->eip = 0x5fcd8bu; recomp_jump(c, 0x5fcd90u); return;
}
__attribute__((noinline)) void fn_005fcd90(X86 *RECOMP_CTX c) {
    {   /* 005fcd90 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcd92u; recomp_jump(c, 0x5fcdaau); return; }  /* 005fcd92 JE 0x5fcdaa */
    c->eip = 0x5fcd92u; recomp_jump(c, 0x5fcd94u); return;
}
__attribute__((noinline)) void fn_005fcd94(X86 *RECOMP_CTX c) {
    {   /* 005fcd94 INC ESI */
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
    {   /* 005fcd95 TEST EBX,0x10000 */
        uint32_t r_ = (c->r[3] & 0x10000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fcd9bu; recomp_jump(c, 0x5fcdaau); return; }  /* 005fcd9b JNE 0x5fcdaa */
    c->eip = 0x5fcd9bu; recomp_jump(c, 0x5fcd9du); return;
}
__attribute__((noinline)) void fn_005fcd9d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 005fcd9d MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 005fcda0 MOV EAX,dword ptr [ECX] */
    {   /* 005fcda2 CALL dword ptr [EAX + 0xdc] */
        uint32_t t_ = rd32((c->r[0] + 0xdcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fcda8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fcda2u; recomp_jump(c, 0x5fcda8u); return;
}
__attribute__((noinline)) void fn_005fcda8(X86 *RECOMP_CTX c) {
    {   /* 005fcda8 ADD ESI,EAX */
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
    c->eip = 0x5fcda8u; recomp_jump(c, 0x5fcdaau); return;
}
__attribute__((noinline)) void fn_005fcdaa(X86 *RECOMP_CTX c) {
    {   /* 005fcdaa ADD ESI,0x4 */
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
    {   /* 005fcdad POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5fcdadu; recomp_jump(c, 0x5fcdaeu); return;
}
__attribute__((noinline)) void fn_005fcdae(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 005fcdae MOV AL,byte ptr [0xad7838] */
    {   /* 005fcdb3 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 005fcdb6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcdb8u; recomp_jump(c, 0x5fce25u); return; }  /* 005fcdb8 JE 0x5fce25 */
    c->eip = 0x5fcdb8u; recomp_jump(c, 0x5fcdbau); return;
}
__attribute__((noinline)) void fn_005fcdba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fcdba MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[1] + 0x88u));  /* 005fcdc0 MOV EDI,dword ptr [ECX + 0x88] */
    {   /* 005fcdc6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcdc8u; recomp_jump(c, 0x5fce0au); return; }  /* 005fcdc8 JE 0x5fce0a */
    c->eip = 0x5fcdc8u; recomp_jump(c, 0x5fcdcau); return;
}
__attribute__((noinline)) void fn_005fcdca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fcdca MOV EDX,dword ptr [EDI] */
    {   /* 005fcdcc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcdcd CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcdd2u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x5fcdcdu; recomp_jump(c, 0x5fcdd2u); return;
}
__attribute__((noinline)) void fn_005fcdd2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x5u));  /* 005fcdd2 MOV ECX,dword ptr [EDI + 0x5] */
    c->r[2] = rd32(c->r[0]);  /* 005fcdd5 MOV EDX,dword ptr [EAX] */
    {   /* 005fcdd7 ADD ESP,0x4 */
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
    {   /* 005fcdda PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcddf PUSH 0xfe */
        uint32_t v_ = 0xfeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcde4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fcde5 MOV ECX,EAX */
    {   /* 005fcde7 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fcdedu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fcde7u; recomp_jump(c, 0x5fcdedu); return;
}
__attribute__((noinline)) void fn_005fcded(X86 *RECOMP_CTX c) {
    {   /* 005fcded PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 005fcdee MOV EAX,dword ptr [EDI] */
    c->r[1] = (uint32_t)((uint16_t)c->r[6]);  /* 005fcdf0 MOVZX ECX,SI */
    {   /* 005fcdf3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcdf4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcdf5 PUSH 0x9eec60 */
        uint32_t v_ = 0x9eec60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcdfa CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcdffu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x5fcdfau; recomp_jump(c, 0x5fcdffu); return;
}
__attribute__((noinline)) void fn_005fcdff(X86 *RECOMP_CTX c) {
    {   /* 005fcdff ADD ESP,0x1c */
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
    {   /* 005fce02 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 005fce03 MOV AX,SI */
    {   /* 005fce06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fce07 RET 0x8 */
}
__attribute__((noinline)) void fn_005fce0a(X86 *RECOMP_CTX c) {
    {   /* 005fce0a PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((uint16_t)c->r[6]);  /* 005fce0f MOVZX EDX,SI */
    {   /* 005fce12 PUSH 0xfe */
        uint32_t v_ = 0xfeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fce17 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fce18 PUSH 0x9eec2c */
        uint32_t v_ = 0x9eec2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fce1d CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fce22u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x5fce1du; recomp_jump(c, 0x5fce22u); return;
}
__attribute__((noinline)) void fn_005fce22(X86 *RECOMP_CTX c) {
    {   /* 005fce22 ADD ESP,0x10 */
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
    c->eip = 0x5fce22u; recomp_jump(c, 0x5fce25u); return;
}
__attribute__((noinline)) void fn_005fce25(X86 *RECOMP_CTX c) {
    {   /* 005fce25 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 005fce26 MOV AX,SI */
    {   /* 005fce29 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fce2a RET 0x8 */
}
__attribute__((noinline)) void fn_005fce30(X86 *RECOMP_CTX c) {
    {   /* 005fce30 SUB ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 005fce33 MOV AL,byte ptr [0xad7838] */
    {   /* 005fce38 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fce39 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fce3a MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 005fce3c MOV ECX,dword ptr [0xad7800] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005fce42 MOV dword ptr [ESP + 0x14],0x0 */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 005fce4a MOV EBP,dword ptr [ECX + 0x14] */
    {   /* 005fce4d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 005fce4e MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 005fce56 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fce5bu);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x5fce56u; recomp_jump(c, 0x5fce5bu); return;
}
__attribute__((noinline)) void fn_005fce5b(X86 *RECOMP_CTX c) {
    {   /* 005fce5b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fce5du; recomp_jump(c, 0x5fce92u); return; }  /* 005fce5d JE 0x5fce92 */
    c->eip = 0x5fce5du; recomp_jump(c, 0x5fce5fu); return;
}
__attribute__((noinline)) void fn_005fce5f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fce5f MOV ECX,dword ptr [0xad7800] */
    {   /* 005fce65 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 005fce67 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 005fce6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4b4f4c42u));  /* 005fce6c MOV dword ptr [ESP + 0x1c],0x4b4f4c42 */
    {   /* 005fce74 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fce79u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x5fce74u; recomp_jump(c, 0x5fce79u); return;
}
__attribute__((noinline)) void fn_005fce79(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fce79 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 005fce7f MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 005fce82 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 005fce84 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 005fce88 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 005fce89 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 005fce8d CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fce92u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x5fce8du; recomp_jump(c, 0x5fce92u); return;
}
__attribute__((noinline)) void fn_005fce92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005fce92 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005fce95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 005fce97 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x5fce9fu; recomp_jump(c, 0x5fcea8u); return; }  /* 005fce9f JE 0x5fcea8 */
    c->eip = 0x5fce9fu; recomp_jump(c, 0x5fcea1u); return;
}
__attribute__((noinline)) void fn_005fcea1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 005fcea1 MOV ECX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 005fcea4 MOV dword ptr [ESP + 0xc],ECX */
    c->eip = 0x5fcea4u; recomp_jump(c, 0x5fcea8u); return;
}
__attribute__((noinline)) void fn_005fcea8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fcea8 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fceae PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 005fceb0 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 005fceb4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fceb5 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcebau);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x5fceb5u; recomp_jump(c, 0x5fcebau); return;
}
__attribute__((noinline)) void fn_005fceba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005fceba MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005fcebe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcec0u; recomp_jump(c, 0x5fcf1eu); return; }  /* 005fcec0 JE 0x5fcf1e */
    c->eip = 0x5fcec0u; recomp_jump(c, 0x5fcec2u); return;
}
__attribute__((noinline)) void fn_005fcec2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 005fcec2 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 005fcec6 TEST EDI,0x20000 */
        uint32_t r_ = (c->r[7] & 0x20000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fceccu; recomp_jump(c, 0x5fcf0du); return; }  /* 005fcecc JE 0x5fcf0d */
    c->eip = 0x5fceccu; recomp_jump(c, 0x5fceceu); return;
}
__attribute__((noinline)) void fn_005fcece(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005fcece MOV ECX,dword ptr [0xad76b4] */
    {   /* 005fced4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fced5 CALL 0x4430c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcedau);
        recomp_call(c, 0x4430c0u);
    }
    c->eip = 0x5fced5u; recomp_jump(c, 0x5fcedau); return;
}
__attribute__((noinline)) void fn_005fceda(X86 *RECOMP_CTX c) {
    {   /* 005fceda TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcedcu; recomp_jump(c, 0x5fcf0du); return; }  /* 005fcedc JE 0x5fcf0d */
    c->eip = 0x5fcedcu; recomp_jump(c, 0x5fcedeu); return;
}
__attribute__((noinline)) void fn_005fcede(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005fcede MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x20u))) & 0xffu);  /* 005fcee1 MOV CL,byte ptr [EAX + 0x20] */
    {   /* 005fcee4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 005fcee6 LEA EDX,dword ptr [ESP + 0x24] */
    wr8((c->r[4] + 0x24u), (uint8_t)((uint8_t)c->r[1]));  /* 005fceea MOV byte ptr [ESP + 0x24],CL */
    c->r[1] = rd32(0xad7800u);  /* 005fceee MOV ECX,dword ptr [0xad7800] */
    {   /* 005fcef4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcef5 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcefau);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x5fcef5u; recomp_jump(c, 0x5fcefau); return;
}
__attribute__((noinline)) void fn_005fcefa(X86 *RECOMP_CTX c) {
    {   /* 005fcefa TEST EDI,0x10000 */
        uint32_t r_ = (c->r[7] & 0x10000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fcf00u; recomp_jump(c, 0x5fcf0du); return; }  /* 005fcf00 JNE 0x5fcf0d */
    c->eip = 0x5fcf00u; recomp_jump(c, 0x5fcf02u); return;
}
__attribute__((noinline)) void fn_005fcf02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 005fcf02 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 005fcf05 MOV EAX,dword ptr [ECX] */
    {   /* 005fcf07 CALL dword ptr [EAX + 0xe0] */
        uint32_t t_ = rd32((c->r[0] + 0xe0u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fcf0du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fcf07u; recomp_jump(c, 0x5fcf0du); return;
}
__attribute__((noinline)) void fn_005fcf0d(X86 *RECOMP_CTX c) {
    {   /* 005fcf0d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 005fcf0f LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 005fcf12 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 005fcf13 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fcf19 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcf1eu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x5fcf19u; recomp_jump(c, 0x5fcf1eu); return;
}
__attribute__((noinline)) void fn_005fcf1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fcf1e MOV ECX,dword ptr [0xad7800] */
    {   /* 005fcf24 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0xcu);  /* 005fcf26 LEA EDX,dword ptr [ESI + 0xc] */
    {   /* 005fcf29 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf2a CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcf2fu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x5fcf2au; recomp_jump(c, 0x5fcf2fu); return;
}
__attribute__((noinline)) void fn_005fcf2f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fcf2f MOV ECX,dword ptr [0xad7800] */
    {   /* 005fcf35 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf37 ADD ESI,0x10 */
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
    {   /* 005fcf3a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf3b CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcf40u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x5fcf3bu; recomp_jump(c, 0x5fcf40u); return;
}
__attribute__((noinline)) void fn_005fcf40(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 005fcf40 MOV AL,byte ptr [0xad7838] */
    {   /* 005fcf45 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcf47u; recomp_jump(c, 0x5fcfaeu); return; }  /* 005fcf47 JE 0x5fcfae */
    c->eip = 0x5fcf47u; recomp_jump(c, 0x5fcf49u); return;
}
__attribute__((noinline)) void fn_005fcf49(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 005fcf49 MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x88u));  /* 005fcf4e MOV EDI,dword ptr [EAX + 0x88] */
    {   /* 005fcf54 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[0] + 0x14u));  /* 005fcf56 MOV ESI,dword ptr [EAX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x5fcf59u; recomp_jump(c, 0x5fcf94u); return; }  /* 005fcf59 JE 0x5fcf94 */
    c->eip = 0x5fcf59u; recomp_jump(c, 0x5fcf5bu); return;
}
__attribute__((noinline)) void fn_005fcf5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005fcf5b MOV EAX,dword ptr [EDI] */
    {   /* 005fcf5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf5e CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcf63u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x5fcf5eu; recomp_jump(c, 0x5fcf63u); return;
}
__attribute__((noinline)) void fn_005fcf63(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x5u));  /* 005fcf63 MOV ECX,dword ptr [EDI + 0x5] */
    c->r[2] = rd32(c->r[0]);  /* 005fcf66 MOV EDX,dword ptr [EAX] */
    {   /* 005fcf68 ADD ESP,0x4 */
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
    {   /* 005fcf6b PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf70 PUSH 0x122 */
        uint32_t v_ = 0x122u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fcf76 MOV ECX,EAX */
    {   /* 005fcf78 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fcf7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fcf78u; recomp_jump(c, 0x5fcf7eu); return;
}
__attribute__((noinline)) void fn_005fcf7e(X86 *RECOMP_CTX c) {
    {   /* 005fcf7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 005fcf7f MOV EAX,dword ptr [EDI] */
    {   /* 005fcf81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf82 SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 005fcf84 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf85 PUSH 0x9eed78 */
        uint32_t v_ = 0x9eed78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf8a CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcf8fu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x5fcf8au; recomp_jump(c, 0x5fcf8fu); return;
}
__attribute__((noinline)) void fn_005fcf8f(X86 *RECOMP_CTX c) {
    {   /* 005fcf8f ADD ESP,0x1c */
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
    c->eip = 0x5fcf92u; recomp_jump(c, 0x5fcfaeu); return;  /* 005fcf92 JMP 0x5fcfae */
}
__attribute__((noinline)) void fn_005fcf94(X86 *RECOMP_CTX c) {
    {   /* 005fcf94 PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf99 PUSH 0x122 */
        uint32_t v_ = 0x122u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcf9e SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 005fcfa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcfa1 PUSH 0x9eed44 */
        uint32_t v_ = 0x9eed44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcfa6 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcfabu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x5fcfa6u; recomp_jump(c, 0x5fcfabu); return;
}
__attribute__((noinline)) void fn_005fcfab(X86 *RECOMP_CTX c) {
    {   /* 005fcfab ADD ESP,0x10 */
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
    c->eip = 0x5fcfabu; recomp_jump(c, 0x5fcfaeu); return;
}
__attribute__((noinline)) void fn_005fcfae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fcfae MOV ECX,dword ptr [0xad7800] */
    {   /* 005fcfb4 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcfb9u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x5fcfb4u; recomp_jump(c, 0x5fcfb9u); return;
}
__attribute__((noinline)) void fn_005fcfb9(X86 *RECOMP_CTX c) {
    {   /* 005fcfb9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fcfbbu; recomp_jump(c, 0x5fcff0u); return; }  /* 005fcfbb JE 0x5fcff0 */
    c->eip = 0x5fcfbbu; recomp_jump(c, 0x5fcfbdu); return;
}
__attribute__((noinline)) void fn_005fcfbd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fcfbd MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 005fcfc3 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 005fcfc7 MOV ESI,dword ptr [ECX + 0x14] */
    c->r[2] = (c->r[7] + 0xffffu);  /* 005fcfca LEA EDX,dword ptr [EDI + 0xffff] */
    {   /* 005fcfd0 CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x5fcfd2u; recomp_jump(c, 0x5fcfebu); return; }  /* 005fcfd2 JBE 0x5fcfeb */
    c->eip = 0x5fcfd2u; recomp_jump(c, 0x5fcfd4u); return;
}
__attribute__((noinline)) void fn_005fcfd4(X86 *RECOMP_CTX c) {
    {   /* 005fcfd4 PUSH 0x122 */
        uint32_t v_ = 0x122u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcfd9 PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcfde PUSH 0x9eecf8 */
        uint32_t v_ = 0x9eecf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fcfe3 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fcfe8u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fcfe3u; recomp_jump(c, 0x5fcfe8u); return;
}
__attribute__((noinline)) void fn_005fcfe8(X86 *RECOMP_CTX c) {
    {   /* 005fcfe8 ADD ESP,0xc */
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
    c->eip = 0x5fcfe8u; recomp_jump(c, 0x5fcfebu); return;
}
__attribute__((noinline)) void fn_005fcfeb(X86 *RECOMP_CTX c) {
    {   /* 005fcfeb SUB ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    wr16(c->r[7], (uint16_t)((uint16_t)c->r[6]));  /* 005fcfed MOV word ptr [EDI],SI */
    c->eip = 0x5fcfedu; recomp_jump(c, 0x5fcff0u); return;
}
__attribute__((noinline)) void fn_005fcff0(X86 *RECOMP_CTX c) {
    {   /* 005fcff0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fcff1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fcff2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fcff3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fcff6 RET 0x8 */
}
__attribute__((noinline)) void fn_005fd000(X86 *RECOMP_CTX c) {
    {   /* 005fd000 SUB ESP,0x10 */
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
    {   /* 005fd003 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd004 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd005 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005fd006 MOV EDI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 005fd008 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd00e XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 005fd010 MOV dword ptr [ESP + 0x14],EBP */
    {   /* 005fd014 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd019u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x5fd014u; recomp_jump(c, 0x5fd019u); return;
}
__attribute__((noinline)) void fn_005fd019(X86 *RECOMP_CTX c) {
    {   /* 005fd019 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd01bu; recomp_jump(c, 0x5fd0bbu); return; }  /* 005fd01b JE 0x5fd0bb */
    c->eip = 0x5fd01bu; recomp_jump(c, 0x5fd021u); return;
}
__attribute__((noinline)) void fn_005fd021(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd021 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd027 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 005fd029 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 005fd02d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd02e CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd033u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x5fd02eu; recomp_jump(c, 0x5fd033u); return;
}
__attribute__((noinline)) void fn_005fd033(X86 *RECOMP_CTX c) {
    {   /* 005fd033 CMP dword ptr [ESP + 0x18],0x4b4f4c42 */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x4b4f4c42u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd03bu; recomp_jump(c, 0x5fd0a6u); return; }  /* 005fd03b JE 0x5fd0a6 */
    c->eip = 0x5fd03bu; recomp_jump(c, 0x5fd03du); return;
}
__attribute__((noinline)) void fn_005fd03d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 005fd03d MOV EAX,dword ptr [0xad7800] */
    c->r[6] = rd32((c->r[0] + 0x84u));  /* 005fd042 MOV ESI,dword ptr [EAX + 0x84] */
    {   /* 005fd048 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd04au; recomp_jump(c, 0x5fd087u); return; }  /* 005fd04a JE 0x5fd087 */
    c->eip = 0x5fd04au; recomp_jump(c, 0x5fd04cu); return;
}
__attribute__((noinline)) void fn_005fd04c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 005fd04c MOV ECX,dword ptr [ESI] */
    {   /* 005fd04e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd04f CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd054u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x5fd04fu; recomp_jump(c, 0x5fd054u); return;
}
__attribute__((noinline)) void fn_005fd054(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x5u));  /* 005fd054 MOV EDX,dword ptr [ESI + 0x5] */
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0x9u)));  /* 005fd057 MOVZX ECX,byte ptr [ESI + 0x9] */
    {   /* 005fd05b ADD ESP,0x4 */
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
    {   /* 005fd05e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 005fd05f MOV EDX,dword ptr [EAX] */
    {   /* 005fd061 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fd062 MOV ECX,EAX */
    {   /* 005fd064 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd06au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd064u; recomp_jump(c, 0x5fd06au); return;
}
__attribute__((noinline)) void fn_005fd06a(X86 *RECOMP_CTX c) {
    {   /* 005fd06a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 005fd06b MOV EAX,dword ptr [ESI] */
    {   /* 005fd06d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd06e PUSH 0x12d */
        uint32_t v_ = 0x12du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd073 PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd078 PUSH 0x9ef058 */
        uint32_t v_ = 0x9ef058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd07d CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd082u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fd07du; recomp_jump(c, 0x5fd082u); return;
}
__attribute__((noinline)) void fn_005fd082(X86 *RECOMP_CTX c) {
    {   /* 005fd082 ADD ESP,0x1c */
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
    c->eip = 0x5fd085u; recomp_jump(c, 0x5fd0a6u); return;  /* 005fd085 JMP 0x5fd0a6 */
}
__attribute__((noinline)) void fn_005fd087(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x80u)));  /* 005fd087 MOVZX ECX,byte ptr [EAX + 0x80] */
    {   /* 005fd08e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd08f PUSH 0x12d */
        uint32_t v_ = 0x12du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd094 PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd099 PUSH 0x9eeff8 */
        uint32_t v_ = 0x9eeff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd09e CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd0a3u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fd09eu; recomp_jump(c, 0x5fd0a3u); return;
}
__attribute__((noinline)) void fn_005fd0a3(X86 *RECOMP_CTX c) {
    {   /* 005fd0a3 ADD ESP,0x10 */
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
    c->eip = 0x5fd0a3u; recomp_jump(c, 0x5fd0a6u); return;
}
__attribute__((noinline)) void fn_005fd0a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd0a6 MOV ECX,dword ptr [0xad7800] */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 005fd0ac MOV EBP,dword ptr [ECX + 0x14] */
    {   /* 005fd0af PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 005fd0b1 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 005fd0b5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd0b6 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd0bbu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x5fd0b6u; recomp_jump(c, 0x5fd0bbu); return;
}
__attribute__((noinline)) void fn_005fd0bb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd0bb MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd0c1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 005fd0c3 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 005fd0c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd0c8 CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd0cdu);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x5fd0c8u; recomp_jump(c, 0x5fd0cdu); return;
}
__attribute__((noinline)) void fn_005fd0cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 005fd0cd MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 005fd0d0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[0]));  /* 005fd0d2 MOV byte ptr [ESP + 0xf],AL */
    if (c->eflags_zf) { c->eip = 0x5fd0d6u; recomp_jump(c, 0x5fd0f0u); return; }  /* 005fd0d6 JE 0x5fd0f0 */
    c->eip = 0x5fd0d6u; recomp_jump(c, 0x5fd0d8u); return;
}
__attribute__((noinline)) void fn_005fd0d8(X86 *RECOMP_CTX c) {
    {   /* 005fd0d8 CALL 0x55a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd0ddu);
        recomp_call(c, 0x55a1c0u);
    }
    c->eip = 0x5fd0d8u; recomp_jump(c, 0x5fd0ddu); return;
}
__attribute__((noinline)) void fn_005fd0dd(X86 *RECOMP_CTX c) {
    {   /* 005fd0dd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd0dfu; recomp_jump(c, 0x5fd0f0u); return; }  /* 005fd0df JE 0x5fd0f0 */
    c->eip = 0x5fd0dfu; recomp_jump(c, 0x5fd0e1u); return;
}
__attribute__((noinline)) void fn_005fd0e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 005fd0e1 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 005fd0e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 005fd0e5 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd0eb CALL 0x458270 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd0f0u);
        recomp_call(c, 0x458270u);
    }
    c->eip = 0x5fd0ebu; recomp_jump(c, 0x5fd0f0u); return;
}
__attribute__((noinline)) void fn_005fd0f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005fd0f0 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005fd0f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fd0f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 005fd0f7 MOV EBX,dword ptr [ESP + 0x2c] */
    wr32((c->r[7] + 0x8u), (uint32_t)(0x0u));  /* 005fd0fb MOV dword ptr [EDI + 0x8],0x0 */
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 005fd102 MOV byte ptr [ESP + 0x12],0x0 */
    if (c->eflags_zf) { c->eip = 0x5fd107u; recomp_jump(c, 0x5fd22eu); return; }  /* 005fd107 JE 0x5fd22e */
    c->eip = 0x5fd107u; recomp_jump(c, 0x5fd10du); return;
}
__attribute__((noinline)) void fn_005fd10d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 005fd10d MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 005fd111 TEST ESI,0x20000 */
        uint32_t r_ = (c->r[6] & 0x20000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd117u; recomp_jump(c, 0x5fd1b9u); return; }  /* 005fd117 JE 0x5fd1b9 */
    c->eip = 0x5fd117u; recomp_jump(c, 0x5fd11du); return;
}
__attribute__((noinline)) void fn_005fd11d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005fd11d MOV ECX,dword ptr [0xad76b4] */
    {   /* 005fd123 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd124 CALL 0x4430c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd129u);
        recomp_call(c, 0x4430c0u);
    }
    c->eip = 0x5fd124u; recomp_jump(c, 0x5fd129u); return;
}
__attribute__((noinline)) void fn_005fd129(X86 *RECOMP_CTX c) {
    {   /* 005fd129 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd12bu; recomp_jump(c, 0x5fd1b5u); return; }  /* 005fd12b JE 0x5fd1b5 */
    c->eip = 0x5fd12bu; recomp_jump(c, 0x5fd131u); return;
}
__attribute__((noinline)) void fn_005fd131(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd131 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd137 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 005fd139 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 005fd13d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd13e CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd143u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x5fd13eu; recomp_jump(c, 0x5fd143u); return;
}
__attribute__((noinline)) void fn_005fd143(X86 *RECOMP_CTX c) {
    {   /* 005fd143 TEST ESI,0x10000 */
        uint32_t r_ = (c->r[6] & 0x10000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd149u; recomp_jump(c, 0x5fd1acu); return; }  /* 005fd149 JNE 0x5fd1ac */
    c->eip = 0x5fd149u; recomp_jump(c, 0x5fd14bu); return;
}
__attribute__((noinline)) void fn_005fd14b(X86 *RECOMP_CTX c) {
    {   /* 005fd14b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd14d PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd152 PUSH 0xab1ba0 */
        uint32_t v_ = 0xab1ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd157 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd159 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd15a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd15fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fd15au; recomp_jump(c, 0x5fd15fu); return;
}
__attribute__((noinline)) void fn_005fd15f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fd15f MOV ESI,EAX */
    {   /* 005fd161 ADD ESP,0x14 */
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
    {   /* 005fd164 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd166u; recomp_jump(c, 0x5fd178u); return; }  /* 005fd166 JNE 0x5fd178 */
    c->eip = 0x5fd166u; recomp_jump(c, 0x5fd168u); return;
}
__attribute__((noinline)) void fn_005fd168(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8f14u);  /* 005fd168 MOV ECX,dword ptr [0xad8f14] */
    c->r[0] = rd32(c->r[1]);  /* 005fd16e MOV EAX,dword ptr [ECX] */
    {   /* 005fd170 PUSH 0x9f1058 */
        uint32_t v_ = 0x9f1058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd175 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd178u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd175u; recomp_jump(c, 0x5fd178u); return;
}
__attribute__((noinline)) void fn_005fd178(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005fd178 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005fd17c MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 005fd180 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 005fd181 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd187 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd188 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd189 CALL 0x45dc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd18eu);
        recomp_call(c, 0x45dc40u);
    }
    c->eip = 0x5fd189u; recomp_jump(c, 0x5fd18eu); return;
}
__attribute__((noinline)) void fn_005fd18e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fd18e MOV ESI,EAX */
    c->r[0] = rd32(c->r[6]);  /* 005fd190 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fd192 MOV ECX,ESI */
    {   /* 005fd194 CALL dword ptr [EAX + 0xe4] */
        uint32_t t_ = rd32((c->r[0] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd19au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd194u; recomp_jump(c, 0x5fd19au); return;
}
__attribute__((noinline)) void fn_005fd19a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 005fd19a MOV dword ptr [EDI + 0x8],ESI */
    {   /* 005fd19d CMP dword ptr [ESI + 0x18],-0x1 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd1a1u; recomp_jump(c, 0x5fd1eeu); return; }  /* 005fd1a1 JNE 0x5fd1ee */
    c->eip = 0x5fd1a1u; recomp_jump(c, 0x5fd1a3u); return;
}
__attribute__((noinline)) void fn_005fd1a3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fd1a3 MOV ECX,ESI */
    {   /* 005fd1a5 CALL 0x55ac50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd1aau);
        recomp_call(c, 0x55ac50u);
    }
    c->eip = 0x5fd1a5u; recomp_jump(c, 0x5fd1aau); return;
}
__attribute__((noinline)) void fn_005fd1aa(X86 *RECOMP_CTX c) {
    c->eip = 0x5fd1aau; recomp_jump(c, 0x5fd1eeu); return;  /* 005fd1aa JMP 0x5fd1ee */
}
__attribute__((noinline)) void fn_005fd1ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005fd1ac MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[1]));  /* 005fd1b0 MOV dword ptr [EDI + 0x8],ECX */
    c->eip = 0x5fd1b3u; recomp_jump(c, 0x5fd1eeu); return;  /* 005fd1b3 JMP 0x5fd1ee */
}
__attribute__((noinline)) void fn_005fd1b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005fd1b5 MOV EAX,dword ptr [ESP + 0x14] */
    c->eip = 0x5fd1b5u; recomp_jump(c, 0x5fd1b9u); return;
}
__attribute__((noinline)) void fn_005fd1b9(X86 *RECOMP_CTX c) {
    {   /* 005fd1b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd1bb PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd1c0 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd1c5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd1c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd1c8 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd1cdu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x5fd1c8u; recomp_jump(c, 0x5fd1cdu); return;
}
__attribute__((noinline)) void fn_005fd1cd(X86 *RECOMP_CTX c) {
    {   /* 005fd1cd ADD ESP,0x4 */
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
    {   /* 005fd1d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd1d1 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd1d6u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fd1d1u; recomp_jump(c, 0x5fd1d6u); return;
}
__attribute__((noinline)) void fn_005fd1d6(X86 *RECOMP_CTX c) {
    {   /* 005fd1d6 ADD ESP,0x14 */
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
    {   /* 005fd1d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 005fd1db MOV dword ptr [EDI + 0x8],EAX */
    if (c->eflags_zf) { c->eip = 0x5fd1deu; recomp_jump(c, 0x5fd1e9u); return; }  /* 005fd1de JE 0x5fd1e9 */
    c->eip = 0x5fd1deu; recomp_jump(c, 0x5fd1e0u); return;
}
__attribute__((noinline)) void fn_005fd1e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fd1e0 MOV ECX,EAX */
    {   /* 005fd1e2 CALL 0x55ac50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd1e7u);
        recomp_call(c, 0x55ac50u);
    }
    c->eip = 0x5fd1e2u; recomp_jump(c, 0x5fd1e7u); return;
}
__attribute__((noinline)) void fn_005fd1e7(X86 *RECOMP_CTX c) {
    c->eip = 0x5fd1e7u; recomp_jump(c, 0x5fd1eeu); return;  /* 005fd1e7 JMP 0x5fd1ee */
}
__attribute__((noinline)) void fn_005fd1e9(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 005fd1e9 MOV byte ptr [ESP + 0x12],0x1 */
    c->eip = 0x5fd1e9u; recomp_jump(c, 0x5fd1eeu); return;
}
__attribute__((noinline)) void fn_005fd1ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd1ee MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd1f4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0x4u);  /* 005fd1f6 LEA ESI,dword ptr [EDI + 0x4] */
    {   /* 005fd1f9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd1fa CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd1ffu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x5fd1fau; recomp_jump(c, 0x5fd1ffu); return;
}
__attribute__((noinline)) void fn_005fd1ff(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 005fd1ff MOV AL,byte ptr [ESP + 0x12] */
    {   /* 005fd203 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd205u; recomp_jump(c, 0x5fd26du); return; }  /* 005fd205 JE 0x5fd26d */
    c->eip = 0x5fd205u; recomp_jump(c, 0x5fd207u); return;
}
__attribute__((noinline)) void fn_005fd207(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005fd207 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005fd20b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 005fd20d MOV EAX,dword ptr [EBX + 0xc] */
    if (c->eflags_zf) { c->eip = 0x5fd210u; recomp_jump(c, 0x5fd24eu); return; }  /* 005fd210 JE 0x5fd24e */
    c->eip = 0x5fd210u; recomp_jump(c, 0x5fd212u); return;
}
__attribute__((noinline)) void fn_005fd212(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fd212 MOV EDX,dword ptr [EBX] */
    {   /* 005fd214 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd215 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fd216 MOV ECX,EBX */
    {   /* 005fd218 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd21eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd218u; recomp_jump(c, 0x5fd21eu); return;
}
__attribute__((noinline)) void fn_005fd21e(X86 *RECOMP_CTX c) {
    {   /* 005fd21e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd21f PUSH 0xa2c228 */
        uint32_t v_ = 0xa2c228u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd224 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd229u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fd224u; recomp_jump(c, 0x5fd229u); return;
}
__attribute__((noinline)) void fn_005fd229(X86 *RECOMP_CTX c) {
    {   /* 005fd229 ADD ESP,0x10 */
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
    c->eip = 0x5fd22cu; recomp_jump(c, 0x5fd267u); return;  /* 005fd22c JMP 0x5fd267 */
}
__attribute__((noinline)) void fn_005fd22e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 005fd22e MOV AL,byte ptr [ESP + 0x13] */
    {   /* 005fd232 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd234u; recomp_jump(c, 0x5fd26du); return; }  /* 005fd234 JE 0x5fd26d */
    c->eip = 0x5fd234u; recomp_jump(c, 0x5fd236u); return;
}
__attribute__((noinline)) void fn_005fd236(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd236 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd23c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd23e CALL 0x44cd90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd243u);
        recomp_call(c, 0x44cd90u);
    }
    c->eip = 0x5fd23eu; recomp_jump(c, 0x5fd243u); return;
}
__attribute__((noinline)) void fn_005fd243(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x4u);  /* 005fd243 LEA ESI,dword ptr [EDI + 0x4] */
    wr32(c->r[6], (uint32_t)(0x0u));  /* 005fd246 MOV dword ptr [ESI],0x0 */
    c->eip = 0x5fd24cu; recomp_jump(c, 0x5fd207u); return;  /* 005fd24c JMP 0x5fd207 */
}
__attribute__((noinline)) void fn_005fd24e(X86 *RECOMP_CTX c) {
    {   /* 005fd24e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[3]);  /* 005fd24f MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fd251 MOV ECX,EBX */
    {   /* 005fd253 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd259u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd253u; recomp_jump(c, 0x5fd259u); return;
}
__attribute__((noinline)) void fn_005fd259(X86 *RECOMP_CTX c) {
    {   /* 005fd259 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd25a PUSH 0xa2c1d0 */
        uint32_t v_ = 0xa2c1d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd25f CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd264u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fd25fu; recomp_jump(c, 0x5fd264u); return;
}
__attribute__((noinline)) void fn_005fd264(X86 *RECOMP_CTX c) {
    {   /* 005fd264 ADD ESP,0xc */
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
    c->eip = 0x5fd264u; recomp_jump(c, 0x5fd267u); return;
}
__attribute__((noinline)) void fn_005fd267(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xffffffffu));  /* 005fd267 MOV dword ptr [ESI],0xffffffff */
    c->eip = 0x5fd267u; recomp_jump(c, 0x5fd26du); return;
}
__attribute__((noinline)) void fn_005fd26d(X86 *RECOMP_CTX c) {
    {   /* 005fd26d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xcu);  /* 005fd26f LEA ECX,dword ptr [EDI + 0xc] */
    {   /* 005fd272 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 005fd273 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd279 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd27eu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x5fd279u; recomp_jump(c, 0x5fd27eu); return;
}
__attribute__((noinline)) void fn_005fd27e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd27e MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd284 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd286 ADD EDI,0x10 */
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
    {   /* 005fd289 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd28a CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd28fu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x5fd28au; recomp_jump(c, 0x5fd28fu); return;
}
__attribute__((noinline)) void fn_005fd28f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd28f MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd295 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd29au);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x5fd295u; recomp_jump(c, 0x5fd29au); return;
}
__attribute__((noinline)) void fn_005fd29a(X86 *RECOMP_CTX c) {
    {   /* 005fd29a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fd29c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x5fd29du; recomp_jump(c, 0x5fd3b5u); return; }  /* 005fd29d JE 0x5fd3b5 */
    c->eip = 0x5fd29du; recomp_jump(c, 0x5fd2a3u); return;
}
__attribute__((noinline)) void fn_005fd2a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fd2a3 MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[1] + 0x84u));  /* 005fd2a9 MOV EDI,dword ptr [ECX + 0x84] */
    {   /* 005fd2af TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 005fd2b1 MOV ESI,dword ptr [ECX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x5fd2b4u; recomp_jump(c, 0x5fd356u); return; }  /* 005fd2b4 JE 0x5fd356 */
    c->eip = 0x5fd2b4u; recomp_jump(c, 0x5fd2bau); return;
}
__attribute__((noinline)) void fn_005fd2ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fd2ba MOV EDX,dword ptr [EDI] */
    {   /* 005fd2bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd2bd CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd2c2u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x5fd2bdu; recomp_jump(c, 0x5fd2c2u); return;
}
__attribute__((noinline)) void fn_005fd2c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fd2c2 MOV ECX,EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 005fd2c4 MOVZX EAX,word ptr [ESP + 0x18] */
    {   /* 005fd2c9 ADD EAX,EBP */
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
    {   /* 005fd2cb ADD ESP,0x4 */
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
    {   /* 005fd2ce CMP ESI,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x5fd2d0u; recomp_jump(c, 0x5fd311u); return; }  /* 005fd2d0 JBE 0x5fd311 */
    c->eip = 0x5fd2d0u; recomp_jump(c, 0x5fd2d2u); return;
}
__attribute__((noinline)) void fn_005fd2d2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x5u));  /* 005fd2d2 MOV EDX,dword ptr [EDI + 0x5] */
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 005fd2d5 MOVZX EAX,byte ptr [EDI + 0x9] */
    {   /* 005fd2d9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[1]);  /* 005fd2da MOV EDX,dword ptr [ECX] */
    {   /* 005fd2dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd2dd CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd2e3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd2ddu; recomp_jump(c, 0x5fd2e3u); return;
}
__attribute__((noinline)) void fn_005fd2e3(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 005fd2e3 MOVZX ECX,word ptr [ESP + 0x1c] */
    {   /* 005fd2e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 005fd2e9 MOV EAX,dword ptr [EDI] */
    {   /* 005fd2eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd2ec PUSH 0x17b */
        uint32_t v_ = 0x17bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd2f1 SUB ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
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
    {   /* 005fd2f3 PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd2f8 SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 005fd2fa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd2fb PUSH 0x9eef38 */
        uint32_t v_ = 0x9eef38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd300 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd305u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fd300u; recomp_jump(c, 0x5fd305u); return;
}
__attribute__((noinline)) void fn_005fd305(X86 *RECOMP_CTX c) {
    {   /* 005fd305 ADD ESP,0x20 */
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
    {   /* 005fd308 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd309 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd30a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fd30b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fd30e RET 0xc */
}
__attribute__((noinline)) void fn_005fd311(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x5fd311u; recomp_jump(c, 0x5fd3b5u); return; }  /* 005fd311 JAE 0x5fd3b5 */
    c->eip = 0x5fd311u; recomp_jump(c, 0x5fd317u); return;
}
__attribute__((noinline)) void fn_005fd317(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x5u));  /* 005fd317 MOV EDX,dword ptr [EDI + 0x5] */
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 005fd31a MOVZX EAX,byte ptr [EDI + 0x9] */
    {   /* 005fd31e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[1]);  /* 005fd31f MOV EDX,dword ptr [ECX] */
    {   /* 005fd321 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd322 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd328u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd322u; recomp_jump(c, 0x5fd328u); return;
}
__attribute__((noinline)) void fn_005fd328(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 005fd328 MOVZX ECX,word ptr [ESP + 0x1c] */
    {   /* 005fd32d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 005fd32e MOV EAX,dword ptr [EDI] */
    {   /* 005fd330 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd331 PUSH 0x17b */
        uint32_t v_ = 0x17bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd336 SUB ECX,ESI */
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
    {   /* 005fd338 PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd33d ADD ECX,EBP */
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
    {   /* 005fd33f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd340 PUSH 0x9eeeb8 */
        uint32_t v_ = 0x9eeeb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd345 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd34au);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fd345u; recomp_jump(c, 0x5fd34au); return;
}
__attribute__((noinline)) void fn_005fd34a(X86 *RECOMP_CTX c) {
    {   /* 005fd34a ADD ESP,0x20 */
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
    {   /* 005fd34d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd34e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd34f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fd350 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fd353 RET 0xc */
}
__attribute__((noinline)) void fn_005fd356(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 005fd356 MOVZX EAX,word ptr [ESP + 0x14] */
    c->r[2] = (c->r[0] + c->r[5]);  /* 005fd35b LEA EDX,dword ptr [EAX + EBP*0x1] */
    {   /* 005fd35e CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x5fd360u; recomp_jump(c, 0x5fd38fu); return; }  /* 005fd360 JBE 0x5fd38f */
    c->eip = 0x5fd360u; recomp_jump(c, 0x5fd362u); return;
}
__attribute__((noinline)) void fn_005fd362(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 005fd362 MOVZX EDX,byte ptr [ECX + 0x80] */
    {   /* 005fd369 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd36a PUSH 0x17b */
        uint32_t v_ = 0x17bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd36f SUB ESI,EAX */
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
    {   /* 005fd371 PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd376 SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 005fd378 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd379 PUSH 0x9eee60 */
        uint32_t v_ = 0x9eee60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd37e CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd383u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fd37eu; recomp_jump(c, 0x5fd383u); return;
}
__attribute__((noinline)) void fn_005fd383(X86 *RECOMP_CTX c) {
    {   /* 005fd383 ADD ESP,0x14 */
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
    {   /* 005fd386 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd387 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd388 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fd389 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fd38c RET 0xc */
}
__attribute__((noinline)) void fn_005fd38f(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x5fd38fu; recomp_jump(c, 0x5fd3b5u); return; }  /* 005fd38f JAE 0x5fd3b5 */
    c->eip = 0x5fd38fu; recomp_jump(c, 0x5fd391u); return;
}
__attribute__((noinline)) void fn_005fd391(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 005fd391 MOVZX ECX,byte ptr [ECX + 0x80] */
    {   /* 005fd398 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd399 PUSH 0x17b */
        uint32_t v_ = 0x17bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd39e SUB EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    {   /* 005fd3a0 PUSH 0xa2c1a0 */
        uint32_t v_ = 0xa2c1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3a5 ADD EAX,EBP */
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
    {   /* 005fd3a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3a8 PUSH 0x9eee08 */
        uint32_t v_ = 0x9eee08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3ad CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd3b2u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5fd3adu; recomp_jump(c, 0x5fd3b2u); return;
}
__attribute__((noinline)) void fn_005fd3b2(X86 *RECOMP_CTX c) {
    {   /* 005fd3b2 ADD ESP,0x14 */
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
    c->eip = 0x5fd3b2u; recomp_jump(c, 0x5fd3b5u); return;
}
__attribute__((noinline)) void fn_005fd3b5(X86 *RECOMP_CTX c) {
    {   /* 005fd3b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd3b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd3b7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fd3b8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fd3bb RET 0xc */
}
__attribute__((noinline)) void fn_005fd3c0(X86 *RECOMP_CTX c) {
    {   /* 005fd3c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fd3c1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005fd3c3 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005fd3c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd3c8u; recomp_jump(c, 0x5fd43fu); return; }  /* 005fd3c8 JE 0x5fd43f */
    c->eip = 0x5fd3c8u; recomp_jump(c, 0x5fd3cau); return;
}
__attribute__((noinline)) void fn_005fd3ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005fd3ca MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005fd3ce TEST ECX,0x20000 */
        uint32_t r_ = (c->r[1] & 0x20000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd3d4u; recomp_jump(c, 0x5fd421u); return; }  /* 005fd3d4 JE 0x5fd421 */
    c->eip = 0x5fd3d4u; recomp_jump(c, 0x5fd3d6u); return;
}
__attribute__((noinline)) void fn_005fd3d6(X86 *RECOMP_CTX c) {
    {   /* 005fd3d6 TEST ECX,0x10000 */
        uint32_t r_ = (c->r[1] & 0x10000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd3dcu; recomp_jump(c, 0x5fd403u); return; }  /* 005fd3dc JE 0x5fd403 */
    c->eip = 0x5fd3dcu; recomp_jump(c, 0x5fd3deu); return;
}
__attribute__((noinline)) void fn_005fd3de(X86 *RECOMP_CTX c) {
    {   /* 005fd3de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3e0 PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3e5 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3ed CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd3f2u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x5fd3edu; recomp_jump(c, 0x5fd3f2u); return;
}
__attribute__((noinline)) void fn_005fd3f2(X86 *RECOMP_CTX c) {
    {   /* 005fd3f2 ADD ESP,0x4 */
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
    {   /* 005fd3f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd3f6 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd3fbu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fd3f6u; recomp_jump(c, 0x5fd3fbu); return;
}
__attribute__((noinline)) void fn_005fd3fb(X86 *RECOMP_CTX c) {
    {   /* 005fd3fb ADD ESP,0x14 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 005fd3fe MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x5fd401u; recomp_jump(c, 0x5fd421u); return;  /* 005fd401 JMP 0x5fd421 */
}
__attribute__((noinline)) void fn_005fd403(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 005fd403 MOV EAX,dword ptr [EAX + 0xc] */
    c->r[1] = rd32(0xad76b4u);  /* 005fd406 MOV ECX,dword ptr [0xad76b4] */
    {   /* 005fd40c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd40d CALL 0x4430c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd412u);
        recomp_call(c, 0x4430c0u);
    }
    c->eip = 0x5fd40du; recomp_jump(c, 0x5fd412u); return;
}
__attribute__((noinline)) void fn_005fd412(X86 *RECOMP_CTX c) {
    {   /* 005fd412 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd414u; recomp_jump(c, 0x5fd421u); return; }  /* 005fd414 JE 0x5fd421 */
    c->eip = 0x5fd414u; recomp_jump(c, 0x5fd416u); return;
}
__attribute__((noinline)) void fn_005fd416(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 005fd416 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 005fd419 MOV EAX,dword ptr [ECX] */
    {   /* 005fd41b CALL dword ptr [EAX + 0xe8] */
        uint32_t t_ = rd32((c->r[0] + 0xe8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd421u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd41bu; recomp_jump(c, 0x5fd421u); return;
}
__attribute__((noinline)) void fn_005fd421(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005fd421 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005fd424 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd426u; recomp_jump(c, 0x5fd43fu); return; }  /* 005fd426 JE 0x5fd43f */
    c->eip = 0x5fd426u; recomp_jump(c, 0x5fd428u); return;
}
__attribute__((noinline)) void fn_005fd428(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x18u));  /* 005fd428 MOV EAX,dword ptr [EAX + 0x18] */
    {   /* 005fd42b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd42c CALL 0x65e070 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd431u);
        recomp_call(c, 0x65e070u);
    }
    c->eip = 0x5fd42cu; recomp_jump(c, 0x5fd431u); return;
}
__attribute__((noinline)) void fn_005fd431(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005fd431 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005fd434 ADD ESP,0x4 */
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
    {   /* 005fd437 CMP ECX,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5fd439u; recomp_jump(c, 0x5fd43fu); return; }  /* 005fd439 JL 0x5fd43f */
    c->eip = 0x5fd439u; recomp_jump(c, 0x5fd43bu); return;
}
__attribute__((noinline)) void fn_005fd43b(X86 *RECOMP_CTX c) {
    {   /* 005fd43b DEC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 005fd43c MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x5fd43cu; recomp_jump(c, 0x5fd43fu); return;
}
__attribute__((noinline)) void fn_005fd43f(X86 *RECOMP_CTX c) {
    {   /* 005fd43f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fd440 RET 0xc */
}
__attribute__((noinline)) void fn_005fd450(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005fd450 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005fd454 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd455 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd457 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd45c PUSH 0xab1ba0 */
        uint32_t v_ = 0xab1ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd461 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd463 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fd464 MOV ESI,ECX */
    {   /* 005fd466 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd46bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fd466u; recomp_jump(c, 0x5fd46bu); return;
}
__attribute__((noinline)) void fn_005fd46b(X86 *RECOMP_CTX c) {
    {   /* 005fd46b ADD ESP,0x14 */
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
    {   /* 005fd46e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd470u; recomp_jump(c, 0x5fd495u); return; }  /* 005fd470 JE 0x5fd495 */
    c->eip = 0x5fd470u; recomp_jump(c, 0x5fd472u); return;
}
__attribute__((noinline)) void fn_005fd472(X86 *RECOMP_CTX c) {
    {   /* 005fd472 CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd478u; recomp_jump(c, 0x5fd495u); return; }  /* 005fd478 JE 0x5fd495 */
    c->eip = 0x5fd478u; recomp_jump(c, 0x5fd47au); return;
}
__attribute__((noinline)) void fn_005fd47a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 005fd47a MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 005fd47d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd47fu; recomp_jump(c, 0x5fd495u); return; }  /* 005fd47f JNE 0x5fd495 */
    c->eip = 0x5fd47fu; recomp_jump(c, 0x5fd481u); return;
}
__attribute__((noinline)) void fn_005fd481(X86 *RECOMP_CTX c) {
    {   /* 005fd481 CMP dword ptr [ESI + 0x4],-0x1 */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd485u; recomp_jump(c, 0x5fd495u); return; }  /* 005fd485 JNE 0x5fd495 */
    c->eip = 0x5fd485u; recomp_jump(c, 0x5fd487u); return;
}
__attribute__((noinline)) void fn_005fd487(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fd487 MOV ECX,EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 005fd489 MOV dword ptr [ESI + 0x4],0x0 */
    {   /* 005fd490 CALL 0x5ec210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd495u);
        recomp_call(c, 0x5ec210u);
    }
    c->eip = 0x5fd490u; recomp_jump(c, 0x5fd495u); return;
}
__attribute__((noinline)) void fn_005fd495(X86 *RECOMP_CTX c) {
    {   /* 005fd495 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fd496 RET 0xc */
}
__attribute__((noinline)) void fn_005fd4a0(X86 *RECOMP_CTX c) {
    {   /* 005fd4a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd4a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 005fd4a2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 005fd4a6 TEST EDI,0x20000 */
        uint32_t r_ = (c->r[7] & 0x20000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 005fd4ac MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x5fd4aeu; recomp_jump(c, 0x5fd4e8u); return; }  /* 005fd4ae JE 0x5fd4e8 */
    c->eip = 0x5fd4aeu; recomp_jump(c, 0x5fd4b0u); return;
}
__attribute__((noinline)) void fn_005fd4b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005fd4b0 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005fd4b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd4b5u; recomp_jump(c, 0x5fd4e8u); return; }  /* 005fd4b5 JE 0x5fd4e8 */
    c->eip = 0x5fd4b5u; recomp_jump(c, 0x5fd4b7u); return;
}
__attribute__((noinline)) void fn_005fd4b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 005fd4b7 MOV EAX,dword ptr [EAX + 0xc] */
    c->r[1] = rd32(0xad76b4u);  /* 005fd4ba MOV ECX,dword ptr [0xad76b4] */
    {   /* 005fd4c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd4c1 CALL 0x4430c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd4c6u);
        recomp_call(c, 0x4430c0u);
    }
    c->eip = 0x5fd4c1u; recomp_jump(c, 0x5fd4c6u); return;
}
__attribute__((noinline)) void fn_005fd4c6(X86 *RECOMP_CTX c) {
    {   /* 005fd4c6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd4c8u; recomp_jump(c, 0x5fd4e8u); return; }  /* 005fd4c8 JE 0x5fd4e8 */
    c->eip = 0x5fd4c8u; recomp_jump(c, 0x5fd4cau); return;
}
__attribute__((noinline)) void fn_005fd4ca(X86 *RECOMP_CTX c) {
    {   /* 005fd4ca TEST EDI,0x10000 */
        uint32_t r_ = (c->r[7] & 0x10000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd4d0u; recomp_jump(c, 0x5fd4e1u); return; }  /* 005fd4d0 JNE 0x5fd4e1 */
    c->eip = 0x5fd4d0u; recomp_jump(c, 0x5fd4d2u); return;
}
__attribute__((noinline)) void fn_005fd4d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005fd4d2 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(0xad7800u);  /* 005fd4d5 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fd4db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd4dc CALL 0x458270 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd4e1u);
        recomp_call(c, 0x458270u);
    }
    c->eip = 0x5fd4dcu; recomp_jump(c, 0x5fd4e1u); return;
}
__attribute__((noinline)) void fn_005fd4e1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 005fd4e1 MOV dword ptr [ESI + 0x8],0x0 */
    c->eip = 0x5fd4e1u; recomp_jump(c, 0x5fd4e8u); return;
}
__attribute__((noinline)) void fn_005fd4e8(X86 *RECOMP_CTX c) {
    {   /* 005fd4e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd4e9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fd4ea RET 0x8 */
}
__attribute__((noinline)) void fn_005fd4f0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa08980u));  /* 005fd4f0 FLD float ptr [0xa08980] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd4f6 RET */
}
__attribute__((noinline)) void fn_005fd500(X86 *RECOMP_CTX c) {
    {   /* 005fd500 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005fd501 MOV EAX,dword ptr [ESP + 0x8] */
    wr32(c->r[4], (uint32_t)(0x0u));  /* 005fd505 MOV dword ptr [ESP],0x0 */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 005fd50c MOV dword ptr [EAX],0x0 */
    {   /* 005fd512 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fd513 RET 0x4 */
}
__attribute__((noinline)) void fn_005fd520(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 005fd520 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 005fd524 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd526u; recomp_jump(c, 0x5fd52du); return; }  /* 005fd526 JE 0x5fd52d */
    c->eip = 0x5fd526u; recomp_jump(c, 0x5fd528u); return;
}
__attribute__((noinline)) void fn_005fd528(X86 *RECOMP_CTX c) {
    {   /* 005fd528 CALL 0x401060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd52du);
        recomp_call(c, 0x401060u);
    }
    c->eip = 0x5fd528u; recomp_jump(c, 0x5fd52du); return;
}
__attribute__((noinline)) void fn_005fd52d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fd52d RET 0x4 */
}
__attribute__((noinline)) void fn_005fd530(X86 *RECOMP_CTX c) {
    {   /* 005fd530 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fd535 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fd536 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa2bc9cu));  /* 005fd538 MOV dword ptr [ESI],0xa2bc9c */
    if (c->eflags_zf) { c->eip = 0x5fd53eu; recomp_jump(c, 0x5fd549u); return; }  /* 005fd53e JE 0x5fd549 */
    c->eip = 0x5fd53eu; recomp_jump(c, 0x5fd540u); return;
}
__attribute__((noinline)) void fn_005fd540(X86 *RECOMP_CTX c) {
    {   /* 005fd540 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd541 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd546u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fd541u; recomp_jump(c, 0x5fd546u); return;
}
__attribute__((noinline)) void fn_005fd546(X86 *RECOMP_CTX c) {
    {   /* 005fd546 ADD ESP,0x4 */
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
    c->eip = 0x5fd546u; recomp_jump(c, 0x5fd549u); return;
}
__attribute__((noinline)) void fn_005fd549(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005fd549 MOV EAX,ESI */
    {   /* 005fd54b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fd54c RET 0x4 */
}
__attribute__((noinline)) void fn_005fd550(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005fd550 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005fd554 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd555 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fd556 MOV ESI,ECX */
    {   /* 005fd558 CALL 0x721060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd55du);
        recomp_call(c, 0x721060u);
    }
    c->eip = 0x5fd558u; recomp_jump(c, 0x5fd55du); return;
}
__attribute__((noinline)) void fn_005fd55d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005fd55d MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->r[6], (uint32_t)(0xa2c2b4u));  /* 005fd561 MOV dword ptr [ESI],0xa2c2b4 */
    wr32((c->r[6] + 0x1e0u), (uint32_t)(0xa2c2a8u));  /* 005fd567 MOV dword ptr [ESI + 0x1e0],0xa2c2a8 */
    wr32((c->r[6] + 0x1f0u), (uint32_t)(0xa2c28cu));  /* 005fd571 MOV dword ptr [ESI + 0x1f0],0xa2c28c */
    wr32((c->r[6] + 0x3d0u), (uint32_t)(c->r[1]));  /* 005fd57b MOV dword ptr [ESI + 0x3d0],ECX */
    c->r[0] = c->r[6];  /* 005fd581 MOV EAX,ESI */
    {   /* 005fd583 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005fd584 RET 0x8 */
}
__attribute__((noinline)) void fn_005fd590(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb49de8u;  /* 005fd590 MOV EAX,0xb49de8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd595 RET */
}
__attribute__((noinline)) void fn_005fd5a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb0u;  /* 005fd5a0 MOV EAX,0xb0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd5a5 RET */
}
__attribute__((noinline)) void fn_005fd5b0(X86 *RECOMP_CTX c) {
    {   /* 005fd5b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fd5b1 MOV ESI,ECX */
    {   /* 005fd5b3 CALL 0x5fd5e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd5b8u);
        recomp_call(c, 0x5fd5e0u);
    }
    c->eip = 0x5fd5b3u; recomp_jump(c, 0x5fd5b8u); return;
}
__attribute__((noinline)) void fn_005fd5b8(X86 *RECOMP_CTX c) {
    {   /* 005fd5b8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd5bdu; recomp_jump(c, 0x5fd5d6u); return; }  /* 005fd5bd JE 0x5fd5d6 */
    c->eip = 0x5fd5bdu; recomp_jump(c, 0x5fd5bfu); return;
}
__attribute__((noinline)) void fn_005fd5bf(X86 *RECOMP_CTX c) {
    {   /* 005fd5bf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd5c1u; recomp_jump(c, 0x5fd5d6u); return; }  /* 005fd5c1 JE 0x5fd5d6 */
    c->eip = 0x5fd5c1u; recomp_jump(c, 0x5fd5c3u); return;
}
__attribute__((noinline)) void fn_005fd5c3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0xffffffffu)));  /* 005fd5c3 MOVZX EAX,byte ptr [ESI + -0x1] */
    c->r[1] = c->r[6];  /* 005fd5c7 MOV ECX,ESI */
    {   /* 005fd5c9 SUB ECX,EAX */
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
    {   /* 005fd5cb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 005fd5cc MOV ECX,0xaae940 */
    {   /* 005fd5d1 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd5d6u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x5fd5d1u; recomp_jump(c, 0x5fd5d6u); return;
}
__attribute__((noinline)) void fn_005fd5d6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005fd5d6 MOV EAX,ESI */
    {   /* 005fd5d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fd5d9 RET 0x4 */
}
__attribute__((noinline)) void fn_005fd5e0(X86 *RECOMP_CTX c) {
    c->eip = 0x5fd5e0u; recomp_jump(c, 0x71cfc0u); return;  /* 005fd5e0 JMP 0x71cfc0 */
}
__attribute__((noinline)) void fn_005fd5f0(X86 *RECOMP_CTX c) {
    {   /* 005fd5f0 SUB ESP,0x18 */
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
    {   /* 005fd5f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 005fd5f4 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 005fd5f8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd5f9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd5fa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd5fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd5fc XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fd5fe CALL 0x7575d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd603u);
        recomp_call(c, 0x7575d0u);
    }
    c->eip = 0x5fd5feu; recomp_jump(c, 0x5fd603u); return;
}
__attribute__((noinline)) void fn_005fd603(X86 *RECOMP_CTX c) {
    {   /* 005fd603 ADD ESP,0x4 */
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
    {   /* 005fd606 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd608u; recomp_jump(c, 0x5fd615u); return; }  /* 005fd608 JE 0x5fd615 */
    c->eip = 0x5fd608u; recomp_jump(c, 0x5fd60au); return;
}
__attribute__((noinline)) void fn_005fd60a(X86 *RECOMP_CTX c) {
    {   /* 005fd60a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd60b CALL 0x4d1b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd610u);
        recomp_call(c, 0x4d1b60u);
    }
    c->eip = 0x5fd60bu; recomp_jump(c, 0x5fd610u); return;
}
__attribute__((noinline)) void fn_005fd610(X86 *RECOMP_CTX c) {
    {   /* 005fd610 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 005fd613 MOV EDI,EAX */
    c->eip = 0x5fd613u; recomp_jump(c, 0x5fd615u); return;
}
__attribute__((noinline)) void fn_005fd615(X86 *RECOMP_CTX c) {
    {   /* 005fd615 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd617 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd61c PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd621 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd623 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd624 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd629u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fd624u; recomp_jump(c, 0x5fd629u); return;
}
__attribute__((noinline)) void fn_005fd629(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fd629 MOV ESI,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x18u))) & 0xffu);  /* 005fd62b MOV AL,byte ptr [EBX + 0x18] */
    {   /* 005fd62e ADD ESP,0x14 */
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
    {   /* 005fd631 CMP AL,0x2 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd633u; recomp_jump(c, 0x5fd6ccu); return; }  /* 005fd633 JNE 0x5fd6cc */
    c->eip = 0x5fd633u; recomp_jump(c, 0x5fd639u); return;
}
__attribute__((noinline)) void fn_005fd639(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x10u));  /* 005fd639 MOV EAX,dword ptr [EBX + 0x10] */
    {   /* 005fd63c ADD EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5fd63eu; recomp_jump(c, 0x5fd6ccu); return; }  /* 005fd63e JE 0x5fd6cc */
    c->eip = 0x5fd63eu; recomp_jump(c, 0x5fd644u); return;
}
__attribute__((noinline)) void fn_005fd644(X86 *RECOMP_CTX c) {
    {   /* 005fd644 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd646u; recomp_jump(c, 0x5fd838u); return; }  /* 005fd646 JE 0x5fd838 */
    c->eip = 0x5fd646u; recomp_jump(c, 0x5fd64cu); return;
}
__attribute__((noinline)) void fn_005fd64c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fd64c MOV EAX,dword ptr [ESI] */
    {   /* 005fd64e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fd650 MOV ECX,ESI */
    {   /* 005fd652 CALL dword ptr [EAX + 0x198] */
        uint32_t t_ = rd32((c->r[0] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd658u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd652u; recomp_jump(c, 0x5fd658u); return;
}
__attribute__((noinline)) void fn_005fd658(X86 *RECOMP_CTX c) {
    {   /* 005fd658 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd65au; recomp_jump(c, 0x5fd838u); return; }  /* 005fd65a JNE 0x5fd838 */
    c->eip = 0x5fd65au; recomp_jump(c, 0x5fd660u); return;
}
__attribute__((noinline)) void fn_005fd660(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fd660 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 005fd663 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd665u; recomp_jump(c, 0x5fd687u); return; }  /* 005fd665 JE 0x5fd687 */
    c->eip = 0x5fd665u; recomp_jump(c, 0x5fd667u); return;
}
__attribute__((noinline)) void fn_005fd667(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005fd667 MOV EDX,dword ptr [ECX] */
    {   /* 005fd669 CALL dword ptr [EDX + 0x2e0] */
        uint32_t t_ = rd32((c->r[2] + 0x2e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd66fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd669u; recomp_jump(c, 0x5fd66fu); return;
}
__attribute__((noinline)) void fn_005fd66f(X86 *RECOMP_CTX c) {
    {   /* 005fd66f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd671u; recomp_jump(c, 0x5fd687u); return; }  /* 005fd671 JE 0x5fd687 */
    c->eip = 0x5fd671u; recomp_jump(c, 0x5fd673u); return;
}
__attribute__((noinline)) void fn_005fd673(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fd673 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fd676 MOV EAX,dword ptr [ECX] */
    {   /* 005fd678 CALL dword ptr [EAX + 0x2e0] */
        uint32_t t_ = rd32((c->r[0] + 0x2e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd67eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd678u; recomp_jump(c, 0x5fd67eu); return;
}
__attribute__((noinline)) void fn_005fd67e(X86 *RECOMP_CTX c) {
    {   /* 005fd67e CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5fd681u; recomp_jump(c, 0x5fd838u); return; }  /* 005fd681 JNE 0x5fd838 */
    c->eip = 0x5fd681u; recomp_jump(c, 0x5fd687u); return;
}
__attribute__((noinline)) void fn_005fd687(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fd687 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fd689 MOV ECX,ESI */
    {   /* 005fd68b CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd691u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd68bu; recomp_jump(c, 0x5fd691u); return;
}
__attribute__((noinline)) void fn_005fd691(X86 *RECOMP_CTX c) {
    {   /* 005fd691 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x5fd694u; recomp_jump(c, 0x5fd6a5u); return; }  /* 005fd694 JE 0x5fd6a5 */
    c->eip = 0x5fd694u; recomp_jump(c, 0x5fd696u); return;
}
__attribute__((noinline)) void fn_005fd696(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fd696 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fd698 MOV ECX,ESI */
    {   /* 005fd69a CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd6a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd69au; recomp_jump(c, 0x5fd6a0u); return;
}
__attribute__((noinline)) void fn_005fd6a0(X86 *RECOMP_CTX c) {
    {   /* 005fd6a0 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd6a3u; recomp_jump(c, 0x5fd6ccu); return; }  /* 005fd6a3 JNE 0x5fd6cc */
    c->eip = 0x5fd6a3u; recomp_jump(c, 0x5fd6a5u); return;
}
__attribute__((noinline)) void fn_005fd6a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005fd6a5 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32((c->r[1] + 0x78u));  /* 005fd6a9 MOV EDI,dword ptr [ECX + 0x78] */
    {   /* 005fd6ac TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd6aeu; recomp_jump(c, 0x5fd838u); return; }  /* 005fd6ae JE 0x5fd838 */
    c->eip = 0x5fd6aeu; recomp_jump(c, 0x5fd6b4u); return;
}
__attribute__((noinline)) void fn_005fd6b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fd6b4 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fd6b6 MOV ECX,ESI */
    {   /* 005fd6b8 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd6beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd6b8u; recomp_jump(c, 0x5fd6beu); return;
}
__attribute__((noinline)) void fn_005fd6be(X86 *RECOMP_CTX c) {
    {   /* 005fd6be PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd6bf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd6c1 SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 005fd6c4 MOV ECX,ESP */
    {   /* 005fd6c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5fd6c7u; recomp_jump(c, 0x5fd81eu); return;  /* 005fd6c7 JMP 0x5fd81e */
}
__attribute__((noinline)) void fn_005fd6cc(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0x1cu));  /* 005fd6cc MOV EBP,dword ptr [EBX + 0x1c] */
    c->r[5] = shr32_f(c, c->r[5], 0x10u);  /* 005fd6cf SHR EBP,0x10 */
    {   /* 005fd6d2 CALL 0x5f7b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd6d7u);
        recomp_call(c, 0x5f7b50u);
    }
    c->eip = 0x5fd6d2u; recomp_jump(c, 0x5fd6d7u); return;
}
__attribute__((noinline)) void fn_005fd6d7(X86 *RECOMP_CTX c) {
    {   /* 005fd6d7 CMP EBP,EAX */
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
    if (c->eflags_zf) { c->eip = 0x5fd6d9u; recomp_jump(c, 0x5fd838u); return; }  /* 005fd6d9 JE 0x5fd838 */
    c->eip = 0x5fd6d9u; recomp_jump(c, 0x5fd6dfu); return;
}
__attribute__((noinline)) void fn_005fd6df(X86 *RECOMP_CTX c) {
    {   /* 005fd6df TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd6e1u; recomp_jump(c, 0x5fd6f5u); return; }  /* 005fd6e1 JE 0x5fd6f5 */
    c->eip = 0x5fd6e1u; recomp_jump(c, 0x5fd6e3u); return;
}
__attribute__((noinline)) void fn_005fd6e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005fd6e3 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005fd6e9 CMP EDI,dword ptr [ECX + 0x578] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[1] + 0x578u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd6efu; recomp_jump(c, 0x5fd838u); return; }  /* 005fd6ef JE 0x5fd838 */
    c->eip = 0x5fd6efu; recomp_jump(c, 0x5fd6f5u); return;
}
__attribute__((noinline)) void fn_005fd6f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 005fd6f5 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 005fd6f9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 005fd6fa LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 005fd6fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd6ff CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd704u);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x5fd6ffu; recomp_jump(c, 0x5fd704u); return;
}
__attribute__((noinline)) void fn_005fd704(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 005fd704 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 005fd708 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 005fd709 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 005fd70d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd70e CALL 0x4cd220 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd713u);
        recomp_call(c, 0x4cd220u);
    }
    c->eip = 0x5fd70eu; recomp_jump(c, 0x5fd713u); return;
}
__attribute__((noinline)) void fn_005fd713(X86 *RECOMP_CTX c) {
    {   /* 005fd713 ADD ESP,0x10 */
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
    {   /* 005fd716 CMP EBP,0x1 */
        uint32_t a_ = c->r[5], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd719u; recomp_jump(c, 0x5fd76bu); return; }  /* 005fd719 JNE 0x5fd76b */
    c->eip = 0x5fd719u; recomp_jump(c, 0x5fd71bu); return;
}
__attribute__((noinline)) void fn_005fd71b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 005fd71b MOV ESI,dword ptr [ESP + 0x2c] */
    c->r[0] = (c->r[4] + 0x1cu);  /* 005fd71f LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 005fd723 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 005fd724 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 005fd728 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fd729 MOV ECX,ESI */
    {   /* 005fd72b CALL 0x5fb850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd730u);
        recomp_call(c, 0x5fb850u);
    }
    c->eip = 0x5fd72bu; recomp_jump(c, 0x5fd730u); return;
}
__attribute__((noinline)) void fn_005fd730(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005fd730 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005fd733 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd735u; recomp_jump(c, 0x5fd838u); return; }  /* 005fd735 JE 0x5fd838 */
    c->eip = 0x5fd735u; recomp_jump(c, 0x5fd73bu); return;
}
__attribute__((noinline)) void fn_005fd73b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005fd73b MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005fd73f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd741 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd743 SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 005fd746 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 005fd748 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005fd74a MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 005fd74e MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005fd751 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 005fd755 MOV dword ptr [EDX + 0x8],ECX */
    {   /* 005fd758 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 005fd759 MOV ECX,0xae4c60 */
    {   /* 005fd75e CALL 0x662ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd763u);
        recomp_call(c, 0x662ac0u);
    }
    c->eip = 0x5fd75eu; recomp_jump(c, 0x5fd763u); return;
}
__attribute__((noinline)) void fn_005fd763(X86 *RECOMP_CTX c) {
    {   /* 005fd763 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd764 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd765 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fd766 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fd767 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd76a RET */
}
__attribute__((noinline)) void fn_005fd76b(X86 *RECOMP_CTX c) {
    {   /* 005fd76b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd76du; recomp_jump(c, 0x5fd838u); return; }  /* 005fd76d JE 0x5fd838 */
    c->eip = 0x5fd76du; recomp_jump(c, 0x5fd773u); return;
}
__attribute__((noinline)) void fn_005fd773(X86 *RECOMP_CTX c) {
    {   /* 005fd773 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd775u; recomp_jump(c, 0x5fd7d8u); return; }  /* 005fd775 JE 0x5fd7d8 */
    c->eip = 0x5fd775u; recomp_jump(c, 0x5fd777u); return;
}
__attribute__((noinline)) void fn_005fd777(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fd777 MOV ECX,ESI */
    {   /* 005fd779 CALL 0x5d5820 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd77eu);
        recomp_call(c, 0x5d5820u);
    }
    c->eip = 0x5fd779u; recomp_jump(c, 0x5fd77eu); return;
}
__attribute__((noinline)) void fn_005fd77e(X86 *RECOMP_CTX c) {
    {   /* 005fd77e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd780u; recomp_jump(c, 0x5fd838u); return; }  /* 005fd780 JNE 0x5fd838 */
    c->eip = 0x5fd780u; recomp_jump(c, 0x5fd786u); return;
}
__attribute__((noinline)) void fn_005fd786(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 005fd786 MOV EBX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32((c->r[3] + 0x78u));  /* 005fd78a MOV EDI,dword ptr [EBX + 0x78] */
    {   /* 005fd78d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd78fu; recomp_jump(c, 0x5fd7beu); return; }  /* 005fd78f JE 0x5fd7be */
    c->eip = 0x5fd78fu; recomp_jump(c, 0x5fd791u); return;
}
__attribute__((noinline)) void fn_005fd791(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fd791 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fd793 MOV ECX,ESI */
    {   /* 005fd795 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd79bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd795u; recomp_jump(c, 0x5fd79bu); return;
}
__attribute__((noinline)) void fn_005fd79b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005fd79b MOV EDX,dword ptr [EAX] */
    {   /* 005fd79d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd79e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd7a0 SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 005fd7a3 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 005fd7a5 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005fd7a7 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fd7aa MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 005fd7ad MOV dword ptr [ECX + 0x4],EDX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 005fd7b0 MOV dword ptr [ECX + 0x8],EAX */
    {   /* 005fd7b3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 005fd7b4 MOV ECX,0xae4c60 */
    {   /* 005fd7b9 CALL 0x662ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd7beu);
        recomp_call(c, 0x662ac0u);
    }
    c->eip = 0x5fd7b9u; recomp_jump(c, 0x5fd7beu); return;
}
__attribute__((noinline)) void fn_005fd7be(X86 *RECOMP_CTX c) {
    {   /* 005fd7be PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 005fd7bf LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 005fd7c3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 005fd7c4 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 005fd7c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fd7c9 MOV ECX,EBX */
    {   /* 005fd7cb CALL 0x5fa5e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd7d0u);
        recomp_call(c, 0x5fa5e0u);
    }
    c->eip = 0x5fd7cbu; recomp_jump(c, 0x5fd7d0u); return;
}
__attribute__((noinline)) void fn_005fd7d0(X86 *RECOMP_CTX c) {
    {   /* 005fd7d0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd7d1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd7d2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fd7d3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fd7d4 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd7d7 RET */
}
__attribute__((noinline)) void fn_005fd7d8(X86 *RECOMP_CTX c) {
    {   /* 005fd7d8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd7d9 CALL 0x4765a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd7deu);
        recomp_call(c, 0x4765a0u);
    }
    c->eip = 0x5fd7d9u; recomp_jump(c, 0x5fd7deu); return;
}
__attribute__((noinline)) void fn_005fd7de(X86 *RECOMP_CTX c) {
    {   /* 005fd7de ADD ESP,0x4 */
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
    {   /* 005fd7e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd7e3u; recomp_jump(c, 0x5fd7eau); return; }  /* 005fd7e3 JE 0x5fd7ea */
    c->eip = 0x5fd7e3u; recomp_jump(c, 0x5fd7e5u); return;
}
__attribute__((noinline)) void fn_005fd7e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 005fd7e5 MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x5fd7e8u; recomp_jump(c, 0x5fd7ecu); return;  /* 005fd7e8 JMP 0x5fd7ec */
}
__attribute__((noinline)) void fn_005fd7ea(X86 *RECOMP_CTX c) {
    {   /* 005fd7ea XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fd7eau; recomp_jump(c, 0x5fd7ecu); return;
}
__attribute__((noinline)) void fn_005fd7ec(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 005fd7ec MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 005fd7f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd7f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 005fd7f2 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 005fd7f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 005fd7f7 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 005fd7fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fd7fc MOV ECX,ESI */
    {   /* 005fd7fe CALL 0x5faf40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd803u);
        recomp_call(c, 0x5faf40u);
    }
    c->eip = 0x5fd7feu; recomp_jump(c, 0x5fd803u); return;
}
__attribute__((noinline)) void fn_005fd803(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x78u));  /* 005fd803 MOV ESI,dword ptr [ESI + 0x78] */
    {   /* 005fd806 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd808u; recomp_jump(c, 0x5fd838u); return; }  /* 005fd808 JE 0x5fd838 */
    c->eip = 0x5fd808u; recomp_jump(c, 0x5fd80au); return;
}
__attribute__((noinline)) void fn_005fd80a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fd80a MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005fd80c MOV ECX,EDI */
    {   /* 005fd80e CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd814u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd80eu; recomp_jump(c, 0x5fd814u); return;
}
__attribute__((noinline)) void fn_005fd814(X86 *RECOMP_CTX c) {
    {   /* 005fd814 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd816 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd818 SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 005fd81b MOV ECX,ESP */
    {   /* 005fd81d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5fd81du; recomp_jump(c, 0x5fd81eu); return;
}
__attribute__((noinline)) void fn_005fd81e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005fd81e MOV EDX,dword ptr [EAX] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 005fd820 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005fd822 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fd825 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 005fd828 MOV dword ptr [ECX + 0x4],EDX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 005fd82b MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = 0xae4c60u;  /* 005fd82e MOV ECX,0xae4c60 */
    {   /* 005fd833 CALL 0x662ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd838u);
        recomp_call(c, 0x662ac0u);
    }
    c->eip = 0x5fd833u; recomp_jump(c, 0x5fd838u); return;
}
__attribute__((noinline)) void fn_005fd838(X86 *RECOMP_CTX c) {
    {   /* 005fd838 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd839 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd83a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fd83b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fd83c ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd83f RET */
}
__attribute__((noinline)) void fn_005fd840(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1e0u));  /* 005fd840 MOV EAX,dword ptr [ECX + 0x1e0] */
    {   /* 005fd846 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd848u; recomp_jump(c, 0x5fd872u); return; }  /* 005fd848 JE 0x5fd872 */
    c->eip = 0x5fd848u; recomp_jump(c, 0x5fd84au); return;
}
__attribute__((noinline)) void fn_005fd84a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 005fd84a MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 005fd84d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd84fu; recomp_jump(c, 0x5fd872u); return; }  /* 005fd84f JNE 0x5fd872 */
    c->eip = 0x5fd84fu; recomp_jump(c, 0x5fd851u); return;
}
__attribute__((noinline)) void fn_005fd851(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 005fd851 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0x5u);  /* 005fd854 SHR ECX,0x5 */
    {   /* 005fd857 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fd85au; recomp_jump(c, 0x5fd872u); return; }  /* 005fd85a JNE 0x5fd872 */
    c->eip = 0x5fd85au; recomp_jump(c, 0x5fd85cu); return;
}
__attribute__((noinline)) void fn_005fd85c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 005fd85c MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = (c->r[1] + 0x10u);  /* 005fd860 LEA EDX,dword ptr [ECX + 0x10] */
    {   /* 005fd863 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd864 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[1] + 0x28u));  /* 005fd865 MOV ECX,dword ptr [ECX + 0x28] */
    {   /* 005fd868 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd869 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd86a CALL 0x5fd5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd86fu);
        recomp_call(c, 0x5fd5f0u);
    }
    c->eip = 0x5fd86au; recomp_jump(c, 0x5fd86fu); return;
}
__attribute__((noinline)) void fn_005fd86f(X86 *RECOMP_CTX c) {
    {   /* 005fd86f ADD ESP,0x10 */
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
    c->eip = 0x5fd86fu; recomp_jump(c, 0x5fd872u); return;
}
__attribute__((noinline)) void fn_005fd872(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fd872 RET 0x4 */
}
__attribute__((noinline)) void fn_005fd880(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae4088u;  /* 005fd880 MOV EAX,0xae4088 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd885 RET */
}
__attribute__((noinline)) void fn_005fd890(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa2c354u));  /* 005fd890 MOV dword ptr [ECX],0xa2c354 */
    c->eip = 0x5fd896u; recomp_jump(c, 0x725190u); return;  /* 005fd896 JMP 0x725190 */
}
__attribute__((noinline)) void fn_005fd8a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005fd8a0 MOV EAX,dword ptr FS:[0x0] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 005fd8a6 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 005fd8aa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fd8ac PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd8ae PUSH 0x98432b */
        uint32_t v_ = 0x98432bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd8b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005fd8b4 MOV dword ptr FS:[0x0],ESP */
    {   /* 005fd8bb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd8bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd8bdu; recomp_jump(c, 0x5fd94eu); return; }  /* 005fd8bd JE 0x5fd94e */
    c->eip = 0x5fd8bdu; recomp_jump(c, 0x5fd8c3u); return;
}
__attribute__((noinline)) void fn_005fd8c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005fd8c3 MOV EAX,dword ptr [ECX] */
    {   /* 005fd8c5 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd8cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd8c5u; recomp_jump(c, 0x5fd8cbu); return;
}
__attribute__((noinline)) void fn_005fd8cb(X86 *RECOMP_CTX c) {
    {   /* 005fd8cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd8cdu; recomp_jump(c, 0x5fd94eu); return; }  /* 005fd8cd JE 0x5fd94e */
    c->eip = 0x5fd8cdu; recomp_jump(c, 0x5fd8cfu); return;
}
__attribute__((noinline)) void fn_005fd8cf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005fd8cf MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 005fd8d1 MOV ECX,EAX */
    {   /* 005fd8d3 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd8d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd8d3u; recomp_jump(c, 0x5fd8d6u); return;
}
__attribute__((noinline)) void fn_005fd8d6(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fd8d6 MOV EDI,EAX */
    {   /* 005fd8d8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd8dau; recomp_jump(c, 0x5fd94eu); return; }  /* 005fd8da JE 0x5fd94e */
    c->eip = 0x5fd8dau; recomp_jump(c, 0x5fd8dcu); return;
}
__attribute__((noinline)) void fn_005fd8dc(X86 *RECOMP_CTX c) {
    {   /* 005fd8dc PUSH 0xae4088 */
        uint32_t v_ = 0xae4088u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fd8e1 MOV ECX,EDI */
    {   /* 005fd8e3 CALL 0x6f2120 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd8e8u);
        recomp_call(c, 0x6f2120u);
    }
    c->eip = 0x5fd8e3u; recomp_jump(c, 0x5fd8e8u); return;
}
__attribute__((noinline)) void fn_005fd8e8(X86 *RECOMP_CTX c) {
    {   /* 005fd8e8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd8eau; recomp_jump(c, 0x5fd905u); return; }  /* 005fd8ea JE 0x5fd905 */
    c->eip = 0x5fd8eau; recomp_jump(c, 0x5fd8ecu); return;
}
__attribute__((noinline)) void fn_005fd8ec(X86 *RECOMP_CTX c) {
    {   /* 005fd8ec OR byte ptr [EAX + 0x8],0x8 */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t r_ = (rd8(ad_) | 0x8u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + 0x3cu), (uint8_t)(0x1u));  /* 005fd8f0 MOV byte ptr [EAX + 0x3c],0x1 */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005fd8f4 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fd8f8 MOV dword ptr FS:[0x0],ECX */
    {   /* 005fd8ff POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fd900 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd901 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd904 RET */
}
__attribute__((noinline)) void fn_005fd905(X86 *RECOMP_CTX c) {
    {   /* 005fd905 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd907 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd90cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fd907u; recomp_jump(c, 0x5fd90cu); return;
}
__attribute__((noinline)) void fn_005fd90c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fd90c MOV ESI,EAX */
    {   /* 005fd90e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 005fd911 MOV dword ptr [ESP + 0x18],ESI */
    {   /* 005fd915 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 005fd917 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x5fd91fu; recomp_jump(c, 0x5fd934u); return; }  /* 005fd91f JE 0x5fd934 */
    c->eip = 0x5fd91fu; recomp_jump(c, 0x5fd921u); return;
}
__attribute__((noinline)) void fn_005fd921(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fd921 MOV ECX,ESI */
    {   /* 005fd923 CALL 0x7250b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd928u);
        recomp_call(c, 0x7250b0u);
    }
    c->eip = 0x5fd923u; recomp_jump(c, 0x5fd928u); return;
}
__attribute__((noinline)) void fn_005fd928(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa2c354u));  /* 005fd928 MOV dword ptr [ESI],0xa2c354 */
    wr8((c->r[6] + 0x3cu), (uint8_t)(0x0u));  /* 005fd92e MOV byte ptr [ESI + 0x3c],0x0 */
    c->eip = 0x5fd932u; recomp_jump(c, 0x5fd936u); return;  /* 005fd932 JMP 0x5fd936 */
}
__attribute__((noinline)) void fn_005fd934(X86 *RECOMP_CTX c) {
    {   /* 005fd934 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fd934u; recomp_jump(c, 0x5fd936u); return;
}
__attribute__((noinline)) void fn_005fd936(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fd936 MOV EAX,dword ptr [ESI] */
    {   /* 005fd938 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fd939 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 005fd93b MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 005fd943 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd946u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd943u; recomp_jump(c, 0x5fd946u); return;
}
__attribute__((noinline)) void fn_005fd946(X86 *RECOMP_CTX c) {
    {   /* 005fd946 OR byte ptr [ESI + 0x8],0x8 */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t r_ = (rd8(ad_) | 0x8u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x3cu), (uint8_t)(0x1u));  /* 005fd94a MOV byte ptr [ESI + 0x3c],0x1 */
    c->eip = 0x5fd94au; recomp_jump(c, 0x5fd94eu); return;
}
__attribute__((noinline)) void fn_005fd94e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005fd94e MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005fd952 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fd953 MOV dword ptr FS:[0x0],ECX */
    {   /* 005fd95a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fd95b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd95e RET */
}
__attribute__((noinline)) void fn_005fd960(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 005fd960 MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 005fd963 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd965u; recomp_jump(c, 0x5fd974u); return; }  /* 005fd965 JE 0x5fd974 */
    c->eip = 0x5fd965u; recomp_jump(c, 0x5fd967u); return;
}
__attribute__((noinline)) void fn_005fd967(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fd967 MOV ECX,EAX */
    c->r[0] = rd32(c->r[1]);  /* 005fd969 MOV EAX,dword ptr [ECX] */
    {   /* 005fd96b CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd96eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd96bu; recomp_jump(c, 0x5fd96eu); return;
}
__attribute__((noinline)) void fn_005fd96e(X86 *RECOMP_CTX c) {
    {   /* 005fd96e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005fd970 SETNE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd973 RET */
}
__attribute__((noinline)) void fn_005fd974(X86 *RECOMP_CTX c) {
    {   /* 005fd974 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fd976 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005fd978 SETNE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fd97b RET */
}
__attribute__((noinline)) void fn_005fd980(X86 *RECOMP_CTX c) {
    {   /* 005fd980 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fd981 MOV ESI,ECX */
    {   /* 005fd983 CALL 0x5fd890 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd988u);
        recomp_call(c, 0x5fd890u);
    }
    c->eip = 0x5fd983u; recomp_jump(c, 0x5fd988u); return;
}
__attribute__((noinline)) void fn_005fd988(X86 *RECOMP_CTX c) {
    {   /* 005fd988 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd98du; recomp_jump(c, 0x5fd998u); return; }  /* 005fd98d JE 0x5fd998 */
    c->eip = 0x5fd98du; recomp_jump(c, 0x5fd98fu); return;
}
__attribute__((noinline)) void fn_005fd98f(X86 *RECOMP_CTX c) {
    {   /* 005fd98f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd990 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fd995u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fd990u; recomp_jump(c, 0x5fd995u); return;
}
__attribute__((noinline)) void fn_005fd995(X86 *RECOMP_CTX c) {
    {   /* 005fd995 ADD ESP,0x4 */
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
    c->eip = 0x5fd995u; recomp_jump(c, 0x5fd998u); return;
}
__attribute__((noinline)) void fn_005fd998(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005fd998 MOV EAX,ESI */
    {   /* 005fd99a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fd99b RET 0x4 */
}
__attribute__((noinline)) void fn_005fd9a0(X86 *RECOMP_CTX c) {
    {   /* 005fd9a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd9a1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 005fd9a2 MOV EBP,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x8u))) & 0xffu);  /* 005fd9a4 MOV AL,byte ptr [EBP + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x3u)) & 0xffu);  /* 005fd9a7 SHR AL,0x3 */
    {   /* 005fd9aa TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd9acu; recomp_jump(c, 0x5fda80u); return; }  /* 005fd9ac JE 0x5fda80 */
    c->eip = 0x5fd9acu; recomp_jump(c, 0x5fd9b2u); return;
}
__attribute__((noinline)) void fn_005fd9b2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x3cu))) & 0xffu);  /* 005fd9b2 MOV AL,byte ptr [EBP + 0x3c] */
    {   /* 005fd9b5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd9b7u; recomp_jump(c, 0x5fd9c2u); return; }  /* 005fd9b7 JE 0x5fd9c2 */
    c->eip = 0x5fd9b7u; recomp_jump(c, 0x5fd9b9u); return;
}
__attribute__((noinline)) void fn_005fd9b9(X86 *RECOMP_CTX c) {
    wr8((c->r[5] + 0x3cu), (uint8_t)(0x0u));  /* 005fd9b9 MOV byte ptr [EBP + 0x3c],0x0 */
    {   /* 005fd9bd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fd9be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fd9bf RET 0x4 */
}
__attribute__((noinline)) void fn_005fd9c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 005fd9c2 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 005fd9c5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fd9c7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd9c8u; recomp_jump(c, 0x5fd9e9u); return; }  /* 005fd9c8 JE 0x5fd9e9 */
    c->eip = 0x5fd9c8u; recomp_jump(c, 0x5fd9cau); return;
}
__attribute__((noinline)) void fn_005fd9ca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005fd9ca MOV EDX,dword ptr [ECX] */
    {   /* 005fd9cc CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fd9cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fd9ccu; recomp_jump(c, 0x5fd9cfu); return;
}
__attribute__((noinline)) void fn_005fd9cf(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fd9cf MOV EDI,EAX */
    {   /* 005fd9d1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd9d3u; recomp_jump(c, 0x5fd9ebu); return; }  /* 005fd9d3 JE 0x5fd9eb */
    c->eip = 0x5fd9d3u; recomp_jump(c, 0x5fd9d5u); return;
}
__attribute__((noinline)) void fn_005fd9d5(X86 *RECOMP_CTX c) {
    {   /* 005fd9d5 CMP word ptr [EDI + 0x20a],0x0 */
        uint32_t ad_ = (c->r[7] + 0x20au);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x5fd9ddu; recomp_jump(c, 0x5fd9ebu); return; }  /* 005fd9dd JBE 0x5fd9eb */
    c->eip = 0x5fd9ddu; recomp_jump(c, 0x5fd9dfu); return;
}
__attribute__((noinline)) void fn_005fd9df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x204u));  /* 005fd9df MOV EAX,dword ptr [EDI + 0x204] */
    c->r[0] = rd32(c->r[0]);  /* 005fd9e5 MOV EAX,dword ptr [EAX] */
    c->eip = 0x5fd9e7u; recomp_jump(c, 0x5fd9edu); return;  /* 005fd9e7 JMP 0x5fd9ed */
}
__attribute__((noinline)) void fn_005fd9e9(X86 *RECOMP_CTX c) {
    {   /* 005fd9e9 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fd9e9u; recomp_jump(c, 0x5fd9ebu); return;
}
__attribute__((noinline)) void fn_005fd9eb(X86 *RECOMP_CTX c) {
    {   /* 005fd9eb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fd9ebu; recomp_jump(c, 0x5fd9edu); return;
}
__attribute__((noinline)) void fn_005fd9ed(X86 *RECOMP_CTX c) {
    {   /* 005fd9ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fd9efu; recomp_jump(c, 0x5fda7fu); return; }  /* 005fd9ef JE 0x5fda7f */
    c->eip = 0x5fd9efu; recomp_jump(c, 0x5fd9f5u); return;
}
__attribute__((noinline)) void fn_005fd9f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 005fd9f5 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 005fd9f8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd9f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd9fa PUSH 0xb48460 */
        uint32_t v_ = 0xb48460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fd9ff CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fda04u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x5fd9ffu; recomp_jump(c, 0x5fda04u); return;
}
__attribute__((noinline)) void fn_005fda04(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fda04 MOV ESI,EAX */
    {   /* 005fda06 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fda09 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fda0bu; recomp_jump(c, 0x5fda7eu); return; }  /* 005fda0b JE 0x5fda7e */
    c->eip = 0x5fda0bu; recomp_jump(c, 0x5fda0du); return;
}
__attribute__((noinline)) void fn_005fda0d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 005fda0d LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 005fda11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fda12 PUSH 0x9ef90c */
        uint32_t v_ = 0x9ef90cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x58u);  /* 005fda17 LEA ECX,dword ptr [ESI + 0x58] */
    {   /* 005fda1a CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fda1fu);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x5fda1au; recomp_jump(c, 0x5fda1fu); return;
}
__attribute__((noinline)) void fn_005fda1f(X86 *RECOMP_CTX c) {
    {   /* 005fda1f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fda21u; recomp_jump(c, 0x5fda7eu); return; }  /* 005fda21 JE 0x5fda7e */
    c->eip = 0x5fda21u; recomp_jump(c, 0x5fda23u); return;
}
__attribute__((noinline)) void fn_005fda23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005fda23 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005fda27 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fda29u; recomp_jump(c, 0x5fda7eu); return; }  /* 005fda29 JE 0x5fda7e */
    c->eip = 0x5fda29u; recomp_jump(c, 0x5fda2bu); return;
}
__attribute__((noinline)) void fn_005fda2b(X86 *RECOMP_CTX c) {
    {   /* 005fda2b CMP dword ptr [EAX + 0x44],0x1 */
        uint32_t ad_ = (c->r[0] + 0x44u);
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
    if (c->eflags_zf) { c->eip = 0x5fda2fu; recomp_jump(c, 0x5fda7eu); return; }  /* 005fda2f JE 0x5fda7e */
    c->eip = 0x5fda2fu; recomp_jump(c, 0x5fda31u); return;
}
__attribute__((noinline)) void fn_005fda31(X86 *RECOMP_CTX c) {
    {   /* 005fda31 PUSH 0xa00a54 */
        uint32_t v_ = 0xa00a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fda36 MOV ECX,ESI */
    {   /* 005fda38 CALL 0x46a4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fda3du);
        recomp_call(c, 0x46a4c0u);
    }
    c->eip = 0x5fda38u; recomp_jump(c, 0x5fda3du); return;
}
__attribute__((noinline)) void fn_005fda3d(X86 *RECOMP_CTX c) {
    {   /* 005fda3d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fda3fu; recomp_jump(c, 0x5fda7eu); return; }  /* 005fda3f JE 0x5fda7e */
    c->eip = 0x5fda3fu; recomp_jump(c, 0x5fda41u); return;
}
__attribute__((noinline)) void fn_005fda41(X86 *RECOMP_CTX c) {
    {   /* 005fda41 CMP dword ptr [EAX + 0x44],0x1 */
        uint32_t ad_ = (c->r[0] + 0x44u);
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
    if (c->eflags_zf) { c->eip = 0x5fda45u; recomp_jump(c, 0x5fda7eu); return; }  /* 005fda45 JE 0x5fda7e */
    c->eip = 0x5fda45u; recomp_jump(c, 0x5fda47u); return;
}
__attribute__((noinline)) void fn_005fda47(X86 *RECOMP_CTX c) {
    {   /* 005fda47 AND byte ptr [EBP + 0x8],0xf7 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t r_ = (rd8(ad_) & 0xf7u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fda4b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fda4c CALL 0x4d1b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fda51u);
        recomp_call(c, 0x4d1b60u);
    }
    c->eip = 0x5fda4cu; recomp_jump(c, 0x5fda51u); return;
}
__attribute__((noinline)) void fn_005fda51(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fda51 MOV ESI,EAX */
    {   /* 005fda53 ADD ESP,0x4 */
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
    {   /* 005fda56 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fda58u; recomp_jump(c, 0x5fda7eu); return; }  /* 005fda58 JE 0x5fda7e */
    c->eip = 0x5fda58u; recomp_jump(c, 0x5fda5au); return;
}
__attribute__((noinline)) void fn_005fda5a(X86 *RECOMP_CTX c) {
    {   /* 005fda5a PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4000u;  /* 005fda5f MOV ECX,0xae4000 */
    {   /* 005fda64 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fda69u);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x5fda64u; recomp_jump(c, 0x5fda69u); return;
}
__attribute__((noinline)) void fn_005fda69(X86 *RECOMP_CTX c) {
    {   /* 005fda69 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4080u;  /* 005fda6a MOV ECX,0xae4080 */
    {   /* 005fda6f CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fda74u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x5fda6fu; recomp_jump(c, 0x5fda74u); return;
}
__attribute__((noinline)) void fn_005fda74(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4000u;  /* 005fda74 MOV ECX,0xae4000 */
    {   /* 005fda79 CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fda7eu);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x5fda79u; recomp_jump(c, 0x5fda7eu); return;
}
__attribute__((noinline)) void fn_005fda7e(X86 *RECOMP_CTX c) {
    {   /* 005fda7e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5fda7eu; recomp_jump(c, 0x5fda7fu); return;
}
__attribute__((noinline)) void fn_005fda7f(X86 *RECOMP_CTX c) {
    {   /* 005fda7f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5fda7fu; recomp_jump(c, 0x5fda80u); return;
}
__attribute__((noinline)) void fn_005fda80(X86 *RECOMP_CTX c) {
    {   /* 005fda80 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fda81 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fda82 RET 0x4 */
}
__attribute__((noinline)) void fn_005fda90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4084u);  /* 005fda90 MOV EAX,dword ptr [0xae4084] */
    c->r[1] = rd32(0xae4080u);  /* 005fda95 MOV ECX,dword ptr [0xae4080] */
    c->eip = 0x5fda9bu; recomp_jump(c, 0x5fdaa0u); return;  /* 005fda9b JMP 0x5fdaa0 */
}
__attribute__((noinline)) void fn_005fdaa0(X86 *RECOMP_CTX c) {
    {   /* 005fdaa0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fdaa2u; recomp_jump(c, 0x5fdaa8u); return; }  /* 005fdaa2 JNE 0x5fdaa8 */
    c->eip = 0x5fdaa2u; recomp_jump(c, 0x5fdaa4u); return;
}
__attribute__((noinline)) void fn_005fdaa4(X86 *RECOMP_CTX c) {
    {   /* 005fdaa4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdaa6u; recomp_jump(c, 0x5fdadfu); return; }  /* 005fdaa6 JE 0x5fdadf */
    c->eip = 0x5fdaa6u; recomp_jump(c, 0x5fdaa8u); return;
}
__attribute__((noinline)) void fn_005fdaa8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005fdaa8 MOV EAX,dword ptr [ECX] */
    {   /* 005fdaaa CALL dword ptr [EAX + 0x148] */
        uint32_t t_ = rd32((c->r[0] + 0x148u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdab0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdaaau; recomp_jump(c, 0x5fdab0u); return;
}
__attribute__((noinline)) void fn_005fdab0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4084u);  /* 005fdab0 MOV EAX,dword ptr [0xae4084] */
    {   /* 005fdab5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdab7u; recomp_jump(c, 0x5fdad5u); return; }  /* 005fdab7 JE 0x5fdad5 */
    c->eip = 0x5fdab7u; recomp_jump(c, 0x5fdab9u); return;
}
__attribute__((noinline)) void fn_005fdab9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 005fdab9 MOV ECX,dword ptr [EAX + 0x4] */
    wr32(0xae4084u, (uint32_t)(c->r[1]));  /* 005fdabc MOV dword ptr [0xae4084],ECX */
    c->r[2] = rd32(c->r[0]);  /* 005fdac2 MOV EDX,dword ptr [EAX] */
    {   /* 005fdac4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae4080u, (uint32_t)(c->r[2]));  /* 005fdac5 MOV dword ptr [0xae4080],EDX */
    {   /* 005fdacb CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdad0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fdacbu; recomp_jump(c, 0x5fdad0u); return;
}
__attribute__((noinline)) void fn_005fdad0(X86 *RECOMP_CTX c) {
    {   /* 005fdad0 ADD ESP,0x4 */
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
    c->eip = 0x5fdad3u; recomp_jump(c, 0x5fda90u); return;  /* 005fdad3 JMP 0x5fda90 */
}
__attribute__((noinline)) void fn_005fdad5(X86 *RECOMP_CTX c) {
    {   /* 005fdad5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae4080u, (uint32_t)(c->r[1]));  /* 005fdad7 MOV dword ptr [0xae4080],ECX */
    c->eip = 0x5fdaddu; recomp_jump(c, 0x5fdaa0u); return;  /* 005fdadd JMP 0x5fdaa0 */
}
__attribute__((noinline)) void fn_005fdadf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fdadf RET */
}
__attribute__((noinline)) void fn_005fdae0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005fdae0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005fdae4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdae6u; recomp_jump(c, 0x5fdaf3u); return; }  /* 005fdae6 JE 0x5fdaf3 */
    c->eip = 0x5fdae6u; recomp_jump(c, 0x5fdae8u); return;
}
__attribute__((noinline)) void fn_005fdae8(X86 *RECOMP_CTX c) {
    {   /* 005fdae8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4080u;  /* 005fdae9 MOV ECX,0xae4080 */
    {   /* 005fdaee CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdaf3u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x5fdaeeu; recomp_jump(c, 0x5fdaf3u); return;
}
__attribute__((noinline)) void fn_005fdaf3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fdaf3 RET */
}
__attribute__((noinline)) void fn_005fdb00(X86 *RECOMP_CTX c) {
    {   /* 005fdb00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdb02 PUSH 0x98434b */
        uint32_t v_ = 0x98434bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005fdb07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005fdb0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005fdb0e MOV dword ptr FS:[0x0],ESP */
    {   /* 005fdb15 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdb16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdb17 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdb18 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005fdb1a MOV EDI,ECX */
    {   /* 005fdb1c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdb21u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fdb1cu; recomp_jump(c, 0x5fdb21u); return;
}
__attribute__((noinline)) void fn_005fdb21(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fdb21 MOV ESI,EAX */
    {   /* 005fdb23 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 005fdb26 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 005fdb2a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005fdb2c MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x5fdb34u; recomp_jump(c, 0x5fdb49u); return; }  /* 005fdb34 JE 0x5fdb49 */
    c->eip = 0x5fdb34u; recomp_jump(c, 0x5fdb36u); return;
}
__attribute__((noinline)) void fn_005fdb36(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fdb36 MOV ECX,ESI */
    {   /* 005fdb38 CALL 0x7250b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdb3du);
        recomp_call(c, 0x7250b0u);
    }
    c->eip = 0x5fdb38u; recomp_jump(c, 0x5fdb3du); return;
}
__attribute__((noinline)) void fn_005fdb3d(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa2c354u));  /* 005fdb3d MOV dword ptr [ESI],0xa2c354 */
    wr8((c->r[6] + 0x3cu), (uint8_t)(0x0u));  /* 005fdb43 MOV byte ptr [ESI + 0x3c],0x0 */
    c->eip = 0x5fdb47u; recomp_jump(c, 0x5fdb4bu); return;  /* 005fdb47 JMP 0x5fdb4b */
}
__attribute__((noinline)) void fn_005fdb49(X86 *RECOMP_CTX c) {
    {   /* 005fdb49 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fdb49u; recomp_jump(c, 0x5fdb4bu); return;
}
__attribute__((noinline)) void fn_005fdb4b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005fdb4b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005fdb4f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdb50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fdb51 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005fdb53 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 005fdb5b CALL 0x725450 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdb60u);
        recomp_call(c, 0x725450u);
    }
    c->eip = 0x5fdb5bu; recomp_jump(c, 0x5fdb60u); return;
}
__attribute__((noinline)) void fn_005fdb60(X86 *RECOMP_CTX c) {
    {   /* 005fdb60 AND byte ptr [ESI + 0x8],0xf7 */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t r_ = (rd8(ad_) & 0xf7u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005fdb64 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005fdb68 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 005fdb69 MOV EAX,ESI */
    {   /* 005fdb6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fdb6c MOV dword ptr FS:[0x0],ECX */
    {   /* 005fdb73 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdb76 RET 0x4 */
}
__attribute__((noinline)) void fn_005fdb80(X86 *RECOMP_CTX c) {
    {   /* 005fdb80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fdb81 MOV ESI,ECX */
    {   /* 005fdb83 CALL 0x7250b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdb88u);
        recomp_call(c, 0x7250b0u);
    }
    c->eip = 0x5fdb83u; recomp_jump(c, 0x5fdb88u); return;
}
__attribute__((noinline)) void fn_005fdb88(X86 *RECOMP_CTX c) {
    {   /* 005fdb88 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 005fdb8a MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 005fdb8d MOV dword ptr [ESI + 0x40],EAX */
    wr32(c->r[6], (uint32_t)(0xa2c3f4u));  /* 005fdb90 MOV dword ptr [ESI],0xa2c3f4 */
    c->r[0] = c->r[6];  /* 005fdb96 MOV EAX,ESI */
    {   /* 005fdb98 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fdb99 RET */
}
__attribute__((noinline)) void fn_005fdba0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae4090u;  /* 005fdba0 MOV EAX,0xae4090 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fdba5 RET */
}
__attribute__((noinline)) void fn_005fdbb0(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa2c3f4u));  /* 005fdbb0 MOV dword ptr [ECX],0xa2c3f4 */
    c->eip = 0x5fdbb6u; recomp_jump(c, 0x725190u); return;  /* 005fdbb6 JMP 0x725190 */
}
__attribute__((noinline)) void fn_005fdbc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005fdbc0 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[0]));  /* 005fdbc4 MOV dword ptr [ECX + 0x3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdbc7 RET 0x4 */
}
__attribute__((noinline)) void fn_005fdbd0(X86 *RECOMP_CTX c) {
    {   /* 005fdbd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fdbd1 MOV ESI,ECX */
    {   /* 005fdbd3 CALL 0x5fdbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdbd8u);
        recomp_call(c, 0x5fdbb0u);
    }
    c->eip = 0x5fdbd3u; recomp_jump(c, 0x5fdbd8u); return;
}
__attribute__((noinline)) void fn_005fdbd8(X86 *RECOMP_CTX c) {
    {   /* 005fdbd8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdbddu; recomp_jump(c, 0x5fdbe8u); return; }  /* 005fdbdd JE 0x5fdbe8 */
    c->eip = 0x5fdbddu; recomp_jump(c, 0x5fdbdfu); return;
}
__attribute__((noinline)) void fn_005fdbdf(X86 *RECOMP_CTX c) {
    {   /* 005fdbdf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdbe0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdbe5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fdbe0u; recomp_jump(c, 0x5fdbe5u); return;
}
__attribute__((noinline)) void fn_005fdbe5(X86 *RECOMP_CTX c) {
    {   /* 005fdbe5 ADD ESP,0x4 */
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
    c->eip = 0x5fdbe5u; recomp_jump(c, 0x5fdbe8u); return;
}
__attribute__((noinline)) void fn_005fdbe8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005fdbe8 MOV EAX,ESI */
    {   /* 005fdbea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdbeb RET 0x4 */
}
__attribute__((noinline)) void fn_005fdbf0(X86 *RECOMP_CTX c) {
    {   /* 005fdbf0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005fdbf1 MOV EDI,ECX */
    fpush(c, (double)rdf32((c->r[7] + 0x3cu)));  /* 005fdbf3 FLD float ptr [EDI + 0x3c] */
    {   /* 005fdbf6 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fdbfc FNSTSW AX */
    {   /* 005fdbfe TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5fdc01u; recomp_jump(c, 0x5fdc7du); return; }  /* 005fdc01 JNP 0x5fdc7d */
    c->eip = 0x5fdc01u; recomp_jump(c, 0x5fdc03u); return;
}
__attribute__((noinline)) void fn_005fdc03(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x40u));  /* 005fdc03 MOV EAX,dword ptr [EDI + 0x40] */
    {   /* 005fdc06 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdc08u; recomp_jump(c, 0x5fdc7du); return; }  /* 005fdc08 JE 0x5fdc7d */
    c->eip = 0x5fdc08u; recomp_jump(c, 0x5fdc0au); return;
}
__attribute__((noinline)) void fn_005fdc0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005fdc0a MOV EAX,dword ptr [0xad51d4] */
    {   /* 005fdc0f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdc11u; recomp_jump(c, 0x5fdc7du); return; }  /* 005fdc11 JE 0x5fdc7d */
    c->eip = 0x5fdc11u; recomp_jump(c, 0x5fdc13u); return;
}
__attribute__((noinline)) void fn_005fdc13(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 005fdc13 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 005fdc16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdc17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdc18 PUSH 0xb48380 */
        uint32_t v_ = 0xb48380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdc1d CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdc22u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x5fdc1du; recomp_jump(c, 0x5fdc22u); return;
}
__attribute__((noinline)) void fn_005fdc22(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fdc22 MOV ESI,EAX */
    {   /* 005fdc24 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fdc27 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdc29u; recomp_jump(c, 0x5fdc7cu); return; }  /* 005fdc29 JE 0x5fdc7c */
    c->eip = 0x5fdc29u; recomp_jump(c, 0x5fdc2bu); return;
}
__attribute__((noinline)) void fn_005fdc2b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005fdc2b MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005fdc31 MOV EDX,dword ptr [ECX] */
    {   /* 005fdc33 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdc39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdc33u; recomp_jump(c, 0x5fdc39u); return;
}
__attribute__((noinline)) void fn_005fdc39(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[0]));  /* 005fdc39 FLD float ptr [EAX] */
    {   /* 005fdc3b FSUB float ptr [ESI + 0x170] */
        double v_ = (double)rdf32((c->r[6] + 0x170u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 005fdc41 FLD float ptr [EAX + 0x4] */
    {   /* 005fdc44 FSUB float ptr [ESI + 0x174] */
        double v_ = (double)rdf32((c->r[6] + 0x174u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 005fdc4a FLD float ptr [EAX + 0x8] */
    {   /* 005fdc4d FSUB float ptr [ESI + 0x178] */
        double v_ = (double)rdf32((c->r[6] + 0x178u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 005fdc53 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 005fdc55 FMUL ST1 */
    fpush_st(c, 2);  /* 005fdc57 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 005fdc59 FMUL ST3 */
    {   /* 005fdc5b FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 005fdc5d FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 005fdc5f FMUL ST4 */
    {   /* 005fdc61 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 005fdc63 FSQRT */
    {   /* 005fdc65 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 005fdc67 FSTP ST0 */
    fdrop(c);  /* 005fdc69 FSTP ST0 */
    {   /* 005fdc6b FCOMP float ptr [EDI + 0x3c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[7] + 0x3cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fdc6e FNSTSW AX */
    {   /* 005fdc70 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5fdc73u; recomp_jump(c, 0x5fdc7cu); return; }  /* 005fdc73 JP 0x5fdc7c */
    c->eip = 0x5fdc73u; recomp_jump(c, 0x5fdc75u); return;
}
__attribute__((noinline)) void fn_005fdc75(X86 *RECOMP_CTX c) {
    {   /* 005fdc75 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdc76 CALL dword ptr [EDI + 0x40] */
        uint32_t t_ = rd32((c->r[7] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdc79u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdc76u; recomp_jump(c, 0x5fdc79u); return;
}
__attribute__((noinline)) void fn_005fdc79(X86 *RECOMP_CTX c) {
    {   /* 005fdc79 ADD ESP,0x4 */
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
    c->eip = 0x5fdc79u; recomp_jump(c, 0x5fdc7cu); return;
}
__attribute__((noinline)) void fn_005fdc7c(X86 *RECOMP_CTX c) {
    {   /* 005fdc7c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5fdc7cu; recomp_jump(c, 0x5fdc7du); return;
}
__attribute__((noinline)) void fn_005fdc7d(X86 *RECOMP_CTX c) {
    {   /* 005fdc7d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdc7e RET 0x4 */
}
__attribute__((noinline)) void fn_005fdc90(X86 *RECOMP_CTX c) {
    {   /* 005fdc90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdc92 PUSH 0x98436b */
        uint32_t v_ = 0x98436bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005fdc97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005fdc9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005fdc9e MOV dword ptr FS:[0x0],ESP */
    {   /* 005fdca5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdca6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdca7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdca8 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005fdcaa MOV EDI,ECX */
    {   /* 005fdcac CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdcb1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fdcacu; recomp_jump(c, 0x5fdcb1u); return;
}
__attribute__((noinline)) void fn_005fdcb1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fdcb1 MOV ESI,EAX */
    {   /* 005fdcb3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 005fdcb6 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 005fdcba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005fdcbc MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x5fdcc4u; recomp_jump(c, 0x5fdce3u); return; }  /* 005fdcc4 JE 0x5fdce3 */
    c->eip = 0x5fdcc4u; recomp_jump(c, 0x5fdcc6u); return;
}
__attribute__((noinline)) void fn_005fdcc6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fdcc6 MOV ECX,ESI */
    {   /* 005fdcc8 CALL 0x7250b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdccdu);
        recomp_call(c, 0x7250b0u);
    }
    c->eip = 0x5fdcc8u; recomp_jump(c, 0x5fdccdu); return;
}
__attribute__((noinline)) void fn_005fdccd(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa2c3f4u));  /* 005fdccd MOV dword ptr [ESI],0xa2c3f4 */
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x0u));  /* 005fdcd3 MOV dword ptr [ESI + 0x3c],0x0 */
    wr32((c->r[6] + 0x40u), (uint32_t)(0x0u));  /* 005fdcda MOV dword ptr [ESI + 0x40],0x0 */
    c->eip = 0x5fdce1u; recomp_jump(c, 0x5fdce5u); return;  /* 005fdce1 JMP 0x5fdce5 */
}
__attribute__((noinline)) void fn_005fdce3(X86 *RECOMP_CTX c) {
    {   /* 005fdce3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fdce3u; recomp_jump(c, 0x5fdce5u); return;
}
__attribute__((noinline)) void fn_005fdce5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x40u));  /* 005fdce5 MOV EAX,dword ptr [EDI + 0x40] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005fdce8 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 005fdcec MOV dword ptr [ESI + 0x40],EAX */
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 005fdcef MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 005fdcf2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[1]));  /* 005fdcf3 MOV dword ptr [ESI + 0x3c],ECX */
    {   /* 005fdcf6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fdcf7 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005fdcf9 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 005fdd01 CALL 0x725450 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdd06u);
        recomp_call(c, 0x725450u);
    }
    c->eip = 0x5fdd01u; recomp_jump(c, 0x5fdd06u); return;
}
__attribute__((noinline)) void fn_005fdd06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005fdd06 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005fdd0a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 005fdd0b MOV EAX,ESI */
    {   /* 005fdd0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fdd0e MOV dword ptr FS:[0x0],ECX */
    {   /* 005fdd15 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdd18 RET 0x4 */
}
__attribute__((noinline)) void fn_005fdd20(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 005fdd20 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 005fdd24 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 005fdd26 MOV EAX,dword ptr [ECX + 0x1c] */
    if (c->eflags_zf) { c->eip = 0x5fdd29u; recomp_jump(c, 0x5fdd36u); return; }  /* 005fdd29 JE 0x5fdd36 */
    c->eip = 0x5fdd29u; recomp_jump(c, 0x5fdd2bu); return;
}
__attribute__((noinline)) void fn_005fdd2b(X86 *RECOMP_CTX c) {
    {   /* 005fdd2b OR EAX,0x1000 */
        uint32_t r_ = (c->r[0] | 0x1000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fdd30 MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdd33 RET 0x4 */
}
__attribute__((noinline)) void fn_005fdd36(X86 *RECOMP_CTX c) {
    {   /* 005fdd36 AND EAX,0xffffefff */
        uint32_t r_ = (c->r[0] & 0xffffefffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fdd3b MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdd3e RET 0x4 */
}
__attribute__((noinline)) void fn_005fdd50(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 005fdd50 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 005fdd54 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 005fdd56 MOV EAX,dword ptr [ECX + 0x1c] */
    if (c->eflags_zf) { c->eip = 0x5fdd59u; recomp_jump(c, 0x5fdd66u); return; }  /* 005fdd59 JE 0x5fdd66 */
    c->eip = 0x5fdd59u; recomp_jump(c, 0x5fdd5bu); return;
}
__attribute__((noinline)) void fn_005fdd5b(X86 *RECOMP_CTX c) {
    {   /* 005fdd5b OR EAX,0x800000 */
        uint32_t r_ = (c->r[0] | 0x800000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fdd60 MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdd63 RET 0x4 */
}
__attribute__((noinline)) void fn_005fdd66(X86 *RECOMP_CTX c) {
    {   /* 005fdd66 AND EAX,0xff7fffff */
        uint32_t r_ = (c->r[0] & 0xff7fffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fdd6b MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdd6e RET 0x4 */
}
__attribute__((noinline)) void fn_005fdd80(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 005fdd80 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 005fdd84 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 005fdd86 MOV EAX,dword ptr [ECX + 0x1c] */
    if (c->eflags_zf) { c->eip = 0x5fdd89u; recomp_jump(c, 0x5fdd96u); return; }  /* 005fdd89 JE 0x5fdd96 */
    c->eip = 0x5fdd89u; recomp_jump(c, 0x5fdd8bu); return;
}
__attribute__((noinline)) void fn_005fdd8b(X86 *RECOMP_CTX c) {
    {   /* 005fdd8b OR EAX,0x200000 */
        uint32_t r_ = (c->r[0] | 0x200000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fdd90 MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdd93 RET 0x4 */
}
__attribute__((noinline)) void fn_005fdd96(X86 *RECOMP_CTX c) {
    {   /* 005fdd96 AND EAX,0xffdfffff */
        uint32_t r_ = (c->r[0] & 0xffdfffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fdd9b MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fdd9e RET 0x4 */
}
__attribute__((noinline)) void fn_005fddb0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 005fddb0 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 005fddb4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 005fddb6 MOV EAX,dword ptr [ECX + 0x1c] */
    if (c->eflags_zf) { c->eip = 0x5fddb9u; recomp_jump(c, 0x5fddc6u); return; }  /* 005fddb9 JE 0x5fddc6 */
    c->eip = 0x5fddb9u; recomp_jump(c, 0x5fddbbu); return;
}
__attribute__((noinline)) void fn_005fddbb(X86 *RECOMP_CTX c) {
    {   /* 005fddbb OR EAX,0x100000 */
        uint32_t r_ = (c->r[0] | 0x100000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fddc0 MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fddc3 RET 0x4 */
}
__attribute__((noinline)) void fn_005fddc6(X86 *RECOMP_CTX c) {
    {   /* 005fddc6 AND EAX,0xffefffff */
        uint32_t r_ = (c->r[0] & 0xffefffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fddcb MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fddce RET 0x4 */
}
__attribute__((noinline)) void fn_005fdde0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005fdde0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005fdde4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdde5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fdde6 MOV ESI,ECX */
    {   /* 005fdde8 CALL 0x5d63a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fddedu);
        recomp_call(c, 0x5d63a0u);
    }
    c->eip = 0x5fdde8u; recomp_jump(c, 0x5fddedu); return;
}
__attribute__((noinline)) void fn_005fdded(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa2c51cu));  /* 005fdded MOV dword ptr [ESI],0xa2c51c */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa2c514u));  /* 005fddf3 MOV dword ptr [ESI + 0x18],0xa2c514 */
    wr32((c->r[6] + 0x5cu), (uint32_t)(0xa2c4ccu));  /* 005fddfa MOV dword ptr [ESI + 0x5c],0xa2c4cc */
    wr32((c->r[6] + 0x68u), (uint32_t)(0xa2c498u));  /* 005fde01 MOV dword ptr [ESI + 0x68],0xa2c498 */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x32u));  /* 005fde08 MOV byte ptr [ESI + 0x4],0x32 */
    wr32((c->r[6] + 0x104u), (uint32_t)(0x0u));  /* 005fde0c MOV dword ptr [ESI + 0x104],0x0 */
    c->r[0] = c->r[6];  /* 005fde16 MOV EAX,ESI */
    {   /* 005fde18 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fde19 RET 0x4 */
}
__attribute__((noinline)) void fn_005fde20(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x108u), (uint32_t)(0xbf800000u));  /* 005fde20 MOV dword ptr [ECX + 0x108],0xbf800000 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fde2a RET */
}
__attribute__((noinline)) void fn_005fde30(X86 *RECOMP_CTX c) {
    {   /* 005fde30 SUB ESP,0x8 */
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
    {   /* 005fde33 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fde34 MOV ESI,ECX */
    c->r[0] = (c->r[4] + 0x8u);  /* 005fde36 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 005fde3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 005fde3b LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 005fde3f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fde40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fde42 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 005fde44 MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005fde4c MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 005fde54 CALL 0x5e8b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fde59u);
        recomp_call(c, 0x5e8b60u);
    }
    c->eip = 0x5fde54u; recomp_jump(c, 0x5fde59u); return;
}
__attribute__((noinline)) void fn_005fde59(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fde59 MOV EDX,dword ptr [ESI] */
    {   /* 005fde5b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fde5c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fde5f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fde61 MOV ECX,ESI */
    {   /* 005fde63 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fde69u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fde63u; recomp_jump(c, 0x5fde69u); return;
}
__attribute__((noinline)) void fn_005fde69(X86 *RECOMP_CTX c) {
    {   /* 005fde69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 005fde6a MOV EAX,dword ptr [ESI] */
    {   /* 005fde6c PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fde6e MOV ECX,ESI */
    {   /* 005fde70 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fde76u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fde70u; recomp_jump(c, 0x5fde76u); return;
}
__attribute__((noinline)) void fn_005fde76(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fde76 MOV EDX,dword ptr [ESI] */
    {   /* 005fde78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fde79 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fde7b MOV ECX,ESI */
    {   /* 005fde7d CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fde83u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fde7du; recomp_jump(c, 0x5fde83u); return;
}
__attribute__((noinline)) void fn_005fde83(X86 *RECOMP_CTX c) {
    {   /* 005fde83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fde84 CALL 0x53baf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fde89u);
        recomp_call(c, 0x53baf0u);
    }
    c->eip = 0x5fde84u; recomp_jump(c, 0x5fde89u); return;
}
__attribute__((noinline)) void fn_005fde89(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 005fde89 FLD float ptr [ESP + 0x20] */
    {   /* 005fde8d ADD ESP,0x1c */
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
    {   /* 005fde90 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fde95u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5fde90u; recomp_jump(c, 0x5fde95u); return;
}
__attribute__((noinline)) void fn_005fde95(X86 *RECOMP_CTX c) {
    {   /* 005fde95 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fde96 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fde99 RET */
}
__attribute__((noinline)) void fn_005fdea0(X86 *RECOMP_CTX c) {
    {   /* 005fdea0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdea1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fdea2 MOV ESI,ECX */
    {   /* 005fdea4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 005fdea5 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005fdea8 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fdeaa CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdeafu);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5fdeaau; recomp_jump(c, 0x5fdeafu); return;
}
__attribute__((noinline)) void fn_005fdeaf(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fdeaf MOV EDI,EAX */
    {   /* 005fdeb1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdeb3u; recomp_jump(c, 0x5fdecau); return; }  /* 005fdeb3 JE 0x5fdeca */
    c->eip = 0x5fdeb3u; recomp_jump(c, 0x5fdeb5u); return;
}
__attribute__((noinline)) void fn_005fdeb5(X86 *RECOMP_CTX c) {
    {   /* 005fdeb5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdeb6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fdeb7 MOV ECX,ESI */
    {   /* 005fdeb9 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdebeu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5fdeb9u; recomp_jump(c, 0x5fdebeu); return;
}
__attribute__((noinline)) void fn_005fdebe(X86 *RECOMP_CTX c) {
    {   /* 005fdebe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fdebf MOV ECX,EDI */
    {   /* 005fdec1 CALL 0x488290 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdec6u);
        recomp_call(c, 0x488290u);
    }
    c->eip = 0x5fdec1u; recomp_jump(c, 0x5fdec6u); return;
}
__attribute__((noinline)) void fn_005fdec6(X86 *RECOMP_CTX c) {
    {   /* 005fdec6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fdec7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fdec8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fdec9 RET */
}
__attribute__((noinline)) void fn_005fdeca(X86 *RECOMP_CTX c) {
    {   /* 005fdeca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fdecb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 005fdecc MOV EAX,EBX */
    {   /* 005fdece POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fdecf RET */
}
__attribute__((noinline)) void fn_005fded0(X86 *RECOMP_CTX c) {
    {   /* 005fded0 SUB ESP,0x10 */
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
    {   /* 005fded3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fded4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fded6 PUSH 0xab5a5c */
        uint32_t v_ = 0xab5a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdedb PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdee0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fdee2 MOV ESI,ECX */
    {   /* 005fdee4 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdee9u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5fdee4u; recomp_jump(c, 0x5fdee9u); return;
}
__attribute__((noinline)) void fn_005fdee9(X86 *RECOMP_CTX c) {
    {   /* 005fdee9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdeea CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdeefu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fdeeau; recomp_jump(c, 0x5fdeefu); return;
}
__attribute__((noinline)) void fn_005fdeef(X86 *RECOMP_CTX c) {
    {   /* 005fdeef ADD ESP,0x14 */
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
    {   /* 005fdef2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fdef4u; recomp_jump(c, 0x5fe0bcu); return; }  /* 005fdef4 JNE 0x5fe0bc */
    c->eip = 0x5fdef4u; recomp_jump(c, 0x5fdefau); return;
}
__attribute__((noinline)) void fn_005fdefa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fdefa MOV EAX,dword ptr [ESI] */
    {   /* 005fdefc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fdefe MOV ECX,ESI */
    {   /* 005fdf00 CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdf00u; recomp_jump(c, 0x5fdf06u); return;
}
__attribute__((noinline)) void fn_005fdf06(X86 *RECOMP_CTX c) {
    {   /* 005fdf06 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fdf08u; recomp_jump(c, 0x5fe0bcu); return; }  /* 005fdf08 JNE 0x5fe0bc */
    c->eip = 0x5fdf08u; recomp_jump(c, 0x5fdf0eu); return;
}
__attribute__((noinline)) void fn_005fdf0e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fdf0e MOV ECX,ESI */
    {   /* 005fdf10 CALL 0x5d4a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf15u);
        recomp_call(c, 0x5d4a70u);
    }
    c->eip = 0x5fdf10u; recomp_jump(c, 0x5fdf15u); return;
}
__attribute__((noinline)) void fn_005fdf15(X86 *RECOMP_CTX c) {
    {   /* 005fdf15 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdf17u; recomp_jump(c, 0x5fdf2cu); return; }  /* 005fdf17 JE 0x5fdf2c */
    c->eip = 0x5fdf17u; recomp_jump(c, 0x5fdf19u); return;
}
__attribute__((noinline)) void fn_005fdf19(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fdf19 MOV ECX,ESI */
    {   /* 005fdf1b CALL 0x5d7ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf20u);
        recomp_call(c, 0x5d7ca0u);
    }
    c->eip = 0x5fdf1bu; recomp_jump(c, 0x5fdf20u); return;
}
__attribute__((noinline)) void fn_005fdf20(X86 *RECOMP_CTX c) {
    {   /* 005fdf20 CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdf26u; recomp_jump(c, 0x5fe0bcu); return; }  /* 005fdf26 JE 0x5fe0bc */
    c->eip = 0x5fdf26u; recomp_jump(c, 0x5fdf2cu); return;
}
__attribute__((noinline)) void fn_005fdf2c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fdf2c MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fdf2e MOV ECX,ESI */
    {   /* 005fdf30 CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf36u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdf30u; recomp_jump(c, 0x5fdf36u); return;
}
__attribute__((noinline)) void fn_005fdf36(X86 *RECOMP_CTX c) {
    {   /* 005fdf36 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdf38u; recomp_jump(c, 0x5fdf5cu); return; }  /* 005fdf38 JE 0x5fdf5c */
    c->eip = 0x5fdf38u; recomp_jump(c, 0x5fdf3au); return;
}
__attribute__((noinline)) void fn_005fdf3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fdf3a MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fdf3c MOV ECX,ESI */
    {   /* 005fdf3e CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf44u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdf3eu; recomp_jump(c, 0x5fdf44u); return;
}
__attribute__((noinline)) void fn_005fdf44(X86 *RECOMP_CTX c) {
    {   /* 005fdf44 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x5fdf47u; recomp_jump(c, 0x5fdf5cu); return; }  /* 005fdf47 JE 0x5fdf5c */
    c->eip = 0x5fdf47u; recomp_jump(c, 0x5fdf49u); return;
}
__attribute__((noinline)) void fn_005fdf49(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fdf49 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fdf4b MOV ECX,ESI */
    {   /* 005fdf4d CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf53u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdf4du; recomp_jump(c, 0x5fdf53u); return;
}
__attribute__((noinline)) void fn_005fdf53(X86 *RECOMP_CTX c) {
    {   /* 005fdf53 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fdf56u; recomp_jump(c, 0x5fe0bcu); return; }  /* 005fdf56 JNE 0x5fe0bc */
    c->eip = 0x5fdf56u; recomp_jump(c, 0x5fdf5cu); return;
}
__attribute__((noinline)) void fn_005fdf5c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fdf5c MOV ECX,ESI */
    {   /* 005fdf5e CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf63u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5fdf5eu; recomp_jump(c, 0x5fdf63u); return;
}
__attribute__((noinline)) void fn_005fdf63(X86 *RECOMP_CTX c) {
    {   /* 005fdf63 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdf65u; recomp_jump(c, 0x5fdf7cu); return; }  /* 005fdf65 JE 0x5fdf7c */
    c->eip = 0x5fdf65u; recomp_jump(c, 0x5fdf67u); return;
}
__attribute__((noinline)) void fn_005fdf67(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fdf67 MOV ECX,ESI */
    {   /* 005fdf69 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf6eu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5fdf69u; recomp_jump(c, 0x5fdf6eu); return;
}
__attribute__((noinline)) void fn_005fdf6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 005fdf6e MOV EAX,dword ptr [EAX + 0x1c] */
    c->r[0] = shr32_f(c, c->r[0], 0xcu);  /* 005fdf71 SHR EAX,0xc */
    {   /* 005fdf74 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fdf76u; recomp_jump(c, 0x5fe0bcu); return; }  /* 005fdf76 JNE 0x5fe0bc */
    c->eip = 0x5fdf76u; recomp_jump(c, 0x5fdf7cu); return;
}
__attribute__((noinline)) void fn_005fdf7c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fdf7c MOV ECX,ESI */
    {   /* 005fdf7e CALL 0x5d4f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf83u);
        recomp_call(c, 0x5d4f50u);
    }
    c->eip = 0x5fdf7eu; recomp_jump(c, 0x5fdf83u); return;
}
__attribute__((noinline)) void fn_005fdf83(X86 *RECOMP_CTX c) {
    {   /* 005fdf83 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdf85u; recomp_jump(c, 0x5fdf91u); return; }  /* 005fdf85 JE 0x5fdf91 */
    c->eip = 0x5fdf85u; recomp_jump(c, 0x5fdf87u); return;
}
__attribute__((noinline)) void fn_005fdf87(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fdf87 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fdf89 MOV ECX,ESI */
    {   /* 005fdf8b CALL dword ptr [EDX + 0x320] */
        uint32_t t_ = rd32((c->r[2] + 0x320u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf91u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdf8bu; recomp_jump(c, 0x5fdf91u); return;
}
__attribute__((noinline)) void fn_005fdf91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fdf91 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fdf94 MOV EAX,dword ptr [ECX] */
    {   /* 005fdf96 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fdf98 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdf9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdf98u; recomp_jump(c, 0x5fdf9eu); return;
}
__attribute__((noinline)) void fn_005fdf9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fdf9e MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fdfa1 MOV EDX,dword ptr [ECX] */
    {   /* 005fdfa3 CALL dword ptr [EDX + 0x498] */
        uint32_t t_ = rd32((c->r[2] + 0x498u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdfa9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdfa3u; recomp_jump(c, 0x5fdfa9u); return;
}
__attribute__((noinline)) void fn_005fdfa9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005fdfa9 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005fdfad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdfafu; recomp_jump(c, 0x5fe0bcu); return; }  /* 005fdfaf JE 0x5fe0bc */
    c->eip = 0x5fdfafu; recomp_jump(c, 0x5fdfb5u); return;
}
__attribute__((noinline)) void fn_005fdfb5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fdfb5 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 005fdfb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 005fdfb9 MOV EDI,dword ptr [EAX + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 005fdfbc MOV EAX,dword ptr [ECX] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 005fdfbe MOV dword ptr [ESP + 0x8],EDI */
    {   /* 005fdfc2 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fdfc5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fdfc2u; recomp_jump(c, 0x5fdfc5u); return;
}
__attribute__((noinline)) void fn_005fdfc5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 005fdfc5 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 005fdfc9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fdfca MOV ECX,EDI */
    {   /* 005fdfcc CALL 0x666b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdfd1u);
        recomp_call(c, 0x666b20u);
    }
    c->eip = 0x5fdfccu; recomp_jump(c, 0x5fdfd1u); return;
}
__attribute__((noinline)) void fn_005fdfd1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xcu);  /* 005fdfd1 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 005fdfd5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fdfd6 MOV ECX,ESI */
    {   /* 005fdfd8 CALL 0x4ce510 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdfddu);
        recomp_call(c, 0x4ce510u);
    }
    c->eip = 0x5fdfd8u; recomp_jump(c, 0x5fdfddu); return;
}
__attribute__((noinline)) void fn_005fdfdd(X86 *RECOMP_CTX c) {
    {   /* 005fdfdd FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 005fdfe1 MOV ECX,ESI */
    {   /* 005fdfe3 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdfe8u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fdfe3u; recomp_jump(c, 0x5fdfe8u); return;
}
__attribute__((noinline)) void fn_005fdfe8(X86 *RECOMP_CTX c) {
    {   /* 005fdfe8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdfeau; recomp_jump(c, 0x5fdfffu); return; }  /* 005fdfea JE 0x5fdfff */
    c->eip = 0x5fdfeau; recomp_jump(c, 0x5fdfecu); return;
}
__attribute__((noinline)) void fn_005fdfec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fdfec MOV ECX,EAX */
    {   /* 005fdfee CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fdff3u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x5fdfeeu; recomp_jump(c, 0x5fdff3u); return;
}
__attribute__((noinline)) void fn_005fdff3(X86 *RECOMP_CTX c) {
    {   /* 005fdff3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fdff5u; recomp_jump(c, 0x5fdfffu); return; }  /* 005fdff5 JE 0x5fdfff */
    c->eip = 0x5fdff5u; recomp_jump(c, 0x5fdff7u); return;
}
__attribute__((noinline)) void fn_005fdff7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd088u));  /* 005fdff7 FLD float ptr [0xadd088] */
    c->eip = 0x5fdffdu; recomp_jump(c, 0x5fe005u); return;  /* 005fdffd JMP 0x5fe005 */
}
__attribute__((noinline)) void fn_005fdfff(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadcfe8u));  /* 005fdfff FLD float ptr [0xadcfe8] */
    c->eip = 0x5fdfffu; recomp_jump(c, 0x5fe005u); return;
}
__attribute__((noinline)) void fn_005fe005(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 005fe005 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 005fe007 FADD ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 005fe009 FLD float ptr [ESP + 0x1c] */
    {   /* 005fe00d FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fe00f FNSTSW AX */
    fdrop(c);  /* 005fe011 FSTP ST0 */
    {   /* 005fe013 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe016u; recomp_jump(c, 0x5fe036u); return; }  /* 005fe016 JNE 0x5fe036 */
    c->eip = 0x5fe016u; recomp_jump(c, 0x5fe018u); return;
}
__attribute__((noinline)) void fn_005fe018(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe018 MOV ECX,ESI */
    {   /* 005fe01a CALL 0x5d4ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe01fu);
        recomp_call(c, 0x5d4ad0u);
    }
    c->eip = 0x5fe01au; recomp_jump(c, 0x5fe01fu); return;
}
__attribute__((noinline)) void fn_005fe01f(X86 *RECOMP_CTX c) {
    {   /* 005fe01f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe021u; recomp_jump(c, 0x5fe0bbu); return; }  /* 005fe021 JE 0x5fe0bb */
    c->eip = 0x5fe021u; recomp_jump(c, 0x5fe027u); return;
}
__attribute__((noinline)) void fn_005fe027(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe027 MOV ECX,ESI */
    {   /* 005fe029 CALL 0x5d7d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe02eu);
        recomp_call(c, 0x5d7d00u);
    }
    c->eip = 0x5fe029u; recomp_jump(c, 0x5fe02eu); return;
}
__attribute__((noinline)) void fn_005fe02e(X86 *RECOMP_CTX c) {
    {   /* 005fe02e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fe02f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fe030 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fe033 RET 0x4 */
}
__attribute__((noinline)) void fn_005fe036(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe036 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 005fe039 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe03bu; recomp_jump(c, 0x5fe066u); return; }  /* 005fe03b JE 0x5fe066 */
    c->eip = 0x5fe03bu; recomp_jump(c, 0x5fe03du); return;
}
__attribute__((noinline)) void fn_005fe03d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005fe03d MOV EAX,dword ptr [ECX] */
    {   /* 005fe03f CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe045u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe03fu; recomp_jump(c, 0x5fe045u); return;
}
__attribute__((noinline)) void fn_005fe045(X86 *RECOMP_CTX c) {
    {   /* 005fe045 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe047u; recomp_jump(c, 0x5fe066u); return; }  /* 005fe047 JE 0x5fe066 */
    c->eip = 0x5fe047u; recomp_jump(c, 0x5fe049u); return;
}
__attribute__((noinline)) void fn_005fe049(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe049 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe04c MOV EDX,dword ptr [ECX] */
    {   /* 005fe04e CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe054u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe04eu; recomp_jump(c, 0x5fe054u); return;
}
__attribute__((noinline)) void fn_005fe054(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fe054 MOV ECX,EAX */
    {   /* 005fe056 CALL 0x55b100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe05bu);
        recomp_call(c, 0x55b100u);
    }
    c->eip = 0x5fe056u; recomp_jump(c, 0x5fe05bu); return;
}
__attribute__((noinline)) void fn_005fe05b(X86 *RECOMP_CTX c) {
    {   /* 005fe05b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe05du; recomp_jump(c, 0x5fe066u); return; }  /* 005fe05d JE 0x5fe066 */
    c->eip = 0x5fe05du; recomp_jump(c, 0x5fe05fu); return;
}
__attribute__((noinline)) void fn_005fe05f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe05f MOV ECX,ESI */
    {   /* 005fe061 CALL 0x5d7d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe066u);
        recomp_call(c, 0x5d7d00u);
    }
    c->eip = 0x5fe061u; recomp_jump(c, 0x5fe066u); return;
}
__attribute__((noinline)) void fn_005fe066(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005fe066 MOV EAX,dword ptr [ESI + 0x58] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 005fe069 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 005fe06c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe06eu; recomp_jump(c, 0x5fe0afu); return; }  /* 005fe06e JE 0x5fe0af */
    c->eip = 0x5fe06eu; recomp_jump(c, 0x5fe070u); return;
}
__attribute__((noinline)) void fn_005fe070(X86 *RECOMP_CTX c) {
    {   /* 005fe070 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fe071 MOV ECX,EAX */
    c->r[2] = rd32(c->r[1]);  /* 005fe073 MOV EDX,dword ptr [ECX] */
    {   /* 005fe075 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005fe076 MOV EDI,EAX */
    c->r[3] = c->r[0];  /* 005fe078 MOV EBX,EAX */
    c->r[5] = c->r[0];  /* 005fe07a MOV EBP,EAX */
    {   /* 005fe07c CALL dword ptr [EDX + 0x38c] */
        uint32_t t_ = rd32((c->r[2] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe082u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe07cu; recomp_jump(c, 0x5fe082u); return;
}
__attribute__((noinline)) void fn_005fe082(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fe082 MOV ECX,EDI */
    {   /* 005fe084 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 005fe085 MOV EAX,dword ptr [EDI] */
    {   /* 005fe087 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe08du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe087u; recomp_jump(c, 0x5fe08du); return;
}
__attribute__((noinline)) void fn_005fe08d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fe08d MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fe08f MOV ECX,EBX */
    {   /* 005fe091 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe092 CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe098u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe092u; recomp_jump(c, 0x5fe098u); return;
}
__attribute__((noinline)) void fn_005fe098(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 005fe098 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 005fe09b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 005fe09c MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 005fe09f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe0a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 005fe0a1 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005fe0a4 CALL 0x424210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe0a9u);
        recomp_call(c, 0x424210u);
    }
    c->eip = 0x5fe0a4u; recomp_jump(c, 0x5fe0a9u); return;
}
__attribute__((noinline)) void fn_005fe0a9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 005fe0a9 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 005fe0ad POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fe0ae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5fe0aeu; recomp_jump(c, 0x5fe0afu); return;
}
__attribute__((noinline)) void fn_005fe0af(X86 *RECOMP_CTX c) {
    {   /* 005fe0af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe0b1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe0b3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe0b4 MOV ECX,ESI */
    {   /* 005fe0b6 CALL 0x5de6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe0bbu);
        recomp_call(c, 0x5de6a0u);
    }
    c->eip = 0x5fe0b6u; recomp_jump(c, 0x5fe0bbu); return;
}
__attribute__((noinline)) void fn_005fe0bb(X86 *RECOMP_CTX c) {
    {   /* 005fe0bb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5fe0bbu; recomp_jump(c, 0x5fe0bcu); return;
}
__attribute__((noinline)) void fn_005fe0bc(X86 *RECOMP_CTX c) {
    {   /* 005fe0bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fe0bd ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fe0c0 RET 0x4 */
}
__attribute__((noinline)) void fn_005fe0d0(X86 *RECOMP_CTX c) {
    {   /* 005fe0d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fe0d1 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005fe0d3 MOV EAX,dword ptr [ESI] */
    {   /* 005fe0d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe0d7 CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe0ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe0d7u; recomp_jump(c, 0x5fe0ddu); return;
}
__attribute__((noinline)) void fn_005fe0dd(X86 *RECOMP_CTX c) {
    {   /* 005fe0dd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe0dfu; recomp_jump(c, 0x5fe218u); return; }  /* 005fe0df JNE 0x5fe218 */
    c->eip = 0x5fe0dfu; recomp_jump(c, 0x5fe0e5u); return;
}
__attribute__((noinline)) void fn_005fe0e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fe0e5 MOV EDX,dword ptr [ESI] */
    {   /* 005fe0e7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe0e9 MOV ECX,ESI */
    {   /* 005fe0eb CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe0f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe0ebu; recomp_jump(c, 0x5fe0f1u); return;
}
__attribute__((noinline)) void fn_005fe0f1(X86 *RECOMP_CTX c) {
    {   /* 005fe0f1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe0f3u; recomp_jump(c, 0x5fe218u); return; }  /* 005fe0f3 JNE 0x5fe218 */
    c->eip = 0x5fe0f3u; recomp_jump(c, 0x5fe0f9u); return;
}
__attribute__((noinline)) void fn_005fe0f9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe0f9 MOV ECX,ESI */
    {   /* 005fe0fb CALL 0x5d4ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe100u);
        recomp_call(c, 0x5d4ad0u);
    }
    c->eip = 0x5fe0fbu; recomp_jump(c, 0x5fe100u); return;
}
__attribute__((noinline)) void fn_005fe100(X86 *RECOMP_CTX c) {
    {   /* 005fe100 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe102u; recomp_jump(c, 0x5fe218u); return; }  /* 005fe102 JNE 0x5fe218 */
    c->eip = 0x5fe102u; recomp_jump(c, 0x5fe108u); return;
}
__attribute__((noinline)) void fn_005fe108(X86 *RECOMP_CTX c) {
    {   /* 005fe108 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe10a MOV ECX,ESI */
    {   /* 005fe10c CALL 0x5d4c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe111u);
        recomp_call(c, 0x5d4c10u);
    }
    c->eip = 0x5fe10cu; recomp_jump(c, 0x5fe111u); return;
}
__attribute__((noinline)) void fn_005fe111(X86 *RECOMP_CTX c) {
    {   /* 005fe111 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe113u; recomp_jump(c, 0x5fe218u); return; }  /* 005fe113 JNE 0x5fe218 */
    c->eip = 0x5fe113u; recomp_jump(c, 0x5fe119u); return;
}
__attribute__((noinline)) void fn_005fe119(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fe119 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fe11b MOV ECX,ESI */
    {   /* 005fe11d CALL dword ptr [EAX + 0x354] */
        uint32_t t_ = rd32((c->r[0] + 0x354u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe123u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe11du; recomp_jump(c, 0x5fe123u); return;
}
__attribute__((noinline)) void fn_005fe123(X86 *RECOMP_CTX c) {
    {   /* 005fe123 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe125u; recomp_jump(c, 0x5fe218u); return; }  /* 005fe125 JNE 0x5fe218 */
    c->eip = 0x5fe125u; recomp_jump(c, 0x5fe12bu); return;
}
__attribute__((noinline)) void fn_005fe12b(X86 *RECOMP_CTX c) {
    {   /* 005fe12b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 005fe12c MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 005fe130 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe132u; recomp_jump(c, 0x5fe13eu); return; }  /* 005fe132 JE 0x5fe13e */
    c->eip = 0x5fe132u; recomp_jump(c, 0x5fe134u); return;
}
__attribute__((noinline)) void fn_005fe134(X86 *RECOMP_CTX c) {
    {   /* 005fe134 CMP dword ptr [EDI + 0x54],0x1 */
        uint32_t ad_ = (c->r[7] + 0x54u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5fe138u; recomp_jump(c, 0x5fe217u); return; }  /* 005fe138 JGE 0x5fe217 */
    c->eip = 0x5fe138u; recomp_jump(c, 0x5fe13eu); return;
}
__attribute__((noinline)) void fn_005fe13e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fe13e MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fe140 MOV ECX,ESI */
    {   /* 005fe142 CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe148u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe142u; recomp_jump(c, 0x5fe148u); return;
}
__attribute__((noinline)) void fn_005fe148(X86 *RECOMP_CTX c) {
    {   /* 005fe148 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe14au; recomp_jump(c, 0x5fe16eu); return; }  /* 005fe14a JE 0x5fe16e */
    c->eip = 0x5fe14au; recomp_jump(c, 0x5fe14cu); return;
}
__attribute__((noinline)) void fn_005fe14c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fe14c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fe14e MOV ECX,ESI */
    {   /* 005fe150 CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe156u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe150u; recomp_jump(c, 0x5fe156u); return;
}
__attribute__((noinline)) void fn_005fe156(X86 *RECOMP_CTX c) {
    {   /* 005fe156 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x5fe159u; recomp_jump(c, 0x5fe16eu); return; }  /* 005fe159 JE 0x5fe16e */
    c->eip = 0x5fe159u; recomp_jump(c, 0x5fe15bu); return;
}
__attribute__((noinline)) void fn_005fe15b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fe15b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fe15d MOV ECX,ESI */
    {   /* 005fe15f CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe165u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe15fu; recomp_jump(c, 0x5fe165u); return;
}
__attribute__((noinline)) void fn_005fe165(X86 *RECOMP_CTX c) {
    {   /* 005fe165 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe168u; recomp_jump(c, 0x5fe217u); return; }  /* 005fe168 JNE 0x5fe217 */
    c->eip = 0x5fe168u; recomp_jump(c, 0x5fe16eu); return;
}
__attribute__((noinline)) void fn_005fe16e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe16e MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe171 MOV EAX,dword ptr [ECX] */
    {   /* 005fe173 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe175 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe17bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe175u; recomp_jump(c, 0x5fe17bu); return;
}
__attribute__((noinline)) void fn_005fe17b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe17b MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe17e MOV EDX,dword ptr [ECX] */
    {   /* 005fe180 CALL dword ptr [EDX + 0x498] */
        uint32_t t_ = rd32((c->r[2] + 0x498u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe186u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe180u; recomp_jump(c, 0x5fe186u); return;
}
__attribute__((noinline)) void fn_005fe186(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe186 MOV ECX,ESI */
    {   /* 005fe188 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe18du);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5fe188u; recomp_jump(c, 0x5fe18du); return;
}
__attribute__((noinline)) void fn_005fe18d(X86 *RECOMP_CTX c) {
    {   /* 005fe18d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe18fu; recomp_jump(c, 0x5fe1aau); return; }  /* 005fe18f JE 0x5fe1aa */
    c->eip = 0x5fe18fu; recomp_jump(c, 0x5fe191u); return;
}
__attribute__((noinline)) void fn_005fe191(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe191 MOV ECX,ESI */
    {   /* 005fe193 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe198u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5fe193u; recomp_jump(c, 0x5fe198u); return;
}
__attribute__((noinline)) void fn_005fe198(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fe198 MOV ECX,EAX */
    {   /* 005fe19a CALL 0x55b100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe19fu);
        recomp_call(c, 0x55b100u);
    }
    c->eip = 0x5fe19au; recomp_jump(c, 0x5fe19fu); return;
}
__attribute__((noinline)) void fn_005fe19f(X86 *RECOMP_CTX c) {
    {   /* 005fe19f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe1a1u; recomp_jump(c, 0x5fe1aau); return; }  /* 005fe1a1 JE 0x5fe1aa */
    c->eip = 0x5fe1a1u; recomp_jump(c, 0x5fe1a3u); return;
}
__attribute__((noinline)) void fn_005fe1a3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe1a3 MOV ECX,ESI */
    {   /* 005fe1a5 CALL 0x5d7d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe1aau);
        recomp_call(c, 0x5d7d00u);
    }
    c->eip = 0x5fe1a5u; recomp_jump(c, 0x5fe1aau); return;
}
__attribute__((noinline)) void fn_005fe1aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe1aa MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe1ad MOV EAX,dword ptr [ECX] */
    {   /* 005fe1af CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe1b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe1afu; recomp_jump(c, 0x5fe1b2u); return;
}
__attribute__((noinline)) void fn_005fe1b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe1b2 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 005fe1b5 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 005fe1b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe1bau; recomp_jump(c, 0x5fe1f9u); return; }  /* 005fe1ba JE 0x5fe1f9 */
    c->eip = 0x5fe1bau; recomp_jump(c, 0x5fe1bcu); return;
}
__attribute__((noinline)) void fn_005fe1bc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005fe1bc MOV EDX,dword ptr [ECX] */
    {   /* 005fe1be PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe1bf PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005fe1c0 MOV EDI,ECX */
    c->r[3] = c->r[1];  /* 005fe1c2 MOV EBX,ECX */
    c->r[5] = c->r[1];  /* 005fe1c4 MOV EBP,ECX */
    {   /* 005fe1c6 CALL dword ptr [EDX + 0x38c] */
        uint32_t t_ = rd32((c->r[2] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe1ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe1c6u; recomp_jump(c, 0x5fe1ccu); return;
}
__attribute__((noinline)) void fn_005fe1cc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fe1cc MOV ECX,EDI */
    {   /* 005fe1ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 005fe1cf MOV EAX,dword ptr [EDI] */
    {   /* 005fe1d1 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe1d7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe1d1u; recomp_jump(c, 0x5fe1d7u); return;
}
__attribute__((noinline)) void fn_005fe1d7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fe1d7 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fe1d9 MOV ECX,EBX */
    {   /* 005fe1db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe1dc CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe1e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe1dcu; recomp_jump(c, 0x5fe1e2u); return;
}
__attribute__((noinline)) void fn_005fe1e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 005fe1e2 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 005fe1e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 005fe1e6 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 005fe1e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe1ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 005fe1eb LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005fe1ee CALL 0x424210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe1f3u);
        recomp_call(c, 0x424210u);
    }
    c->eip = 0x5fe1eeu; recomp_jump(c, 0x5fe1f3u); return;
}
__attribute__((noinline)) void fn_005fe1f3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 005fe1f3 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 005fe1f7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fe1f8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5fe1f8u; recomp_jump(c, 0x5fe1f9u); return;
}
__attribute__((noinline)) void fn_005fe1f9(X86 *RECOMP_CTX c) {
    {   /* 005fe1f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe1fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe1fd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe1fe MOV ECX,ESI */
    {   /* 005fe200 CALL 0x5de6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe205u);
        recomp_call(c, 0x5de6a0u);
    }
    c->eip = 0x5fe200u; recomp_jump(c, 0x5fe205u); return;
}
__attribute__((noinline)) void fn_005fe205(X86 *RECOMP_CTX c) {
    {   /* 005fe205 INC dword ptr [EDI + 0x54] */
        uint32_t ad_ = (c->r[7] + 0x54u);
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
    c->r[6] = rd32((c->r[6] + 0x58u));  /* 005fe208 MOV ESI,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[6]);  /* 005fe20b MOV EDX,dword ptr [ESI] */
    {   /* 005fe20d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe20f MOV ECX,ESI */
    {   /* 005fe211 CALL dword ptr [EDX + 0x178] */
        uint32_t t_ = rd32((c->r[2] + 0x178u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe217u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe211u; recomp_jump(c, 0x5fe217u); return;
}
__attribute__((noinline)) void fn_005fe217(X86 *RECOMP_CTX c) {
    {   /* 005fe217 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5fe217u; recomp_jump(c, 0x5fe218u); return;
}
__attribute__((noinline)) void fn_005fe218(X86 *RECOMP_CTX c) {
    {   /* 005fe218 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fe219 RET 0x4 */
}
__attribute__((noinline)) void fn_005fe220(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005fe220 MOV EAX,dword ptr [ECX] */
    {   /* 005fe222 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe224 PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe229 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe22e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe230 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe236u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe230u; recomp_jump(c, 0x5fe236u); return;
}
__attribute__((noinline)) void fn_005fe236(X86 *RECOMP_CTX c) {
    {   /* 005fe236 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe237 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe23cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fe237u; recomp_jump(c, 0x5fe23cu); return;
}
__attribute__((noinline)) void fn_005fe23c(X86 *RECOMP_CTX c) {
    {   /* 005fe23c ADD ESP,0x14 */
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
    c->r[1] = c->r[0];  /* 005fe23f MOV ECX,EAX */
    c->eip = 0x5fe241u; recomp_jump(c, 0x51ddc0u); return;  /* 005fe241 JMP 0x51ddc0 */
}
__attribute__((noinline)) void fn_005fe250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005fe250 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005fe256 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe258 PUSH 0x9843ac */
        uint32_t v_ = 0x9843acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe25d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005fe25e MOV dword ptr FS:[0x0],ESP */
    {   /* 005fe265 SUB ESP,0x8 */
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
    {   /* 005fe268 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe269 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fe26a MOV ESI,ECX */
    {   /* 005fe26c CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe271u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x5fe26cu; recomp_jump(c, 0x5fe271u); return;
}
__attribute__((noinline)) void fn_005fe271(X86 *RECOMP_CTX c) {
    {   /* 005fe271 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe273u; recomp_jump(c, 0x5fe5b3u); return; }  /* 005fe273 JNE 0x5fe5b3 */
    c->eip = 0x5fe273u; recomp_jump(c, 0x5fe279u); return;
}
__attribute__((noinline)) void fn_005fe279(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 005fe279 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[1] = c->r[3];  /* 005fe27d MOV ECX,EBX */
    {   /* 005fe27f CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe284u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x5fe27fu; recomp_jump(c, 0x5fe284u); return;
}
__attribute__((noinline)) void fn_005fe284(X86 *RECOMP_CTX c) {
    {   /* 005fe284 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe286u; recomp_jump(c, 0x5fe5b3u); return; }  /* 005fe286 JNE 0x5fe5b3 */
    c->eip = 0x5fe286u; recomp_jump(c, 0x5fe28cu); return;
}
__attribute__((noinline)) void fn_005fe28c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005fe28c MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005fe28f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[0] + 0x8u));  /* 005fe290 MOV EBP,dword ptr [EAX + 0x8] */
    {   /* 005fe293 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe294 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe296 CMP EBX,EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 005fe298 MOV dword ptr [ESP + 0x14],EBP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 005fe29c MOV dword ptr [ESP + 0x28],EDI */
    if (c->eflags_zf) { c->eip = 0x5fe2a0u; recomp_jump(c, 0x5fe59cu); return; }  /* 005fe2a0 JE 0x5fe59c */
    c->eip = 0x5fe2a0u; recomp_jump(c, 0x5fe2a6u); return;
}
__attribute__((noinline)) void fn_005fe2a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fe2a6 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fe2a8 MOV ECX,EBX */
    {   /* 005fe2aa CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe2b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe2aau; recomp_jump(c, 0x5fe2b0u); return;
}
__attribute__((noinline)) void fn_005fe2b0(X86 *RECOMP_CTX c) {
    {   /* 005fe2b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe2b2u; recomp_jump(c, 0x5fe2d6u); return; }  /* 005fe2b2 JE 0x5fe2d6 */
    c->eip = 0x5fe2b2u; recomp_jump(c, 0x5fe2b4u); return;
}
__attribute__((noinline)) void fn_005fe2b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fe2b4 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fe2b6 MOV ECX,EBX */
    {   /* 005fe2b8 CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe2beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe2b8u; recomp_jump(c, 0x5fe2beu); return;
}
__attribute__((noinline)) void fn_005fe2be(X86 *RECOMP_CTX c) {
    {   /* 005fe2be CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x5fe2c1u; recomp_jump(c, 0x5fe2d6u); return; }  /* 005fe2c1 JE 0x5fe2d6 */
    c->eip = 0x5fe2c1u; recomp_jump(c, 0x5fe2c3u); return;
}
__attribute__((noinline)) void fn_005fe2c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fe2c3 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fe2c5 MOV ECX,EBX */
    {   /* 005fe2c7 CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe2cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe2c7u; recomp_jump(c, 0x5fe2cdu); return;
}
__attribute__((noinline)) void fn_005fe2cd(X86 *RECOMP_CTX c) {
    {   /* 005fe2cd CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe2d0u; recomp_jump(c, 0x5fe59cu); return; }  /* 005fe2d0 JNE 0x5fe59c */
    c->eip = 0x5fe2d0u; recomp_jump(c, 0x5fe2d6u); return;
}
__attribute__((noinline)) void fn_005fe2d6(X86 *RECOMP_CTX c) {
    {   /* 005fe2d6 CMP EBX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[3], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe2dcu; recomp_jump(c, 0x5fe313u); return; }  /* 005fe2dc JE 0x5fe313 */
    c->eip = 0x5fe2dcu; recomp_jump(c, 0x5fe2deu); return;
}
__attribute__((noinline)) void fn_005fe2de(X86 *RECOMP_CTX c) {
    {   /* 005fe2de PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe2e0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe2e5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fe2e0u; recomp_jump(c, 0x5fe2e5u); return;
}
__attribute__((noinline)) void fn_005fe2e5(X86 *RECOMP_CTX c) {
    {   /* 005fe2e5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005fe2e8 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 005fe2ec CMP EAX,EDI */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 005fe2ee MOV dword ptr [ESP + 0x20],EDI */
    if (c->eflags_zf) { c->eip = 0x5fe2f2u; recomp_jump(c, 0x5fe305u); return; }  /* 005fe2f2 JE 0x5fe305 */
    c->eip = 0x5fe2f2u; recomp_jump(c, 0x5fe2f4u); return;
}
__attribute__((noinline)) void fn_005fe2f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005fe2f4 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 005fe2f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe2f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe2fa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe2fb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fe2fc MOV ECX,EAX */
    {   /* 005fe2fe CALL 0x69e0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe303u);
        recomp_call(c, 0x69e0d0u);
    }
    c->eip = 0x5fe2feu; recomp_jump(c, 0x5fe303u); return;
}
__attribute__((noinline)) void fn_005fe303(X86 *RECOMP_CTX c) {
    c->eip = 0x5fe303u; recomp_jump(c, 0x5fe307u); return;  /* 005fe303 JMP 0x5fe307 */
}
__attribute__((noinline)) void fn_005fe305(X86 *RECOMP_CTX c) {
    {   /* 005fe305 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fe305u; recomp_jump(c, 0x5fe307u); return;
}
__attribute__((noinline)) void fn_005fe307(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 005fe307 MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005fe30f MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x5fe30fu; recomp_jump(c, 0x5fe313u); return;
}
__attribute__((noinline)) void fn_005fe313(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe313 MOV ECX,ESI */
    {   /* 005fe315 CALL 0x5e3720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe31au);
        recomp_call(c, 0x5e3720u);
    }
    c->eip = 0x5fe315u; recomp_jump(c, 0x5fe31au); return;
}
__attribute__((noinline)) void fn_005fe31a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fe31a MOV EDX,dword ptr [ESI] */
    {   /* 005fe31c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe31d MOV ECX,ESI */
    {   /* 005fe31f CALL dword ptr [EDX + 0x340] */
        uint32_t t_ = rd32((c->r[2] + 0x340u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe325u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe31fu; recomp_jump(c, 0x5fe325u); return;
}
__attribute__((noinline)) void fn_005fe325(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe325 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe328 MOV EAX,dword ptr [ECX] */
    {   /* 005fe32a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe32b CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe331u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe32bu; recomp_jump(c, 0x5fe331u); return;
}
__attribute__((noinline)) void fn_005fe331(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fe331 MOV EDX,dword ptr [ESI] */
    {   /* 005fe333 PUSH 0x2f */
        uint32_t v_ = 0x2fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe335 MOV ECX,ESI */
    {   /* 005fe337 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe33du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe337u; recomp_jump(c, 0x5fe33du); return;
}
__attribute__((noinline)) void fn_005fe33d(X86 *RECOMP_CTX c) {
    {   /* 005fe33d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5fe33fu; recomp_jump(c, 0x5fe34fu); return; }  /* 005fe33f JLE 0x5fe34f */
    c->eip = 0x5fe33fu; recomp_jump(c, 0x5fe341u); return;
}
__attribute__((noinline)) void fn_005fe341(X86 *RECOMP_CTX c) {
    {   /* 005fe341 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe342 PUSH 0x49564e49 */
        uint32_t v_ = 0x49564e49u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 005fe347 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 005fe34a CALL 0x68ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe34fu);
        recomp_call(c, 0x68ab60u);
    }
    c->eip = 0x5fe34au; recomp_jump(c, 0x5fe34fu); return;
}
__attribute__((noinline)) void fn_005fe34f(X86 *RECOMP_CTX c) {
    {   /* 005fe34f CMP EBX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[3], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe355u; recomp_jump(c, 0x5fe368u); return; }  /* 005fe355 JE 0x5fe368 */
    c->eip = 0x5fe355u; recomp_jump(c, 0x5fe357u); return;
}
__attribute__((noinline)) void fn_005fe357(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005fe357 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005fe35b CALL 0x69e160 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe360u);
        recomp_call(c, 0x69e160u);
    }
    c->eip = 0x5fe35bu; recomp_jump(c, 0x5fe360u); return;
}
__attribute__((noinline)) void fn_005fe360(X86 *RECOMP_CTX c) {
    {   /* 005fe360 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe362u; recomp_jump(c, 0x5fe59cu); return; }  /* 005fe362 JE 0x5fe59c */
    c->eip = 0x5fe362u; recomp_jump(c, 0x5fe368u); return;
}
__attribute__((noinline)) void fn_005fe368(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005fe368 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005fe36b CMP dword ptr [EAX + 0x8],EDI */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x5fe36eu; recomp_jump(c, 0x5fe3b2u); return; }  /* 005fe36e JE 0x5fe3b2 */
    c->eip = 0x5fe36eu; recomp_jump(c, 0x5fe370u); return;
}
__attribute__((noinline)) void fn_005fe370(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fe370 MOV ECX,EAX */
    c->r[2] = c->r[0];  /* 005fe372 MOV EDX,EAX */
    c->r[7] = c->r[0];  /* 005fe374 MOV EDI,EAX */
    c->r[5] = c->r[0];  /* 005fe376 MOV EBP,EAX */
    c->r[0] = rd32(c->r[1]);  /* 005fe378 MOV EAX,dword ptr [ECX] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 005fe37a MOV dword ptr [ESP + 0x10],EDX */
    {   /* 005fe37e CALL dword ptr [EAX + 0x38c] */
        uint32_t t_ = rd32((c->r[0] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe384u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe37eu; recomp_jump(c, 0x5fe384u); return;
}
__attribute__((noinline)) void fn_005fe384(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fe384 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005fe386 MOV ECX,EDI */
    {   /* 005fe388 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe389 CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe38fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe389u; recomp_jump(c, 0x5fe38fu); return;
}
__attribute__((noinline)) void fn_005fe38f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005fe38f MOV ECX,EBP */
    {   /* 005fe391 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[5]);  /* 005fe392 MOV EAX,dword ptr [EBP] */
    {   /* 005fe395 CALL dword ptr [EAX + 0xc8] */
        uint32_t t_ = rd32((c->r[0] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe39bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe395u; recomp_jump(c, 0x5fe39bu); return;
}
__attribute__((noinline)) void fn_005fe39b(X86 *RECOMP_CTX c) {
    {   /* 005fe39b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[5];  /* 005fe39c MOV EAX,EBP */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 005fe39e MOV ECX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 005fe3a1 MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 005fe3a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe3a5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 005fe3a6 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005fe3a9 CALL 0x424210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe3aeu);
        recomp_call(c, 0x424210u);
    }
    c->eip = 0x5fe3a9u; recomp_jump(c, 0x5fe3aeu); return;
}
__attribute__((noinline)) void fn_005fe3ae(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 005fe3ae MOV EBP,dword ptr [ESP + 0x14] */
    c->eip = 0x5fe3aeu; recomp_jump(c, 0x5fe3b2u); return;
}
__attribute__((noinline)) void fn_005fe3b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe3b2 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe3b5 MOV EAX,dword ptr [ECX] */
    {   /* 005fe3b7 CALL dword ptr [EAX + 0x498] */
        uint32_t t_ = rd32((c->r[0] + 0x498u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe3bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe3b7u; recomp_jump(c, 0x5fe3bdu); return;
}
__attribute__((noinline)) void fn_005fe3bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe3bd MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe3c0 MOV EDX,dword ptr [ECX] */
    {   /* 005fe3c2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe3c3 CALL dword ptr [EDX + 0x48c] */
        uint32_t t_ = rd32((c->r[2] + 0x48cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe3c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe3c3u; recomp_jump(c, 0x5fe3c9u); return;
}
__attribute__((noinline)) void fn_005fe3c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 005fe3c9 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe3cc MOV EAX,dword ptr [ECX] */
    {   /* 005fe3ce CALL dword ptr [EAX + 0x498] */
        uint32_t t_ = rd32((c->r[0] + 0x498u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe3d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe3ceu; recomp_jump(c, 0x5fe3d4u); return;
}
__attribute__((noinline)) void fn_005fe3d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 005fe3d4 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe3d7 MOV EDX,dword ptr [ECX] */
    {   /* 005fe3d9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe3da CALL dword ptr [EDX + 0x48c] */
        uint32_t t_ = rd32((c->r[2] + 0x48cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe3e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe3dau; recomp_jump(c, 0x5fe3e0u); return;
}
__attribute__((noinline)) void fn_005fe3e0(X86 *RECOMP_CTX c) {
    {   /* 005fe3e0 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe3e2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe3e7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fe3e2u; recomp_jump(c, 0x5fe3e7u); return;
}
__attribute__((noinline)) void fn_005fe3e7(X86 *RECOMP_CTX c) {
    {   /* 005fe3e7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005fe3ea MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005fe3ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x1u));  /* 005fe3f0 MOV dword ptr [ESP + 0x20],0x1 */
    if (c->eflags_zf) { c->eip = 0x5fe3f8u; recomp_jump(c, 0x5fe40cu); return; }  /* 005fe3f8 JE 0x5fe40c */
    c->eip = 0x5fe3f8u; recomp_jump(c, 0x5fe3fau); return;
}
__attribute__((noinline)) void fn_005fe3fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005fe3fa MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005fe3fe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe3ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe400 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fe401 MOV ECX,EAX */
    {   /* 005fe403 CALL 0x6152b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe408u);
        recomp_call(c, 0x6152b0u);
    }
    c->eip = 0x5fe403u; recomp_jump(c, 0x5fe408u); return;
}
__attribute__((noinline)) void fn_005fe408(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fe408 MOV EDI,EAX */
    c->eip = 0x5fe40au; recomp_jump(c, 0x5fe40eu); return;  /* 005fe40a JMP 0x5fe40e */
}
__attribute__((noinline)) void fn_005fe40c(X86 *RECOMP_CTX c) {
    {   /* 005fe40c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fe40cu; recomp_jump(c, 0x5fe40eu); return;
}
__attribute__((noinline)) void fn_005fe40e(X86 *RECOMP_CTX c) {
    {   /* 005fe40e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 005fe410 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 005fe414 MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[7] + 0x40u), (uint32_t)(c->r[2]));  /* 005fe41c MOV dword ptr [EDI + 0x40],EDX */
    if (c->eflags_zf) { c->eip = 0x5fe41fu; recomp_jump(c, 0x5fe46fu); return; }  /* 005fe41f JE 0x5fe46f */
    c->eip = 0x5fe41fu; recomp_jump(c, 0x5fe421u); return;
}
__attribute__((noinline)) void fn_005fe421(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005fe421 MOV EAX,dword ptr [EBP + 0x1c] */
    c->r[0] = shr32_f(c, c->r[0], 0xcu);  /* 005fe424 SHR EAX,0xc */
    {   /* 005fe427 AND EAX,0xffffff01 */
        uint32_t r_ = (c->r[0] & 0xffffff01u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe42c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe42d MOV ECX,EDI */
    {   /* 005fe42f CALL 0x5fdd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe434u);
        recomp_call(c, 0x5fdd20u);
    }
    c->eip = 0x5fe42fu; recomp_jump(c, 0x5fe434u); return;
}
__attribute__((noinline)) void fn_005fe434(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 005fe434 MOV ECX,dword ptr [EBP + 0x1c] */
    c->r[1] = shr32_f(c, c->r[1], 0x17u);  /* 005fe437 SHR ECX,0x17 */
    {   /* 005fe43a AND ECX,0xffffff01 */
        uint32_t r_ = (c->r[1] & 0xffffff01u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe440 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe441 MOV ECX,EDI */
    {   /* 005fe443 CALL 0x5fdd50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe448u);
        recomp_call(c, 0x5fdd50u);
    }
    c->eip = 0x5fe443u; recomp_jump(c, 0x5fe448u); return;
}
__attribute__((noinline)) void fn_005fe448(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x1cu));  /* 005fe448 MOV EDX,dword ptr [EBP + 0x1c] */
    c->r[2] = shr32_f(c, c->r[2], 0x14u);  /* 005fe44b SHR EDX,0x14 */
    {   /* 005fe44e AND EDX,0xffffff01 */
        uint32_t r_ = (c->r[2] & 0xffffff01u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe454 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe455 MOV ECX,EDI */
    {   /* 005fe457 CALL 0x5fddb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe45cu);
        recomp_call(c, 0x5fddb0u);
    }
    c->eip = 0x5fe457u; recomp_jump(c, 0x5fe45cu); return;
}
__attribute__((noinline)) void fn_005fe45c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005fe45c MOV EAX,dword ptr [EBP + 0x1c] */
    c->r[0] = shr32_f(c, c->r[0], 0x15u);  /* 005fe45f SHR EAX,0x15 */
    {   /* 005fe462 AND EAX,0xffffff01 */
        uint32_t r_ = (c->r[0] & 0xffffff01u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe467 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe468 MOV ECX,EDI */
    {   /* 005fe46a CALL 0x5fdd80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe46fu);
        recomp_call(c, 0x5fdd80u);
    }
    c->eip = 0x5fe46au; recomp_jump(c, 0x5fe46fu); return;
}
__attribute__((noinline)) void fn_005fe46f(X86 *RECOMP_CTX c) {
    {   /* 005fe46f PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe471 MOV ECX,EDI */
    {   /* 005fe473 CALL 0x55c090 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe478u);
        recomp_call(c, 0x55c090u);
    }
    c->eip = 0x5fe473u; recomp_jump(c, 0x5fe478u); return;
}
__attribute__((noinline)) void fn_005fe478(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 005fe478 MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 005fe47b OR EAX,0x6 */
        uint32_t r_ = (c->r[0] | 0x6u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe47e PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fe480 MOV dword ptr [EDI + 0x1c],EAX */
    {   /* 005fe483 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe488u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fe483u; recomp_jump(c, 0x5fe488u); return;
}
__attribute__((noinline)) void fn_005fe488(X86 *RECOMP_CTX c) {
    {   /* 005fe488 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 005fe48b MOV dword ptr [ESP + 0x30],EAX */
    {   /* 005fe48f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x2u));  /* 005fe491 MOV dword ptr [ESP + 0x20],0x2 */
    if (c->eflags_zf) { c->eip = 0x5fe499u; recomp_jump(c, 0x5fe4a6u); return; }  /* 005fe499 JE 0x5fe4a6 */
    c->eip = 0x5fe499u; recomp_jump(c, 0x5fe49bu); return;
}
__attribute__((noinline)) void fn_005fe49b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fe49b MOV ECX,EAX */
    {   /* 005fe49d CALL 0x55d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe4a2u);
        recomp_call(c, 0x55d440u);
    }
    c->eip = 0x5fe49du; recomp_jump(c, 0x5fe4a2u); return;
}
__attribute__((noinline)) void fn_005fe4a2(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005fe4a2 MOV EBP,EAX */
    c->eip = 0x5fe4a4u; recomp_jump(c, 0x5fe4a8u); return;  /* 005fe4a4 JMP 0x5fe4a8 */
}
__attribute__((noinline)) void fn_005fe4a6(X86 *RECOMP_CTX c) {
    {   /* 005fe4a6 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fe4a6u; recomp_jump(c, 0x5fe4a8u); return;
}
__attribute__((noinline)) void fn_005fe4a8(X86 *RECOMP_CTX c) {
    {   /* 005fe4a8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fe4aa MOV ECX,EBP */
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 005fe4ac MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 005fe4b4 CALL 0x55d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe4b9u);
        recomp_call(c, 0x55d4e0u);
    }
    c->eip = 0x5fe4b4u; recomp_jump(c, 0x5fe4b9u); return;
}
__attribute__((noinline)) void fn_005fe4b9(X86 *RECOMP_CTX c) {
    {   /* 005fe4b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fe4ba MOV ECX,EBP */
    {   /* 005fe4bc CALL 0x55d580 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe4c1u);
        recomp_call(c, 0x55d580u);
    }
    c->eip = 0x5fe4bcu; recomp_jump(c, 0x5fe4c1u); return;
}
__attribute__((noinline)) void fn_005fe4c1(X86 *RECOMP_CTX c) {
    {   /* 005fe4c1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe4c2 MOV ECX,EDI */
    {   /* 005fe4c4 CALL 0x559de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe4c9u);
        recomp_call(c, 0x559de0u);
    }
    c->eip = 0x5fe4c4u; recomp_jump(c, 0x5fe4c9u); return;
}
__attribute__((noinline)) void fn_005fe4c9(X86 *RECOMP_CTX c) {
    {   /* 005fe4c9 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe4cbu; recomp_jump(c, 0x5fe4ddu); return; }  /* 005fe4cb JE 0x5fe4dd */
    c->eip = 0x5fe4cbu; recomp_jump(c, 0x5fe4cdu); return;
}
__attribute__((noinline)) void fn_005fe4cd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005fe4cd MOV ECX,EBP */
    {   /* 005fe4cf CALL 0x55d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe4d4u);
        recomp_call(c, 0x55d4c0u);
    }
    c->eip = 0x5fe4cfu; recomp_jump(c, 0x5fe4d4u); return;
}
__attribute__((noinline)) void fn_005fe4d4(X86 *RECOMP_CTX c) {
    {   /* 005fe4d4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe4d5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe4dau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fe4d5u; recomp_jump(c, 0x5fe4dau); return;
}
__attribute__((noinline)) void fn_005fe4da(X86 *RECOMP_CTX c) {
    {   /* 005fe4da ADD ESP,0x4 */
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
    c->eip = 0x5fe4dau; recomp_jump(c, 0x5fe4ddu); return;
}
__attribute__((noinline)) void fn_005fe4dd(X86 *RECOMP_CTX c) {
    {   /* 005fe4dd PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe4df CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe4e4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fe4dfu; recomp_jump(c, 0x5fe4e4u); return;
}
__attribute__((noinline)) void fn_005fe4e4(X86 *RECOMP_CTX c) {
    {   /* 005fe4e4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 005fe4e7 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 005fe4eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3u));  /* 005fe4ed MOV dword ptr [ESP + 0x20],0x3 */
    if (c->eflags_zf) { c->eip = 0x5fe4f5u; recomp_jump(c, 0x5fe502u); return; }  /* 005fe4f5 JE 0x5fe502 */
    c->eip = 0x5fe4f5u; recomp_jump(c, 0x5fe4f7u); return;
}
__attribute__((noinline)) void fn_005fe4f7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fe4f7 MOV ECX,EAX */
    {   /* 005fe4f9 CALL 0x55dbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe4feu);
        recomp_call(c, 0x55dbe0u);
    }
    c->eip = 0x5fe4f9u; recomp_jump(c, 0x5fe4feu); return;
}
__attribute__((noinline)) void fn_005fe4fe(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005fe4fe MOV EBP,EAX */
    c->eip = 0x5fe500u; recomp_jump(c, 0x5fe504u); return;  /* 005fe500 JMP 0x5fe504 */
}
__attribute__((noinline)) void fn_005fe502(X86 *RECOMP_CTX c) {
    {   /* 005fe502 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fe502u; recomp_jump(c, 0x5fe504u); return;
}
__attribute__((noinline)) void fn_005fe504(X86 *RECOMP_CTX c) {
    {   /* 005fe504 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe505 MOV ECX,EDI */
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 005fe507 MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 005fe50f CALL 0x559e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe514u);
        recomp_call(c, 0x559e90u);
    }
    c->eip = 0x5fe50fu; recomp_jump(c, 0x5fe514u); return;
}
__attribute__((noinline)) void fn_005fe514(X86 *RECOMP_CTX c) {
    {   /* 005fe514 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe516u; recomp_jump(c, 0x5fe528u); return; }  /* 005fe516 JE 0x5fe528 */
    c->eip = 0x5fe516u; recomp_jump(c, 0x5fe518u); return;
}
__attribute__((noinline)) void fn_005fe518(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005fe518 MOV ECX,EBP */
    {   /* 005fe51a CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe51fu);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x5fe51au; recomp_jump(c, 0x5fe51fu); return;
}
__attribute__((noinline)) void fn_005fe51f(X86 *RECOMP_CTX c) {
    {   /* 005fe51f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe520 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe525u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fe520u; recomp_jump(c, 0x5fe525u); return;
}
__attribute__((noinline)) void fn_005fe525(X86 *RECOMP_CTX c) {
    {   /* 005fe525 ADD ESP,0x4 */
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
    c->eip = 0x5fe525u; recomp_jump(c, 0x5fe528u); return;
}
__attribute__((noinline)) void fn_005fe528(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 005fe528 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 005fe52b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x18u), (uint32_t)(0xau));  /* 005fe52d MOV dword ptr [EDI + 0x18],0xa */
    {   /* 005fe534 CALL 0x55dc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe539u);
        recomp_call(c, 0x55dc30u);
    }
    c->eip = 0x5fe534u; recomp_jump(c, 0x5fe539u); return;
}
__attribute__((noinline)) void fn_005fe539(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 005fe539 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 005fe53c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe53d CALL 0x55dc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe542u);
        recomp_call(c, 0x55dc60u);
    }
    c->eip = 0x5fe53du; recomp_jump(c, 0x5fe542u); return;
}
__attribute__((noinline)) void fn_005fe542(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe542 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe545 MOV EDX,dword ptr [ECX] */
    {   /* 005fe547 CALL dword ptr [EDX + 0x368] */
        uint32_t t_ = rd32((c->r[2] + 0x368u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe54du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe547u; recomp_jump(c, 0x5fe54du); return;
}
__attribute__((noinline)) void fn_005fe54d(X86 *RECOMP_CTX c) {
    {   /* 005fe54d CMP EAX,0x4 */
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
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 005fe550 MOV ECX,dword ptr [EDI + 0x28] */
    if (!c->eflags_zf) { c->eip = 0x5fe553u; recomp_jump(c, 0x5fe55cu); return; }  /* 005fe553 JNE 0x5fe55c */
    c->eip = 0x5fe553u; recomp_jump(c, 0x5fe555u); return;
}
__attribute__((noinline)) void fn_005fe555(X86 *RECOMP_CTX c) {
    {   /* 005fe555 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5fe55au; recomp_jump(c, 0x5fe55eu); return;  /* 005fe55a JMP 0x5fe55e */
}
__attribute__((noinline)) void fn_005fe55c(X86 *RECOMP_CTX c) {
    {   /* 005fe55c PUSH 0x5a */
        uint32_t v_ = 0x5au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5fe55cu; recomp_jump(c, 0x5fe55eu); return;
}
__attribute__((noinline)) void fn_005fe55e(X86 *RECOMP_CTX c) {
    {   /* 005fe55e CALL 0x668b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe563u);
        recomp_call(c, 0x668b30u);
    }
    c->eip = 0x5fe55eu; recomp_jump(c, 0x5fe563u); return;
}
__attribute__((noinline)) void fn_005fe563(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe563 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe566 MOV EAX,dword ptr [ECX] */
    {   /* 005fe568 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe56bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe568u; recomp_jump(c, 0x5fe56bu); return;
}
__attribute__((noinline)) void fn_005fe56b(X86 *RECOMP_CTX c) {
    {   /* 005fe56b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe56d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe56f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe570 MOV ECX,ESI */
    {   /* 005fe572 CALL 0x5de6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe577u);
        recomp_call(c, 0x5de6a0u);
    }
    c->eip = 0x5fe572u; recomp_jump(c, 0x5fe577u); return;
}
__attribute__((noinline)) void fn_005fe577(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 005fe577 MOV AL,byte ptr [ESP + 0x2c] */
    {   /* 005fe57b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe57du; recomp_jump(c, 0x5fe585u); return; }  /* 005fe57d JE 0x5fe585 */
    c->eip = 0x5fe57du; recomp_jump(c, 0x5fe57fu); return;
}
__attribute__((noinline)) void fn_005fe57f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x58u));  /* 005fe57f MOV ESI,dword ptr [ESI + 0x58] */
    {   /* 005fe582 INC dword ptr [ESI + 0x4] */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    c->eip = 0x5fe582u; recomp_jump(c, 0x5fe585u); return;
}
__attribute__((noinline)) void fn_005fe585(X86 *RECOMP_CTX c) {
    {   /* 005fe585 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fe586 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fe587 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005fe588 MOV AL,0x1 */
    {   /* 005fe58a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005fe58b MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fe58f MOV dword ptr FS:[0x0],ECX */
    {   /* 005fe596 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fe599 RET 0xc */
}
__attribute__((noinline)) void fn_005fe59c(X86 *RECOMP_CTX c) {
    {   /* 005fe59c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fe59d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fe59e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fe59f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe5a1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005fe5a2 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fe5a6 MOV dword ptr FS:[0x0],ECX */
    {   /* 005fe5ad ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fe5b0 RET 0xc */
}
__attribute__((noinline)) void fn_005fe5b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005fe5b3 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005fe5b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fe5b8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe5ba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fe5bb MOV dword ptr FS:[0x0],ECX */
    {   /* 005fe5c2 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 005fe5c5 RET 0xc */
}
__attribute__((noinline)) void fn_005fe5d0(X86 *RECOMP_CTX c) {
    {   /* 005fe5d0 ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 005fe5d3 CALL 0x41e4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe5d8u);
        recomp_call(c, 0x41e4e0u);
    }
    c->eip = 0x5fe5d3u; recomp_jump(c, 0x5fe5d8u); return;
}
__attribute__((noinline)) void fn_005fe5d8(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));  /* 005fe5d8 FCOM float ptr [0x9eb4e0] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fe5de FNSTSW AX */
    {   /* 005fe5e0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5fe5e3u; recomp_jump(c, 0x5fe5fau); return; }  /* 005fe5e3 JP 0x5fe5fa */
    c->eip = 0x5fe5e3u; recomp_jump(c, 0x5fe5e5u); return;
}
__attribute__((noinline)) void fn_005fe5e5(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 005fe5e5 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fe5eb FNSTSW AX */
    {   /* 005fe5ed TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe5f0u; recomp_jump(c, 0x5fe5fau); return; }  /* 005fe5f0 JNE 0x5fe5fa */
    c->eip = 0x5fe5f0u; recomp_jump(c, 0x5fe5f2u); return;
}
__attribute__((noinline)) void fn_005fe5f2(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005fe5f2 FSTP ST0 */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005fe5f4 FLD float ptr [0x9eb4e0] */
    c->eip = 0x5fe5f4u; recomp_jump(c, 0x5fe5fau); return;
}
__attribute__((noinline)) void fn_005fe5fa(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fe5fa RET */
}
__attribute__((noinline)) void fn_005fe600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005fe600 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005fe604 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005fe605 MOV EDI,ECX */
    {   /* 005fe607 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x44u);  /* 005fe608 LEA ECX,dword ptr [EDI + 0x44] */
    {   /* 005fe60b CALL 0x424330 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe610u);
        recomp_call(c, 0x424330u);
    }
    c->eip = 0x5fe60bu; recomp_jump(c, 0x5fe610u); return;
}
__attribute__((noinline)) void fn_005fe610(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 005fe610 FLD float ptr [ESP + 0x8] */
    {   /* 005fe614 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fe61a FNSTSW AX */
    {   /* 005fe61c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe61fu; recomp_jump(c, 0x5fe690u); return; }  /* 005fe61f JNE 0x5fe690 */
    c->eip = 0x5fe61fu; recomp_jump(c, 0x5fe621u); return;
}
__attribute__((noinline)) void fn_005fe621(X86 *RECOMP_CTX c) {
    {   /* 005fe621 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xad51d4u);  /* 005fe622 MOV ESI,dword ptr [0xad51d4] */
    {   /* 005fe628 CMP EDI,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x5fe62au; recomp_jump(c, 0x5fe68fu); return; }  /* 005fe62a JNE 0x5fe68f */
    c->eip = 0x5fe62au; recomp_jump(c, 0x5fe62cu); return;
}
__attribute__((noinline)) void fn_005fe62c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005fe62c FLD float ptr [ESP + 0xc] */
    {   /* 005fe630 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe635u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5fe630u; recomp_jump(c, 0x5fe635u); return;
}
__attribute__((noinline)) void fn_005fe635(X86 *RECOMP_CTX c) {
    {   /* 005fe635 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe636 MOV ECX,ESI */
    {   /* 005fe638 CALL 0x649d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe63du);
        recomp_call(c, 0x649d60u);
    }
    c->eip = 0x5fe638u; recomp_jump(c, 0x5fe63du); return;
}
__attribute__((noinline)) void fn_005fe63d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005fe63d MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32((c->r[1] + 0x668u));  /* 005fe643 MOV EAX,dword ptr [ECX + 0x668] */
    fpush_int(c, (int32_t)rd32((c->r[1] + 0x668u)));  /* 005fe649 FILD dword ptr [ECX + 0x668] */
    {   /* 005fe64f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5fe651u; recomp_jump(c, 0x5fe659u); return; }  /* 005fe651 JGE 0x5fe659 */
    c->eip = 0x5fe651u; recomp_jump(c, 0x5fe653u); return;
}
__attribute__((noinline)) void fn_005fe653(X86 *RECOMP_CTX c) {
    {   /* 005fe653 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x5fe653u; recomp_jump(c, 0x5fe659u); return;
}
__attribute__((noinline)) void fn_005fe659(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005fe659 MOV EDX,dword ptr [ECX] */
    {   /* 005fe65b FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005fe65f CALL dword ptr [EDX + 0x250] */
        uint32_t t_ = rd32((c->r[2] + 0x250u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe665u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe65fu; recomp_jump(c, 0x5fe665u); return;
}
__attribute__((noinline)) void fn_005fe665(X86 *RECOMP_CTX c) {
    {   /* 005fe665 FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fe669 FNSTSW AX */
    {   /* 005fe66b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe66eu; recomp_jump(c, 0x5fe68fu); return; }  /* 005fe66e JNE 0x5fe68f */
    c->eip = 0x5fe66eu; recomp_jump(c, 0x5fe670u); return;
}
__attribute__((noinline)) void fn_005fe670(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005fe670 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005fe676 MOV EAX,dword ptr [ECX] */
    {   /* 005fe678 CALL dword ptr [EAX + 0x250] */
        uint32_t t_ = rd32((c->r[0] + 0x250u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe67eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe678u; recomp_jump(c, 0x5fe67eu); return;
}
__attribute__((noinline)) void fn_005fe67e(X86 *RECOMP_CTX c) {
    {   /* 005fe67e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe683u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5fe67eu; recomp_jump(c, 0x5fe683u); return;
}
__attribute__((noinline)) void fn_005fe683(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005fe683 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[1] + 0x668u), (uint32_t)(c->r[0]));  /* 005fe689 MOV dword ptr [ECX + 0x668],EAX */
    c->eip = 0x5fe689u; recomp_jump(c, 0x5fe68fu); return;
}
__attribute__((noinline)) void fn_005fe68f(X86 *RECOMP_CTX c) {
    {   /* 005fe68f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5fe68fu; recomp_jump(c, 0x5fe690u); return;
}
__attribute__((noinline)) void fn_005fe690(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fe690 MOV EDX,dword ptr [EDI] */
    {   /* 005fe692 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe697 MOV ECX,EDI */
    {   /* 005fe699 CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe69cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe699u; recomp_jump(c, 0x5fe69cu); return;
}
__attribute__((noinline)) void fn_005fe69c(X86 *RECOMP_CTX c) {
    {   /* 005fe69c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fe69d RET 0x4 */
}
__attribute__((noinline)) void fn_005fe6a0(X86 *RECOMP_CTX c) {
    {   /* 005fe6a0 SUB ESP,0xc */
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
    {   /* 005fe6a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005fe6a4 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x58u));  /* 005fe6a6 MOV EAX,dword ptr [EBX + 0x58] */
    {   /* 005fe6a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[3]));  /* 005fe6ab MOV dword ptr [ESP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x5fe6afu; recomp_jump(c, 0x5fea49u); return; }  /* 005fe6af JE 0x5fea49 */
    c->eip = 0x5fe6afu; recomp_jump(c, 0x5fe6b5u); return;
}
__attribute__((noinline)) void fn_005fe6b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fe6b5 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fe6bb CALL 0x4529a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe6c0u);
        recomp_call(c, 0x4529a0u);
    }
    c->eip = 0x5fe6bbu; recomp_jump(c, 0x5fe6c0u); return;
}
__attribute__((noinline)) void fn_005fe6c0(X86 *RECOMP_CTX c) {
    {   /* 005fe6c0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe6c2u; recomp_jump(c, 0x5fea49u); return; }  /* 005fe6c2 JNE 0x5fea49 */
    c->eip = 0x5fe6c2u; recomp_jump(c, 0x5fe6c8u); return;
}
__attribute__((noinline)) void fn_005fe6c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 005fe6c8 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 005fe6cb MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 005fe6ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe6d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe6d1u; recomp_jump(c, 0x5fea60u); return; }  /* 005fe6d1 JE 0x5fea60 */
    c->eip = 0x5fe6d1u; recomp_jump(c, 0x5fe6d7u); return;
}
__attribute__((noinline)) void fn_005fe6d7(X86 *RECOMP_CTX c) {
    {   /* 005fe6d7 CMP byte ptr [EAX + 0x20],0x12 */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0x12u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe6dbu; recomp_jump(c, 0x5fea60u); return; }  /* 005fe6db JNE 0x5fea60 */
    c->eip = 0x5fe6dbu; recomp_jump(c, 0x5fe6e1u); return;
}
__attribute__((noinline)) void fn_005fe6e1(X86 *RECOMP_CTX c) {
    {   /* 005fe6e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe6e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe6e4 PUSH 0xab1c4c */
        uint32_t v_ = 0xab1c4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe6e9 PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe6ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe6f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe6f1 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe6f6u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fe6f1u; recomp_jump(c, 0x5fe6f6u); return;
}
__attribute__((noinline)) void fn_005fe6f6(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fe6f6 MOV EDI,EAX */
    {   /* 005fe6f8 ADD ESP,0x14 */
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
    {   /* 005fe6fb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005fe6fd MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x5fe701u; recomp_jump(c, 0x5fea47u); return; }  /* 005fe701 JE 0x5fea47 */
    c->eip = 0x5fe701u; recomp_jump(c, 0x5fe707u); return;
}
__attribute__((noinline)) void fn_005fe707(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 005fe707 MOV EAX,dword ptr [EDI + 0x3c] */
    {   /* 005fe70a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe70cu; recomp_jump(c, 0x5fe715u); return; }  /* 005fe70c JE 0x5fe715 */
    c->eip = 0x5fe70cu; recomp_jump(c, 0x5fe70eu); return;
}
__attribute__((noinline)) void fn_005fe70e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fe70e MOV ECX,EDI */
    {   /* 005fe710 CALL 0x614a30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe715u);
        recomp_call(c, 0x614a30u);
    }
    c->eip = 0x5fe710u; recomp_jump(c, 0x5fe715u); return;
}
__attribute__((noinline)) void fn_005fe715(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fe715 MOV ECX,EDI */
    {   /* 005fe717 CALL 0x6149e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe71cu);
        recomp_call(c, 0x6149e0u);
    }
    c->eip = 0x5fe717u; recomp_jump(c, 0x5fe71cu); return;
}
__attribute__((noinline)) void fn_005fe71c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fe71c MOV ECX,EDI */
    c->r[6] = c->r[0];  /* 005fe71e MOV ESI,EAX */
    {   /* 005fe720 CALL 0x6149f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe725u);
        recomp_call(c, 0x6149f0u);
    }
    c->eip = 0x5fe720u; recomp_jump(c, 0x5fe725u); return;
}
__attribute__((noinline)) void fn_005fe725(X86 *RECOMP_CTX c) {
    {   /* 005fe725 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4cdcu;  /* 005fe726 MOV ECX,0xae4cdc */
    c->r[7] = c->r[0];  /* 005fe72b MOV EDI,EAX */
    {   /* 005fe72d CALL 0x62fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe732u);
        recomp_call(c, 0x62fcb0u);
    }
    c->eip = 0x5fe72du; recomp_jump(c, 0x5fe732u); return;
}
__attribute__((noinline)) void fn_005fe732(X86 *RECOMP_CTX c) {
    {   /* 005fe732 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4cdcu;  /* 005fe733 MOV ECX,0xae4cdc */
    {   /* 005fe738 CALL 0x62fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe73du);
        recomp_call(c, 0x62fcb0u);
    }
    c->eip = 0x5fe738u; recomp_jump(c, 0x5fe73du); return;
}
__attribute__((noinline)) void fn_005fe73d(X86 *RECOMP_CTX c) {
    {   /* 005fe73d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe73fu; recomp_jump(c, 0x5fe74cu); return; }  /* 005fe73f JE 0x5fe74c */
    c->eip = 0x5fe73fu; recomp_jump(c, 0x5fe741u); return;
}
__attribute__((noinline)) void fn_005fe741(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe741 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe744 MOV EAX,dword ptr [ECX] */
    {   /* 005fe746 CALL dword ptr [EAX + 0x4a4] */
        uint32_t t_ = rd32((c->r[0] + 0x4a4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe74cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe746u; recomp_jump(c, 0x5fe74cu); return;
}
__attribute__((noinline)) void fn_005fe74c(X86 *RECOMP_CTX c) {
    {   /* 005fe74c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe74eu; recomp_jump(c, 0x5fe75bu); return; }  /* 005fe74e JE 0x5fe75b */
    c->eip = 0x5fe74eu; recomp_jump(c, 0x5fe750u); return;
}
__attribute__((noinline)) void fn_005fe750(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fe750 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe753 MOV EDX,dword ptr [ECX] */
    {   /* 005fe755 CALL dword ptr [EDX + 0x4a4] */
        uint32_t t_ = rd32((c->r[2] + 0x4a4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe75bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe755u; recomp_jump(c, 0x5fe75bu); return;
}
__attribute__((noinline)) void fn_005fe75b(X86 *RECOMP_CTX c) {
    {   /* 005fe75b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe75du; recomp_jump(c, 0x5fe7a6u); return; }  /* 005fe75d JE 0x5fe7a6 */
    c->eip = 0x5fe75du; recomp_jump(c, 0x5fe75fu); return;
}
__attribute__((noinline)) void fn_005fe75f(X86 *RECOMP_CTX c) {
    {   /* 005fe75f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe761u; recomp_jump(c, 0x5fe7a6u); return; }  /* 005fe761 JE 0x5fe7a6 */
    c->eip = 0x5fe761u; recomp_jump(c, 0x5fe763u); return;
}
__attribute__((noinline)) void fn_005fe763(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe763 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe766 MOV EAX,dword ptr [ECX] */
    {   /* 005fe768 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe769 CALL dword ptr [EAX + 0x47c] */
        uint32_t t_ = rd32((c->r[0] + 0x47cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe76fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe769u; recomp_jump(c, 0x5fe76fu); return;
}
__attribute__((noinline)) void fn_005fe76f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fe76f MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe772 MOV EDX,dword ptr [ECX] */
    {   /* 005fe774 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe775 CALL dword ptr [EDX + 0x47c] */
        uint32_t t_ = rd32((c->r[2] + 0x47cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe77bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe775u; recomp_jump(c, 0x5fe77bu); return;
}
__attribute__((noinline)) void fn_005fe77b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3f800000u;  /* 005fe77b MOV EAX,0x3f800000 */
    wr32((c->r[6] + 0x100u), (uint32_t)(c->r[0]));  /* 005fe780 MOV dword ptr [ESI + 0x100],EAX */
    wr32((c->r[7] + 0x100u), (uint32_t)(c->r[0]));  /* 005fe786 MOV dword ptr [EDI + 0x100],EAX */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe78c MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe78f MOV EAX,dword ptr [ECX] */
    {   /* 005fe791 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe793 CALL dword ptr [EAX + 0x254] */
        uint32_t t_ = rd32((c->r[0] + 0x254u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe799u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe793u; recomp_jump(c, 0x5fe799u); return;
}
__attribute__((noinline)) void fn_005fe799(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fe799 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe79c MOV EDX,dword ptr [ECX] */
    {   /* 005fe79e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe7a0 CALL dword ptr [EDX + 0x254] */
        uint32_t t_ = rd32((c->r[2] + 0x254u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe7a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe7a0u; recomp_jump(c, 0x5fe7a6u); return;
}
__attribute__((noinline)) void fn_005fe7a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fe7a6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fe7a8 MOV ECX,ESI */
    {   /* 005fe7aa CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe7b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe7aau; recomp_jump(c, 0x5fe7b0u); return;
}
__attribute__((noinline)) void fn_005fe7b0(X86 *RECOMP_CTX c) {
    {   /* 005fe7b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe7b2u; recomp_jump(c, 0x5fe7bfu); return; }  /* 005fe7b2 JE 0x5fe7bf */
    c->eip = 0x5fe7b2u; recomp_jump(c, 0x5fe7b4u); return;
}
__attribute__((noinline)) void fn_005fe7b4(X86 *RECOMP_CTX c) {
    {   /* 005fe7b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe7b6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fe7b8 MOV ECX,EAX */
    {   /* 005fe7ba CALL 0x46d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe7bfu);
        recomp_call(c, 0x46d4e0u);
    }
    c->eip = 0x5fe7bau; recomp_jump(c, 0x5fe7bfu); return;
}
__attribute__((noinline)) void fn_005fe7bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005fe7bf MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005fe7c1 MOV ECX,EDI */
    {   /* 005fe7c3 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe7c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe7c3u; recomp_jump(c, 0x5fe7c9u); return;
}
__attribute__((noinline)) void fn_005fe7c9(X86 *RECOMP_CTX c) {
    {   /* 005fe7c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe7cbu; recomp_jump(c, 0x5fe7d8u); return; }  /* 005fe7cb JE 0x5fe7d8 */
    c->eip = 0x5fe7cbu; recomp_jump(c, 0x5fe7cdu); return;
}
__attribute__((noinline)) void fn_005fe7cd(X86 *RECOMP_CTX c) {
    {   /* 005fe7cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe7cf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005fe7d1 MOV ECX,EAX */
    {   /* 005fe7d3 CALL 0x46d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe7d8u);
        recomp_call(c, 0x46d4e0u);
    }
    c->eip = 0x5fe7d3u; recomp_jump(c, 0x5fe7d8u); return;
}
__attribute__((noinline)) void fn_005fe7d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe7d8 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 005fe7db TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe7ddu; recomp_jump(c, 0x5fe7e9u); return; }  /* 005fe7dd JE 0x5fe7e9 */
    c->eip = 0x5fe7ddu; recomp_jump(c, 0x5fe7dfu); return;
}
__attribute__((noinline)) void fn_005fe7df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005fe7df MOV EAX,dword ptr [ECX] */
    {   /* 005fe7e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe7e3 CALL dword ptr [EAX + 0x1dc] */
        uint32_t t_ = rd32((c->r[0] + 0x1dcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe7e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe7e3u; recomp_jump(c, 0x5fe7e9u); return;
}
__attribute__((noinline)) void fn_005fe7e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fe7e9 MOV ECX,dword ptr [EDI + 0x58] */
    {   /* 005fe7ec TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe7eeu; recomp_jump(c, 0x5fe7fau); return; }  /* 005fe7ee JE 0x5fe7fa */
    c->eip = 0x5fe7eeu; recomp_jump(c, 0x5fe7f0u); return;
}
__attribute__((noinline)) void fn_005fe7f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005fe7f0 MOV EDX,dword ptr [ECX] */
    {   /* 005fe7f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe7f4 CALL dword ptr [EDX + 0x1dc] */
        uint32_t t_ = rd32((c->r[2] + 0x1dcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe7fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe7f4u; recomp_jump(c, 0x5fe7fau); return;
}
__attribute__((noinline)) void fn_005fe7fa(X86 *RECOMP_CTX c) {
    {   /* 005fe7fa PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe7fb MOV ECX,EDI */
    {   /* 005fe7fd CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe802u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5fe7fdu; recomp_jump(c, 0x5fe802u); return;
}
__attribute__((noinline)) void fn_005fe802(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe802 MOV ECX,ESI */
    {   /* 005fe804 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe809u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5fe804u; recomp_jump(c, 0x5fe809u); return;
}
__attribute__((noinline)) void fn_005fe809(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005fe809 MOV EAX,dword ptr [ESI] */
    {   /* 005fe80b PUSH 0x30000 */
        uint32_t v_ = 0x30000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe810 MOV ECX,ESI */
    {   /* 005fe812 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe815u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe812u; recomp_jump(c, 0x5fe815u); return;
}
__attribute__((noinline)) void fn_005fe815(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[6] + 0x44u);  /* 005fe815 LEA EBP,dword ptr [ESI + 0x44] */
    c->r[1] = c->r[5];  /* 005fe818 MOV ECX,EBP */
    {   /* 005fe81a CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe81fu);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x5fe81au; recomp_jump(c, 0x5fe81fu); return;
}
__attribute__((noinline)) void fn_005fe81f(X86 *RECOMP_CTX c) {
    {   /* 005fe81f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe821 MOV ECX,dword ptr [ESI + 0x58] */
    if (c->eflags_zf) { c->eip = 0x5fe824u; recomp_jump(c, 0x5fe982u); return; }  /* 005fe824 JE 0x5fe982 */
    c->eip = 0x5fe824u; recomp_jump(c, 0x5fe82au); return;
}
__attribute__((noinline)) void fn_005fe82a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 005fe82a MOV dword ptr [ESP + 0x18],ECX */
    c->r[1] = c->r[5];  /* 005fe82e MOV ECX,EBP */
    {   /* 005fe830 CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe835u);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x5fe830u; recomp_jump(c, 0x5fe835u); return;
}
__attribute__((noinline)) void fn_005fe835(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005fe835 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 005fe839 MOV dword ptr [EDX + 0x8],EAX */
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005fe83c MOV EAX,dword ptr [ESI + 0x58] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 005fe83f MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 005fe842 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fe843 MOV ECX,EBX */
    {   /* 005fe845 CALL 0x5d57d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe84au);
        recomp_call(c, 0x5d57d0u);
    }
    c->eip = 0x5fe845u; recomp_jump(c, 0x5fe84au); return;
}
__attribute__((noinline)) void fn_005fe84a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x58u));  /* 005fe84a MOV EDX,dword ptr [ESI + 0x58] */
    c->r[1] = c->r[5];  /* 005fe84d MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 005fe84f MOV dword ptr [ESP + 0x18],EDX */
    {   /* 005fe853 CALL 0x41e3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe858u);
        recomp_call(c, 0x41e3a0u);
    }
    c->eip = 0x5fe853u; recomp_jump(c, 0x5fe858u); return;
}
__attribute__((noinline)) void fn_005fe858(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005fe858 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 005fe85c MOV dword ptr [ECX + 0x4],EAX */
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005fe85f MOV EAX,dword ptr [ESI + 0x58] */
    c->r[5] = (c->r[3] + 0x44u);  /* 005fe862 LEA EBP,dword ptr [EBX + 0x44] */
    c->r[3] = rd32(c->r[0]);  /* 005fe865 MOV EBX,dword ptr [EAX] */
    c->r[1] = c->r[5];  /* 005fe867 MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005fe869 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005fe86d CALL 0x41e3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe872u);
        recomp_call(c, 0x41e3c0u);
    }
    c->eip = 0x5fe86du; recomp_jump(c, 0x5fe872u); return;
}
__attribute__((noinline)) void fn_005fe872(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005fe872 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005fe876 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe877 CALL dword ptr [EBX + 0xcc] */
        uint32_t t_ = rd32((c->r[3] + 0xccu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe87du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe877u; recomp_jump(c, 0x5fe87du); return;
}
__attribute__((noinline)) void fn_005fe87d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[6]);  /* 005fe87d MOV EBX,dword ptr [ESI] */
    c->r[1] = c->r[5];  /* 005fe87f MOV ECX,EBP */
    {   /* 005fe881 CALL 0x41e3e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe886u);
        recomp_call(c, 0x41e3e0u);
    }
    c->eip = 0x5fe881u; recomp_jump(c, 0x5fe886u); return;
}
__attribute__((noinline)) void fn_005fe886(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe886 MOV ECX,ESI */
    {   /* 005fe888 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe889 CALL dword ptr [EBX + 0x17c] */
        uint32_t t_ = rd32((c->r[3] + 0x17cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe88fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe889u; recomp_jump(c, 0x5fe88fu); return;
}
__attribute__((noinline)) void fn_005fe88f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x58u));  /* 005fe88f MOV EBX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[3]);  /* 005fe892 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[5];  /* 005fe894 MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005fe896 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005fe89a CALL 0x41e400 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe89fu);
        recomp_call(c, 0x41e400u);
    }
    c->eip = 0x5fe89au; recomp_jump(c, 0x5fe89fu); return;
}
__attribute__((noinline)) void fn_005fe89f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005fe89f MOV ECX,EBX */
    {   /* 005fe8a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005fe8a2 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005fe8a6 CALL dword ptr [EAX + 0x390] */
        uint32_t t_ = rd32((c->r[0] + 0x390u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe8acu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe8a6u; recomp_jump(c, 0x5fe8acu); return;
}
__attribute__((noinline)) void fn_005fe8ac(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 005fe8ac LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005fe8af CALL 0x4214b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe8b4u);
        recomp_call(c, 0x4214b0u);
    }
    c->eip = 0x5fe8afu; recomp_jump(c, 0x5fe8b4u); return;
}
__attribute__((noinline)) void fn_005fe8b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad76b4u);  /* 005fe8b4 MOV EDX,dword ptr [0xad76b4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] + 0xccdu))) & 0xffu);  /* 005fe8ba MOV AL,byte ptr [EDX + 0xccd] */
    {   /* 005fe8c0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe8c2u; recomp_jump(c, 0x5fe8cfu); return; }  /* 005fe8c2 JNE 0x5fe8cf */
    c->eip = 0x5fe8c2u; recomp_jump(c, 0x5fe8c4u); return;
}
__attribute__((noinline)) void fn_005fe8c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe8c4 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe8c7 MOV EAX,dword ptr [ECX] */
    {   /* 005fe8c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe8cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe8cc CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe8cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe8ccu; recomp_jump(c, 0x5fe8cfu); return;
}
__attribute__((noinline)) void fn_005fe8cf(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 005fe8cf MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x5fe8cfu; recomp_jump(c, 0x5fe8d3u); return;
}
__attribute__((noinline)) void fn_005fe8d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fe8d3 MOV ECX,EDI */
    {   /* 005fe8d5 CALL 0x5d4a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe8dau);
        recomp_call(c, 0x5d4a70u);
    }
    c->eip = 0x5fe8d5u; recomp_jump(c, 0x5fe8dau); return;
}
__attribute__((noinline)) void fn_005fe8da(X86 *RECOMP_CTX c) {
    {   /* 005fe8da TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe8dcu; recomp_jump(c, 0x5fea27u); return; }  /* 005fe8dc JE 0x5fea27 */
    c->eip = 0x5fe8dcu; recomp_jump(c, 0x5fe8e2u); return;
}
__attribute__((noinline)) void fn_005fe8e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005fe8e2 MOV EAX,dword ptr [EDI] */
    {   /* 005fe8e4 PUSH 0x30000 */
        uint32_t v_ = 0x30000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe8e9 MOV ECX,EDI */
    {   /* 005fe8eb CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe8eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe8ebu; recomp_jump(c, 0x5fe8eeu); return;
}
__attribute__((noinline)) void fn_005fe8ee(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x44u);  /* 005fe8ee LEA ESI,dword ptr [EDI + 0x44] */
    c->r[1] = c->r[6];  /* 005fe8f1 MOV ECX,ESI */
    {   /* 005fe8f3 CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe8f8u);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x5fe8f3u; recomp_jump(c, 0x5fe8f8u); return;
}
__attribute__((noinline)) void fn_005fe8f8(X86 *RECOMP_CTX c) {
    {   /* 005fe8f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fe8fau; recomp_jump(c, 0x5fe9d4u); return; }  /* 005fe8fa JE 0x5fe9d4 */
    c->eip = 0x5fe8fau; recomp_jump(c, 0x5fe900u); return;
}
__attribute__((noinline)) void fn_005fe900(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x58u));  /* 005fe900 MOV EBP,dword ptr [EDI + 0x58] */
    c->r[1] = c->r[6];  /* 005fe903 MOV ECX,ESI */
    {   /* 005fe905 CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe90au);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x5fe905u; recomp_jump(c, 0x5fe90au); return;
}
__attribute__((noinline)) void fn_005fe90a(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 005fe90a MOV dword ptr [EBP + 0x8],EAX */
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fe90d MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 005fe910 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 005fe913 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fe914 MOV ECX,EBX */
    {   /* 005fe916 CALL 0x5d57d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe91bu);
        recomp_call(c, 0x5d57d0u);
    }
    c->eip = 0x5fe916u; recomp_jump(c, 0x5fe91bu); return;
}
__attribute__((noinline)) void fn_005fe91b(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x58u));  /* 005fe91b MOV EBP,dword ptr [EDI + 0x58] */
    c->r[1] = c->r[6];  /* 005fe91e MOV ECX,ESI */
    {   /* 005fe920 CALL 0x41e3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe925u);
        recomp_call(c, 0x41e3a0u);
    }
    c->eip = 0x5fe920u; recomp_jump(c, 0x5fe925u); return;
}
__attribute__((noinline)) void fn_005fe925(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 005fe925 MOV dword ptr [EBP + 0x4],EAX */
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 005fe928 MOV EAX,dword ptr [EDI + 0x58] */
    c->r[5] = rd32(c->r[0]);  /* 005fe92b MOV EBP,dword ptr [EAX] */
    c->r[1] = c->r[6];  /* 005fe92d MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005fe92f MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005fe933 CALL 0x41e3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe938u);
        recomp_call(c, 0x41e3c0u);
    }
    c->eip = 0x5fe933u; recomp_jump(c, 0x5fe938u); return;
}
__attribute__((noinline)) void fn_005fe938(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005fe938 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005fe93c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe93d CALL dword ptr [EBP + 0xcc] */
        uint32_t t_ = rd32((c->r[5] + 0xccu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe943u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe93du; recomp_jump(c, 0x5fe943u); return;
}
__attribute__((noinline)) void fn_005fe943(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 005fe943 MOV EBP,dword ptr [EDI] */
    {   /* 005fe945 ADD EBX,0x44 */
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
    c->r[1] = c->r[3];  /* 005fe948 MOV ECX,EBX */
    {   /* 005fe94a CALL 0x41e3e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe94fu);
        recomp_call(c, 0x41e3e0u);
    }
    c->eip = 0x5fe94au; recomp_jump(c, 0x5fe94fu); return;
}
__attribute__((noinline)) void fn_005fe94f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fe94f MOV ECX,EDI */
    {   /* 005fe951 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe952 CALL dword ptr [EBP + 0x17c] */
        uint32_t t_ = rd32((c->r[5] + 0x17cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe958u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe952u; recomp_jump(c, 0x5fe958u); return;
}
__attribute__((noinline)) void fn_005fe958(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x58u));  /* 005fe958 MOV EBP,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[5]);  /* 005fe95b MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[3];  /* 005fe95e MOV ECX,EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005fe960 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005fe964 CALL 0x41e400 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe969u);
        recomp_call(c, 0x41e400u);
    }
    c->eip = 0x5fe964u; recomp_jump(c, 0x5fe969u); return;
}
__attribute__((noinline)) void fn_005fe969(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005fe969 MOV ECX,EBP */
    {   /* 005fe96b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005fe96c MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005fe970 CALL dword ptr [EAX + 0x390] */
        uint32_t t_ = rd32((c->r[0] + 0x390u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe976u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe970u; recomp_jump(c, 0x5fe976u); return;
}
__attribute__((noinline)) void fn_005fe976(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fe976 MOV ECX,ESI */
    {   /* 005fe978 CALL 0x4214b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fe97du);
        recomp_call(c, 0x4214b0u);
    }
    c->eip = 0x5fe978u; recomp_jump(c, 0x5fe97du); return;
}
__attribute__((noinline)) void fn_005fe97d(X86 *RECOMP_CTX c) {
    c->eip = 0x5fe97du; recomp_jump(c, 0x5fea09u); return;  /* 005fe97d JMP 0x5fea09 */
}
__attribute__((noinline)) void fn_005fe982(X86 *RECOMP_CTX c) {
    {   /* 005fe982 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[5]));  /* 005fe984 MOV dword ptr [ECX + 0x8],EBP */
    c->r[2] = rd32((c->r[6] + 0x58u));  /* 005fe987 MOV EDX,dword ptr [ESI + 0x58] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[5]));  /* 005fe98a MOV dword ptr [EDX + 0x4],EBP */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe98d MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe990 MOV EAX,dword ptr [ECX] */
    {   /* 005fe992 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe993 CALL dword ptr [EAX + 0xcc] */
        uint32_t t_ = rd32((c->r[0] + 0xccu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe999u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe993u; recomp_jump(c, 0x5fe999u); return;
}
__attribute__((noinline)) void fn_005fe999(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fe999 MOV EDX,dword ptr [ESI] */
    {   /* 005fe99b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fe99c MOV ECX,ESI */
    {   /* 005fe99e CALL dword ptr [EDX + 0x17c] */
        uint32_t t_ = rd32((c->r[2] + 0x17cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe9a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe99eu; recomp_jump(c, 0x5fe9a4u); return;
}
__attribute__((noinline)) void fn_005fe9a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe9a4 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fe9a7 MOV EAX,dword ptr [ECX] */
    {   /* 005fe9a9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe9aa CALL dword ptr [EAX + 0x390] */
        uint32_t t_ = rd32((c->r[0] + 0x390u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe9b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe9aau; recomp_jump(c, 0x5fe9b0u); return;
}
__attribute__((noinline)) void fn_005fe9b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005fe9b0 MOV ECX,dword ptr [0xad76b4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0xccdu))) & 0xffu);  /* 005fe9b6 MOV AL,byte ptr [ECX + 0xccd] */
    {   /* 005fe9bc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fe9beu; recomp_jump(c, 0x5fe8d3u); return; }  /* 005fe9be JNE 0x5fe8d3 */
    c->eip = 0x5fe9beu; recomp_jump(c, 0x5fe9c4u); return;
}
__attribute__((noinline)) void fn_005fe9c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fe9c4 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe9c7 MOV EDX,dword ptr [ECX] */
    {   /* 005fe9c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe9cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe9cc CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe9cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe9ccu; recomp_jump(c, 0x5fe9cfu); return;
}
__attribute__((noinline)) void fn_005fe9cf(X86 *RECOMP_CTX c) {
    c->eip = 0x5fe9cfu; recomp_jump(c, 0x5fe8d3u); return;  /* 005fe9cf JMP 0x5fe8d3 */
}
__attribute__((noinline)) void fn_005fe9d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 005fe9d4 MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 005fe9d7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fe9d9 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x5fe9dbu; recomp_jump(c, 0x5fea09u); return; }  /* 005fe9db JE 0x5fea09 */
    c->eip = 0x5fe9dbu; recomp_jump(c, 0x5fe9ddu); return;
}
__attribute__((noinline)) void fn_005fe9dd(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 005fe9dd MOV dword ptr [EAX + 0x8],ESI */
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 005fe9e0 MOV EAX,dword ptr [EDI + 0x58] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 005fe9e3 MOV dword ptr [EAX + 0x4],ESI */
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fe9e6 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fe9e9 MOV EDX,dword ptr [ECX] */
    {   /* 005fe9eb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fe9ec CALL dword ptr [EDX + 0xcc] */
        uint32_t t_ = rd32((c->r[2] + 0xccu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe9f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe9ecu; recomp_jump(c, 0x5fe9f2u); return;
}
__attribute__((noinline)) void fn_005fe9f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005fe9f2 MOV EAX,dword ptr [EDI] */
    {   /* 005fe9f4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fe9f5 MOV ECX,EDI */
    {   /* 005fe9f7 CALL dword ptr [EAX + 0x17c] */
        uint32_t t_ = rd32((c->r[0] + 0x17cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fe9fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fe9f7u; recomp_jump(c, 0x5fe9fdu); return;
}
__attribute__((noinline)) void fn_005fe9fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fe9fd MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fea00 MOV EDX,dword ptr [ECX] */
    {   /* 005fea02 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fea03 CALL dword ptr [EDX + 0x390] */
        uint32_t t_ = rd32((c->r[2] + 0x390u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fea09u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fea03u; recomp_jump(c, 0x5fea09u); return;
}
__attribute__((noinline)) void fn_005fea09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fea09 MOV ECX,dword ptr [EDI + 0x58] */
    {   /* 005fea0c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fea0eu; recomp_jump(c, 0x5fea27u); return; }  /* 005fea0e JE 0x5fea27 */
    c->eip = 0x5fea0eu; recomp_jump(c, 0x5fea10u); return;
}
__attribute__((noinline)) void fn_005fea10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 005fea10 MOV EAX,dword ptr [0xad76b4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0xccdu))) & 0xffu);  /* 005fea15 MOV DL,byte ptr [EAX + 0xccd] */
    {   /* 005fea1b TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fea1du; recomp_jump(c, 0x5fea27u); return; }  /* 005fea1d JNE 0x5fea27 */
    c->eip = 0x5fea1du; recomp_jump(c, 0x5fea1fu); return;
}
__attribute__((noinline)) void fn_005fea1f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005fea1f MOV EDX,dword ptr [ECX] */
    {   /* 005fea21 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fea23 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fea24 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fea27u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fea24u; recomp_jump(c, 0x5fea27u); return;
}
__attribute__((noinline)) void fn_005fea27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fea27 MOV ECX,dword ptr [0xad7800] */
    {   /* 005fea2d CALL 0x4529a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fea32u);
        recomp_call(c, 0x4529a0u);
    }
    c->eip = 0x5fea2du; recomp_jump(c, 0x5fea32u); return;
}
__attribute__((noinline)) void fn_005fea32(X86 *RECOMP_CTX c) {
    {   /* 005fea32 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fea34 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x5fea35u; recomp_jump(c, 0x5fea4eu); return; }  /* 005fea35 JE 0x5fea4e */
    c->eip = 0x5fea35u; recomp_jump(c, 0x5fea37u); return;
}
__attribute__((noinline)) void fn_005fea37(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005fea37 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(0xad7800u);  /* 005fea3b MOV ECX,dword ptr [0xad7800] */
    {   /* 005fea41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fea42 CALL 0x458270 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fea47u);
        recomp_call(c, 0x458270u);
    }
    c->eip = 0x5fea42u; recomp_jump(c, 0x5fea47u); return;
}
__attribute__((noinline)) void fn_005fea47(X86 *RECOMP_CTX c) {
    {   /* 005fea47 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fea48 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5fea48u; recomp_jump(c, 0x5fea49u); return;
}
__attribute__((noinline)) void fn_005fea49(X86 *RECOMP_CTX c) {
    {   /* 005fea49 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fea4a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fea4d RET */
}
__attribute__((noinline)) void fn_005fea4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005fea4e MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 005fea52 MOV EDX,dword ptr [ECX] */
    {   /* 005fea54 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fea56 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fea59u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fea56u; recomp_jump(c, 0x5fea59u); return;
}
__attribute__((noinline)) void fn_005fea59(X86 *RECOMP_CTX c) {
    {   /* 005fea59 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fea5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fea5b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fea5c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fea5f RET */
}
__attribute__((noinline)) void fn_005fea60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005fea60 MOV EAX,dword ptr [ECX] */
    {   /* 005fea62 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fea64 CALL dword ptr [EAX + 0x4c4] */
        uint32_t t_ = rd32((c->r[0] + 0x4c4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fea6au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fea64u; recomp_jump(c, 0x5fea6au); return;
}
__attribute__((noinline)) void fn_005fea6a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 005fea6a MOV ECX,dword ptr [EBX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fea6d MOV EDX,dword ptr [ECX] */
    c->r[6] = c->r[0];  /* 005fea6f MOV ESI,EAX */
    {   /* 005fea71 CALL dword ptr [EDX + 0x4a4] */
        uint32_t t_ = rd32((c->r[2] + 0x4a4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fea77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fea71u; recomp_jump(c, 0x5fea77u); return;
}
__attribute__((noinline)) void fn_005fea77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 005fea77 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fea7a MOV EAX,dword ptr [ECX] */
    {   /* 005fea7c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fea7d CALL dword ptr [EAX + 0x47c] */
        uint32_t t_ = rd32((c->r[0] + 0x47cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fea83u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fea7du; recomp_jump(c, 0x5fea83u); return;
}
__attribute__((noinline)) void fn_005fea83(X86 *RECOMP_CTX c) {
    {   /* 005fea83 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x100u), (uint32_t)(0x3f800000u));  /* 005fea84 MOV dword ptr [EBX + 0x100],0x3f800000 */
    {   /* 005fea8e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fea8f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fea92 RET */
}
__attribute__((noinline)) void fn_005feaa0(X86 *RECOMP_CTX c) {
    {   /* 005feaa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feaa1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 005feaa2 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[6] = c->r[1];  /* 005feaa6 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005feaa8 MOV EAX,dword ptr [ESI] */
    {   /* 005feaaa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feaab CALL dword ptr [EAX + 0x370] */
        uint32_t t_ = rd32((c->r[0] + 0x370u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feab1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feaabu; recomp_jump(c, 0x5feab1u); return;
}
__attribute__((noinline)) void fn_005feab1(X86 *RECOMP_CTX c) {
    {   /* 005feab1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(c->r[6]);  /* 005feab3 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005feab5 MOV ECX,ESI */
    {   /* 005feab7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5feab9u; recomp_jump(c, 0x5feb19u); return; }  /* 005feab9 JE 0x5feb19 */
    c->eip = 0x5feab9u; recomp_jump(c, 0x5feabbu); return;
}
__attribute__((noinline)) void fn_005feabb(X86 *RECOMP_CTX c) {
    {   /* 005feabb PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feabd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feabe CALL dword ptr [EDX + 0x308] */
        uint32_t t_ = rd32((c->r[2] + 0x308u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feac4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feabeu; recomp_jump(c, 0x5feac4u); return;
}
__attribute__((noinline)) void fn_005feac4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005feac4 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005feac6 MOV ECX,ESI */
    {   /* 005feac8 CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feaceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feac8u; recomp_jump(c, 0x5feaceu); return;
}
__attribute__((noinline)) void fn_005feace(X86 *RECOMP_CTX c) {
    {   /* 005feace TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fead0u; recomp_jump(c, 0x5feae4u); return; }  /* 005fead0 JE 0x5feae4 */
    c->eip = 0x5fead0u; recomp_jump(c, 0x5fead2u); return;
}
__attribute__((noinline)) void fn_005fead2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fead2 MOV EDX,dword ptr [ESI] */
    {   /* 005fead4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fead5 MOV ECX,ESI */
    {   /* 005fead7 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feaddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fead7u; recomp_jump(c, 0x5feaddu); return;
}
__attribute__((noinline)) void fn_005feadd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005feadd MOV ECX,EAX */
    {   /* 005feadf CALL 0x605ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5feae4u);
        recomp_call(c, 0x605ed0u);
    }
    c->eip = 0x5feadfu; recomp_jump(c, 0x5feae4u); return;
}
__attribute__((noinline)) void fn_005feae4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005feae4 MOV EAX,dword ptr [ESI] */
    {   /* 005feae6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005feae7 MOV ECX,ESI */
    {   /* 005feae9 CALL dword ptr [EAX + 0x340] */
        uint32_t t_ = rd32((c->r[0] + 0x340u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feaefu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feae9u; recomp_jump(c, 0x5feaefu); return;
}
__attribute__((noinline)) void fn_005feaef(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005feaef MOV ECX,ESI */
    {   /* 005feaf1 CALL 0x5d4ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5feaf6u);
        recomp_call(c, 0x5d4ba0u);
    }
    c->eip = 0x5feaf1u; recomp_jump(c, 0x5feaf6u); return;
}
__attribute__((noinline)) void fn_005feaf6(X86 *RECOMP_CTX c) {
    {   /* 005feaf6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5feaf8u; recomp_jump(c, 0x5feb22u); return; }  /* 005feaf8 JE 0x5feb22 */
    c->eip = 0x5feaf8u; recomp_jump(c, 0x5feafau); return;
}
__attribute__((noinline)) void fn_005feafa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005feafa MOV EAX,dword ptr [0xad51d4] */
    {   /* 005feaff CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x5feb01u; recomp_jump(c, 0x5feb22u); return; }  /* 005feb01 JNE 0x5feb22 */
    c->eip = 0x5feb01u; recomp_jump(c, 0x5feb03u); return;
}
__attribute__((noinline)) void fn_005feb03(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x734u))) & 0xffu);  /* 005feb03 MOV CL,byte ptr [EAX + 0x734] */
    {   /* 005feb09 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5feb0bu; recomp_jump(c, 0x5feb22u); return; }  /* 005feb0b JE 0x5feb22 */
    c->eip = 0x5feb0bu; recomp_jump(c, 0x5feb0du); return;
}
__attribute__((noinline)) void fn_005feb0d(X86 *RECOMP_CTX c) {
    {   /* 005feb0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[0] + 0x734u), (uint8_t)(0x0u));  /* 005feb0e MOV byte ptr [EAX + 0x734],0x0 */
    {   /* 005feb15 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005feb16 RET 0x4 */
}
__attribute__((noinline)) void fn_005feb19(X86 *RECOMP_CTX c) {
    {   /* 005feb19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb1b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb1c CALL dword ptr [EDX + 0x308] */
        uint32_t t_ = rd32((c->r[2] + 0x308u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feb22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feb1cu; recomp_jump(c, 0x5feb22u); return;
}
__attribute__((noinline)) void fn_005feb22(X86 *RECOMP_CTX c) {
    {   /* 005feb22 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005feb23 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005feb24 RET 0x4 */
}
__attribute__((noinline)) void fn_005feb30(X86 *RECOMP_CTX c) {
    {   /* 005feb30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005feb31 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005feb33 MOV EAX,dword ptr [ESI] */
    {   /* 005feb35 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb36 CALL dword ptr [EAX + 0x1a0] */
        uint32_t t_ = rd32((c->r[0] + 0x1a0u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feb3cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feb36u; recomp_jump(c, 0x5feb3cu); return;
}
__attribute__((noinline)) void fn_005feb3c(X86 *RECOMP_CTX c) {
    {   /* 005feb3c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5feb3eu; recomp_jump(c, 0x5febe2u); return; }  /* 005feb3e JNE 0x5febe2 */
    c->eip = 0x5feb3eu; recomp_jump(c, 0x5feb44u); return;
}
__attribute__((noinline)) void fn_005feb44(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 005feb44 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32(0xad51d4u);  /* 005feb48 MOV EAX,dword ptr [0xad51d4] */
    {   /* 005feb4d CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x5feb4fu; recomp_jump(c, 0x5feb5fu); return; }  /* 005feb4f JNE 0x5feb5f */
    c->eip = 0x5feb4fu; recomp_jump(c, 0x5feb51u); return;
}
__attribute__((noinline)) void fn_005feb51(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x610u))) & 0xffu);  /* 005feb51 MOV CL,byte ptr [EAX + 0x610] */
    {   /* 005feb57 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5feb59u; recomp_jump(c, 0x5febe2u); return; }  /* 005feb59 JNE 0x5febe2 */
    c->eip = 0x5feb59u; recomp_jump(c, 0x5feb5fu); return;
}
__attribute__((noinline)) void fn_005feb5f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005feb5f MOV ECX,ESI */
    {   /* 005feb61 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5feb66u);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x5feb61u; recomp_jump(c, 0x5feb66u); return;
}
__attribute__((noinline)) void fn_005feb66(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005feb66 MOV EDX,dword ptr [EAX] */
    {   /* 005feb68 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005feb6a MOV ECX,EAX */
    {   /* 005feb6c CALL dword ptr [EDX + 0x16c] */
        uint32_t t_ = rd32((c->r[2] + 0x16cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5feb72u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feb6cu; recomp_jump(c, 0x5feb72u); return;
}
__attribute__((noinline)) void fn_005feb72(X86 *RECOMP_CTX c) {
    {   /* 005feb72 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5feb74u; recomp_jump(c, 0x5febe2u); return; }  /* 005feb74 JNE 0x5febe2 */
    c->eip = 0x5feb74u; recomp_jump(c, 0x5feb76u); return;
}
__attribute__((noinline)) void fn_005feb76(X86 *RECOMP_CTX c) {
    {   /* 005feb76 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb78 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb7a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb7c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb7e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb80 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005feb81 MOV ECX,ESI */
    {   /* 005feb83 CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x5feb88u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x5feb83u; recomp_jump(c, 0x5feb88u); return;
}
__attribute__((noinline)) void fn_005feb88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005feb88 MOV EAX,dword ptr [ESI] */
    {   /* 005feb8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb8b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005feb8e PUSH 0x21 */
        uint32_t v_ = 0x21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005feb90 MOV ECX,ESI */
    {   /* 005feb92 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feb98u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feb92u; recomp_jump(c, 0x5feb98u); return;
}
__attribute__((noinline)) void fn_005feb98(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005feb98 MOV EDX,dword ptr [ESI] */
    {   /* 005feb9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb9b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feb9d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005feb9e MOV ECX,ESI */
    {   /* 005feba0 CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feba6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feba0u; recomp_jump(c, 0x5feba6u); return;
}
__attribute__((noinline)) void fn_005feba6(X86 *RECOMP_CTX c) {
    {   /* 005feba6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feba7 CALL 0x53ac50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5febacu);
        recomp_call(c, 0x53ac50u);
    }
    c->eip = 0x5feba7u; recomp_jump(c, 0x5febacu); return;
}
__attribute__((noinline)) void fn_005febac(X86 *RECOMP_CTX c) {
    {   /* 005febac ADD ESP,0x20 */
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
    {   /* 005febaf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5febb1u; recomp_jump(c, 0x5febe2u); return; }  /* 005febb1 JG 0x5febe2 */
    c->eip = 0x5febb1u; recomp_jump(c, 0x5febb3u); return;
}
__attribute__((noinline)) void fn_005febb3(X86 *RECOMP_CTX c) {
    {   /* 005febb3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5febb5u; recomp_jump(c, 0x5febcdu); return; }  /* 005febb5 JE 0x5febcd */
    c->eip = 0x5febb5u; recomp_jump(c, 0x5febb7u); return;
}
__attribute__((noinline)) void fn_005febb7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x5cu);  /* 005febb7 LEA EAX,dword ptr [EDI + 0x5c] */
    {   /* 005febba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 005febbb LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 005febbe CALL 0x68a640 */
        c->r[4] -= 4; wr32(c->r[4], 0x5febc3u);
        recomp_call(c, 0x68a640u);
    }
    c->eip = 0x5febbeu; recomp_jump(c, 0x5febc3u); return;
}
__attribute__((noinline)) void fn_005febc3(X86 *RECOMP_CTX c) {
    {   /* 005febc3 NEG AL */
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
    {   /* 005febc5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005febc6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005febc7 SBB EAX,EAX */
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
    {   /* 005febc9 INC EAX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005febca RET 0x4 */
}
__attribute__((noinline)) void fn_005febcd(X86 *RECOMP_CTX c) {
    {   /* 005febcd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005febcf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 005febd0 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 005febd3 CALL 0x68a640 */
        c->r[4] -= 4; wr32(c->r[4], 0x5febd8u);
        recomp_call(c, 0x68a640u);
    }
    c->eip = 0x5febd3u; recomp_jump(c, 0x5febd8u); return;
}
__attribute__((noinline)) void fn_005febd8(X86 *RECOMP_CTX c) {
    {   /* 005febd8 NEG AL */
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
    {   /* 005febda POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005febdb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005febdc SBB EAX,EAX */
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
    {   /* 005febde INC EAX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005febdf RET 0x4 */
}
__attribute__((noinline)) void fn_005febe2(X86 *RECOMP_CTX c) {
    {   /* 005febe2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005febe3 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005febe5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005febe6 RET 0x4 */
}
__attribute__((noinline)) void fn_005febf0(X86 *RECOMP_CTX c) {
    {   /* 005febf0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005febf1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005febf2 MOV ESI,ECX */
    {   /* 005febf4 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005febf6 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5febfbu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5febf6u; recomp_jump(c, 0x5febfbu); return;
}
__attribute__((noinline)) void fn_005febfb(X86 *RECOMP_CTX c) {
    {   /* 005febfb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5febfdu; recomp_jump(c, 0x5fec11u); return; }  /* 005febfd JE 0x5fec11 */
    c->eip = 0x5febfdu; recomp_jump(c, 0x5febffu); return;
}
__attribute__((noinline)) void fn_005febff(X86 *RECOMP_CTX c) {
    {   /* 005febff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fec00 MOV ECX,ESI */
    {   /* 005fec02 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fec07u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5fec02u; recomp_jump(c, 0x5fec07u); return;
}
__attribute__((noinline)) void fn_005fec07(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fec07 MOV ECX,EAX */
    {   /* 005fec09 CALL 0x4c0e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fec0eu);
        recomp_call(c, 0x4c0e00u);
    }
    c->eip = 0x5fec09u; recomp_jump(c, 0x5fec0eu); return;
}
__attribute__((noinline)) void fn_005fec0e(X86 *RECOMP_CTX c) {
    {   /* 005fec0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fec0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fec10 RET */
}
__attribute__((noinline)) void fn_005fec11(X86 *RECOMP_CTX c) {
    {   /* 005fec11 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 005fec12 MOV AL,BL */
    {   /* 005fec14 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fec15 RET */
}
__attribute__((noinline)) void fn_005fec20(X86 *RECOMP_CTX c) {
    {   /* 005fec20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fec21 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fec23 PUSH 0xabfe9c */
        uint32_t v_ = 0xabfe9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fec28 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fec2a MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fec2d MOV EAX,dword ptr [ECX] */
    {   /* 005fec2f PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fec34 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fec36 CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fec3cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fec36u; recomp_jump(c, 0x5fec3cu); return;
}
__attribute__((noinline)) void fn_005fec3c(X86 *RECOMP_CTX c) {
    {   /* 005fec3c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fec3d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fec42u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fec3du; recomp_jump(c, 0x5fec42u); return;
}
__attribute__((noinline)) void fn_005fec42(X86 *RECOMP_CTX c) {
    {   /* 005fec42 ADD ESP,0x14 */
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
    {   /* 005fec45 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fec47u; recomp_jump(c, 0x5fec69u); return; }  /* 005fec47 JNE 0x5fec69 */
    c->eip = 0x5fec47u; recomp_jump(c, 0x5fec49u); return;
}
__attribute__((noinline)) void fn_005fec49(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fec49 MOV ECX,ESI */
    {   /* 005fec4b CALL 0x5d2060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fec50u);
        recomp_call(c, 0x5d2060u);
    }
    c->eip = 0x5fec4bu; recomp_jump(c, 0x5fec50u); return;
}
__attribute__((noinline)) void fn_005fec50(X86 *RECOMP_CTX c) {
    {   /* 005fec50 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fec52u; recomp_jump(c, 0x5fec65u); return; }  /* 005fec52 JE 0x5fec65 */
    c->eip = 0x5fec52u; recomp_jump(c, 0x5fec54u); return;
}
__attribute__((noinline)) void fn_005fec54(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005fec54 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005fec57 MOV EDX,dword ptr [ECX] */
    {   /* 005fec59 CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fec5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fec59u; recomp_jump(c, 0x5fec5fu); return;
}
__attribute__((noinline)) void fn_005fec5f(X86 *RECOMP_CTX c) {
    {   /* 005fec5f CMP byte ptr [EAX + 0x20],0x1 */
        uint32_t ad_ = (c->r[0] + 0x20u);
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
    if (c->eflags_zf) { c->eip = 0x5fec63u; recomp_jump(c, 0x5fec69u); return; }  /* 005fec63 JE 0x5fec69 */
    c->eip = 0x5fec63u; recomp_jump(c, 0x5fec65u); return;
}
__attribute__((noinline)) void fn_005fec65(X86 *RECOMP_CTX c) {
    {   /* 005fec65 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fec67 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fec68 RET */
}
__attribute__((noinline)) void fn_005fec69(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005fec69 MOV AL,0x1 */
    {   /* 005fec6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fec6c RET */
}
__attribute__((noinline)) void fn_005fec70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 005fec70 MOV EAX,dword ptr [ECX + 0x58] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005fec73 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 005fec76 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fec78u; recomp_jump(c, 0x5fec83u); return; }  /* 005fec78 JE 0x5fec83 */
    c->eip = 0x5fec78u; recomp_jump(c, 0x5fec7au); return;
}
__attribute__((noinline)) void fn_005fec7a(X86 *RECOMP_CTX c) {
    {   /* 005fec7a CMP byte ptr [EAX + 0x20],0x1b */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0x1bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fec7eu; recomp_jump(c, 0x5fec83u); return; }  /* 005fec7e JNE 0x5fec83 */
    c->eip = 0x5fec7eu; recomp_jump(c, 0x5fec80u); return;
}
__attribute__((noinline)) void fn_005fec80(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005fec80 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fec82 RET */
}
__attribute__((noinline)) void fn_005fec83(X86 *RECOMP_CTX c) {
    {   /* 005fec83 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fec85 RET */
}
__attribute__((noinline)) void fn_005fec90(X86 *RECOMP_CTX c) {
    {   /* 005fec90 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fec91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fec92 MOV ESI,ECX */
    {   /* 005fec94 CALL 0x4cda30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fec99u);
        recomp_call(c, 0x4cda30u);
    }
    c->eip = 0x5fec94u; recomp_jump(c, 0x5fec99u); return;
}
__attribute__((noinline)) void fn_005fec99(X86 *RECOMP_CTX c) {
    {   /* 005fec99 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 005fec9d MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005fec9f MOV ECX,ESI */
    {   /* 005feca1 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5feca7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5feca1u; recomp_jump(c, 0x5feca7u); return;
}
__attribute__((noinline)) void fn_005feca7(X86 *RECOMP_CTX c) {
    {   /* 005feca7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5feca9u; recomp_jump(c, 0x5fecdbu); return; }  /* 005feca9 JE 0x5fecdb */
    c->eip = 0x5feca9u; recomp_jump(c, 0x5fecabu); return;
}
__attribute__((noinline)) void fn_005fecab(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0xe8u));  /* 005fecab MOV ESI,dword ptr [EAX + 0xe8] */
    {   /* 005fecb1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fecb3u; recomp_jump(c, 0x5fecdbu); return; }  /* 005fecb3 JE 0x5fecdb */
    c->eip = 0x5fecb3u; recomp_jump(c, 0x5fecb5u); return;
}
__attribute__((noinline)) void fn_005fecb5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fecb5 MOV ECX,EAX */
    {   /* 005fecb7 CALL 0x50f4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fecbcu);
        recomp_call(c, 0x50f4c0u);
    }
    c->eip = 0x5fecb7u; recomp_jump(c, 0x5fecbcu); return;
}
__attribute__((noinline)) void fn_005fecbc(X86 *RECOMP_CTX c) {
    {   /* 005fecbc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5fecbeu; recomp_jump(c, 0x5feccfu); return; }  /* 005fecbe JL 0x5feccf */
    c->eip = 0x5fecbeu; recomp_jump(c, 0x5fecc0u); return;
}
__attribute__((noinline)) void fn_005fecc0(X86 *RECOMP_CTX c) {
    {   /* 005fecc0 CMP EAX,0x2 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5fecc3u; recomp_jump(c, 0x5feccfu); return; }  /* 005fecc3 JGE 0x5feccf */
    c->eip = 0x5fecc3u; recomp_jump(c, 0x5fecc5u); return;
}
__attribute__((noinline)) void fn_005fecc5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[0] * 4u + 0x60u)));  /* 005fecc5 FLD float ptr [ESI + EAX*0x4 + 0x60] */
    {   /* 005fecc9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fecca FMUL float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005feccd POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fecce RET */
}
__attribute__((noinline)) void fn_005feccf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005feccf FLD float ptr [0xa60f94] */
    {   /* 005fecd5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fecd6 FMUL float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fecd9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fecda RET */
}
__attribute__((noinline)) void fn_005fecdb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 005fecdb FLD float ptr [ESP + 0x4] */
    {   /* 005fecdf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fece0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fece1 RET */
}
__attribute__((noinline)) void fn_005fecf0(X86 *RECOMP_CTX c) {
    {   /* 005fecf0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fecf2 PUSH 0x9843d6 */
        uint32_t v_ = 0x9843d6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005fecf7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005fecfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005fecfe MOV dword ptr FS:[0x0],ESP */
    {   /* 005fed05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fed06 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005fed07 MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 005fed09 MOV EAX,dword ptr [EBX] */
    {   /* 005fed0b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fed0c CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fed12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fed0cu; recomp_jump(c, 0x5fed12u); return;
}
__attribute__((noinline)) void fn_005fed12(X86 *RECOMP_CTX c) {
    {   /* 005fed12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fed14u; recomp_jump(c, 0x5fed5au); return; }  /* 005fed14 JNE 0x5fed5a */
    c->eip = 0x5fed14u; recomp_jump(c, 0x5fed16u); return;
}
__attribute__((noinline)) void fn_005fed16(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005fed16 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005fed18 MOV ECX,EBX */
    {   /* 005fed1a CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fed20u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fed1au; recomp_jump(c, 0x5fed20u); return;
}
__attribute__((noinline)) void fn_005fed20(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fed20 MOV ESI,EAX */
    {   /* 005fed22 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fed24u; recomp_jump(c, 0x5fee09u); return; }  /* 005fed24 JE 0x5fee09 */
    c->eip = 0x5fed24u; recomp_jump(c, 0x5fed2au); return;
}
__attribute__((noinline)) void fn_005fed2a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005fed2a MOV EAX,dword ptr [EBX] */
    {   /* 005fed2c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fed2e MOV ECX,EBX */
    {   /* 005fed30 CALL dword ptr [EAX + 0x384] */
        uint32_t t_ = rd32((c->r[0] + 0x384u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fed36u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fed30u; recomp_jump(c, 0x5fed36u); return;
}
__attribute__((noinline)) void fn_005fed36(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005fed36 MOV EDX,dword ptr [ESI] */
    {   /* 005fed38 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fed3a MOV ECX,ESI */
    {   /* 005fed3c CALL dword ptr [EDX + 0x38c] */
        uint32_t t_ = rd32((c->r[2] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fed42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fed3cu; recomp_jump(c, 0x5fed42u); return;
}
__attribute__((noinline)) void fn_005fed42(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fed42 MOV ECX,ESI */
    {   /* 005fed44 CALL 0x5d7d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fed49u);
        recomp_call(c, 0x5d7d00u);
    }
    c->eip = 0x5fed44u; recomp_jump(c, 0x5fed49u); return;
}
__attribute__((noinline)) void fn_005fed49(X86 *RECOMP_CTX c) {
    {   /* 005fed49 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fed4a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 005fed4b MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fed4f MOV dword ptr FS:[0x0],ECX */
    {   /* 005fed56 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fed59 RET */
}
__attribute__((noinline)) void fn_005fed5a(X86 *RECOMP_CTX c) {
    {   /* 005fed5a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fed5b PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fed5d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fed62u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fed5du; recomp_jump(c, 0x5fed62u); return;
}
__attribute__((noinline)) void fn_005fed62(X86 *RECOMP_CTX c) {
    {   /* 005fed62 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005fed65 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 005fed69 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fed6b CMP EAX,EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 005fed6d MOV dword ptr [ESP + 0x18],EDI */
    if (c->eflags_zf) { c->eip = 0x5fed71u; recomp_jump(c, 0x5fed7eu); return; }  /* 005fed71 JE 0x5fed7e */
    c->eip = 0x5fed71u; recomp_jump(c, 0x5fed73u); return;
}
__attribute__((noinline)) void fn_005fed73(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fed73 MOV ECX,EAX */
    {   /* 005fed75 CALL 0x55cb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fed7au);
        recomp_call(c, 0x55cb10u);
    }
    c->eip = 0x5fed75u; recomp_jump(c, 0x5fed7au); return;
}
__attribute__((noinline)) void fn_005fed7a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fed7a MOV ESI,EAX */
    c->eip = 0x5fed7cu; recomp_jump(c, 0x5fed80u); return;  /* 005fed7c JMP 0x5fed80 */
}
__attribute__((noinline)) void fn_005fed7e(X86 *RECOMP_CTX c) {
    {   /* 005fed7e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5fed7eu; recomp_jump(c, 0x5fed80u); return;
}
__attribute__((noinline)) void fn_005fed80(X86 *RECOMP_CTX c) {
    {   /* 005fed80 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fed82 MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005fed84 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 005fed8c CALL 0x55c090 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fed91u);
        recomp_call(c, 0x55c090u);
    }
    c->eip = 0x5fed8cu; recomp_jump(c, 0x5fed91u); return;
}
__attribute__((noinline)) void fn_005fed91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 005fed91 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 005fed94 AND EAX,0xfffffffd */
        uint32_t r_ = (c->r[0] & 0xfffffffdu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fed97 OR EAX,0x4 */
        uint32_t r_ = (c->r[0] | 0x4u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005fed9a PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 005fed9c MOV dword ptr [ESI + 0x1c],EAX */
    {   /* 005fed9f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5feda4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5fed9fu; recomp_jump(c, 0x5feda4u); return;
}
__attribute__((noinline)) void fn_005feda4(X86 *RECOMP_CTX c) {
    {   /* 005feda4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005feda7 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 005fedab CMP EAX,EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 005fedad MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x5fedb5u; recomp_jump(c, 0x5fedc0u); return; }  /* 005fedb5 JE 0x5fedc0 */
    c->eip = 0x5fedb5u; recomp_jump(c, 0x5fedb7u); return;
}
__attribute__((noinline)) void fn_005fedb7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005fedb7 MOV ECX,EAX */
    {   /* 005fedb9 CALL 0x55d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fedbeu);
        recomp_call(c, 0x55d440u);
    }
    c->eip = 0x5fedb9u; recomp_jump(c, 0x5fedbeu); return;
}
__attribute__((noinline)) void fn_005fedbe(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005fedbe MOV EDI,EAX */
    c->eip = 0x5fedbeu; recomp_jump(c, 0x5fedc0u); return;
}
__attribute__((noinline)) void fn_005fedc0(X86 *RECOMP_CTX c) {
    {   /* 005fedc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fedc2 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005fedc4 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 005fedcc CALL 0x55d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fedd1u);
        recomp_call(c, 0x55d4e0u);
    }
    c->eip = 0x5fedccu; recomp_jump(c, 0x5fedd1u); return;
}
__attribute__((noinline)) void fn_005fedd1(X86 *RECOMP_CTX c) {
    {   /* 005fedd1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fedd2 MOV ECX,EDI */
    {   /* 005fedd4 CALL 0x55d580 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fedd9u);
        recomp_call(c, 0x55d580u);
    }
    c->eip = 0x5fedd4u; recomp_jump(c, 0x5fedd9u); return;
}
__attribute__((noinline)) void fn_005fedd9(X86 *RECOMP_CTX c) {
    {   /* 005fedd9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fedda MOV ECX,ESI */
    {   /* 005feddc CALL 0x559de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fede1u);
        recomp_call(c, 0x559de0u);
    }
    c->eip = 0x5feddcu; recomp_jump(c, 0x5fede1u); return;
}
__attribute__((noinline)) void fn_005fede1(X86 *RECOMP_CTX c) {
    {   /* 005fede1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fede3u; recomp_jump(c, 0x5fedf5u); return; }  /* 005fede3 JE 0x5fedf5 */
    c->eip = 0x5fede3u; recomp_jump(c, 0x5fede5u); return;
}
__attribute__((noinline)) void fn_005fede5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005fede5 MOV ECX,EDI */
    {   /* 005fede7 CALL 0x55d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fedecu);
        recomp_call(c, 0x55d4c0u);
    }
    c->eip = 0x5fede7u; recomp_jump(c, 0x5fedecu); return;
}
__attribute__((noinline)) void fn_005fedec(X86 *RECOMP_CTX c) {
    {   /* 005fedec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feded CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fedf2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fededu; recomp_jump(c, 0x5fedf2u); return;
}
__attribute__((noinline)) void fn_005fedf2(X86 *RECOMP_CTX c) {
    {   /* 005fedf2 ADD ESP,0x4 */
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
    c->eip = 0x5fedf2u; recomp_jump(c, 0x5fedf5u); return;
}
__attribute__((noinline)) void fn_005fedf5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fedf5 MOV ECX,ESI */
    {   /* 005fedf7 CALL 0x55ac50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fedfcu);
        recomp_call(c, 0x55ac50u);
    }
    c->eip = 0x5fedf7u; recomp_jump(c, 0x5fedfcu); return;
}
__attribute__((noinline)) void fn_005fedfc(X86 *RECOMP_CTX c) {
    {   /* 005fedfc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fedfe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fee01 MOV ECX,EBX */
    {   /* 005fee03 CALL 0x5de6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fee08u);
        recomp_call(c, 0x5de6a0u);
    }
    c->eip = 0x5fee03u; recomp_jump(c, 0x5fee08u); return;
}
__attribute__((noinline)) void fn_005fee08(X86 *RECOMP_CTX c) {
    {   /* 005fee08 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5fee08u; recomp_jump(c, 0x5fee09u); return;
}
__attribute__((noinline)) void fn_005fee09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005fee09 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005fee0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fee0e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fee0f MOV dword ptr FS:[0x0],ECX */
    {   /* 005fee16 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fee19 RET */
}
__attribute__((noinline)) void fn_005fee20(X86 *RECOMP_CTX c) {
    {   /* 005fee20 SUB ESP,0x8 */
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
    {   /* 005fee23 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee24 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee25 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee27 PUSH 0xab2304 */
        uint32_t v_ = 0xab2304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee2c PUSH 0xab1c6c */
        uint32_t v_ = 0xab1c6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fee31 MOV ESI,ECX */
    {   /* 005fee33 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 005fee36 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 005fee3e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fee43u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fee3eu; recomp_jump(c, 0x5fee43u); return;
}
__attribute__((noinline)) void fn_005fee43(X86 *RECOMP_CTX c) {
    {   /* 005fee43 ADD ESP,0x14 */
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
    c->r[1] = (c->r[6] + 0x44u);  /* 005fee46 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005fee49 CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fee4eu);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5fee49u; recomp_jump(c, 0x5fee4eu); return;
}
__attribute__((noinline)) void fn_005fee4e(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005fee4e MOV EBP,EAX */
    {   /* 005fee50 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fee52u; recomp_jump(c, 0x5fef72u); return; }  /* 005fee52 JE 0x5fef72 */
    c->eip = 0x5fee52u; recomp_jump(c, 0x5fee58u); return;
}
__attribute__((noinline)) void fn_005fee58(X86 *RECOMP_CTX c) {
    {   /* 005fee58 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee5a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 005fee5c LEA ESP,dword ptr [ESP] */
    c->eip = 0x5fee5cu; recomp_jump(c, 0x5fee60u); return;
}
__attribute__((noinline)) void fn_005fee60(X86 *RECOMP_CTX c) {
    {   /* 005fee60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee62 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005fee63 MOV ECX,EBP */
    {   /* 005fee65 CALL 0x481770 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fee6au);
        recomp_call(c, 0x481770u);
    }
    c->eip = 0x5fee65u; recomp_jump(c, 0x5fee6au); return;
}
__attribute__((noinline)) void fn_005fee6a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005fee6a MOV ESI,EAX */
    {   /* 005fee6c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fee6eu; recomp_jump(c, 0x5fef49u); return; }  /* 005fee6e JE 0x5fef49 */
    c->eip = 0x5fee6eu; recomp_jump(c, 0x5fee74u); return;
}
__attribute__((noinline)) void fn_005fee74(X86 *RECOMP_CTX c) {
    {   /* 005fee74 CMP EBX,0x8 */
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
    if (c->eflags_zf) { c->eip = 0x5fee77u; recomp_jump(c, 0x5feef8u); return; }  /* 005fee77 JE 0x5feef8 */
    c->eip = 0x5fee77u; recomp_jump(c, 0x5fee79u); return;
}
__attribute__((noinline)) void fn_005fee79(X86 *RECOMP_CTX c) {
    {   /* 005fee79 CMP EBX,0x7 */
        uint32_t a_ = c->r[3], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fee7cu; recomp_jump(c, 0x5feef8u); return; }  /* 005fee7c JE 0x5feef8 */
    c->eip = 0x5fee7cu; recomp_jump(c, 0x5fee7eu); return;
}
__attribute__((noinline)) void fn_005fee7e(X86 *RECOMP_CTX c) {
    {   /* 005fee7e CMP EBX,0x6 */
        uint32_t a_ = c->r[3], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fee81u; recomp_jump(c, 0x5feef8u); return; }  /* 005fee81 JE 0x5feef8 */
    c->eip = 0x5fee81u; recomp_jump(c, 0x5fee83u); return;
}
__attribute__((noinline)) void fn_005fee83(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005fee83 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005fee86 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee88 PUSH 0xaafd90 */
        uint32_t v_ = 0xaafd90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee8d PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee94 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee95 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fee9au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fee95u; recomp_jump(c, 0x5fee9au); return;
}
__attribute__((noinline)) void fn_005fee9a(X86 *RECOMP_CTX c) {
    {   /* 005fee9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fee9c PUSH 0xab23cc */
        uint32_t v_ = 0xab23ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feea1 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005feea6 MOV EDI,EAX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005feea8 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005feeab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feead PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feeae CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5feeb3u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5feeaeu; recomp_jump(c, 0x5feeb3u); return;
}
__attribute__((noinline)) void fn_005feeb3(X86 *RECOMP_CTX c) {
    {   /* 005feeb3 ADD ESP,0x28 */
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
    {   /* 005feeb6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5feeb8u; recomp_jump(c, 0x5feed7u); return; }  /* 005feeb8 JE 0x5feed7 */
    c->eip = 0x5feeb8u; recomp_jump(c, 0x5feebau); return;
}
__attribute__((noinline)) void fn_005feeba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005feeba MOV ECX,ESI */
    {   /* 005feebc CALL 0x47d390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5feec1u);
        recomp_call(c, 0x47d390u);
    }
    c->eip = 0x5feebcu; recomp_jump(c, 0x5feec1u); return;
}
__attribute__((noinline)) void fn_005feec1(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005feec1 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005feec5 FILD dword ptr [ESP + 0x14] */
    {   /* 005feec9 FMUL float ptr [0xade100] */
        double v_ = (double)rdf32(0xade100u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005feecf FADD float ptr [0xade040] */
        double v_ = (double)rdf32(0xade040u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x5feed5u; recomp_jump(c, 0x5fef31u); return;  /* 005feed5 JMP 0x5fef31 */
}
__attribute__((noinline)) void fn_005feed7(X86 *RECOMP_CTX c) {
    {   /* 005feed7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5feed9u; recomp_jump(c, 0x5fef39u); return; }  /* 005feed9 JE 0x5fef39 */
    c->eip = 0x5feed9u; recomp_jump(c, 0x5feedbu); return;
}
__attribute__((noinline)) void fn_005feedb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005feedb MOV ECX,ESI */
    {   /* 005feedd CALL 0x47d390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5feee2u);
        recomp_call(c, 0x47d390u);
    }
    c->eip = 0x5feeddu; recomp_jump(c, 0x5feee2u); return;
}
__attribute__((noinline)) void fn_005feee2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005feee2 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005feee6 FILD dword ptr [ESP + 0x14] */
    {   /* 005feeea FMUL float ptr [0xaddfa0] */
        double v_ = (double)rdf32(0xaddfa0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005feef0 FADD float ptr [0xadd888] */
        double v_ = (double)rdf32(0xadd888u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x5feef6u; recomp_jump(c, 0x5fef31u); return;  /* 005feef6 JMP 0x5fef31 */
}
__attribute__((noinline)) void fn_005feef8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005feef8 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005feefb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005feefd PUSH 0xab23cc */
        uint32_t v_ = 0xab23ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fef02 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fef07 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fef09 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fef0a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5fef0fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5fef0au; recomp_jump(c, 0x5fef0fu); return;
}
__attribute__((noinline)) void fn_005fef0f(X86 *RECOMP_CTX c) {
    {   /* 005fef0f ADD ESP,0x14 */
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
    {   /* 005fef12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fef14u; recomp_jump(c, 0x5fef39u); return; }  /* 005fef14 JE 0x5fef39 */
    c->eip = 0x5fef14u; recomp_jump(c, 0x5fef16u); return;
}
__attribute__((noinline)) void fn_005fef16(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fef16 MOV ECX,ESI */
    {   /* 005fef18 CALL 0x47d390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fef1du);
        recomp_call(c, 0x47d390u);
    }
    c->eip = 0x5fef18u; recomp_jump(c, 0x5fef1du); return;
}
__attribute__((noinline)) void fn_005fef1d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005fef1d MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005fef21 FILD dword ptr [ESP + 0x14] */
    {   /* 005fef25 FMUL float ptr [0xadde50] */
        double v_ = (double)rdf32(0xadde50u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005fef2b FADD float ptr [0xaddfe0] */
        double v_ = (double)rdf32(0xaddfe0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x5fef2bu; recomp_jump(c, 0x5fef31u); return;
}
__attribute__((noinline)) void fn_005fef31(X86 *RECOMP_CTX c) {
    {   /* 005fef31 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005fef35 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5fef35u; recomp_jump(c, 0x5fef39u); return;
}
__attribute__((noinline)) void fn_005fef39(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005fef39 MOV ECX,ESI */
    {   /* 005fef3b CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fef40u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5fef3bu; recomp_jump(c, 0x5fef40u); return;
}
__attribute__((noinline)) void fn_005fef40(X86 *RECOMP_CTX c) {
    {   /* 005fef40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fef41 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fef46u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fef41u; recomp_jump(c, 0x5fef46u); return;
}
__attribute__((noinline)) void fn_005fef46(X86 *RECOMP_CTX c) {
    {   /* 005fef46 ADD ESP,0x4 */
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
    c->eip = 0x5fef46u; recomp_jump(c, 0x5fef49u); return;
}
__attribute__((noinline)) void fn_005fef49(X86 *RECOMP_CTX c) {
    {   /* 005fef49 INC EBX */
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
    {   /* 005fef4a CMP EBX,0x10 */
        uint32_t a_ = c->r[3], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5fef4du; recomp_jump(c, 0x5fee60u); return; }  /* 005fef4d JL 0x5fee60 */
    c->eip = 0x5fef4du; recomp_jump(c, 0x5fef53u); return;
}
__attribute__((noinline)) void fn_005fef53(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 005fef53 FLD float ptr [ESP + 0x10] */
    {   /* 005fef57 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fef58 FCOMP float ptr [0x9ec940] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ec940u));
        fdrop(c);
    }
    {   /* 005fef5e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005fef5f FNSTSW AX */
    {   /* 005fef61 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fef64u; recomp_jump(c, 0x5fef72u); return; }  /* 005fef64 JNE 0x5fef72 */
    c->eip = 0x5fef64u; recomp_jump(c, 0x5fef66u); return;
}
__attribute__((noinline)) void fn_005fef66(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9ec940u));  /* 005fef66 FLD float ptr [0x9ec940] */
    {   /* 005fef6c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fef6d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fef6e ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fef71 RET */
}
__attribute__((noinline)) void fn_005fef72(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 005fef72 FLD float ptr [ESP + 0x8] */
    {   /* 005fef76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fef77 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fef78 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fef7b RET */
}
__attribute__((noinline)) void fn_005fef80(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae0fb8u));  /* 005fef80 FLD float ptr [0xae0fb8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005fef86 RET */
}
__attribute__((noinline)) void fn_005fef90(X86 *RECOMP_CTX c) {
    c->eip = 0x5fef90u; recomp_jump(c, 0x5dbb80u); return;  /* 005fef90 JMP 0x5dbb80 */
}
__attribute__((noinline)) void fn_005fefa0(X86 *RECOMP_CTX c) {
    c->eip = 0x5fefa0u; recomp_jump(c, 0x5dbd30u); return;  /* 005fefa0 JMP 0x5dbd30 */
}
__attribute__((noinline)) void fn_005fefb0(X86 *RECOMP_CTX c) {
    c->eip = 0x5fefb0u; recomp_jump(c, 0x5ec980u); return;  /* 005fefb0 JMP 0x5ec980 */
}
__attribute__((noinline)) void fn_005fefc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005fefc0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005fefc4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fefc5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005fefc6 MOV ESI,ECX */
    {   /* 005fefc8 CALL 0x5e43a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fefcdu);
        recomp_call(c, 0x5e43a0u);
    }
    c->eip = 0x5fefc8u; recomp_jump(c, 0x5fefcdu); return;
}
__attribute__((noinline)) void fn_005fefcd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 005fefcd MOV ECX,dword ptr [0xad7800] */
    c->r[0] = rd32((c->r[1] + 0x48u));  /* 005fefd3 MOV EAX,dword ptr [ECX + 0x48] */
    {   /* 005fefd6 CMP EAX,0x1ffff080 */
        uint32_t a_ = c->r[0], b_ = 0x1ffff080u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fefdbu; recomp_jump(c, 0x5fefe4u); return; }  /* 005fefdb JE 0x5fefe4 */
    c->eip = 0x5fefdbu; recomp_jump(c, 0x5fefddu); return;
}
__attribute__((noinline)) void fn_005fefdd(X86 *RECOMP_CTX c) {
    {   /* 005fefdd CMP EAX,0x7ffff080 */
        uint32_t a_ = c->r[0], b_ = 0x7ffff080u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fefe2u; recomp_jump(c, 0x5fefeeu); return; }  /* 005fefe2 JNE 0x5fefee */
    c->eip = 0x5fefe2u; recomp_jump(c, 0x5fefe4u); return;
}
__attribute__((noinline)) void fn_005fefe4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x108u), (uint32_t)(0xbf800000u));  /* 005fefe4 MOV dword ptr [ESI + 0x108],0xbf800000 */
    c->eip = 0x5fefe4u; recomp_jump(c, 0x5fefeeu); return;
}
__attribute__((noinline)) void fn_005fefee(X86 *RECOMP_CTX c) {
    {   /* 005fefee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005fefef RET 0x4 */
}
__attribute__((noinline)) void fn_005ff000(X86 *RECOMP_CTX c) {
    {   /* 005ff000 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ff001 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005ff003 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005ff006 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff008u; recomp_jump(c, 0x5ff025u); return; }  /* 005ff008 JE 0x5ff025 */
    c->eip = 0x5ff008u; recomp_jump(c, 0x5ff00au); return;
}
__attribute__((noinline)) void fn_005ff00a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005ff00a MOV EAX,dword ptr [ESI] */
    {   /* 005ff00c PUSH 0x45 */
        uint32_t v_ = 0x45u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff00e CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff014u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff00eu; recomp_jump(c, 0x5ff014u); return;
}
__attribute__((noinline)) void fn_005ff014(X86 *RECOMP_CTX c) {
    {   /* 005ff014 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff016u; recomp_jump(c, 0x5ff025u); return; }  /* 005ff016 JE 0x5ff025 */
    c->eip = 0x5ff016u; recomp_jump(c, 0x5ff018u); return;
}
__attribute__((noinline)) void fn_005ff018(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ff018 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005ff01b MOV EDX,dword ptr [ECX] */
    {   /* 005ff01d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff01f CALL dword ptr [EDX + 0x318] */
        uint32_t t_ = rd32((c->r[2] + 0x318u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff025u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff01fu; recomp_jump(c, 0x5ff025u); return;
}
__attribute__((noinline)) void fn_005ff025(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005ff025 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005ff029 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005ff02d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff02e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ff02f MOV ECX,ESI */
    {   /* 005ff031 CALL 0x5dc1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff036u);
        recomp_call(c, 0x5dc1f0u);
    }
    c->eip = 0x5ff031u; recomp_jump(c, 0x5ff036u); return;
}
__attribute__((noinline)) void fn_005ff036(X86 *RECOMP_CTX c) {
    {   /* 005ff036 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ff037 RET 0x8 */
}
__attribute__((noinline)) void fn_005ff040(X86 *RECOMP_CTX c) {
    {   /* 005ff040 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff041 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff042 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff043 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff044 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff046 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 005ff047 MOV EBP,ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005ff049 MOV dword ptr [ESP + 0x10],EBX */
    c->r[6] = 0xcu;  /* 005ff04d MOV ESI,0xc */
    c->eip = 0x5ff04du; recomp_jump(c, 0x5ff052u); return;
}
__attribute__((noinline)) void fn_005ff052(X86 *RECOMP_CTX c) {
    {   /* 005ff052 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ff054 MOV ECX,EBP */
    {   /* 005ff056 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff05bu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ff056u; recomp_jump(c, 0x5ff05bu); return;
}
__attribute__((noinline)) void fn_005ff05b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005ff05b MOV EDX,dword ptr [EAX] */
    {   /* 005ff05d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ff05e MOV ECX,EAX */
    {   /* 005ff060 CALL dword ptr [EDX + 0x128] */
        uint32_t t_ = rd32((c->r[2] + 0x128u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff066u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff060u; recomp_jump(c, 0x5ff066u); return;
}
__attribute__((noinline)) void fn_005ff066(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ff066 MOV EDI,EAX */
    {   /* 005ff068 CMP EDI,EBX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5ff06au; recomp_jump(c, 0x5ff089u); return; }  /* 005ff06a JLE 0x5ff089 */
    c->eip = 0x5ff06au; recomp_jump(c, 0x5ff06cu); return;
}
__attribute__((noinline)) void fn_005ff06c(X86 *RECOMP_CTX c) {
    {   /* 005ff06c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff06d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff06f CALL 0x559d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff074u);
        recomp_call(c, 0x559d00u);
    }
    c->eip = 0x5ff06fu; recomp_jump(c, 0x5ff074u); return;
}
__attribute__((noinline)) void fn_005ff074(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005ff074 MOV ECX,dword ptr [0xad76b4] */
    {   /* 005ff07a ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff07d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff07e CALL 0x441ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff083u);
        recomp_call(c, 0x441ca0u);
    }
    c->eip = 0x5ff07eu; recomp_jump(c, 0x5ff083u); return;
}
__attribute__((noinline)) void fn_005ff083(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005ff083 MOV dword ptr [ESP + 0x10],EAX */
    c->r[3] = c->r[7];  /* 005ff087 MOV EBX,EDI */
    c->eip = 0x5ff087u; recomp_jump(c, 0x5ff089u); return;
}
__attribute__((noinline)) void fn_005ff089(X86 *RECOMP_CTX c) {
    {   /* 005ff089 INC ESI */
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
    {   /* 005ff08a CMP ESI,0x21 */
        uint32_t a_ = c->r[6], b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5ff08du; recomp_jump(c, 0x5ff052u); return; }  /* 005ff08d JLE 0x5ff052 */
    c->eip = 0x5ff08du; recomp_jump(c, 0x5ff08fu); return;
}
__attribute__((noinline)) void fn_005ff08f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005ff08f MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005ff093 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ff094 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ff095 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ff096 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ff097 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ff098 RET */
}
__attribute__((noinline)) void fn_005ff0a0(X86 *RECOMP_CTX c) {
    {   /* 005ff0a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ff0a1 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005ff0a3 MOV EAX,dword ptr [ESI] */
    {   /* 005ff0a5 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff0abu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff0a5u; recomp_jump(c, 0x5ff0abu); return;
}
__attribute__((noinline)) void fn_005ff0ab(X86 *RECOMP_CTX c) {
    {   /* 005ff0ab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff0adu; recomp_jump(c, 0x5ff0c4u); return; }  /* 005ff0ad JE 0x5ff0c4 */
    c->eip = 0x5ff0adu; recomp_jump(c, 0x5ff0afu); return;
}
__attribute__((noinline)) void fn_005ff0af(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005ff0af MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005ff0b1 MOV ECX,ESI */
    {   /* 005ff0b3 CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff0b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff0b3u; recomp_jump(c, 0x5ff0b9u); return;
}
__attribute__((noinline)) void fn_005ff0b9(X86 *RECOMP_CTX c) {
    {   /* 005ff0b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff0bbu; recomp_jump(c, 0x5ff0c4u); return; }  /* 005ff0bb JE 0x5ff0c4 */
    c->eip = 0x5ff0bbu; recomp_jump(c, 0x5ff0bdu); return;
}
__attribute__((noinline)) void fn_005ff0bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ff0bd MOV ECX,ESI */
    {   /* 005ff0bf CALL 0x5dc7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff0c4u);
        recomp_call(c, 0x5dc7e0u);
    }
    c->eip = 0x5ff0bfu; recomp_jump(c, 0x5ff0c4u); return;
}
__attribute__((noinline)) void fn_005ff0c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005ff0c4 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 005ff0c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ff0c9 MOV ECX,ESI */
    wr8(0xad6f98u, (uint8_t)(0x1u));  /* 005ff0cb MOV byte ptr [0xad6f98],0x1 */
    {   /* 005ff0d2 CALL 0x4d8480 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff0d7u);
        recomp_call(c, 0x4d8480u);
    }
    c->eip = 0x5ff0d2u; recomp_jump(c, 0x5ff0d7u); return;
}
__attribute__((noinline)) void fn_005ff0d7(X86 *RECOMP_CTX c) {
    wr8(0xad6f98u, (uint8_t)(0x0u));  /* 005ff0d7 MOV byte ptr [0xad6f98],0x0 */
    {   /* 005ff0de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005ff0df RET 0x4 */
}
__attribute__((noinline)) void fn_005ff0f0(X86 *RECOMP_CTX c) {
    {   /* 005ff0f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ff0f1 MOV ESI,ECX */
    {   /* 005ff0f3 CALL 0x5d6160 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff0f8u);
        recomp_call(c, 0x5d6160u);
    }
    c->eip = 0x5ff0f3u; recomp_jump(c, 0x5ff0f8u); return;
}
__attribute__((noinline)) void fn_005ff0f8(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa2c51cu));  /* 005ff0f8 MOV dword ptr [ESI],0xa2c51c */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa2c514u));  /* 005ff0fe MOV dword ptr [ESI + 0x18],0xa2c514 */
    wr32((c->r[6] + 0x5cu), (uint32_t)(0xa2c4ccu));  /* 005ff105 MOV dword ptr [ESI + 0x5c],0xa2c4cc */
    wr32((c->r[6] + 0x68u), (uint32_t)(0xa2c498u));  /* 005ff10c MOV dword ptr [ESI + 0x68],0xa2c498 */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x32u));  /* 005ff113 MOV byte ptr [ESI + 0x4],0x32 */
    wr32((c->r[6] + 0x104u), (uint32_t)(0x0u));  /* 005ff117 MOV dword ptr [ESI + 0x104],0x0 */
    wr32((c->r[6] + 0x108u), (uint32_t)(0xbf800000u));  /* 005ff121 MOV dword ptr [ESI + 0x108],0xbf800000 */
    c->r[0] = c->r[6];  /* 005ff12b MOV EAX,ESI */
    {   /* 005ff12d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ff12e RET */
}
__attribute__((noinline)) void fn_005ff130(X86 *RECOMP_CTX c) {
    {   /* 005ff130 CMP ECX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[1], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 005ff136 MOV EAX,dword ptr [ECX + 0x3c] */
    if (c->eflags_zf) { c->eip = 0x5ff139u; recomp_jump(c, 0x5ff14au); return; }  /* 005ff139 JE 0x5ff14a */
    c->eip = 0x5ff139u; recomp_jump(c, 0x5ff13bu); return;
}
__attribute__((noinline)) void fn_005ff13b(X86 *RECOMP_CTX c) {
    {   /* 005ff13b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff13du; recomp_jump(c, 0x5ff14au); return; }  /* 005ff13d JE 0x5ff14a */
    c->eip = 0x5ff13du; recomp_jump(c, 0x5ff13fu); return;
}
__attribute__((noinline)) void fn_005ff13f(X86 *RECOMP_CTX c) {
    {   /* 005ff13f TEST byte ptr [EAX + 0x100],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x100u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff146u; recomp_jump(c, 0x5ff14au); return; }  /* 005ff146 JE 0x5ff14a */
    c->eip = 0x5ff146u; recomp_jump(c, 0x5ff148u); return;
}
__attribute__((noinline)) void fn_005ff148(X86 *RECOMP_CTX c) {
    {   /* 005ff148 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ff148u; recomp_jump(c, 0x5ff14au); return;
}
__attribute__((noinline)) void fn_005ff14a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ff14a RET */
}
__attribute__((noinline)) void fn_005ff150(X86 *RECOMP_CTX c) {
    {   /* 005ff150 SUB ESP,0x50 */
        uint32_t a_ = c->r[4], b_ = 0x50u;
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
    {   /* 005ff153 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff154 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 005ff155 MOV EBP,ECX */
    fpush(c, (double)rdf32((c->r[5] + 0x108u)));  /* 005ff157 FLD float ptr [EBP + 0x108] */
    {   /* 005ff15d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff15f FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 005ff165 MOV dword ptr [ESP + 0x18],EBX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ff169 FNSTSW AX */
    {   /* 005ff16b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5ff16eu; recomp_jump(c, 0x5ff2d5u); return; }  /* 005ff16e JP 0x5ff2d5 */
    c->eip = 0x5ff16eu; recomp_jump(c, 0x5ff174u); return;
}
__attribute__((noinline)) void fn_005ff174(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x44u);  /* 005ff174 LEA ECX,dword ptr [EBP + 0x44] */
    wr32((c->r[5] + 0x108u), (uint32_t)(c->r[3]));  /* 005ff177 MOV dword ptr [EBP + 0x108],EBX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 005ff17d MOV dword ptr [ESP + 0xc],EBX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[3]));  /* 005ff181 MOV dword ptr [ESP + 0x8],EBX */
    {   /* 005ff185 CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff18au);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5ff185u; recomp_jump(c, 0x5ff18au); return;
}
__attribute__((noinline)) void fn_005ff18a(X86 *RECOMP_CTX c) {
    {   /* 005ff18a CMP EAX,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005ff18c MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x5ff190u; recomp_jump(c, 0x5ff2c7u); return; }  /* 005ff190 JE 0x5ff2c7 */
    c->eip = 0x5ff190u; recomp_jump(c, 0x5ff196u); return;
}
__attribute__((noinline)) void fn_005ff196(X86 *RECOMP_CTX c) {
    {   /* 005ff196 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff197 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff199 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 005ff19a MOV dword ptr [ESP + 0x18],EDX */
    c->eip = 0x5ff19eu; recomp_jump(c, 0x5ff1a4u); return;  /* 005ff19e JMP 0x5ff1a4 */
}
__attribute__((noinline)) void fn_005ff1a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005ff1a0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->eip = 0x5ff1a0u; recomp_jump(c, 0x5ff1a4u); return;
}
__attribute__((noinline)) void fn_005ff1a4(X86 *RECOMP_CTX c) {
    {   /* 005ff1a4 CMP EDX,0xd */
        uint32_t a_ = c->r[2], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff1a7u; recomp_jump(c, 0x5ff21cu); return; }  /* 005ff1a7 JNE 0x5ff21c */
    c->eip = 0x5ff1a7u; recomp_jump(c, 0x5ff1a9u); return;
}
__attribute__((noinline)) void fn_005ff1a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 005ff1a9 MOV ECX,dword ptr [EBP + 0x58] */
    {   /* 005ff1ac TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff1aeu; recomp_jump(c, 0x5ff2b3u); return; }  /* 005ff1ae JE 0x5ff2b3 */
    c->eip = 0x5ff1aeu; recomp_jump(c, 0x5ff1b4u); return;
}
__attribute__((noinline)) void fn_005ff1b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005ff1b4 MOV EAX,dword ptr [ECX] */
    {   /* 005ff1b6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff1b8 CALL dword ptr [EAX + 0xf4] */
        uint32_t t_ = rd32((c->r[0] + 0xf4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff1beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff1b8u; recomp_jump(c, 0x5ff1beu); return;
}
__attribute__((noinline)) void fn_005ff1be(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ff1be MOV ESI,EAX */
    {   /* 005ff1c0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff1c2u; recomp_jump(c, 0x5ff2b3u); return; }  /* 005ff1c2 JE 0x5ff2b3 */
    c->eip = 0x5ff1c2u; recomp_jump(c, 0x5ff1c8u); return;
}
__attribute__((noinline)) void fn_005ff1c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005ff1c8 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005ff1cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff1cd PUSH 0xaafd90 */
        uint32_t v_ = 0xaafd90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff1d2 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff1d7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff1d9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff1da CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff1dfu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ff1dau; recomp_jump(c, 0x5ff1dfu); return;
}
__attribute__((noinline)) void fn_005ff1df(X86 *RECOMP_CTX c) {
    {   /* 005ff1df ADD ESP,0x14 */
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
    {   /* 005ff1e2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff1e4u; recomp_jump(c, 0x5ff2b3u); return; }  /* 005ff1e4 JE 0x5ff2b3 */
    c->eip = 0x5ff1e4u; recomp_jump(c, 0x5ff1eau); return;
}
__attribute__((noinline)) void fn_005ff1ea(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ff1ea MOV ECX,EAX */
    {   /* 005ff1ec CALL 0x4ac370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff1f1u);
        recomp_call(c, 0x4ac370u);
    }
    c->eip = 0x5ff1ecu; recomp_jump(c, 0x5ff1f1u); return;
}
__attribute__((noinline)) void fn_005ff1f1(X86 *RECOMP_CTX c) {
    {   /* 005ff1f1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 005ff1f3 MOV ECX,ESI */
    {   /* 005ff1f5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff1f6u; recomp_jump(c, 0x5ff20au); return; }  /* 005ff1f6 JNE 0x5ff20a */
    c->eip = 0x5ff1f6u; recomp_jump(c, 0x5ff1f8u); return;
}
__attribute__((noinline)) void fn_005ff1f8(X86 *RECOMP_CTX c) {
    {   /* 005ff1f8 CALL 0x47e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff1fdu);
        recomp_call(c, 0x47e140u);
    }
    c->eip = 0x5ff1f8u; recomp_jump(c, 0x5ff1fdu); return;
}
__attribute__((noinline)) void fn_005ff1fd(X86 *RECOMP_CTX c) {
    {   /* 005ff1fd FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005ff201 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5ff205u; recomp_jump(c, 0x5ff2b3u); return;  /* 005ff205 JMP 0x5ff2b3 */
}
__attribute__((noinline)) void fn_005ff20a(X86 *RECOMP_CTX c) {
    {   /* 005ff20a CALL 0x47e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff20fu);
        recomp_call(c, 0x47e140u);
    }
    c->eip = 0x5ff20au; recomp_jump(c, 0x5ff20fu); return;
}
__attribute__((noinline)) void fn_005ff20f(X86 *RECOMP_CTX c) {
    {   /* 005ff20f FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005ff213 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5ff217u; recomp_jump(c, 0x5ff2b3u); return;  /* 005ff217 JMP 0x5ff2b3 */
}
__attribute__((noinline)) void fn_005ff21c(X86 *RECOMP_CTX c) {
    {   /* 005ff21c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff21e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ff21f MOV ECX,EAX */
    {   /* 005ff221 CALL 0x481770 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff226u);
        recomp_call(c, 0x481770u);
    }
    c->eip = 0x5ff221u; recomp_jump(c, 0x5ff226u); return;
}
__attribute__((noinline)) void fn_005ff226(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ff226 MOV EDI,EAX */
    {   /* 005ff228 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff22au; recomp_jump(c, 0x5ff2b3u); return; }  /* 005ff22a JE 0x5ff2b3 */
    c->eip = 0x5ff22au; recomp_jump(c, 0x5ff230u); return;
}
__attribute__((noinline)) void fn_005ff230(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 005ff230 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 005ff233 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff235 PUSH 0xaafd90 */
        uint32_t v_ = 0xaafd90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff23a PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff23f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff241 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff242 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff247u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ff242u; recomp_jump(c, 0x5ff247u); return;
}
__attribute__((noinline)) void fn_005ff247(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ff247 MOV ESI,EAX */
    {   /* 005ff249 ADD ESP,0x14 */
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
    {   /* 005ff24c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff24eu; recomp_jump(c, 0x5ff2a3u); return; }  /* 005ff24e JE 0x5ff2a3 */
    c->eip = 0x5ff24eu; recomp_jump(c, 0x5ff250u); return;
}
__attribute__((noinline)) void fn_005ff250(X86 *RECOMP_CTX c) {
    {   /* 005ff250 XOR CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] ^ (uint8_t)c->r[1]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff252 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff254u; recomp_jump(c, 0x5ff274u); return; }  /* 005ff254 JE 0x5ff274 */
    c->eip = 0x5ff254u; recomp_jump(c, 0x5ff256u); return;
}
__attribute__((noinline)) void fn_005ff256(X86 *RECOMP_CTX c) {
    {   /* 005ff256 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff258 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5ff25au; recomp_jump(c, 0x5ff274u); return; }  /* 005ff25a JLE 0x5ff274 */
    c->eip = 0x5ff25au; recomp_jump(c, 0x5ff25cu); return;
}
__attribute__((noinline)) void fn_005ff25c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 005ff25c LEA ESP,dword ptr [ESP] */
    c->eip = 0x5ff25cu; recomp_jump(c, 0x5ff260u); return;
}
__attribute__((noinline)) void fn_005ff260(X86 *RECOMP_CTX c) {
    {   /* 005ff260 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff262u; recomp_jump(c, 0x5ff2a3u); return; }  /* 005ff262 JNE 0x5ff2a3 */
    c->eip = 0x5ff262u; recomp_jump(c, 0x5ff264u); return;
}
__attribute__((noinline)) void fn_005ff264(X86 *RECOMP_CTX c) {
    {   /* 005ff264 CMP dword ptr [ESP + EAX*0x4 + 0x20],ESI */
        uint32_t ad_ = (c->r[4] + c->r[0] * 4u + 0x20u);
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005ff268 SETE CL */
    {   /* 005ff26b INC EAX */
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
    {   /* 005ff26c CMP EAX,EBX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5ff26eu; recomp_jump(c, 0x5ff260u); return; }  /* 005ff26e JL 0x5ff260 */
    c->eip = 0x5ff26eu; recomp_jump(c, 0x5ff270u); return;
}
__attribute__((noinline)) void fn_005ff270(X86 *RECOMP_CTX c) {
    {   /* 005ff270 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff272u; recomp_jump(c, 0x5ff2a3u); return; }  /* 005ff272 JNE 0x5ff2a3 */
    c->eip = 0x5ff272u; recomp_jump(c, 0x5ff274u); return;
}
__attribute__((noinline)) void fn_005ff274(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ff274 MOV ECX,ESI */
    {   /* 005ff276 CALL 0x4ac370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff27bu);
        recomp_call(c, 0x4ac370u);
    }
    c->eip = 0x5ff276u; recomp_jump(c, 0x5ff27bu); return;
}
__attribute__((noinline)) void fn_005ff27b(X86 *RECOMP_CTX c) {
    {   /* 005ff27b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 005ff27d MOV ECX,EDI */
    {   /* 005ff27f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff280u; recomp_jump(c, 0x5ff291u); return; }  /* 005ff280 JNE 0x5ff291 */
    c->eip = 0x5ff280u; recomp_jump(c, 0x5ff282u); return;
}
__attribute__((noinline)) void fn_005ff282(X86 *RECOMP_CTX c) {
    {   /* 005ff282 CALL 0x47e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff287u);
        recomp_call(c, 0x47e140u);
    }
    c->eip = 0x5ff282u; recomp_jump(c, 0x5ff287u); return;
}
__attribute__((noinline)) void fn_005ff287(X86 *RECOMP_CTX c) {
    {   /* 005ff287 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005ff28b FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5ff28fu; recomp_jump(c, 0x5ff29eu); return;  /* 005ff28f JMP 0x5ff29e */
}
__attribute__((noinline)) void fn_005ff291(X86 *RECOMP_CTX c) {
    {   /* 005ff291 CALL 0x47e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff296u);
        recomp_call(c, 0x47e140u);
    }
    c->eip = 0x5ff291u; recomp_jump(c, 0x5ff296u); return;
}
__attribute__((noinline)) void fn_005ff296(X86 *RECOMP_CTX c) {
    {   /* 005ff296 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005ff29a FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5ff29au; recomp_jump(c, 0x5ff29eu); return;
}
__attribute__((noinline)) void fn_005ff29e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + c->r[3] * 4u + 0x20u), (uint32_t)(c->r[6]));  /* 005ff29e MOV dword ptr [ESP + EBX*0x4 + 0x20],ESI */
    {   /* 005ff2a2 INC EBX */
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
    c->eip = 0x5ff2a2u; recomp_jump(c, 0x5ff2a3u); return;
}
__attribute__((noinline)) void fn_005ff2a3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ff2a3 MOV ECX,EDI */
    {   /* 005ff2a5 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff2aau);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5ff2a5u; recomp_jump(c, 0x5ff2aau); return;
}
__attribute__((noinline)) void fn_005ff2aa(X86 *RECOMP_CTX c) {
    {   /* 005ff2aa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff2ab CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff2b0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ff2abu; recomp_jump(c, 0x5ff2b0u); return;
}
__attribute__((noinline)) void fn_005ff2b0(X86 *RECOMP_CTX c) {
    {   /* 005ff2b0 ADD ESP,0x4 */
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
    c->eip = 0x5ff2b0u; recomp_jump(c, 0x5ff2b3u); return;
}
__attribute__((noinline)) void fn_005ff2b3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005ff2b3 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005ff2b7 INC EDX */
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
    {   /* 005ff2b8 CMP EDX,0x10 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 005ff2bb MOV dword ptr [ESP + 0x18],EDX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5ff2bfu; recomp_jump(c, 0x5ff1a0u); return; }  /* 005ff2bf JL 0x5ff1a0 */
    c->eip = 0x5ff2bfu; recomp_jump(c, 0x5ff2c5u); return;
}
__attribute__((noinline)) void fn_005ff2c5(X86 *RECOMP_CTX c) {
    {   /* 005ff2c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ff2c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5ff2c6u; recomp_jump(c, 0x5ff2c7u); return;
}
__attribute__((noinline)) void fn_005ff2c7(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 005ff2cf FSTP float ptr [EBP + 0x108] */
        wrf32((c->r[5] + 0x108u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5ff2cfu; recomp_jump(c, 0x5ff2d5u); return;
}
__attribute__((noinline)) void fn_005ff2d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x108u));  /* 005ff2d5 MOV ECX,dword ptr [EBP + 0x108] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 005ff2db MOV dword ptr [ESP + 0xc],ECX */
    {   /* 005ff2df PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ff2e1 MOV ECX,EBP */
    {   /* 005ff2e3 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff2e8u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5ff2e3u; recomp_jump(c, 0x5ff2e8u); return;
}
__attribute__((noinline)) void fn_005ff2e8(X86 *RECOMP_CTX c) {
    {   /* 005ff2e8 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5ff2ebu; recomp_jump(c, 0x5ff318u); return; }  /* 005ff2eb JNE 0x5ff318 */
    c->eip = 0x5ff2ebu; recomp_jump(c, 0x5ff2edu); return;
}
__attribute__((noinline)) void fn_005ff2ed(X86 *RECOMP_CTX c) {
    {   /* 005ff2ed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ff2ef MOV ECX,EBP */
    {   /* 005ff2f1 CALL 0x5d4070 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff2f6u);
        recomp_call(c, 0x5d4070u);
    }
    c->eip = 0x5ff2f1u; recomp_jump(c, 0x5ff2f6u); return;
}
__attribute__((noinline)) void fn_005ff2f6(X86 *RECOMP_CTX c) {
    {   /* 005ff2f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff2f8u; recomp_jump(c, 0x5ff318u); return; }  /* 005ff2f8 JNE 0x5ff318 */
    c->eip = 0x5ff2f8u; recomp_jump(c, 0x5ff2fau); return;
}
__attribute__((noinline)) void fn_005ff2fa(X86 *RECOMP_CTX c) {
    {   /* 005ff2fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ff2fb MOV ECX,EBP */
    {   /* 005ff2fd CALL 0x5d4070 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff302u);
        recomp_call(c, 0x5d4070u);
    }
    c->eip = 0x5ff2fdu; recomp_jump(c, 0x5ff302u); return;
}
__attribute__((noinline)) void fn_005ff302(X86 *RECOMP_CTX c) {
    {   /* 005ff302 CMP EAX,dword ptr [0xadd750] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadd750u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5ff308u; recomp_jump(c, 0x5ff318u); return; }  /* 005ff308 JL 0x5ff318 */
    c->eip = 0x5ff308u; recomp_jump(c, 0x5ff30au); return;
}
__attribute__((noinline)) void fn_005ff30a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xadd648u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005ff314 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5ff314u; recomp_jump(c, 0x5ff318u); return;
}
__attribute__((noinline)) void fn_005ff318(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005ff318 MOV ECX,EBP */
    {   /* 005ff31a CALL 0x5d4670 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff31fu);
        recomp_call(c, 0x5d4670u);
    }
    c->eip = 0x5ff31au; recomp_jump(c, 0x5ff31fu); return;
}
__attribute__((noinline)) void fn_005ff31f(X86 *RECOMP_CTX c) {
    {   /* 005ff31f FADD float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush(c, (double)rdf32(0xaddfd8u));  /* 005ff323 FLD float ptr [0xaddfd8] */
    {   /* 005ff329 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ff32a FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    {   /* 005ff330 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ff331 FNSTSW AX */
    {   /* 005ff333 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff336u; recomp_jump(c, 0x5ff34du); return; }  /* 005ff336 JNE 0x5ff34d */
    c->eip = 0x5ff336u; recomp_jump(c, 0x5ff338u); return;
}
__attribute__((noinline)) void fn_005ff338(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0xaddfd8u));  /* 005ff338 FCOM float ptr [0xaddfd8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ff33e FNSTSW AX */
    {   /* 005ff340 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5ff343u; recomp_jump(c, 0x5ff34du); return; }  /* 005ff343 JNP 0x5ff34d */
    c->eip = 0x5ff343u; recomp_jump(c, 0x5ff345u); return;
}
__attribute__((noinline)) void fn_005ff345(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005ff345 FSTP ST0 */
    fpush(c, (double)rdf32(0xaddfd8u));  /* 005ff347 FLD float ptr [0xaddfd8] */
    c->eip = 0x5ff347u; recomp_jump(c, 0x5ff34du); return;
}
__attribute__((noinline)) void fn_005ff34d(X86 *RECOMP_CTX c) {
    {   /* 005ff34d ADD ESP,0x50 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ff350 RET */
}
__attribute__((noinline)) void fn_005ff360(X86 *RECOMP_CTX c) {
    {   /* 005ff360 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff361 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff362 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ff363 MOV ESI,ECX */
    {   /* 005ff365 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 005ff366 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005ff369 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff36b CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff370u);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5ff36bu; recomp_jump(c, 0x5ff370u); return;
}
__attribute__((noinline)) void fn_005ff370(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ff370 MOV EDI,EAX */
    {   /* 005ff372 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 005ff374 MOV dword ptr [ESP + 0xc],EBX */
    if (c->eflags_zf) { c->eip = 0x5ff378u; recomp_jump(c, 0x5ff397u); return; }  /* 005ff378 JE 0x5ff397 */
    c->eip = 0x5ff378u; recomp_jump(c, 0x5ff37au); return;
}
__attribute__((noinline)) void fn_005ff37a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005ff37a MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005ff37e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff37f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 005ff380 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 005ff384 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff385 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ff386 MOV ECX,ESI */
    {   /* 005ff388 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff38du);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ff388u; recomp_jump(c, 0x5ff38du); return;
}
__attribute__((noinline)) void fn_005ff38d(X86 *RECOMP_CTX c) {
    {   /* 005ff38d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff38e MOV ECX,EDI */
    {   /* 005ff390 CALL 0x488670 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff395u);
        recomp_call(c, 0x488670u);
    }
    c->eip = 0x5ff390u; recomp_jump(c, 0x5ff395u); return;
}
__attribute__((noinline)) void fn_005ff395(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ff395 MOV EBX,EAX */
    c->eip = 0x5ff395u; recomp_jump(c, 0x5ff397u); return;
}
__attribute__((noinline)) void fn_005ff397(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005ff397 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005ff39a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff39cu; recomp_jump(c, 0x5ff3adu); return; }  /* 005ff39c JE 0x5ff3ad */
    c->eip = 0x5ff39cu; recomp_jump(c, 0x5ff39eu); return;
}
__attribute__((noinline)) void fn_005ff39e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ff39e MOV ECX,EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005ff3a0 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 005ff3a4 MOV EDX,dword ptr [ECX] */
    {   /* 005ff3a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff3a7 CALL dword ptr [EDX + 0x324] */
        uint32_t t_ = rd32((c->r[2] + 0x324u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff3adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff3a7u; recomp_jump(c, 0x5ff3adu); return;
}
__attribute__((noinline)) void fn_005ff3ad(X86 *RECOMP_CTX c) {
    {   /* 005ff3ad TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff3afu; recomp_jump(c, 0x5ff429u); return; }  /* 005ff3af JE 0x5ff429 */
    c->eip = 0x5ff3afu; recomp_jump(c, 0x5ff3b1u); return;
}
__attribute__((noinline)) void fn_005ff3b1(X86 *RECOMP_CTX c) {
    {   /* 005ff3b1 CMP ESI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff3b7u; recomp_jump(c, 0x5ff429u); return; }  /* 005ff3b7 JE 0x5ff429 */
    c->eip = 0x5ff3b7u; recomp_jump(c, 0x5ff3b9u); return;
}
__attribute__((noinline)) void fn_005ff3b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 005ff3b9 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 005ff3bc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff3be PUSH 0xaafcf8 */
        uint32_t v_ = 0xaafcf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff3c3 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff3c8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff3ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff3cb CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff3d0u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ff3cbu; recomp_jump(c, 0x5ff3d0u); return;
}
__attribute__((noinline)) void fn_005ff3d0(X86 *RECOMP_CTX c) {
    {   /* 005ff3d0 ADD ESP,0x14 */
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
    {   /* 005ff3d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff3d5u; recomp_jump(c, 0x5ff429u); return; }  /* 005ff3d5 JE 0x5ff429 */
    c->eip = 0x5ff3d5u; recomp_jump(c, 0x5ff3d7u); return;
}
__attribute__((noinline)) void fn_005ff3d7(X86 *RECOMP_CTX c) {
    {   /* 005ff3d7 CMP byte ptr [EAX + 0x90],0x5 */
        uint32_t ad_ = (c->r[0] + 0x90u);
        uint32_t a_ = rd8(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff3deu; recomp_jump(c, 0x5ff429u); return; }  /* 005ff3de JNE 0x5ff429 */
    c->eip = 0x5ff3deu; recomp_jump(c, 0x5ff3e0u); return;
}
__attribute__((noinline)) void fn_005ff3e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ff3e0 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005ff3e3 MOV EDX,dword ptr [ECX] */
    {   /* 005ff3e5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff3e7 CALL dword ptr [EDX + 0xf0] */
        uint32_t t_ = rd32((c->r[2] + 0xf0u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff3edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff3e7u; recomp_jump(c, 0x5ff3edu); return;
}
__attribute__((noinline)) void fn_005ff3ed(X86 *RECOMP_CTX c) {
    {   /* 005ff3ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff3efu; recomp_jump(c, 0x5ff429u); return; }  /* 005ff3ef JNE 0x5ff429 */
    c->eip = 0x5ff3efu; recomp_jump(c, 0x5ff3f1u); return;
}
__attribute__((noinline)) void fn_005ff3f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005ff3f1 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005ff3f3 MOV ECX,ESI */
    {   /* 005ff3f5 CALL dword ptr [EAX + 0x2bc] */
        uint32_t t_ = rd32((c->r[0] + 0x2bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff3fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff3f5u; recomp_jump(c, 0x5ff3fbu); return;
}
__attribute__((noinline)) void fn_005ff3fb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ff3fb MOV EDI,EAX */
    {   /* 005ff3fd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff3ffu; recomp_jump(c, 0x5ff429u); return; }  /* 005ff3ff JE 0x5ff429 */
    c->eip = 0x5ff3ffu; recomp_jump(c, 0x5ff401u); return;
}
__attribute__((noinline)) void fn_005ff401(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ff401 MOV ECX,EDI */
    {   /* 005ff403 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff408u);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x5ff403u; recomp_jump(c, 0x5ff408u); return;
}
__attribute__((noinline)) void fn_005ff408(X86 *RECOMP_CTX c) {
    {   /* 005ff408 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ff40au; recomp_jump(c, 0x5ff40eu); return; }  /* 005ff40a JGE 0x5ff40e */
    c->eip = 0x5ff40au; recomp_jump(c, 0x5ff40cu); return;
}
__attribute__((noinline)) void fn_005ff40c(X86 *RECOMP_CTX c) {
    {   /* 005ff40c NEG EAX */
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
    c->eip = 0x5ff40cu; recomp_jump(c, 0x5ff40eu); return;
}
__attribute__((noinline)) void fn_005ff40e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005ff40e MOV EDX,dword ptr [EDI] */
    {   /* 005ff410 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff412 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff414u; recomp_jump(c, 0x5ff418u); return; }  /* 005ff414 JE 0x5ff418 */
    c->eip = 0x5ff414u; recomp_jump(c, 0x5ff416u); return;
}
__attribute__((noinline)) void fn_005ff416(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[2]);  /* 005ff416 MOV ECX,dword ptr [EDX] */
    c->eip = 0x5ff416u; recomp_jump(c, 0x5ff418u); return;
}
__attribute__((noinline)) void fn_005ff418(X86 *RECOMP_CTX c) {
    {   /* 005ff418 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff41a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff41c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 005ff41d MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 005ff420 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff421 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ff422 MOV ECX,ESI */
    {   /* 005ff424 CALL 0x5e64c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff429u);
        recomp_call(c, 0x5e64c0u);
    }
    c->eip = 0x5ff424u; recomp_jump(c, 0x5ff429u); return;
}
__attribute__((noinline)) void fn_005ff429(X86 *RECOMP_CTX c) {
    {   /* 005ff429 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ff42a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 005ff42b MOV EAX,EBX */
    {   /* 005ff42d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ff42e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005ff42f RET 0x4 */
}
__attribute__((noinline)) void fn_005ff440(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005ff440 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005ff446 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff448 PUSH 0x984401 */
        uint32_t v_ = 0x984401u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff44d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005ff44e MOV dword ptr FS:[0x0],ESP */
    {   /* 005ff455 SUB ESP,0x8 */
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
    {   /* 005ff458 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ff459 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005ff45b MOV EAX,dword ptr [ESI] */
    {   /* 005ff45d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff45f CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff465u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff45fu; recomp_jump(c, 0x5ff465u); return;
}
__attribute__((noinline)) void fn_005ff465(X86 *RECOMP_CTX c) {
    {   /* 005ff465 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff467u; recomp_jump(c, 0x5ff69du); return; }  /* 005ff467 JNE 0x5ff69d */
    c->eip = 0x5ff467u; recomp_jump(c, 0x5ff46du); return;
}
__attribute__((noinline)) void fn_005ff46d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ff46d MOV ECX,ESI */
    {   /* 005ff46f CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff474u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ff46fu; recomp_jump(c, 0x5ff474u); return;
}
__attribute__((noinline)) void fn_005ff474(X86 *RECOMP_CTX c) {
    {   /* 005ff474 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff476u; recomp_jump(c, 0x5ff48eu); return; }  /* 005ff476 JE 0x5ff48e */
    c->eip = 0x5ff476u; recomp_jump(c, 0x5ff478u); return;
}
__attribute__((noinline)) void fn_005ff478(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ff478 MOV ECX,ESI */
    {   /* 005ff47a CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff47fu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ff47au; recomp_jump(c, 0x5ff47fu); return;
}
__attribute__((noinline)) void fn_005ff47f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 005ff47f MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[1] = shr32_f(c, c->r[1], 0xcu);  /* 005ff482 SHR ECX,0xc */
    {   /* 005ff485 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff488u; recomp_jump(c, 0x5ff69du); return; }  /* 005ff488 JNE 0x5ff69d */
    c->eip = 0x5ff488u; recomp_jump(c, 0x5ff48eu); return;
}
__attribute__((noinline)) void fn_005ff48e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ff48e MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005ff491 MOV EDX,dword ptr [ECX] */
    {   /* 005ff493 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff494 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff495 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff496 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff498 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff499 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff49fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff499u; recomp_jump(c, 0x5ff49fu); return;
}
__attribute__((noinline)) void fn_005ff49f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ff49f MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005ff4a2 MOV EAX,dword ptr [ECX] */
    {   /* 005ff4a4 CALL dword ptr [EAX + 0x498] */
        uint32_t t_ = rd32((c->r[0] + 0x498u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff4aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff4a4u; recomp_jump(c, 0x5ff4aau); return;
}
__attribute__((noinline)) void fn_005ff4aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005ff4aa MOV EAX,dword ptr [ESI + 0x58] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 005ff4ad MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 005ff4b0 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = c->r[6];  /* 005ff4b4 MOV ECX,ESI */
    {   /* 005ff4b6 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff4bbu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ff4b6u; recomp_jump(c, 0x5ff4bbu); return;
}
__attribute__((noinline)) void fn_005ff4bb(X86 *RECOMP_CTX c) {
    {   /* 005ff4bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff4bdu; recomp_jump(c, 0x5ff4dbu); return; }  /* 005ff4bd JE 0x5ff4db */
    c->eip = 0x5ff4bdu; recomp_jump(c, 0x5ff4bfu); return;
}
__attribute__((noinline)) void fn_005ff4bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ff4bf MOV ECX,ESI */
    {   /* 005ff4c1 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff4c6u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ff4c1u; recomp_jump(c, 0x5ff4c6u); return;
}
__attribute__((noinline)) void fn_005ff4c6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ff4c6 MOV ECX,EAX */
    {   /* 005ff4c8 CALL 0x55b100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff4cdu);
        recomp_call(c, 0x55b100u);
    }
    c->eip = 0x5ff4c8u; recomp_jump(c, 0x5ff4cdu); return;
}
__attribute__((noinline)) void fn_005ff4cd(X86 *RECOMP_CTX c) {
    {   /* 005ff4cd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff4cfu; recomp_jump(c, 0x5ff4dbu); return; }  /* 005ff4cf JE 0x5ff4db */
    c->eip = 0x5ff4cfu; recomp_jump(c, 0x5ff4d1u); return;
}
__attribute__((noinline)) void fn_005ff4d1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005ff4d1 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005ff4d3 MOV ECX,ESI */
    {   /* 005ff4d5 CALL dword ptr [EDX + 0x30c] */
        uint32_t t_ = rd32((c->r[2] + 0x30cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff4dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff4d5u; recomp_jump(c, 0x5ff4dbu); return;
}
__attribute__((noinline)) void fn_005ff4db(X86 *RECOMP_CTX c) {
    {   /* 005ff4db PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff4dd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff4e2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5ff4ddu; recomp_jump(c, 0x5ff4e2u); return;
}
__attribute__((noinline)) void fn_005ff4e2(X86 *RECOMP_CTX c) {
    {   /* 005ff4e2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005ff4e5 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005ff4e9 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 005ff4eb MOV dword ptr [ESP + 0x20],EBX */
    if (c->eflags_zf) { c->eip = 0x5ff4efu; recomp_jump(c, 0x5ff4fcu); return; }  /* 005ff4ef JE 0x5ff4fc */
    c->eip = 0x5ff4efu; recomp_jump(c, 0x5ff4f1u); return;
}
__attribute__((noinline)) void fn_005ff4f1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ff4f1 MOV ECX,EAX */
    {   /* 005ff4f3 CALL 0x55cb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff4f8u);
        recomp_call(c, 0x55cb10u);
    }
    c->eip = 0x5ff4f3u; recomp_jump(c, 0x5ff4f8u); return;
}
__attribute__((noinline)) void fn_005ff4f8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ff4f8 MOV EDI,EAX */
    c->eip = 0x5ff4fau; recomp_jump(c, 0x5ff4feu); return;  /* 005ff4fa JMP 0x5ff4fe */
}
__attribute__((noinline)) void fn_005ff4fc(X86 *RECOMP_CTX c) {
    {   /* 005ff4fc XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ff4fcu; recomp_jump(c, 0x5ff4feu); return;
}
__attribute__((noinline)) void fn_005ff4fe(X86 *RECOMP_CTX c) {
    {   /* 005ff4fe OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff501 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff503 MOV ECX,EDI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 005ff505 MOV dword ptr [ESP + 0x24],EBP */
    {   /* 005ff509 CALL 0x55c090 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff50eu);
        recomp_call(c, 0x55c090u);
    }
    c->eip = 0x5ff509u; recomp_jump(c, 0x5ff50eu); return;
}
__attribute__((noinline)) void fn_005ff50e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 005ff50e MOV ECX,dword ptr [EDI + 0x1c] */
    {   /* 005ff511 OR ECX,0x6 */
        uint32_t r_ = (c->r[1] | 0x6u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ff514 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x1cu), (uint32_t)(c->r[1]));  /* 005ff516 MOV dword ptr [EDI + 0x1c],ECX */
    {   /* 005ff519 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff51eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5ff519u; recomp_jump(c, 0x5ff51eu); return;
}
__attribute__((noinline)) void fn_005ff51e(X86 *RECOMP_CTX c) {
    {   /* 005ff51e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005ff521 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005ff525 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0x1u));  /* 005ff527 MOV dword ptr [ESP + 0x20],0x1 */
    if (c->eflags_zf) { c->eip = 0x5ff52fu; recomp_jump(c, 0x5ff53au); return; }  /* 005ff52f JE 0x5ff53a */
    c->eip = 0x5ff52fu; recomp_jump(c, 0x5ff531u); return;
}
__attribute__((noinline)) void fn_005ff531(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ff531 MOV ECX,EAX */
    {   /* 005ff533 CALL 0x55d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff538u);
        recomp_call(c, 0x55d440u);
    }
    c->eip = 0x5ff533u; recomp_jump(c, 0x5ff538u); return;
}
__attribute__((noinline)) void fn_005ff538(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ff538 MOV EBX,EAX */
    c->eip = 0x5ff538u; recomp_jump(c, 0x5ff53au); return;
}
__attribute__((noinline)) void fn_005ff53a(X86 *RECOMP_CTX c) {
    {   /* 005ff53a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ff53c MOV ECX,EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 005ff53e MOV dword ptr [ESP + 0x24],EBP */
    {   /* 005ff542 CALL 0x55d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff547u);
        recomp_call(c, 0x55d4e0u);
    }
    c->eip = 0x5ff542u; recomp_jump(c, 0x5ff547u); return;
}
__attribute__((noinline)) void fn_005ff547(X86 *RECOMP_CTX c) {
    {   /* 005ff547 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ff548 MOV ECX,EBX */
    {   /* 005ff54a CALL 0x55d580 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff54fu);
        recomp_call(c, 0x55d580u);
    }
    c->eip = 0x5ff54au; recomp_jump(c, 0x5ff54fu); return;
}
__attribute__((noinline)) void fn_005ff54f(X86 *RECOMP_CTX c) {
    {   /* 005ff54f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff550 MOV ECX,EDI */
    {   /* 005ff552 CALL 0x559de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff557u);
        recomp_call(c, 0x559de0u);
    }
    c->eip = 0x5ff552u; recomp_jump(c, 0x5ff557u); return;
}
__attribute__((noinline)) void fn_005ff557(X86 *RECOMP_CTX c) {
    {   /* 005ff557 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff559u; recomp_jump(c, 0x5ff56bu); return; }  /* 005ff559 JE 0x5ff56b */
    c->eip = 0x5ff559u; recomp_jump(c, 0x5ff55bu); return;
}
__attribute__((noinline)) void fn_005ff55b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005ff55b MOV ECX,EBX */
    {   /* 005ff55d CALL 0x55d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff562u);
        recomp_call(c, 0x55d4c0u);
    }
    c->eip = 0x5ff55du; recomp_jump(c, 0x5ff562u); return;
}
__attribute__((noinline)) void fn_005ff562(X86 *RECOMP_CTX c) {
    {   /* 005ff562 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff563 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff568u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ff563u; recomp_jump(c, 0x5ff568u); return;
}
__attribute__((noinline)) void fn_005ff568(X86 *RECOMP_CTX c) {
    {   /* 005ff568 ADD ESP,0x4 */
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
    c->eip = 0x5ff568u; recomp_jump(c, 0x5ff56bu); return;
}
__attribute__((noinline)) void fn_005ff56b(X86 *RECOMP_CTX c) {
    {   /* 005ff56b PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff56d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff572u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5ff56du; recomp_jump(c, 0x5ff572u); return;
}
__attribute__((noinline)) void fn_005ff572(X86 *RECOMP_CTX c) {
    {   /* 005ff572 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005ff575 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005ff579 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x2u));  /* 005ff57b MOV dword ptr [ESP + 0x20],0x2 */
    if (c->eflags_zf) { c->eip = 0x5ff583u; recomp_jump(c, 0x5ff590u); return; }  /* 005ff583 JE 0x5ff590 */
    c->eip = 0x5ff583u; recomp_jump(c, 0x5ff585u); return;
}
__attribute__((noinline)) void fn_005ff585(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ff585 MOV ECX,EAX */
    {   /* 005ff587 CALL 0x55dbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff58cu);
        recomp_call(c, 0x55dbe0u);
    }
    c->eip = 0x5ff587u; recomp_jump(c, 0x5ff58cu); return;
}
__attribute__((noinline)) void fn_005ff58c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ff58c MOV EBX,EAX */
    c->eip = 0x5ff58eu; recomp_jump(c, 0x5ff592u); return;  /* 005ff58e JMP 0x5ff592 */
}
__attribute__((noinline)) void fn_005ff590(X86 *RECOMP_CTX c) {
    {   /* 005ff590 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ff590u; recomp_jump(c, 0x5ff592u); return;
}
__attribute__((noinline)) void fn_005ff592(X86 *RECOMP_CTX c) {
    {   /* 005ff592 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff593 MOV ECX,EDI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 005ff595 MOV dword ptr [ESP + 0x24],EBP */
    {   /* 005ff599 CALL 0x559e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff59eu);
        recomp_call(c, 0x559e90u);
    }
    c->eip = 0x5ff599u; recomp_jump(c, 0x5ff59eu); return;
}
__attribute__((noinline)) void fn_005ff59e(X86 *RECOMP_CTX c) {
    {   /* 005ff59e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff5a0u; recomp_jump(c, 0x5ff5b2u); return; }  /* 005ff5a0 JE 0x5ff5b2 */
    c->eip = 0x5ff5a0u; recomp_jump(c, 0x5ff5a2u); return;
}
__attribute__((noinline)) void fn_005ff5a2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005ff5a2 MOV ECX,EBX */
    {   /* 005ff5a4 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff5a9u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x5ff5a4u; recomp_jump(c, 0x5ff5a9u); return;
}
__attribute__((noinline)) void fn_005ff5a9(X86 *RECOMP_CTX c) {
    {   /* 005ff5a9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff5aa CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff5afu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ff5aau; recomp_jump(c, 0x5ff5afu); return;
}
__attribute__((noinline)) void fn_005ff5af(X86 *RECOMP_CTX c) {
    {   /* 005ff5af ADD ESP,0x4 */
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
    c->eip = 0x5ff5afu; recomp_jump(c, 0x5ff5b2u); return;
}
__attribute__((noinline)) void fn_005ff5b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 005ff5b2 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 005ff5b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x18u), (uint32_t)(0x1fu));  /* 005ff5b7 MOV dword ptr [EDI + 0x18],0x1f */
    {   /* 005ff5be CALL 0x55dc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff5c3u);
        recomp_call(c, 0x55dc30u);
    }
    c->eip = 0x5ff5beu; recomp_jump(c, 0x5ff5c3u); return;
}
__attribute__((noinline)) void fn_005ff5c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005ff5c3 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 005ff5c7 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 005ff5ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff5cb CALL 0x55dc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff5d0u);
        recomp_call(c, 0x55dc60u);
    }
    c->eip = 0x5ff5cbu; recomp_jump(c, 0x5ff5d0u); return;
}
__attribute__((noinline)) void fn_005ff5d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 005ff5d0 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 005ff5d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff5d5 CALL 0x668b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff5dau);
        recomp_call(c, 0x668b30u);
    }
    c->eip = 0x5ff5d5u; recomp_jump(c, 0x5ff5dau); return;
}
__attribute__((noinline)) void fn_005ff5da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005ff5da MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005ff5de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff5e0u; recomp_jump(c, 0x5ff61du); return; }  /* 005ff5e0 JE 0x5ff61d */
    c->eip = 0x5ff5e0u; recomp_jump(c, 0x5ff5e2u); return;
}
__attribute__((noinline)) void fn_005ff5e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 005ff5e2 MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[1] = shr32_f(c, c->r[1], 0x14u);  /* 005ff5e5 SHR ECX,0x14 */
    {   /* 005ff5e8 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 005ff5eb MOV ECX,dword ptr [EDI + 0x1c] */
    if (c->eflags_zf) { c->eip = 0x5ff5eeu; recomp_jump(c, 0x5ff5f8u); return; }  /* 005ff5ee JE 0x5ff5f8 */
    c->eip = 0x5ff5eeu; recomp_jump(c, 0x5ff5f0u); return;
}
__attribute__((noinline)) void fn_005ff5f0(X86 *RECOMP_CTX c) {
    {   /* 005ff5f0 OR ECX,0x100000 */
        uint32_t r_ = (c->r[1] | 0x100000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ff5f6u; recomp_jump(c, 0x5ff5feu); return;  /* 005ff5f6 JMP 0x5ff5fe */
}
__attribute__((noinline)) void fn_005ff5f8(X86 *RECOMP_CTX c) {
    {   /* 005ff5f8 AND ECX,0xffefffff */
        uint32_t r_ = (c->r[1] & 0xffefffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ff5f8u; recomp_jump(c, 0x5ff5feu); return;
}
__attribute__((noinline)) void fn_005ff5fe(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x1cu), (uint32_t)(c->r[1]));  /* 005ff5fe MOV dword ptr [EDI + 0x1c],ECX */
    c->r[2] = rd32((c->r[0] + 0x1cu));  /* 005ff601 MOV EDX,dword ptr [EAX + 0x1c] */
    c->r[2] = shr32_f(c, c->r[2], 0x15u);  /* 005ff604 SHR EDX,0x15 */
    {   /* 005ff607 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[1];  /* 005ff60a MOV EAX,ECX */
    if (c->eflags_zf) { c->eip = 0x5ff60cu; recomp_jump(c, 0x5ff615u); return; }  /* 005ff60c JE 0x5ff615 */
    c->eip = 0x5ff60cu; recomp_jump(c, 0x5ff60eu); return;
}
__attribute__((noinline)) void fn_005ff60e(X86 *RECOMP_CTX c) {
    {   /* 005ff60e OR EAX,0x200000 */
        uint32_t r_ = (c->r[0] | 0x200000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ff613u; recomp_jump(c, 0x5ff61au); return;  /* 005ff613 JMP 0x5ff61a */
}
__attribute__((noinline)) void fn_005ff615(X86 *RECOMP_CTX c) {
    {   /* 005ff615 AND EAX,0xffdfffff */
        uint32_t r_ = (c->r[0] & 0xffdfffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ff615u; recomp_jump(c, 0x5ff61au); return;
}
__attribute__((noinline)) void fn_005ff61a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ff61a MOV dword ptr [EDI + 0x1c],EAX */
    c->eip = 0x5ff61au; recomp_jump(c, 0x5ff61du); return;
}
__attribute__((noinline)) void fn_005ff61d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ff61d MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005ff620 MOV EAX,dword ptr [ECX] */
    {   /* 005ff622 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff625u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff622u; recomp_jump(c, 0x5ff625u); return;
}
__attribute__((noinline)) void fn_005ff625(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ff625 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 005ff628 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 005ff62b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff62du; recomp_jump(c, 0x5ff66bu); return; }  /* 005ff62d JE 0x5ff66b */
    c->eip = 0x5ff62du; recomp_jump(c, 0x5ff62fu); return;
}
__attribute__((noinline)) void fn_005ff62f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005ff62f MOV EAX,dword ptr [ECX] */
    c->r[2] = c->r[1];  /* 005ff631 MOV EDX,ECX */
    c->r[3] = c->r[1];  /* 005ff633 MOV EBX,ECX */
    c->r[5] = c->r[1];  /* 005ff635 MOV EBP,ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 005ff637 MOV dword ptr [ESP + 0x10],EDX */
    {   /* 005ff63b CALL dword ptr [EAX + 0x38c] */
        uint32_t t_ = rd32((c->r[0] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff641u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff63bu; recomp_jump(c, 0x5ff641u); return;
}
__attribute__((noinline)) void fn_005ff641(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005ff641 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 005ff643 MOV ECX,EBX */
    {   /* 005ff645 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff646 CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff64cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff646u; recomp_jump(c, 0x5ff64cu); return;
}
__attribute__((noinline)) void fn_005ff64c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005ff64c MOV ECX,EBP */
    {   /* 005ff64e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[5]);  /* 005ff64f MOV EAX,dword ptr [EBP] */
    {   /* 005ff652 CALL dword ptr [EAX + 0xc8] */
        uint32_t t_ = rd32((c->r[0] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff658u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff652u; recomp_jump(c, 0x5ff658u); return;
}
__attribute__((noinline)) void fn_005ff658(X86 *RECOMP_CTX c) {
    {   /* 005ff658 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[5];  /* 005ff659 MOV EAX,EBP */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 005ff65b MOV ECX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 005ff65e MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 005ff661 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff662 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 005ff663 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005ff666 CALL 0x424210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff66bu);
        recomp_call(c, 0x424210u);
    }
    c->eip = 0x5ff666u; recomp_jump(c, 0x5ff66bu); return;
}
__attribute__((noinline)) void fn_005ff66b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 005ff66b MOV EDX,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005ff66f MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005ff672 MOV EAX,dword ptr [ECX] */
    {   /* 005ff674 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 005ff675 MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 005ff679 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 005ff67a MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 005ff67e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff67f CALL dword ptr [EAX + 0x3e4] */
        uint32_t t_ = rd32((c->r[0] + 0x3e4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff685u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff67fu; recomp_jump(c, 0x5ff685u); return;
}
__attribute__((noinline)) void fn_005ff685(X86 *RECOMP_CTX c) {
    {   /* 005ff685 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff687 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff689 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ff68a MOV ECX,ESI */
    {   /* 005ff68c CALL 0x5de6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff691u);
        recomp_call(c, 0x5de6a0u);
    }
    c->eip = 0x5ff68cu; recomp_jump(c, 0x5ff691u); return;
}
__attribute__((noinline)) void fn_005ff691(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005ff691 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005ff695 CALL 0x5e4100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff69au);
        recomp_call(c, 0x5e4100u);
    }
    c->eip = 0x5ff695u; recomp_jump(c, 0x5ff69au); return;
}
__attribute__((noinline)) void fn_005ff69a(X86 *RECOMP_CTX c) {
    {   /* 005ff69a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ff69b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ff69c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5ff69cu; recomp_jump(c, 0x5ff69du); return;
}
__attribute__((noinline)) void fn_005ff69d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005ff69d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005ff6a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ff6a2 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ff6a9 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005ff6ac RET 0x10 */
}
__attribute__((noinline)) void fn_005ff6b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005ff6b0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005ff6b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff6b8 PUSH 0x984431 */
        uint32_t v_ = 0x984431u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff6bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005ff6be MOV dword ptr FS:[0x0],ESP */
    {   /* 005ff6c5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff6c6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff6c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff6c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005ff6c9 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 005ff6cb MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 005ff6ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff6d0u; recomp_jump(c, 0x5ff6e3u); return; }  /* 005ff6d0 JE 0x5ff6e3 */
    c->eip = 0x5ff6d0u; recomp_jump(c, 0x5ff6d2u); return;
}
__attribute__((noinline)) void fn_005ff6d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005ff6d2 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 005ff6d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff6d7u; recomp_jump(c, 0x5ff6e3u); return; }  /* 005ff6d7 JE 0x5ff6e3 */
    c->eip = 0x5ff6d7u; recomp_jump(c, 0x5ff6d9u); return;
}
__attribute__((noinline)) void fn_005ff6d9(X86 *RECOMP_CTX c) {
    {   /* 005ff6d9 CMP byte ptr [EAX + 0x20],0xf */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff6ddu; recomp_jump(c, 0x5ffff5u); return; }  /* 005ff6dd JE 0x5ffff5 */
    c->eip = 0x5ff6ddu; recomp_jump(c, 0x5ff6e3u); return;
}
__attribute__((noinline)) void fn_005ff6e3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 005ff6e3 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 005ff6e7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff6e9u; recomp_jump(c, 0x5ff7a3u); return; }  /* 005ff6e9 JE 0x5ff7a3 */
    c->eip = 0x5ff6e9u; recomp_jump(c, 0x5ff6efu); return;
}
__attribute__((noinline)) void fn_005ff6ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005ff6ef MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005ff6f2 CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5ff6f5u; recomp_jump(c, 0x5ff7a3u); return; }  /* 005ff6f5 JA 0x5ff7a3 */
    c->eip = 0x5ff6f5u; recomp_jump(c, 0x5ff6fbu); return;
}
__attribute__((noinline)) void fn_005ff6fb(X86 *RECOMP_CTX c) {
    {   /* 005ff6fb JMP dword ptr [EAX*0x4 + 0x60000c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x60000cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005ff702(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 005ff702 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 005ff705 PUSH 0x80000 */
        uint32_t v_ = 0x80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[7] + 0x44u);  /* 005ff70a LEA EBP,dword ptr [EDI + 0x44] */
    {   /* 005ff70d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff70e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff70f CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff714u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x5ff70fu; recomp_jump(c, 0x5ff714u); return;
}
__attribute__((noinline)) void fn_005ff714(X86 *RECOMP_CTX c) {
    {   /* 005ff714 PUSH 0x2000000 */
        uint32_t v_ = 0x2000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5ff719u; recomp_jump(c, 0x5ff796u); return;  /* 005ff719 JMP 0x5ff796 */
}
__attribute__((noinline)) void fn_005ff71b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 005ff71b MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 005ff71e PUSH 0x100000 */
        uint32_t v_ = 0x100000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[7] + 0x44u);  /* 005ff723 LEA EBP,dword ptr [EDI + 0x44] */
    {   /* 005ff726 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff727 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff728 CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff72du);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x5ff728u; recomp_jump(c, 0x5ff72du); return;
}
__attribute__((noinline)) void fn_005ff72d(X86 *RECOMP_CTX c) {
    {   /* 005ff72d PUSH 0x4000000 */
        uint32_t v_ = 0x4000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5ff732u; recomp_jump(c, 0x5ff796u); return;  /* 005ff732 JMP 0x5ff796 */
}
__attribute__((noinline)) void fn_005ff734(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 005ff734 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 005ff737 PUSH 0x10000 */
        uint32_t v_ = 0x10000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[7] + 0x44u);  /* 005ff73c LEA EBP,dword ptr [EDI + 0x44] */
    {   /* 005ff73f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff740 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff741 CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff746u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x5ff741u; recomp_jump(c, 0x5ff746u); return;
}
__attribute__((noinline)) void fn_005ff746(X86 *RECOMP_CTX c) {
    {   /* 005ff746 PUSH 0x400000 */
        uint32_t v_ = 0x400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5ff74bu; recomp_jump(c, 0x5ff796u); return;  /* 005ff74b JMP 0x5ff796 */
}
__attribute__((noinline)) void fn_005ff74d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 005ff74d MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 005ff750 PUSH 0x40000 */
        uint32_t v_ = 0x40000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[7] + 0x44u);  /* 005ff755 LEA EBP,dword ptr [EDI + 0x44] */
    {   /* 005ff758 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff759 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff75a CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff75fu);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x5ff75au; recomp_jump(c, 0x5ff75fu); return;
}
__attribute__((noinline)) void fn_005ff75f(X86 *RECOMP_CTX c) {
    {   /* 005ff75f PUSH 0x1000000 */
        uint32_t v_ = 0x1000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5ff764u; recomp_jump(c, 0x5ff796u); return;  /* 005ff764 JMP 0x5ff796 */
}
__attribute__((noinline)) void fn_005ff766(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 005ff766 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 005ff769 PUSH 0x200000 */
        uint32_t v_ = 0x200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[7] + 0x44u);  /* 005ff76e LEA EBP,dword ptr [EDI + 0x44] */
    {   /* 005ff771 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff772 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff773 CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff778u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x5ff773u; recomp_jump(c, 0x5ff778u); return;
}
__attribute__((noinline)) void fn_005ff778(X86 *RECOMP_CTX c) {
    {   /* 005ff778 PUSH 0x8000000 */
        uint32_t v_ = 0x8000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5ff77du; recomp_jump(c, 0x5ff796u); return;  /* 005ff77d JMP 0x5ff796 */
}
__attribute__((noinline)) void fn_005ff77f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 005ff77f MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 005ff782 PUSH 0x20000 */
        uint32_t v_ = 0x20000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[7] + 0x44u);  /* 005ff787 LEA EBP,dword ptr [EDI + 0x44] */
    {   /* 005ff78a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff78b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff78c CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff791u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x5ff78cu; recomp_jump(c, 0x5ff791u); return;
}
__attribute__((noinline)) void fn_005ff791(X86 *RECOMP_CTX c) {
    {   /* 005ff791 PUSH 0x800000 */
        uint32_t v_ = 0x800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5ff791u; recomp_jump(c, 0x5ff796u); return;
}
__attribute__((noinline)) void fn_005ff796(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005ff796 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005ff799 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff79a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff79b CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff7a0u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x5ff79bu; recomp_jump(c, 0x5ff7a0u); return;
}
__attribute__((noinline)) void fn_005ff7a0(X86 *RECOMP_CTX c) {
    {   /* 005ff7a0 ADD ESP,0x18 */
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
    c->eip = 0x5ff7a0u; recomp_jump(c, 0x5ff7a3u); return;
}
__attribute__((noinline)) void fn_005ff7a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005ff7a3 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005ff7a5 MOV ECX,EDI */
    {   /* 005ff7a7 CALL dword ptr [EAX + 0x380] */
        uint32_t t_ = rd32((c->r[0] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff7adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff7a7u; recomp_jump(c, 0x5ff7adu); return;
}
__attribute__((noinline)) void fn_005ff7ad(X86 *RECOMP_CTX c) {
    {   /* 005ff7ad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff7afu; recomp_jump(c, 0x5ff7e2u); return; }  /* 005ff7af JE 0x5ff7e2 */
    c->eip = 0x5ff7afu; recomp_jump(c, 0x5ff7b1u); return;
}
__attribute__((noinline)) void fn_005ff7b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005ff7b1 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005ff7b4 MOV EDX,dword ptr [ECX] */
    {   /* 005ff7b6 CALL dword ptr [EDX + 0x368] */
        uint32_t t_ = rd32((c->r[2] + 0x368u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff7bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff7b6u; recomp_jump(c, 0x5ff7bcu); return;
}
__attribute__((noinline)) void fn_005ff7bc(X86 *RECOMP_CTX c) {
    {   /* 005ff7bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff7beu; recomp_jump(c, 0x5ff7e2u); return; }  /* 005ff7be JNE 0x5ff7e2 */
    c->eip = 0x5ff7beu; recomp_jump(c, 0x5ff7c0u); return;
}
__attribute__((noinline)) void fn_005ff7c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005ff7c0 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005ff7c2 MOV ECX,EDI */
    {   /* 005ff7c4 CALL dword ptr [EAX + 0x380] */
        uint32_t t_ = rd32((c->r[0] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff7cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff7c4u; recomp_jump(c, 0x5ff7cau); return;
}
__attribute__((noinline)) void fn_005ff7ca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005ff7ca MOV EDX,dword ptr [EAX] */
    {   /* 005ff7cc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ff7ce MOV ECX,EAX */
    {   /* 005ff7d0 CALL dword ptr [EDX + 0x38c] */
        uint32_t t_ = rd32((c->r[2] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff7d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff7d0u; recomp_jump(c, 0x5ff7d6u); return;
}
__attribute__((noinline)) void fn_005ff7d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005ff7d6 MOV EAX,dword ptr [EDI] */
    {   /* 005ff7d8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff7da MOV ECX,EDI */
    {   /* 005ff7dc CALL dword ptr [EAX + 0x384] */
        uint32_t t_ = rd32((c->r[0] + 0x384u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff7e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff7dcu; recomp_jump(c, 0x5ff7e2u); return;
}
__attribute__((noinline)) void fn_005ff7e2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ff7e2 MOV ECX,EDI */
    {   /* 005ff7e4 CALL 0x5d4ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff7e9u);
        recomp_call(c, 0x5d4ba0u);
    }
    c->eip = 0x5ff7e4u; recomp_jump(c, 0x5ff7e9u); return;
}
__attribute__((noinline)) void fn_005ff7e9(X86 *RECOMP_CTX c) {
    {   /* 005ff7e9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff7ebu; recomp_jump(c, 0x5ffa2cu); return; }  /* 005ff7eb JE 0x5ffa2c */
    c->eip = 0x5ff7ebu; recomp_jump(c, 0x5ff7f1u); return;
}
__attribute__((noinline)) void fn_005ff7f1(X86 *RECOMP_CTX c) {
    {   /* 005ff7f1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 005ff7f3 MOV EBP,dword ptr [ESP + 0x2c] */
    if (c->eflags_zf) { c->eip = 0x5ff7f7u; recomp_jump(c, 0x5ff804u); return; }  /* 005ff7f7 JE 0x5ff804 */
    c->eip = 0x5ff7f7u; recomp_jump(c, 0x5ff7f9u); return;
}
__attribute__((noinline)) void fn_005ff7f9(X86 *RECOMP_CTX c) {
    {   /* 005ff7f9 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff7fbu; recomp_jump(c, 0x5ff804u); return; }  /* 005ff7fb JNE 0x5ff804 */
    c->eip = 0x5ff7fbu; recomp_jump(c, 0x5ff7fdu); return;
}
__attribute__((noinline)) void fn_005ff7fd(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0xcu));  /* 005ff7fd MOV EBP,dword ptr [ESI + 0xc] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 005ff800 MOV dword ptr [ESP + 0x2c],EBP */
    c->eip = 0x5ff800u; recomp_jump(c, 0x5ff804u); return;
}
__attribute__((noinline)) void fn_005ff804(X86 *RECOMP_CTX c) {
    {   /* 005ff804 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff806 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff808 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 005ff809 MOV ECX,0xae4c60 */
    {   /* 005ff80e CALL 0x65ff80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff813u);
        recomp_call(c, 0x65ff80u);
    }
    c->eip = 0x5ff80eu; recomp_jump(c, 0x5ff813u); return;
}
__attribute__((noinline)) void fn_005ff813(X86 *RECOMP_CTX c) {
    {   /* 005ff813 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 005ff815 MOV ECX,dword ptr [EBP + 0x58] */
    if (!c->eflags_zf) { c->eip = 0x5ff818u; recomp_jump(c, 0x5ff825u); return; }  /* 005ff818 JNE 0x5ff825 */
    c->eip = 0x5ff818u; recomp_jump(c, 0x5ff81au); return;
}
__attribute__((noinline)) void fn_005ff81a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005ff81a MOV EDX,dword ptr [ECX] */
    {   /* 005ff81c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff81d CALL dword ptr [EDX + 0x230] */
        uint32_t t_ = rd32((c->r[2] + 0x230u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff823u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff81du; recomp_jump(c, 0x5ff823u); return;
}
__attribute__((noinline)) void fn_005ff823(X86 *RECOMP_CTX c) {
    c->eip = 0x5ff823u; recomp_jump(c, 0x5ff83du); return;  /* 005ff823 JMP 0x5ff83d */
}
__attribute__((noinline)) void fn_005ff825(X86 *RECOMP_CTX c) {
    {   /* 005ff825 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ff825u; recomp_jump(c, 0x5ff827u); return;
}
__attribute__((noinline)) void fn_005ff827(X86 *RECOMP_CTX c) {
    {   /* 005ff827 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x5ff82au; recomp_jump(c, 0x5ff82du); return; }  /* 005ff82a JE 0x5ff82d */
    c->eip = 0x5ff82au; recomp_jump(c, 0x5ff82cu); return;
}
__attribute__((noinline)) void fn_005ff82c(X86 *RECOMP_CTX c) {
    {   /* 005ff82c INC EDX */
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
    c->eip = 0x5ff82cu; recomp_jump(c, 0x5ff82du); return;
}
__attribute__((noinline)) void fn_005ff82d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005ff82d MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 005ff830 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff832u; recomp_jump(c, 0x5ff827u); return; }  /* 005ff832 JNE 0x5ff827 */
    c->eip = 0x5ff832u; recomp_jump(c, 0x5ff834u); return;
}
__attribute__((noinline)) void fn_005ff834(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005ff834 MOV EAX,dword ptr [ECX] */
    {   /* 005ff836 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff837 CALL dword ptr [EAX + 0x230] */
        uint32_t t_ = rd32((c->r[0] + 0x230u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff83du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff837u; recomp_jump(c, 0x5ff83du); return;
}
__attribute__((noinline)) void fn_005ff83d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 005ff83d MOV ECX,dword ptr [EBP + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005ff840 MOV EDX,dword ptr [ECX] */
    {   /* 005ff842 CALL dword ptr [EDX + 0x440] */
        uint32_t t_ = rd32((c->r[2] + 0x440u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff848u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff842u; recomp_jump(c, 0x5ff848u); return;
}
__attribute__((noinline)) void fn_005ff848(X86 *RECOMP_CTX c) {
    {   /* 005ff848 CMP EAX,dword ptr [0xadcc30] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadcc30u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5ff84eu; recomp_jump(c, 0x5ff91cu); return; }  /* 005ff84e JL 0x5ff91c */
    c->eip = 0x5ff84eu; recomp_jump(c, 0x5ff854u); return;
}
__attribute__((noinline)) void fn_005ff854(X86 *RECOMP_CTX c) {
    {   /* 005ff854 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff856u; recomp_jump(c, 0x5ffff5u); return; }  /* 005ff856 JE 0x5ffff5 */
    c->eip = 0x5ff856u; recomp_jump(c, 0x5ff85cu); return;
}
__attribute__((noinline)) void fn_005ff85c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ff85c MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 005ff85f CALL 0x5d2390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff864u);
        recomp_call(c, 0x5d2390u);
    }
    c->eip = 0x5ff85fu; recomp_jump(c, 0x5ff864u); return;
}
__attribute__((noinline)) void fn_005ff864(X86 *RECOMP_CTX c) {
    {   /* 005ff864 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff866u; recomp_jump(c, 0x5ffff5u); return; }  /* 005ff866 JE 0x5ffff5 */
    c->eip = 0x5ff866u; recomp_jump(c, 0x5ff86cu); return;
}
__attribute__((noinline)) void fn_005ff86c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x11u))) & 0xffu);  /* 005ff86c MOV AL,byte ptr [ESI + 0x11] */
    {   /* 005ff86f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff871u; recomp_jump(c, 0x5ffff5u); return; }  /* 005ff871 JNE 0x5ffff5 */
    c->eip = 0x5ff871u; recomp_jump(c, 0x5ff877u); return;
}
__attribute__((noinline)) void fn_005ff877(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005ff877 MOV EAX,dword ptr [EDI] */
    {   /* 005ff879 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff87b MOV ECX,EDI */
    {   /* 005ff87d CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff883u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff87du; recomp_jump(c, 0x5ff883u); return;
}
__attribute__((noinline)) void fn_005ff883(X86 *RECOMP_CTX c) {
    {   /* 005ff883 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ff886u; recomp_jump(c, 0x5ff89eu); return; }  /* 005ff886 JGE 0x5ff89e */
    c->eip = 0x5ff886u; recomp_jump(c, 0x5ff888u); return;
}
__attribute__((noinline)) void fn_005ff888(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ff888 MOV ECX,EDI */
    {   /* 005ff88a CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff88fu);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ff88au; recomp_jump(c, 0x5ff88fu); return;
}
__attribute__((noinline)) void fn_005ff88f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ff88f MOV ECX,EAX */
    {   /* 005ff891 CALL 0x511710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff896u);
        recomp_call(c, 0x511710u);
    }
    c->eip = 0x5ff891u; recomp_jump(c, 0x5ff896u); return;
}
__attribute__((noinline)) void fn_005ff896(X86 *RECOMP_CTX c) {
    {   /* 005ff896 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff898u; recomp_jump(c, 0x5ffff5u); return; }  /* 005ff898 JE 0x5ffff5 */
    c->eip = 0x5ff898u; recomp_jump(c, 0x5ff89eu); return;
}
__attribute__((noinline)) void fn_005ff89e(X86 *RECOMP_CTX c) {
    {   /* 005ff89e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff8a0 MOV ECX,EDI */
    {   /* 005ff8a2 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff8a7u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ff8a2u; recomp_jump(c, 0x5ff8a7u); return;
}
__attribute__((noinline)) void fn_005ff8a7(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ff8a7 MOV EBX,EAX */
    c->r[1] = (c->r[3] + 0x3cu);  /* 005ff8a9 LEA ECX,dword ptr [EBX + 0x3c] */
    {   /* 005ff8ac CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff8b1u);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x5ff8acu; recomp_jump(c, 0x5ff8b1u); return;
}
__attribute__((noinline)) void fn_005ff8b1(X86 *RECOMP_CTX c) {
    {   /* 005ff8b1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff8b3u; recomp_jump(c, 0x5ff8c0u); return; }  /* 005ff8b3 JE 0x5ff8c0 */
    c->eip = 0x5ff8b3u; recomp_jump(c, 0x5ff8b5u); return;
}
__attribute__((noinline)) void fn_005ff8b5(X86 *RECOMP_CTX c) {
    {   /* 005ff8b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff8b7 MOV ECX,EDI */
    {   /* 005ff8b9 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff8beu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ff8b9u; recomp_jump(c, 0x5ff8beu); return;
}
__attribute__((noinline)) void fn_005ff8be(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ff8be MOV EBX,EAX */
    c->eip = 0x5ff8beu; recomp_jump(c, 0x5ff8c0u); return;
}
__attribute__((noinline)) void fn_005ff8c0(X86 *RECOMP_CTX c) {
    {   /* 005ff8c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff8c2 PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff8c7 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff8cc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff8ce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff8cf CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff8d4u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ff8cfu; recomp_jump(c, 0x5ff8d4u); return;
}
__attribute__((noinline)) void fn_005ff8d4(X86 *RECOMP_CTX c) {
    {   /* 005ff8d4 ADD ESP,0x14 */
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
    c->r[1] = c->r[6];  /* 005ff8d7 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 005ff8d9 MOV EDI,EAX */
    {   /* 005ff8db CALL 0x5f65a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff8e0u);
        recomp_call(c, 0x5f65a0u);
    }
    c->eip = 0x5ff8dbu; recomp_jump(c, 0x5ff8e0u); return;
}
__attribute__((noinline)) void fn_005ff8e0(X86 *RECOMP_CTX c) {
    {   /* 005ff8e0 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005ff8e4 MOV ECX,EDI */
    {   /* 005ff8e6 CALL 0x519cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff8ebu);
        recomp_call(c, 0x519cb0u);
    }
    c->eip = 0x5ff8e6u; recomp_jump(c, 0x5ff8ebu); return;
}
__attribute__((noinline)) void fn_005ff8eb(X86 *RECOMP_CTX c) {
    {   /* 005ff8eb FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ff8ef MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 005ff8f2 MOV EDX,dword ptr [ECX] */
    {   /* 005ff8f4 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005ff8f8 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 005ff8fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff8fd CALL dword ptr [EDX + 0x254] */
        uint32_t t_ = rd32((c->r[2] + 0x254u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff903u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff8fdu; recomp_jump(c, 0x5ff903u); return;
}
__attribute__((noinline)) void fn_005ff903(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x11u), (uint8_t)(0x1u));  /* 005ff903 MOV byte ptr [ESI + 0x11],0x1 */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ff907 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ff90b MOV dword ptr FS:[0x0],ECX */
    {   /* 005ff912 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ff913 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ff914 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ff915 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ff916 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005ff919 RET 0x10 */
}
__attribute__((noinline)) void fn_005ff91c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005ff91c MOV EAX,dword ptr [0xad51d4] */
    {   /* 005ff921 CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x5ff923u; recomp_jump(c, 0x5ffa1cu); return; }  /* 005ff923 JNE 0x5ffa1c */
    c->eip = 0x5ff923u; recomp_jump(c, 0x5ff929u); return;
}
__attribute__((noinline)) void fn_005ff929(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x734u))) & 0xffu);  /* 005ff929 MOV CL,byte ptr [EAX + 0x734] */
    {   /* 005ff92f TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff931u; recomp_jump(c, 0x5ffa1cu); return; }  /* 005ff931 JE 0x5ffa1c */
    c->eip = 0x5ff931u; recomp_jump(c, 0x5ff937u); return;
}
__attribute__((noinline)) void fn_005ff937(X86 *RECOMP_CTX c) {
    {   /* 005ff937 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff939u; recomp_jump(c, 0x5ff9eau); return; }  /* 005ff939 JE 0x5ff9ea */
    c->eip = 0x5ff939u; recomp_jump(c, 0x5ff93fu); return;
}
__attribute__((noinline)) void fn_005ff93f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ff93f MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 005ff942 CALL 0x5d2390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff947u);
        recomp_call(c, 0x5d2390u);
    }
    c->eip = 0x5ff942u; recomp_jump(c, 0x5ff947u); return;
}
__attribute__((noinline)) void fn_005ff947(X86 *RECOMP_CTX c) {
    {   /* 005ff947 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff949u; recomp_jump(c, 0x5ff9eau); return; }  /* 005ff949 JE 0x5ff9ea */
    c->eip = 0x5ff949u; recomp_jump(c, 0x5ff94fu); return;
}
__attribute__((noinline)) void fn_005ff94f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x11u))) & 0xffu);  /* 005ff94f MOV AL,byte ptr [ESI + 0x11] */
    {   /* 005ff952 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ff954u; recomp_jump(c, 0x5ff9eau); return; }  /* 005ff954 JNE 0x5ff9ea */
    c->eip = 0x5ff954u; recomp_jump(c, 0x5ff95au); return;
}
__attribute__((noinline)) void fn_005ff95a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005ff95a MOV EDX,dword ptr [EDI] */
    {   /* 005ff95c PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff95e MOV ECX,EDI */
    {   /* 005ff960 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff966u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff960u; recomp_jump(c, 0x5ff966u); return;
}
__attribute__((noinline)) void fn_005ff966(X86 *RECOMP_CTX c) {
    {   /* 005ff966 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ff969u; recomp_jump(c, 0x5ff97du); return; }  /* 005ff969 JGE 0x5ff97d */
    c->eip = 0x5ff969u; recomp_jump(c, 0x5ff96bu); return;
}
__attribute__((noinline)) void fn_005ff96b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ff96b MOV ECX,EDI */
    {   /* 005ff96d CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff972u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ff96du; recomp_jump(c, 0x5ff972u); return;
}
__attribute__((noinline)) void fn_005ff972(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ff972 MOV ECX,EAX */
    {   /* 005ff974 CALL 0x511710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff979u);
        recomp_call(c, 0x511710u);
    }
    c->eip = 0x5ff974u; recomp_jump(c, 0x5ff979u); return;
}
__attribute__((noinline)) void fn_005ff979(X86 *RECOMP_CTX c) {
    {   /* 005ff979 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff97bu; recomp_jump(c, 0x5ff9eau); return; }  /* 005ff97b JE 0x5ff9ea */
    c->eip = 0x5ff97bu; recomp_jump(c, 0x5ff97du); return;
}
__attribute__((noinline)) void fn_005ff97d(X86 *RECOMP_CTX c) {
    {   /* 005ff97d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff97f MOV ECX,EDI */
    {   /* 005ff981 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff986u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ff981u; recomp_jump(c, 0x5ff986u); return;
}
__attribute__((noinline)) void fn_005ff986(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ff986 MOV EBX,EAX */
    c->r[1] = (c->r[3] + 0x3cu);  /* 005ff988 LEA ECX,dword ptr [EBX + 0x3c] */
    {   /* 005ff98b CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff990u);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x5ff98bu; recomp_jump(c, 0x5ff990u); return;
}
__attribute__((noinline)) void fn_005ff990(X86 *RECOMP_CTX c) {
    {   /* 005ff990 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ff992u; recomp_jump(c, 0x5ff99fu); return; }  /* 005ff992 JE 0x5ff99f */
    c->eip = 0x5ff992u; recomp_jump(c, 0x5ff994u); return;
}
__attribute__((noinline)) void fn_005ff994(X86 *RECOMP_CTX c) {
    {   /* 005ff994 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ff996 MOV ECX,EDI */
    {   /* 005ff998 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff99du);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ff998u; recomp_jump(c, 0x5ff99du); return;
}
__attribute__((noinline)) void fn_005ff99d(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ff99d MOV EBX,EAX */
    c->eip = 0x5ff99du; recomp_jump(c, 0x5ff99fu); return;
}
__attribute__((noinline)) void fn_005ff99f(X86 *RECOMP_CTX c) {
    {   /* 005ff99f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9a1 PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9a6 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9ad PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9ae CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff9b3u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ff9aeu; recomp_jump(c, 0x5ff9b3u); return;
}
__attribute__((noinline)) void fn_005ff9b3(X86 *RECOMP_CTX c) {
    {   /* 005ff9b3 ADD ESP,0x14 */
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
    c->r[1] = c->r[6];  /* 005ff9b6 MOV ECX,ESI */
    c->r[3] = c->r[0];  /* 005ff9b8 MOV EBX,EAX */
    {   /* 005ff9ba CALL 0x5f65a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff9bfu);
        recomp_call(c, 0x5f65a0u);
    }
    c->eip = 0x5ff9bau; recomp_jump(c, 0x5ff9bfu); return;
}
__attribute__((noinline)) void fn_005ff9bf(X86 *RECOMP_CTX c) {
    {   /* 005ff9bf FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[3];  /* 005ff9c3 MOV ECX,EBX */
    {   /* 005ff9c5 CALL 0x519cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ff9cau);
        recomp_call(c, 0x519cb0u);
    }
    c->eip = 0x5ff9c5u; recomp_jump(c, 0x5ff9cau); return;
}
__attribute__((noinline)) void fn_005ff9ca(X86 *RECOMP_CTX c) {
    {   /* 005ff9ca FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ff9ce MOV ECX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32(c->r[1]);  /* 005ff9d1 MOV EAX,dword ptr [ECX] */
    {   /* 005ff9d3 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 005ff9d7 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 005ff9db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9dc CALL dword ptr [EAX + 0x254] */
        uint32_t t_ = rd32((c->r[0] + 0x254u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ff9e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ff9dcu; recomp_jump(c, 0x5ff9e2u); return;
}
__attribute__((noinline)) void fn_005ff9e2(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x11u), (uint8_t)(0x1u));  /* 005ff9e2 MOV byte ptr [ESI + 0x11],0x1 */
    wr8((c->r[6] + 0x2cu), (uint8_t)(0x1u));  /* 005ff9e6 MOV byte ptr [ESI + 0x2c],0x1 */
    c->eip = 0x5ff9e6u; recomp_jump(c, 0x5ff9eau); return;
}
__attribute__((noinline)) void fn_005ff9ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005ff9ea MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005ff9ed MOV EAX,dword ptr [ECX] */
    {   /* 005ff9ef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9f1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9f3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9f5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ff9ff PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffa00 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffa01 CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa07u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffa01u; recomp_jump(c, 0x5ffa07u); return;
}
__attribute__((noinline)) void fn_005ffa07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ffa07 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ffa0b MOV dword ptr FS:[0x0],ECX */
    {   /* 005ffa12 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ffa13 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ffa14 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ffa15 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ffa16 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005ffa19 RET 0x10 */
}
__attribute__((noinline)) void fn_005ffa1c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x58u));  /* 005ffa1c MOV EBP,dword ptr [EBP + 0x58] */
    c->r[2] = rd32(c->r[5]);  /* 005ffa1f MOV EDX,dword ptr [EBP] */
    {   /* 005ffa22 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ffa24 MOV ECX,EBP */
    {   /* 005ffa26 CALL dword ptr [EDX + 0x444] */
        uint32_t t_ = rd32((c->r[2] + 0x444u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa2cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffa26u; recomp_jump(c, 0x5ffa2cu); return;
}
__attribute__((noinline)) void fn_005ffa2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005ffa2c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005ffa2e MOV ECX,EDI */
    {   /* 005ffa30 CALL dword ptr [EAX + 0x18c] */
        uint32_t t_ = rd32((c->r[0] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa36u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffa30u; recomp_jump(c, 0x5ffa36u); return;
}
__attribute__((noinline)) void fn_005ffa36(X86 *RECOMP_CTX c) {
    {   /* 005ffa36 CMP EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffa39u; recomp_jump(c, 0x5ffa45u); return; }  /* 005ffa39 JNE 0x5ffa45 */
    c->eip = 0x5ffa39u; recomp_jump(c, 0x5ffa3bu); return;
}
__attribute__((noinline)) void fn_005ffa3b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005ffa3b MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005ffa3d MOV ECX,EDI */
    {   /* 005ffa3f CALL dword ptr [EDX + 0x320] */
        uint32_t t_ = rd32((c->r[2] + 0x320u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa45u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffa3fu; recomp_jump(c, 0x5ffa45u); return;
}
__attribute__((noinline)) void fn_005ffa45(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ffa45 MOV ECX,EDI */
    {   /* 005ffa47 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ffa49 CALL 0x5d2050 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa4eu);
        recomp_call(c, 0x5d2050u);
    }
    c->eip = 0x5ffa49u; recomp_jump(c, 0x5ffa4eu); return;
}
__attribute__((noinline)) void fn_005ffa4e(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ffa4e MOV EBP,EAX */
    {   /* 005ffa50 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffa52u; recomp_jump(c, 0x5ffa69u); return; }  /* 005ffa52 JE 0x5ffa69 */
    c->eip = 0x5ffa52u; recomp_jump(c, 0x5ffa54u); return;
}
__attribute__((noinline)) void fn_005ffa54(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005ffa54 MOV ECX,EBP */
    {   /* 005ffa56 CALL 0x55b100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa5bu);
        recomp_call(c, 0x55b100u);
    }
    c->eip = 0x5ffa56u; recomp_jump(c, 0x5ffa5bu); return;
}
__attribute__((noinline)) void fn_005ffa5b(X86 *RECOMP_CTX c) {
    {   /* 005ffa5b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffa5du; recomp_jump(c, 0x5ffa69u); return; }  /* 005ffa5d JE 0x5ffa69 */
    c->eip = 0x5ffa5du; recomp_jump(c, 0x5ffa5fu); return;
}
__attribute__((noinline)) void fn_005ffa5f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x44u);  /* 005ffa5f LEA ECX,dword ptr [EDI + 0x44] */
    {   /* 005ffa62 CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa67u);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x5ffa62u; recomp_jump(c, 0x5ffa67u); return;
}
__attribute__((noinline)) void fn_005ffa67(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ffa67 MOV EBP,EAX */
    c->eip = 0x5ffa67u; recomp_jump(c, 0x5ffa69u); return;
}
__attribute__((noinline)) void fn_005ffa69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005ffa69 MOV EAX,dword ptr [EDI] */
    {   /* 005ffa6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffa6d MOV ECX,EDI */
    {   /* 005ffa6f CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa75u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffa6fu; recomp_jump(c, 0x5ffa75u); return;
}
__attribute__((noinline)) void fn_005ffa75(X86 *RECOMP_CTX c) {
    {   /* 005ffa75 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffa77u; recomp_jump(c, 0x5ffacau); return; }  /* 005ffa77 JNE 0x5ffaca */
    c->eip = 0x5ffa77u; recomp_jump(c, 0x5ffa79u); return;
}
__attribute__((noinline)) void fn_005ffa79(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005ffa79 MOV EDX,dword ptr [EDI] */
    {   /* 005ffa7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffa7d MOV ECX,EDI */
    {   /* 005ffa7f CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffa7fu; recomp_jump(c, 0x5ffa85u); return;
}
__attribute__((noinline)) void fn_005ffa85(X86 *RECOMP_CTX c) {
    {   /* 005ffa85 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffa87u; recomp_jump(c, 0x5ffacau); return; }  /* 005ffa87 JNE 0x5ffaca */
    c->eip = 0x5ffa87u; recomp_jump(c, 0x5ffa89u); return;
}
__attribute__((noinline)) void fn_005ffa89(X86 *RECOMP_CTX c) {
    {   /* 005ffa89 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffa8b MOV ECX,EDI */
    {   /* 005ffa8d CALL 0x5d4c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffa92u);
        recomp_call(c, 0x5d4c10u);
    }
    c->eip = 0x5ffa8du; recomp_jump(c, 0x5ffa92u); return;
}
__attribute__((noinline)) void fn_005ffa92(X86 *RECOMP_CTX c) {
    {   /* 005ffa92 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffa94u; recomp_jump(c, 0x5ffacau); return; }  /* 005ffa94 JNE 0x5ffaca */
    c->eip = 0x5ffa94u; recomp_jump(c, 0x5ffa96u); return;
}
__attribute__((noinline)) void fn_005ffa96(X86 *RECOMP_CTX c) {
    {   /* 005ffa96 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffa98u; recomp_jump(c, 0x5ffbcau); return; }  /* 005ffa98 JE 0x5ffbca */
    c->eip = 0x5ffa98u; recomp_jump(c, 0x5ffa9eu); return;
}
__attribute__((noinline)) void fn_005ffa9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005ffa9e MOV EAX,dword ptr [EBP + 0x1c] */
    c->r[0] = shr32_f(c, c->r[0], 0x16u);  /* 005ffaa1 SHR EAX,0x16 */
    {   /* 005ffaa4 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffaa6u; recomp_jump(c, 0x5ffbcau); return; }  /* 005ffaa6 JE 0x5ffbca */
    c->eip = 0x5ffaa6u; recomp_jump(c, 0x5ffaacu); return;
}
__attribute__((noinline)) void fn_005ffaac(X86 *RECOMP_CTX c) {
    {   /* 005ffaac TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffaaeu; recomp_jump(c, 0x5ffbcau); return; }  /* 005ffaae JE 0x5ffbca */
    c->eip = 0x5ffaaeu; recomp_jump(c, 0x5ffab4u); return;
}
__attribute__((noinline)) void fn_005ffab4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005ffab4 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005ffab7 MOV EDX,dword ptr [ECX] */
    c->r[5] = rd32((c->r[6] + 0x8u));  /* 005ffab9 MOV EBP,dword ptr [ESI + 0x8] */
    {   /* 005ffabc CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffac2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffabcu; recomp_jump(c, 0x5ffac2u); return;
}
__attribute__((noinline)) void fn_005ffac2(X86 *RECOMP_CTX c) {
    {   /* 005ffac2 CMP EBP,EAX */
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
    if (c->eflags_zf) { c->eip = 0x5ffac4u; recomp_jump(c, 0x5ffbcau); return; }  /* 005ffac4 JE 0x5ffbca */
    c->eip = 0x5ffac4u; recomp_jump(c, 0x5ffacau); return;
}
__attribute__((noinline)) void fn_005ffaca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 005ffaca MOV AL,byte ptr [ESP + 0x28] */
    {   /* 005fface TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffad0u; recomp_jump(c, 0x5ffbcau); return; }  /* 005ffad0 JE 0x5ffbca */
    c->eip = 0x5ffad0u; recomp_jump(c, 0x5ffad6u); return;
}
__attribute__((noinline)) void fn_005ffad6(X86 *RECOMP_CTX c) {
    {   /* 005ffad6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffad8u; recomp_jump(c, 0x5ffb85u); return; }  /* 005ffad8 JE 0x5ffb85 */
    c->eip = 0x5ffad8u; recomp_jump(c, 0x5ffadeu); return;
}
__attribute__((noinline)) void fn_005ffade(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ffade MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 005ffae1 CALL 0x5d2390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffae6u);
        recomp_call(c, 0x5d2390u);
    }
    c->eip = 0x5ffae1u; recomp_jump(c, 0x5ffae6u); return;
}
__attribute__((noinline)) void fn_005ffae6(X86 *RECOMP_CTX c) {
    {   /* 005ffae6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffae8u; recomp_jump(c, 0x5ffb85u); return; }  /* 005ffae8 JE 0x5ffb85 */
    c->eip = 0x5ffae8u; recomp_jump(c, 0x5ffaeeu); return;
}
__attribute__((noinline)) void fn_005ffaee(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x11u))) & 0xffu);  /* 005ffaee MOV AL,byte ptr [ESI + 0x11] */
    {   /* 005ffaf1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffaf3u; recomp_jump(c, 0x5ffb85u); return; }  /* 005ffaf3 JNE 0x5ffb85 */
    c->eip = 0x5ffaf3u; recomp_jump(c, 0x5ffaf9u); return;
}
__attribute__((noinline)) void fn_005ffaf9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005ffaf9 MOV EAX,dword ptr [EDI] */
    {   /* 005ffafb PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffafd MOV ECX,EDI */
    {   /* 005ffaff CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb05u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffaffu; recomp_jump(c, 0x5ffb05u); return;
}
__attribute__((noinline)) void fn_005ffb05(X86 *RECOMP_CTX c) {
    {   /* 005ffb05 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ffb08u; recomp_jump(c, 0x5ffb1cu); return; }  /* 005ffb08 JGE 0x5ffb1c */
    c->eip = 0x5ffb08u; recomp_jump(c, 0x5ffb0au); return;
}
__attribute__((noinline)) void fn_005ffb0a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ffb0a MOV ECX,EDI */
    {   /* 005ffb0c CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb11u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ffb0cu; recomp_jump(c, 0x5ffb11u); return;
}
__attribute__((noinline)) void fn_005ffb11(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ffb11 MOV ECX,EAX */
    {   /* 005ffb13 CALL 0x511710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb18u);
        recomp_call(c, 0x511710u);
    }
    c->eip = 0x5ffb13u; recomp_jump(c, 0x5ffb18u); return;
}
__attribute__((noinline)) void fn_005ffb18(X86 *RECOMP_CTX c) {
    {   /* 005ffb18 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffb1au; recomp_jump(c, 0x5ffb85u); return; }  /* 005ffb1a JE 0x5ffb85 */
    c->eip = 0x5ffb1au; recomp_jump(c, 0x5ffb1cu); return;
}
__attribute__((noinline)) void fn_005ffb1c(X86 *RECOMP_CTX c) {
    {   /* 005ffb1c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffb1e MOV ECX,EDI */
    {   /* 005ffb20 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb25u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ffb20u; recomp_jump(c, 0x5ffb25u); return;
}
__attribute__((noinline)) void fn_005ffb25(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ffb25 MOV EBX,EAX */
    c->r[1] = (c->r[3] + 0x3cu);  /* 005ffb27 LEA ECX,dword ptr [EBX + 0x3c] */
    {   /* 005ffb2a CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb2fu);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x5ffb2au; recomp_jump(c, 0x5ffb2fu); return;
}
__attribute__((noinline)) void fn_005ffb2f(X86 *RECOMP_CTX c) {
    {   /* 005ffb2f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffb31u; recomp_jump(c, 0x5ffb3eu); return; }  /* 005ffb31 JE 0x5ffb3e */
    c->eip = 0x5ffb31u; recomp_jump(c, 0x5ffb33u); return;
}
__attribute__((noinline)) void fn_005ffb33(X86 *RECOMP_CTX c) {
    {   /* 005ffb33 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffb35 MOV ECX,EDI */
    {   /* 005ffb37 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb3cu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ffb37u; recomp_jump(c, 0x5ffb3cu); return;
}
__attribute__((noinline)) void fn_005ffb3c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ffb3c MOV EBX,EAX */
    c->eip = 0x5ffb3cu; recomp_jump(c, 0x5ffb3eu); return;
}
__attribute__((noinline)) void fn_005ffb3e(X86 *RECOMP_CTX c) {
    {   /* 005ffb3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffb40 PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffb45 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffb4a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffb4c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffb4d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb52u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ffb4du; recomp_jump(c, 0x5ffb52u); return;
}
__attribute__((noinline)) void fn_005ffb52(X86 *RECOMP_CTX c) {
    {   /* 005ffb52 ADD ESP,0x14 */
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
    c->r[1] = c->r[6];  /* 005ffb55 MOV ECX,ESI */
    c->r[3] = c->r[0];  /* 005ffb57 MOV EBX,EAX */
    {   /* 005ffb59 CALL 0x5f65a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb5eu);
        recomp_call(c, 0x5f65a0u);
    }
    c->eip = 0x5ffb59u; recomp_jump(c, 0x5ffb5eu); return;
}
__attribute__((noinline)) void fn_005ffb5e(X86 *RECOMP_CTX c) {
    {   /* 005ffb5e FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[3];  /* 005ffb62 MOV ECX,EBX */
    {   /* 005ffb64 CALL 0x519cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb69u);
        recomp_call(c, 0x519cb0u);
    }
    c->eip = 0x5ffb64u; recomp_jump(c, 0x5ffb69u); return;
}
__attribute__((noinline)) void fn_005ffb69(X86 *RECOMP_CTX c) {
    {   /* 005ffb69 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ffb6d MOV ECX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 005ffb70 MOV EDX,dword ptr [ECX] */
    {   /* 005ffb72 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005ffb76 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 005ffb7a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffb7b CALL dword ptr [EDX + 0x254] */
        uint32_t t_ = rd32((c->r[2] + 0x254u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb81u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffb7bu; recomp_jump(c, 0x5ffb81u); return;
}
__attribute__((noinline)) void fn_005ffb81(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x11u), (uint8_t)(0x1u));  /* 005ffb81 MOV byte ptr [ESI + 0x11],0x1 */
    c->eip = 0x5ffb81u; recomp_jump(c, 0x5ffb85u); return;
}
__attribute__((noinline)) void fn_005ffb85(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005ffb85 MOV EDX,dword ptr [EDI] */
    {   /* 005ffb87 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffb89 MOV ECX,EDI */
    {   /* 005ffb8b CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffb91u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffb8bu; recomp_jump(c, 0x5ffb91u); return;
}
__attribute__((noinline)) void fn_005ffb91(X86 *RECOMP_CTX c) {
    {   /* 005ffb91 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffb93u; recomp_jump(c, 0x5ffff5u); return; }  /* 005ffb93 JNE 0x5ffff5 */
    c->eip = 0x5ffb93u; recomp_jump(c, 0x5ffb99u); return;
}
__attribute__((noinline)) void fn_005ffb99(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x10u))) & 0xffu);  /* 005ffb99 MOV AL,byte ptr [ESI + 0x10] */
    {   /* 005ffb9c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffb9eu; recomp_jump(c, 0x5ffff5u); return; }  /* 005ffb9e JNE 0x5ffff5 */
    c->eip = 0x5ffb9eu; recomp_jump(c, 0x5ffba4u); return;
}
__attribute__((noinline)) void fn_005ffba4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 005ffba4 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005ffba7 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005ffbaa MOV EAX,dword ptr [ECX] */
    {   /* 005ffbac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffbad PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffbae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffbaf CALL dword ptr [EAX + 0x22c] */
        uint32_t t_ = rd32((c->r[0] + 0x22cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffbb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffbafu; recomp_jump(c, 0x5ffbb5u); return;
}
__attribute__((noinline)) void fn_005ffbb5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ffbb5 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ffbb9 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ffbc0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ffbc1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ffbc2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ffbc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ffbc4 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005ffbc7 RET 0x10 */
}
__attribute__((noinline)) void fn_005ffbca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005ffbca MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005ffbcd MOV EAX,dword ptr [ECX] */
    {   /* 005ffbcf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffbd1 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffbd7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffbd1u; recomp_jump(c, 0x5ffbd7u); return;
}
__attribute__((noinline)) void fn_005ffbd7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ffbd7 MOV ECX,EDI */
    {   /* 005ffbd9 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffbdeu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ffbd9u; recomp_jump(c, 0x5ffbdeu); return;
}
__attribute__((noinline)) void fn_005ffbde(X86 *RECOMP_CTX c) {
    {   /* 005ffbde TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffbe0u; recomp_jump(c, 0x5ffc11u); return; }  /* 005ffbe0 JE 0x5ffc11 */
    c->eip = 0x5ffbe0u; recomp_jump(c, 0x5ffbe2u); return;
}
__attribute__((noinline)) void fn_005ffbe2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ffbe2 MOV ECX,EDI */
    {   /* 005ffbe4 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffbe9u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ffbe4u; recomp_jump(c, 0x5ffbe9u); return;
}
__attribute__((noinline)) void fn_005ffbe9(X86 *RECOMP_CTX c) {
    {   /* 005ffbe9 CMP byte ptr [EAX + 0x20],0xf */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 005ffbed MOV ECX,EDI */
    if (!c->eflags_zf) { c->eip = 0x5ffbefu; recomp_jump(c, 0x5ffbfau); return; }  /* 005ffbef JNE 0x5ffbfa */
    c->eip = 0x5ffbefu; recomp_jump(c, 0x5ffbf1u); return;
}
__attribute__((noinline)) void fn_005ffbf1(X86 *RECOMP_CTX c) {
    {   /* 005ffbf1 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffbf6u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ffbf1u; recomp_jump(c, 0x5ffbf6u); return;
}
__attribute__((noinline)) void fn_005ffbf6(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ffbf6 MOV EBX,EAX */
    c->eip = 0x5ffbf8u; recomp_jump(c, 0x5ffc11u); return;  /* 005ffbf8 JMP 0x5ffc11 */
}
__attribute__((noinline)) void fn_005ffbfa(X86 *RECOMP_CTX c) {
    {   /* 005ffbfa CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffbffu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ffbfau; recomp_jump(c, 0x5ffbffu); return;
}
__attribute__((noinline)) void fn_005ffbff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ffbff MOV ECX,EAX */
    {   /* 005ffc01 CALL 0x55b100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc06u);
        recomp_call(c, 0x55b100u);
    }
    c->eip = 0x5ffc01u; recomp_jump(c, 0x5ffc06u); return;
}
__attribute__((noinline)) void fn_005ffc06(X86 *RECOMP_CTX c) {
    {   /* 005ffc06 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffc08u; recomp_jump(c, 0x5ffc11u); return; }  /* 005ffc08 JE 0x5ffc11 */
    c->eip = 0x5ffc08u; recomp_jump(c, 0x5ffc0au); return;
}
__attribute__((noinline)) void fn_005ffc0a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ffc0a MOV ECX,EDI */
    {   /* 005ffc0c CALL 0x5d7d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc11u);
        recomp_call(c, 0x5d7d00u);
    }
    c->eip = 0x5ffc0cu; recomp_jump(c, 0x5ffc11u); return;
}
__attribute__((noinline)) void fn_005ffc11(X86 *RECOMP_CTX c) {
    {   /* 005ffc11 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffc13u; recomp_jump(c, 0x5ffdb4u); return; }  /* 005ffc13 JE 0x5ffdb4 */
    c->eip = 0x5ffc13u; recomp_jump(c, 0x5ffc19u); return;
}
__attribute__((noinline)) void fn_005ffc19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ffc19 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 005ffc1c CALL 0x5d2390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc21u);
        recomp_call(c, 0x5d2390u);
    }
    c->eip = 0x5ffc1cu; recomp_jump(c, 0x5ffc21u); return;
}
__attribute__((noinline)) void fn_005ffc21(X86 *RECOMP_CTX c) {
    {   /* 005ffc21 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffc23u; recomp_jump(c, 0x5ffcc0u); return; }  /* 005ffc23 JE 0x5ffcc0 */
    c->eip = 0x5ffc23u; recomp_jump(c, 0x5ffc29u); return;
}
__attribute__((noinline)) void fn_005ffc29(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x11u))) & 0xffu);  /* 005ffc29 MOV AL,byte ptr [ESI + 0x11] */
    {   /* 005ffc2c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffc2eu; recomp_jump(c, 0x5ffcc0u); return; }  /* 005ffc2e JNE 0x5ffcc0 */
    c->eip = 0x5ffc2eu; recomp_jump(c, 0x5ffc34u); return;
}
__attribute__((noinline)) void fn_005ffc34(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005ffc34 MOV EDX,dword ptr [EDI] */
    {   /* 005ffc36 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffc38 MOV ECX,EDI */
    {   /* 005ffc3a CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffc3au; recomp_jump(c, 0x5ffc40u); return;
}
__attribute__((noinline)) void fn_005ffc40(X86 *RECOMP_CTX c) {
    {   /* 005ffc40 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ffc43u; recomp_jump(c, 0x5ffc57u); return; }  /* 005ffc43 JGE 0x5ffc57 */
    c->eip = 0x5ffc43u; recomp_jump(c, 0x5ffc45u); return;
}
__attribute__((noinline)) void fn_005ffc45(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ffc45 MOV ECX,EDI */
    {   /* 005ffc47 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc4cu);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ffc47u; recomp_jump(c, 0x5ffc4cu); return;
}
__attribute__((noinline)) void fn_005ffc4c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ffc4c MOV ECX,EAX */
    {   /* 005ffc4e CALL 0x511710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc53u);
        recomp_call(c, 0x511710u);
    }
    c->eip = 0x5ffc4eu; recomp_jump(c, 0x5ffc53u); return;
}
__attribute__((noinline)) void fn_005ffc53(X86 *RECOMP_CTX c) {
    {   /* 005ffc53 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffc55u; recomp_jump(c, 0x5ffcc0u); return; }  /* 005ffc55 JE 0x5ffcc0 */
    c->eip = 0x5ffc55u; recomp_jump(c, 0x5ffc57u); return;
}
__attribute__((noinline)) void fn_005ffc57(X86 *RECOMP_CTX c) {
    {   /* 005ffc57 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffc59 MOV ECX,EDI */
    {   /* 005ffc5b CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc60u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ffc5bu; recomp_jump(c, 0x5ffc60u); return;
}
__attribute__((noinline)) void fn_005ffc60(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ffc60 MOV EBP,EAX */
    c->r[1] = (c->r[5] + 0x3cu);  /* 005ffc62 LEA ECX,dword ptr [EBP + 0x3c] */
    {   /* 005ffc65 CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc6au);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x5ffc65u; recomp_jump(c, 0x5ffc6au); return;
}
__attribute__((noinline)) void fn_005ffc6a(X86 *RECOMP_CTX c) {
    {   /* 005ffc6a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffc6cu; recomp_jump(c, 0x5ffc79u); return; }  /* 005ffc6c JE 0x5ffc79 */
    c->eip = 0x5ffc6cu; recomp_jump(c, 0x5ffc6eu); return;
}
__attribute__((noinline)) void fn_005ffc6e(X86 *RECOMP_CTX c) {
    {   /* 005ffc6e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ffc70 MOV ECX,EDI */
    {   /* 005ffc72 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc77u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5ffc72u; recomp_jump(c, 0x5ffc77u); return;
}
__attribute__((noinline)) void fn_005ffc77(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ffc77 MOV EBP,EAX */
    c->eip = 0x5ffc77u; recomp_jump(c, 0x5ffc79u); return;
}
__attribute__((noinline)) void fn_005ffc79(X86 *RECOMP_CTX c) {
    {   /* 005ffc79 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffc7b PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffc80 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffc85 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffc87 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffc88 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc8du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ffc88u; recomp_jump(c, 0x5ffc8du); return;
}
__attribute__((noinline)) void fn_005ffc8d(X86 *RECOMP_CTX c) {
    {   /* 005ffc8d ADD ESP,0x14 */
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
    c->r[1] = c->r[6];  /* 005ffc90 MOV ECX,ESI */
    c->r[5] = c->r[0];  /* 005ffc92 MOV EBP,EAX */
    {   /* 005ffc94 CALL 0x5f65a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffc99u);
        recomp_call(c, 0x5f65a0u);
    }
    c->eip = 0x5ffc94u; recomp_jump(c, 0x5ffc99u); return;
}
__attribute__((noinline)) void fn_005ffc99(X86 *RECOMP_CTX c) {
    {   /* 005ffc99 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[5];  /* 005ffc9d MOV ECX,EBP */
    {   /* 005ffc9f CALL 0x519cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffca4u);
        recomp_call(c, 0x519cb0u);
    }
    c->eip = 0x5ffc9fu; recomp_jump(c, 0x5ffca4u); return;
}
__attribute__((noinline)) void fn_005ffca4(X86 *RECOMP_CTX c) {
    {   /* 005ffca4 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ffca8 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32(c->r[1]);  /* 005ffcab MOV EAX,dword ptr [ECX] */
    {   /* 005ffcad FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 005ffcb1 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 005ffcb5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffcb6 CALL dword ptr [EAX + 0x254] */
        uint32_t t_ = rd32((c->r[0] + 0x254u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffcbcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffcb6u; recomp_jump(c, 0x5ffcbcu); return;
}
__attribute__((noinline)) void fn_005ffcbc(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x11u), (uint8_t)(0x1u));  /* 005ffcbc MOV byte ptr [ESI + 0x11],0x1 */
    c->eip = 0x5ffcbcu; recomp_jump(c, 0x5ffcc0u); return;
}
__attribute__((noinline)) void fn_005ffcc0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005ffcc0 MOV ECX,EDI */
    {   /* 005ffcc2 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffcc7u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ffcc2u; recomp_jump(c, 0x5ffcc7u); return;
}
__attribute__((noinline)) void fn_005ffcc7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ffcc7 MOV ECX,EAX */
    {   /* 005ffcc9 CALL 0x511710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffcceu);
        recomp_call(c, 0x511710u);
    }
    c->eip = 0x5ffcc9u; recomp_jump(c, 0x5ffcceu); return;
}
__attribute__((noinline)) void fn_005ffcce(X86 *RECOMP_CTX c) {
    {   /* 005ffcce TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffcd0u; recomp_jump(c, 0x5ffdb4u); return; }  /* 005ffcd0 JE 0x5ffdb4 */
    c->eip = 0x5ffcd0u; recomp_jump(c, 0x5ffcd6u); return;
}
__attribute__((noinline)) void fn_005ffcd6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 005ffcd6 MOV EAX,dword ptr [ESI + 0xc] */
    wr8((c->r[6] + 0x2cu), (uint8_t)(0x1u));  /* 005ffcd9 MOV byte ptr [ESI + 0x2c],0x1 */
    c->r[1] = rd32(0xad51d4u);  /* 005ffcdd MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ffce3 CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x5ffce5u; recomp_jump(c, 0x5ffd35u); return; }  /* 005ffce5 JNE 0x5ffd35 */
    c->eip = 0x5ffce5u; recomp_jump(c, 0x5ffce7u); return;
}
__attribute__((noinline)) void fn_005ffce7(X86 *RECOMP_CTX c) {
    {   /* 005ffce7 CALL 0x649db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffcecu);
        recomp_call(c, 0x649db0u);
    }
    c->eip = 0x5ffce7u; recomp_jump(c, 0x5ffcecu); return;
}
__attribute__((noinline)) void fn_005ffcec(X86 *RECOMP_CTX c) {
    {   /* 005ffcec TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffceeu; recomp_jump(c, 0x5ffd35u); return; }  /* 005ffcee JE 0x5ffd35 */
    c->eip = 0x5ffceeu; recomp_jump(c, 0x5ffcf0u); return;
}
__attribute__((noinline)) void fn_005ffcf0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ffcf0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ffcf6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffcf8 CALL 0x6498c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffcfdu);
        recomp_call(c, 0x6498c0u);
    }
    c->eip = 0x5ffcf8u; recomp_jump(c, 0x5ffcfdu); return;
}
__attribute__((noinline)) void fn_005ffcfd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 005ffcfd MOV EDX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005ffd03 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005ffd06 MOV EAX,dword ptr [ECX] */
    {   /* 005ffd08 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd0a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd0c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd14 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd16 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd18 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd19 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd1a CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffd20u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffd1au; recomp_jump(c, 0x5ffd20u); return;
}
__attribute__((noinline)) void fn_005ffd20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ffd20 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ffd24 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ffd2b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ffd2c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ffd2d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ffd2e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ffd2f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005ffd32 RET 0x10 */
}
__attribute__((noinline)) void fn_005ffd35(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ffd35 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 005ffd38 CALL 0x5d2390 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffd3du);
        recomp_call(c, 0x5d2390u);
    }
    c->eip = 0x5ffd38u; recomp_jump(c, 0x5ffd3du); return;
}
__attribute__((noinline)) void fn_005ffd3d(X86 *RECOMP_CTX c) {
    {   /* 005ffd3d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffd3fu; recomp_jump(c, 0x5ffdb4u); return; }  /* 005ffd3f JE 0x5ffdb4 */
    c->eip = 0x5ffd3fu; recomp_jump(c, 0x5ffd41u); return;
}
__attribute__((noinline)) void fn_005ffd41(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ffd41 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 005ffd44 CMP ECX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[1], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffd4au; recomp_jump(c, 0x5ffdb4u); return; }  /* 005ffd4a JE 0x5ffdb4 */
    c->eip = 0x5ffd4au; recomp_jump(c, 0x5ffd4cu); return;
}
__attribute__((noinline)) void fn_005ffd4c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005ffd4c MOV EAX,dword ptr [ECX] */
    {   /* 005ffd4e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd50 CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffd56u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffd50u; recomp_jump(c, 0x5ffd56u); return;
}
__attribute__((noinline)) void fn_005ffd56(X86 *RECOMP_CTX c) {
    {   /* 005ffd56 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffd58u; recomp_jump(c, 0x5ffdb4u); return; }  /* 005ffd58 JNE 0x5ffdb4 */
    c->eip = 0x5ffd58u; recomp_jump(c, 0x5ffd5au); return;
}
__attribute__((noinline)) void fn_005ffd5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005ffd5a MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 005ffd5d CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffd62u);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x5ffd5du; recomp_jump(c, 0x5ffd62u); return;
}
__attribute__((noinline)) void fn_005ffd62(X86 *RECOMP_CTX c) {
    {   /* 005ffd62 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffd64u; recomp_jump(c, 0x5ffdb4u); return; }  /* 005ffd64 JE 0x5ffdb4 */
    c->eip = 0x5ffd64u; recomp_jump(c, 0x5ffd66u); return;
}
__attribute__((noinline)) void fn_005ffd66(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0xcu));  /* 005ffd66 MOV EBP,dword ptr [ESI + 0xc] */
    {   /* 005ffd69 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ffd6b MOV ECX,EBP */
    {   /* 005ffd6d CALL 0x5d4c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffd72u);
        recomp_call(c, 0x5d4c10u);
    }
    c->eip = 0x5ffd6du; recomp_jump(c, 0x5ffd72u); return;
}
__attribute__((noinline)) void fn_005ffd72(X86 *RECOMP_CTX c) {
    {   /* 005ffd72 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffd74u; recomp_jump(c, 0x5ffd8au); return; }  /* 005ffd74 JNE 0x5ffd8a */
    c->eip = 0x5ffd74u; recomp_jump(c, 0x5ffd76u); return;
}
__attribute__((noinline)) void fn_005ffd76(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 005ffd76 MOV EDX,dword ptr [EBP] */
    {   /* 005ffd79 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd7d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd7f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd81 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ffd82 MOV ECX,EBP */
    {   /* 005ffd84 CALL dword ptr [EDX + 0x318] */
        uint32_t t_ = rd32((c->r[2] + 0x318u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ffd8au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ffd84u; recomp_jump(c, 0x5ffd8au); return;
}
__attribute__((noinline)) void fn_005ffd8a(X86 *RECOMP_CTX c) {
    {   /* 005ffd8a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd8c PUSH 0xab5a5c */
        uint32_t v_ = 0xab5a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd91 PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffd96 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ffd98 MOV ECX,EBP */
    {   /* 005ffd9a CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffd9fu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x5ffd9au; recomp_jump(c, 0x5ffd9fu); return;
}
__attribute__((noinline)) void fn_005ffd9f(X86 *RECOMP_CTX c) {
    {   /* 005ffd9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffda0 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffda5u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5ffda0u; recomp_jump(c, 0x5ffda5u); return;
}
__attribute__((noinline)) void fn_005ffda5(X86 *RECOMP_CTX c) {
    {   /* 005ffda5 ADD ESP,0x14 */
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
    {   /* 005ffda8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffdaau; recomp_jump(c, 0x5ffdb4u); return; }  /* 005ffdaa JE 0x5ffdb4 */
    c->eip = 0x5ffdaau; recomp_jump(c, 0x5ffdacu); return;
}
__attribute__((noinline)) void fn_005ffdac(X86 *RECOMP_CTX c) {
    {   /* 005ffdac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ffdad MOV ECX,EAX */
    {   /* 005ffdaf CALL 0x6160c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffdb4u);
        recomp_call(c, 0x6160c0u);
    }
    c->eip = 0x5ffdafu; recomp_jump(c, 0x5ffdb4u); return;
}
__attribute__((noinline)) void fn_005ffdb4(X86 *RECOMP_CTX c) {
    {   /* 005ffdb4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ffdb6u; recomp_jump(c, 0x5fffceu); return; }  /* 005ffdb6 JNE 0x5fffce */
    c->eip = 0x5ffdb6u; recomp_jump(c, 0x5ffdbcu); return;
}
__attribute__((noinline)) void fn_005ffdbc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 005ffdbc MOV EAX,dword ptr [EDI + 0x58] */
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 005ffdbf MOV EBX,dword ptr [EAX + 0x8] */
    {   /* 005ffdc2 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffdc4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffdc9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5ffdc4u; recomp_jump(c, 0x5ffdc9u); return;
}
__attribute__((noinline)) void fn_005ffdc9(X86 *RECOMP_CTX c) {
    {   /* 005ffdc9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005ffdcc MOV dword ptr [ESP + 0x28],EAX */
    {   /* 005ffdd0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 005ffdd2 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x5ffddau; recomp_jump(c, 0x5ffde8u); return; }  /* 005ffdda JE 0x5ffde8 */
    c->eip = 0x5ffddau; recomp_jump(c, 0x5ffddcu); return;
}
__attribute__((noinline)) void fn_005ffddc(X86 *RECOMP_CTX c) {
    {   /* 005ffddc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ffddd MOV ECX,EAX */
    {   /* 005ffddf CALL 0x5f6fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffde4u);
        recomp_call(c, 0x5f6fc0u);
    }
    c->eip = 0x5ffddfu; recomp_jump(c, 0x5ffde4u); return;
}
__attribute__((noinline)) void fn_005ffde4(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ffde4 MOV EBP,EAX */
    c->eip = 0x5ffde6u; recomp_jump(c, 0x5ffdeau); return;  /* 005ffde6 JMP 0x5ffdea */
}
__attribute__((noinline)) void fn_005ffde8(X86 *RECOMP_CTX c) {
    {   /* 005ffde8 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffde8u; recomp_jump(c, 0x5ffdeau); return;
}
__attribute__((noinline)) void fn_005ffdea(X86 *RECOMP_CTX c) {
    {   /* 005ffdea PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ffdec MOV ECX,EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005ffdee MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 005ffdf6 CALL 0x55c090 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffdfbu);
        recomp_call(c, 0x55c090u);
    }
    c->eip = 0x5ffdf6u; recomp_jump(c, 0x5ffdfbu); return;
}
__attribute__((noinline)) void fn_005ffdfb(X86 *RECOMP_CTX c) {
    {   /* 005ffdfb TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffdfdu; recomp_jump(c, 0x5ffe5bu); return; }  /* 005ffdfd JE 0x5ffe5b */
    c->eip = 0x5ffdfdu; recomp_jump(c, 0x5ffdffu); return;
}
__attribute__((noinline)) void fn_005ffdff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1cu));  /* 005ffdff MOV EAX,dword ptr [EBX + 0x1c] */
    c->r[0] = shr32_f(c, c->r[0], 0x17u);  /* 005ffe02 SHR EAX,0x17 */
    {   /* 005ffe05 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[0]));  /* 005ffe07 MOV byte ptr [ESP + 0x28],AL */
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005ffe0b MOV EAX,dword ptr [EBP + 0x1c] */
    if (c->eflags_zf) { c->eip = 0x5ffe0eu; recomp_jump(c, 0x5ffe17u); return; }  /* 005ffe0e JE 0x5ffe17 */
    c->eip = 0x5ffe0eu; recomp_jump(c, 0x5ffe10u); return;
}
__attribute__((noinline)) void fn_005ffe10(X86 *RECOMP_CTX c) {
    {   /* 005ffe10 OR EAX,0x800000 */
        uint32_t r_ = (c->r[0] | 0x800000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffe15u; recomp_jump(c, 0x5ffe1cu); return;  /* 005ffe15 JMP 0x5ffe1c */
}
__attribute__((noinline)) void fn_005ffe17(X86 *RECOMP_CTX c) {
    {   /* 005ffe17 AND EAX,0xff7fffff */
        uint32_t r_ = (c->r[0] & 0xff7fffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffe17u; recomp_jump(c, 0x5ffe1cu); return;
}
__attribute__((noinline)) void fn_005ffe1c(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ffe1c MOV dword ptr [EBP + 0x1c],EAX */
    c->r[1] = rd32((c->r[3] + 0x1cu));  /* 005ffe1f MOV ECX,dword ptr [EBX + 0x1c] */
    c->r[1] = shr32_f(c, c->r[1], 0x14u);  /* 005ffe22 SHR ECX,0x14 */
    {   /* 005ffe25 AND CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[1]));  /* 005ffe28 MOV byte ptr [ESP + 0x28],CL */
    if (c->eflags_zf) { c->eip = 0x5ffe2cu; recomp_jump(c, 0x5ffe35u); return; }  /* 005ffe2c JE 0x5ffe35 */
    c->eip = 0x5ffe2cu; recomp_jump(c, 0x5ffe2eu); return;
}
__attribute__((noinline)) void fn_005ffe2e(X86 *RECOMP_CTX c) {
    {   /* 005ffe2e OR EAX,0x100000 */
        uint32_t r_ = (c->r[0] | 0x100000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffe33u; recomp_jump(c, 0x5ffe3au); return;  /* 005ffe33 JMP 0x5ffe3a */
}
__attribute__((noinline)) void fn_005ffe35(X86 *RECOMP_CTX c) {
    {   /* 005ffe35 AND EAX,0xffefffff */
        uint32_t r_ = (c->r[0] & 0xffefffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffe35u; recomp_jump(c, 0x5ffe3au); return;
}
__attribute__((noinline)) void fn_005ffe3a(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ffe3a MOV dword ptr [EBP + 0x1c],EAX */
    c->r[2] = rd32((c->r[3] + 0x1cu));  /* 005ffe3d MOV EDX,dword ptr [EBX + 0x1c] */
    c->r[2] = shr32_f(c, c->r[2], 0x15u);  /* 005ffe40 SHR EDX,0x15 */
    {   /* 005ffe43 AND DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[2]));  /* 005ffe46 MOV byte ptr [ESP + 0x28],DL */
    if (c->eflags_zf) { c->eip = 0x5ffe4au; recomp_jump(c, 0x5ffe53u); return; }  /* 005ffe4a JE 0x5ffe53 */
    c->eip = 0x5ffe4au; recomp_jump(c, 0x5ffe4cu); return;
}
__attribute__((noinline)) void fn_005ffe4c(X86 *RECOMP_CTX c) {
    {   /* 005ffe4c OR EAX,0x200000 */
        uint32_t r_ = (c->r[0] | 0x200000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffe51u; recomp_jump(c, 0x5ffe58u); return;  /* 005ffe51 JMP 0x5ffe58 */
}
__attribute__((noinline)) void fn_005ffe53(X86 *RECOMP_CTX c) {
    {   /* 005ffe53 AND EAX,0xffdfffff */
        uint32_t r_ = (c->r[0] & 0xffdfffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffe53u; recomp_jump(c, 0x5ffe58u); return;
}
__attribute__((noinline)) void fn_005ffe58(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ffe58 MOV dword ptr [EBP + 0x1c],EAX */
    c->eip = 0x5ffe58u; recomp_jump(c, 0x5ffe5bu); return;
}
__attribute__((noinline)) void fn_005ffe5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005ffe5b MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 005ffe5e OR EAX,0x6 */
        uint32_t r_ = (c->r[0] | 0x6u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ffe61 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ffe63 MOV dword ptr [EBP + 0x1c],EAX */
    {   /* 005ffe66 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffe6bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5ffe66u; recomp_jump(c, 0x5ffe6bu); return;
}
__attribute__((noinline)) void fn_005ffe6b(X86 *RECOMP_CTX c) {
    {   /* 005ffe6b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005ffe6e MOV dword ptr [ESP + 0x28],EAX */
    {   /* 005ffe72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 005ffe74 MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x5ffe7cu; recomp_jump(c, 0x5ffe89u); return; }  /* 005ffe7c JE 0x5ffe89 */
    c->eip = 0x5ffe7cu; recomp_jump(c, 0x5ffe7eu); return;
}
__attribute__((noinline)) void fn_005ffe7e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ffe7e MOV ECX,EAX */
    {   /* 005ffe80 CALL 0x55d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffe85u);
        recomp_call(c, 0x55d440u);
    }
    c->eip = 0x5ffe80u; recomp_jump(c, 0x5ffe85u); return;
}
__attribute__((noinline)) void fn_005ffe85(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ffe85 MOV EBX,EAX */
    c->eip = 0x5ffe87u; recomp_jump(c, 0x5ffe8bu); return;  /* 005ffe87 JMP 0x5ffe8b */
}
__attribute__((noinline)) void fn_005ffe89(X86 *RECOMP_CTX c) {
    {   /* 005ffe89 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffe89u; recomp_jump(c, 0x5ffe8bu); return;
}
__attribute__((noinline)) void fn_005ffe8b(X86 *RECOMP_CTX c) {
    {   /* 005ffe8b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005ffe8d MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005ffe8f MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 005ffe97 CALL 0x55d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffe9cu);
        recomp_call(c, 0x55d4e0u);
    }
    c->eip = 0x5ffe97u; recomp_jump(c, 0x5ffe9cu); return;
}
__attribute__((noinline)) void fn_005ffe9c(X86 *RECOMP_CTX c) {
    {   /* 005ffe9c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 005ffe9e MOV ECX,EBX */
    if (c->eflags_zf) { c->eip = 0x5ffea0u; recomp_jump(c, 0x5ffea7u); return; }  /* 005ffea0 JE 0x5ffea7 */
    c->eip = 0x5ffea0u; recomp_jump(c, 0x5ffea2u); return;
}
__attribute__((noinline)) void fn_005ffea2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 005ffea2 MOV EAX,dword ptr [ESI + 0xc] */
    c->eip = 0x5ffea5u; recomp_jump(c, 0x5ffeabu); return;  /* 005ffea5 JMP 0x5ffeab */
}
__attribute__((noinline)) void fn_005ffea7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 005ffea7 MOV EAX,dword ptr [ESP + 0x2c] */
    c->eip = 0x5ffea7u; recomp_jump(c, 0x5ffeabu); return;
}
__attribute__((noinline)) void fn_005ffeab(X86 *RECOMP_CTX c) {
    {   /* 005ffeab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffeac CALL 0x55d580 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffeb1u);
        recomp_call(c, 0x55d580u);
    }
    c->eip = 0x5ffeacu; recomp_jump(c, 0x5ffeb1u); return;
}
__attribute__((noinline)) void fn_005ffeb1(X86 *RECOMP_CTX c) {
    {   /* 005ffeb1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ffeb2 MOV ECX,EBP */
    {   /* 005ffeb4 CALL 0x559de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffeb9u);
        recomp_call(c, 0x559de0u);
    }
    c->eip = 0x5ffeb4u; recomp_jump(c, 0x5ffeb9u); return;
}
__attribute__((noinline)) void fn_005ffeb9(X86 *RECOMP_CTX c) {
    {   /* 005ffeb9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ffebbu; recomp_jump(c, 0x5ffecdu); return; }  /* 005ffebb JE 0x5ffecd */
    c->eip = 0x5ffebbu; recomp_jump(c, 0x5ffebdu); return;
}
__attribute__((noinline)) void fn_005ffebd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005ffebd MOV ECX,EBX */
    {   /* 005ffebf CALL 0x55d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffec4u);
        recomp_call(c, 0x55d4c0u);
    }
    c->eip = 0x5ffebfu; recomp_jump(c, 0x5ffec4u); return;
}
__attribute__((noinline)) void fn_005ffec4(X86 *RECOMP_CTX c) {
    {   /* 005ffec4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffec5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffecau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5ffec5u; recomp_jump(c, 0x5ffecau); return;
}
__attribute__((noinline)) void fn_005ffeca(X86 *RECOMP_CTX c) {
    {   /* 005ffeca ADD ESP,0x4 */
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
    c->eip = 0x5ffecau; recomp_jump(c, 0x5ffecdu); return;
}
__attribute__((noinline)) void fn_005ffecd(X86 *RECOMP_CTX c) {
    {   /* 005ffecd PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ffecf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffed4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5ffecfu; recomp_jump(c, 0x5ffed4u); return;
}
__attribute__((noinline)) void fn_005ffed4(X86 *RECOMP_CTX c) {
    {   /* 005ffed4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005ffed7 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 005ffedb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 005ffedd MOV dword ptr [ESP + 0x18],0x2 */
    if (c->eflags_zf) { c->eip = 0x5ffee5u; recomp_jump(c, 0x5ffef2u); return; }  /* 005ffee5 JE 0x5ffef2 */
    c->eip = 0x5ffee5u; recomp_jump(c, 0x5ffee7u); return;
}
__attribute__((noinline)) void fn_005ffee7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ffee7 MOV ECX,EAX */
    {   /* 005ffee9 CALL 0x55dbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffeeeu);
        recomp_call(c, 0x55dbe0u);
    }
    c->eip = 0x5ffee9u; recomp_jump(c, 0x5ffeeeu); return;
}
__attribute__((noinline)) void fn_005ffeee(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005ffeee MOV EBX,EAX */
    c->eip = 0x5ffef0u; recomp_jump(c, 0x5ffef4u); return;  /* 005ffef0 JMP 0x5ffef4 */
}
__attribute__((noinline)) void fn_005ffef2(X86 *RECOMP_CTX c) {
    {   /* 005ffef2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ffef2u; recomp_jump(c, 0x5ffef4u); return;
}
__attribute__((noinline)) void fn_005ffef4(X86 *RECOMP_CTX c) {
    {   /* 005ffef4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ffef5 MOV ECX,EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005ffef7 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 005ffeff CALL 0x559e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fff04u);
        recomp_call(c, 0x559e90u);
    }
    c->eip = 0x5ffeffu; recomp_jump(c, 0x5fff04u); return;
}
__attribute__((noinline)) void fn_005fff04(X86 *RECOMP_CTX c) {
    {   /* 005fff04 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fff06u; recomp_jump(c, 0x5fff18u); return; }  /* 005fff06 JE 0x5fff18 */
    c->eip = 0x5fff06u; recomp_jump(c, 0x5fff08u); return;
}
__attribute__((noinline)) void fn_005fff08(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005fff08 MOV ECX,EBX */
    {   /* 005fff0a CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fff0fu);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x5fff0au; recomp_jump(c, 0x5fff0fu); return;
}
__attribute__((noinline)) void fn_005fff0f(X86 *RECOMP_CTX c) {
    {   /* 005fff0f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fff10 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fff15u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5fff10u; recomp_jump(c, 0x5fff15u); return;
}
__attribute__((noinline)) void fn_005fff15(X86 *RECOMP_CTX c) {
    {   /* 005fff15 ADD ESP,0x4 */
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
    c->eip = 0x5fff15u; recomp_jump(c, 0x5fff18u); return;
}
__attribute__((noinline)) void fn_005fff18(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x28u));  /* 005fff18 MOV ECX,dword ptr [EBP + 0x28] */
    {   /* 005fff1b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x18u), (uint32_t)(0xbu));  /* 005fff1d MOV dword ptr [EBP + 0x18],0xb */
    {   /* 005fff24 CALL 0x55dc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fff29u);
        recomp_call(c, 0x55dc30u);
    }
    c->eip = 0x5fff24u; recomp_jump(c, 0x5fff29u); return;
}
__attribute__((noinline)) void fn_005fff29(X86 *RECOMP_CTX c) {
    {   /* 005fff29 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fff2bu; recomp_jump(c, 0x5fff33u); return; }  /* 005fff2b JE 0x5fff33 */
    c->eip = 0x5fff2bu; recomp_jump(c, 0x5fff2du); return;
}
__attribute__((noinline)) void fn_005fff2d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 005fff2d MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 005fff30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5fff31u; recomp_jump(c, 0x5fff38u); return;  /* 005fff31 JMP 0x5fff38 */
}
__attribute__((noinline)) void fn_005fff33(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 005fff33 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 005fff37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5fff37u; recomp_jump(c, 0x5fff38u); return;
}
__attribute__((noinline)) void fn_005fff38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x28u));  /* 005fff38 MOV ECX,dword ptr [EBP + 0x28] */
    {   /* 005fff3b CALL 0x55dc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fff40u);
        recomp_call(c, 0x55dc60u);
    }
    c->eip = 0x5fff3bu; recomp_jump(c, 0x5fff40u); return;
}
__attribute__((noinline)) void fn_005fff40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fff40 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005fff43 MOV EAX,dword ptr [ECX] */
    {   /* 005fff45 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fff48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fff45u; recomp_jump(c, 0x5fff48u); return;
}
__attribute__((noinline)) void fn_005fff48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fff48 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 005fff4b MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 005fff4e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fff50u; recomp_jump(c, 0x5fff91u); return; }  /* 005fff50 JE 0x5fff91 */
    c->eip = 0x5fff50u; recomp_jump(c, 0x5fff52u); return;
}
__attribute__((noinline)) void fn_005fff52(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[1];  /* 005fff52 MOV EDX,ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 005fff54 MOV dword ptr [ESP + 0x28],EDX */
    c->r[2] = rd32(c->r[1]);  /* 005fff58 MOV EDX,dword ptr [ECX] */
    c->r[0] = c->r[1];  /* 005fff5a MOV EAX,ECX */
    c->r[3] = c->r[1];  /* 005fff5c MOV EBX,ECX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 005fff5e MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 005fff62 CALL dword ptr [EDX + 0x38c] */
        uint32_t t_ = rd32((c->r[2] + 0x38cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fff68u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fff62u; recomp_jump(c, 0x5fff68u); return;
}
__attribute__((noinline)) void fn_005fff68(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005fff68 MOV ECX,EBX */
    {   /* 005fff6a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[3]);  /* 005fff6b MOV EAX,dword ptr [EBX] */
    {   /* 005fff6d CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5fff73u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fff6du; recomp_jump(c, 0x5fff73u); return;
}
__attribute__((noinline)) void fn_005fff73(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005fff73 MOV ECX,EBX */
    c->r[2] = rd32(c->r[1]);  /* 005fff75 MOV EDX,dword ptr [ECX] */
    {   /* 005fff77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fff78 CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fff7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fff78u; recomp_jump(c, 0x5fff7eu); return;
}
__attribute__((noinline)) void fn_005fff7e(X86 *RECOMP_CTX c) {
    {   /* 005fff7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 005fff7f MOV EAX,EBX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 005fff81 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 005fff84 MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 005fff87 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fff88 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x44u);  /* 005fff89 LEA ECX,dword ptr [EDI + 0x44] */
    {   /* 005fff8c CALL 0x424210 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fff91u);
        recomp_call(c, 0x424210u);
    }
    c->eip = 0x5fff8cu; recomp_jump(c, 0x5fff91u); return;
}
__attribute__((noinline)) void fn_005fff91(X86 *RECOMP_CTX c) {
    {   /* 005fff91 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fff93 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fff95 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005fff96 MOV ECX,EDI */
    {   /* 005fff98 CALL 0x5de6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fff9du);
        recomp_call(c, 0x5de6a0u);
    }
    c->eip = 0x5fff98u; recomp_jump(c, 0x5fff9du); return;
}
__attribute__((noinline)) void fn_005fff9d(X86 *RECOMP_CTX c) {
    {   /* 005fff9d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fff9fu; recomp_jump(c, 0x5fffa9u); return; }  /* 005fff9f JE 0x5fffa9 */
    c->eip = 0x5fff9fu; recomp_jump(c, 0x5fffa1u); return;
}
__attribute__((noinline)) void fn_005fffa1(X86 *RECOMP_CTX c) {
    {   /* 005fffa1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005fffa2 MOV ECX,ESI */
    {   /* 005fffa4 CALL 0x5f6720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fffa9u);
        recomp_call(c, 0x5f6720u);
    }
    c->eip = 0x5fffa4u; recomp_jump(c, 0x5fffa9u); return;
}
__attribute__((noinline)) void fn_005fffa9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005fffa9 MOV ECX,dword ptr [EDI + 0x58] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 005fffac MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 005fffb0 MOV EAX,dword ptr [ECX] */
    {   /* 005fffb2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005fffb3 CALL dword ptr [EAX + 0x178] */
        uint32_t t_ = rd32((c->r[0] + 0x178u));
        c->r[4] -= 4; wr32(c->r[4], 0x5fffb9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5fffb3u; recomp_jump(c, 0x5fffb9u); return;
}
__attribute__((noinline)) void fn_005fffb9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005fffb9 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005fffbd MOV dword ptr FS:[0x0],ECX */
    {   /* 005fffc4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005fffc5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005fffc6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005fffc7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005fffc8 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005fffcb RET 0x10 */
}
__attribute__((noinline)) void fn_005fffce(X86 *RECOMP_CTX c) {
    {   /* 005fffce TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5fffd0u; recomp_jump(c, 0x5ffff5u); return; }  /* 005fffd0 JE 0x5ffff5 */
    c->eip = 0x5fffd0u; recomp_jump(c, 0x5fffd2u); return;
}
__attribute__((noinline)) void fn_005fffd2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x28u));  /* 005fffd2 MOV ECX,dword ptr [EBX + 0x28] */
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 005fffd5 MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 005fffd8 CALL 0x55dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fffddu);
        recomp_call(c, 0x55dc00u);
    }
    c->eip = 0x5fffd8u; recomp_jump(c, 0x5fffddu); return;
}
__attribute__((noinline)) void fn_005fffdd(X86 *RECOMP_CTX c) {
    {   /* 005fffdd CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x5fffdfu; recomp_jump(c, 0x5ffff5u); return; }  /* 005fffdf JNE 0x5ffff5 */
    c->eip = 0x5fffdfu; recomp_jump(c, 0x5fffe1u); return;
}
__attribute__((noinline)) void fn_005fffe1(X86 *RECOMP_CTX c) {
    {   /* 005fffe1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fffe2 MOV ECX,EBX */
    {   /* 005fffe4 CALL 0x5f70d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5fffe9u);
        recomp_call(c, 0x5f70d0u);
    }
    c->eip = 0x5fffe4u; recomp_jump(c, 0x5fffe9u); return;
}
__attribute__((noinline)) void fn_005fffe9(X86 *RECOMP_CTX c) {
    {   /* 005fffe9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5fffebu; recomp_jump(c, 0x5ffff5u); return; }  /* 005fffeb JNE 0x5ffff5 */
    c->eip = 0x5fffebu; recomp_jump(c, 0x5fffedu); return;
}
__attribute__((noinline)) void fn_005fffed(X86 *RECOMP_CTX c) {
    {   /* 005fffed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005fffee MOV ECX,EBX */
    {   /* 005ffff0 CALL 0x5f7100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ffff5u);
        recomp_call(c, 0x5f7100u);
    }
    c->eip = 0x5ffff0u; recomp_jump(c, 0x5ffff5u); return;
}
__attribute__((noinline)) void fn_005ffff5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ffff5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005ffff9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ffffa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ffffb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ffffc MOV dword ptr FS:[0x0],ECX */
    {   /* 00600003 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00600004 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00600007 RET 0x10 */
}
bool unit_005fbdd7(X86* c, uint32_t va) {
    switch (va) {
    case 0x5fbdd7: fn_005fbdd7(c); return true;
    case 0x5fbddf: fn_005fbddf(c); return true;
    case 0x5fbdf1: fn_005fbdf1(c); return true;
    case 0x5fbdfc: fn_005fbdfc(c); return true;
    case 0x5fbe01: fn_005fbe01(c); return true;
    case 0x5fbe07: fn_005fbe07(c); return true;
    case 0x5fbe1e: fn_005fbe1e(c); return true;
    case 0x5fbe25: fn_005fbe25(c); return true;
    case 0x5fbe2c: fn_005fbe2c(c); return true;
    case 0x5fbe32: fn_005fbe32(c); return true;
    case 0x5fbe33: fn_005fbe33(c); return true;
    case 0x5fbe43: fn_005fbe43(c); return true;
    case 0x5fbe50: fn_005fbe50(c); return true;
    case 0x5fbe5a: fn_005fbe5a(c); return true;
    case 0x5fbe65: fn_005fbe65(c); return true;
    case 0x5fbe6c: fn_005fbe6c(c); return true;
    case 0x5fbe77: fn_005fbe77(c); return true;
    case 0x5fbe81: fn_005fbe81(c); return true;
    case 0x5fbe87: fn_005fbe87(c); return true;
    case 0x5fbe93: fn_005fbe93(c); return true;
    case 0x5fbea0: fn_005fbea0(c); return true;
    case 0x5fbead: fn_005fbead(c); return true;
    case 0x5fbeb5: fn_005fbeb5(c); return true;
    case 0x5fbeb9: fn_005fbeb9(c); return true;
    case 0x5fbec3: fn_005fbec3(c); return true;
    case 0x5fbec9: fn_005fbec9(c); return true;
    case 0x5fbed0: fn_005fbed0(c); return true;
    case 0x5fbeda: fn_005fbeda(c); return true;
    case 0x5fbee3: fn_005fbee3(c); return true;
    case 0x5fbeed: fn_005fbeed(c); return true;
    case 0x5fbef2: fn_005fbef2(c); return true;
    case 0x5fbeff: fn_005fbeff(c); return true;
    case 0x5fbf06: fn_005fbf06(c); return true;
    case 0x5fbf0e: fn_005fbf0e(c); return true;
    case 0x5fbf10: fn_005fbf10(c); return true;
    case 0x5fbf18: fn_005fbf18(c); return true;
    case 0x5fbf1a: fn_005fbf1a(c); return true;
    case 0x5fbf22: fn_005fbf22(c); return true;
    case 0x5fbf24: fn_005fbf24(c); return true;
    case 0x5fbf2c: fn_005fbf2c(c); return true;
    case 0x5fbf2e: fn_005fbf2e(c); return true;
    case 0x5fbf36: fn_005fbf36(c); return true;
    case 0x5fbf3c: fn_005fbf3c(c); return true;
    case 0x5fbf43: fn_005fbf43(c); return true;
    case 0x5fbf49: fn_005fbf49(c); return true;
    case 0x5fbf53: fn_005fbf53(c); return true;
    case 0x5fbf5a: fn_005fbf5a(c); return true;
    case 0x5fbf80: fn_005fbf80(c); return true;
    case 0x5fbf93: fn_005fbf93(c); return true;
    case 0x5fbf9a: fn_005fbf9a(c); return true;
    case 0x5fbfa1: fn_005fbfa1(c); return true;
    case 0x5fbfa5: fn_005fbfa5(c); return true;
    case 0x5fbfac: fn_005fbfac(c); return true;
    case 0x5fbfb3: fn_005fbfb3(c); return true;
    case 0x5fbfcb: fn_005fbfcb(c); return true;
    case 0x5fbfd6: fn_005fbfd6(c); return true;
    case 0x5fbfe1: fn_005fbfe1(c); return true;
    case 0x5fbffc: fn_005fbffc(c); return true;
    case 0x5fc013: fn_005fc013(c); return true;
    case 0x5fc01a: fn_005fc01a(c); return true;
    case 0x5fc028: fn_005fc028(c); return true;
    case 0x5fc033: fn_005fc033(c); return true;
    case 0x5fc03a: fn_005fc03a(c); return true;
    case 0x5fc042: fn_005fc042(c); return true;
    case 0x5fc068: fn_005fc068(c); return true;
    case 0x5fc083: fn_005fc083(c); return true;
    case 0x5fc09e: fn_005fc09e(c); return true;
    case 0x5fc0ac: fn_005fc0ac(c); return true;
    case 0x5fc0d1: fn_005fc0d1(c); return true;
    case 0x5fc0f2: fn_005fc0f2(c); return true;
    case 0x5fc0fb: fn_005fc0fb(c); return true;
    case 0x5fc102: fn_005fc102(c); return true;
    case 0x5fc119: fn_005fc119(c); return true;
    case 0x5fc120: fn_005fc120(c); return true;
    case 0x5fc134: fn_005fc134(c); return true;
    case 0x5fc138: fn_005fc138(c); return true;
    case 0x5fc13c: fn_005fc13c(c); return true;
    case 0x5fc15e: fn_005fc15e(c); return true;
    case 0x5fc16b: fn_005fc16b(c); return true;
    case 0x5fc176: fn_005fc176(c); return true;
    case 0x5fc194: fn_005fc194(c); return true;
    case 0x5fc1d5: fn_005fc1d5(c); return true;
    case 0x5fc21a: fn_005fc21a(c); return true;
    case 0x5fc229: fn_005fc229(c); return true;
    case 0x5fc24a: fn_005fc24a(c); return true;
    case 0x5fc260: fn_005fc260(c); return true;
    case 0x5fc26c: fn_005fc26c(c); return true;
    case 0x5fc277: fn_005fc277(c); return true;
    case 0x5fc281: fn_005fc281(c); return true;
    case 0x5fc285: fn_005fc285(c); return true;
    case 0x5fc2a7: fn_005fc2a7(c); return true;
    case 0x5fc2b3: fn_005fc2b3(c); return true;
    case 0x5fc2b8: fn_005fc2b8(c); return true;
    case 0x5fc2ba: fn_005fc2ba(c); return true;
    case 0x5fc2c1: fn_005fc2c1(c); return true;
    case 0x5fc2c9: fn_005fc2c9(c); return true;
    case 0x5fc2cd: fn_005fc2cd(c); return true;
    case 0x5fc2da: fn_005fc2da(c); return true;
    case 0x5fc2dc: fn_005fc2dc(c); return true;
    case 0x5fc2e7: fn_005fc2e7(c); return true;
    case 0x5fc2e9: fn_005fc2e9(c); return true;
    case 0x5fc2ee: fn_005fc2ee(c); return true;
    case 0x5fc2f5: fn_005fc2f5(c); return true;
    case 0x5fc2fc: fn_005fc2fc(c); return true;
    case 0x5fc309: fn_005fc309(c); return true;
    case 0x5fc30b: fn_005fc30b(c); return true;
    case 0x5fc310: fn_005fc310(c); return true;
    case 0x5fc32d: fn_005fc32d(c); return true;
    case 0x5fc341: fn_005fc341(c); return true;
    case 0x5fc345: fn_005fc345(c); return true;
    case 0x5fc34f: fn_005fc34f(c); return true;
    case 0x5fc352: fn_005fc352(c); return true;
    case 0x5fc356: fn_005fc356(c); return true;
    case 0x5fc364: fn_005fc364(c); return true;
    case 0x5fc370: fn_005fc370(c); return true;
    case 0x5fc39e: fn_005fc39e(c); return true;
    case 0x5fc3ad: fn_005fc3ad(c); return true;
    case 0x5fc3b7: fn_005fc3b7(c); return true;
    case 0x5fc405: fn_005fc405(c); return true;
    case 0x5fc427: fn_005fc427(c); return true;
    case 0x5fc453: fn_005fc453(c); return true;
    case 0x5fc4a2: fn_005fc4a2(c); return true;
    case 0x5fc4a6: fn_005fc4a6(c); return true;
    case 0x5fc4b2: fn_005fc4b2(c); return true;
    case 0x5fc4b4: fn_005fc4b4(c); return true;
    case 0x5fc4c4: fn_005fc4c4(c); return true;
    case 0x5fc539: fn_005fc539(c); return true;
    case 0x5fc545: fn_005fc545(c); return true;
    case 0x5fc56c: fn_005fc56c(c); return true;
    case 0x5fc575: fn_005fc575(c); return true;
    case 0x5fc579: fn_005fc579(c); return true;
    case 0x5fc581: fn_005fc581(c); return true;
    case 0x5fc583: fn_005fc583(c); return true;
    case 0x5fc588: fn_005fc588(c); return true;
    case 0x5fc59a: fn_005fc59a(c); return true;
    case 0x5fc5a2: fn_005fc5a2(c); return true;
    case 0x5fc5b0: fn_005fc5b0(c); return true;
    case 0x5fc5c1: fn_005fc5c1(c); return true;
    case 0x5fc5ef: fn_005fc5ef(c); return true;
    case 0x5fc5fa: fn_005fc5fa(c); return true;
    case 0x5fc600: fn_005fc600(c); return true;
    case 0x5fc60b: fn_005fc60b(c); return true;
    case 0x5fc613: fn_005fc613(c); return true;
    case 0x5fc617: fn_005fc617(c); return true;
    case 0x5fc669: fn_005fc669(c); return true;
    case 0x5fc681: fn_005fc681(c); return true;
    case 0x5fc68b: fn_005fc68b(c); return true;
    case 0x5fc68f: fn_005fc68f(c); return true;
    case 0x5fc6a7: fn_005fc6a7(c); return true;
    case 0x5fc6be: fn_005fc6be(c); return true;
    case 0x5fc6e0: fn_005fc6e0(c); return true;
    case 0x5fc70c: fn_005fc70c(c); return true;
    case 0x5fc7b1: fn_005fc7b1(c); return true;
    case 0x5fc7b9: fn_005fc7b9(c); return true;
    case 0x5fc7c4: fn_005fc7c4(c); return true;
    case 0x5fc7d5: fn_005fc7d5(c); return true;
    case 0x5fc7e6: fn_005fc7e6(c); return true;
    case 0x5fc7f0: fn_005fc7f0(c); return true;
    case 0x5fc7f7: fn_005fc7f7(c); return true;
    case 0x5fc818: fn_005fc818(c); return true;
    case 0x5fc821: fn_005fc821(c); return true;
    case 0x5fc82c: fn_005fc82c(c); return true;
    case 0x5fc82e: fn_005fc82e(c); return true;
    case 0x5fc83e: fn_005fc83e(c); return true;
    case 0x5fc847: fn_005fc847(c); return true;
    case 0x5fc84b: fn_005fc84b(c); return true;
    case 0x5fc855: fn_005fc855(c); return true;
    case 0x5fc85c: fn_005fc85c(c); return true;
    case 0x5fc86d: fn_005fc86d(c); return true;
    case 0x5fc880: fn_005fc880(c); return true;
    case 0x5fc88d: fn_005fc88d(c); return true;
    case 0x5fc8a1: fn_005fc8a1(c); return true;
    case 0x5fc8a8: fn_005fc8a8(c); return true;
    case 0x5fc8af: fn_005fc8af(c); return true;
    case 0x5fc8c0: fn_005fc8c0(c); return true;
    case 0x5fc8cb: fn_005fc8cb(c); return true;
    case 0x5fc8dd: fn_005fc8dd(c); return true;
    case 0x5fc8e7: fn_005fc8e7(c); return true;
    case 0x5fc8ee: fn_005fc8ee(c); return true;
    case 0x5fc8f5: fn_005fc8f5(c); return true;
    case 0x5fc8ff: fn_005fc8ff(c); return true;
    case 0x5fc909: fn_005fc909(c); return true;
    case 0x5fc90d: fn_005fc90d(c); return true;
    case 0x5fc914: fn_005fc914(c); return true;
    case 0x5fc91b: fn_005fc91b(c); return true;
    case 0x5fc92b: fn_005fc92b(c); return true;
    case 0x5fc939: fn_005fc939(c); return true;
    case 0x5fc93d: fn_005fc93d(c); return true;
    case 0x5fc93f: fn_005fc93f(c); return true;
    case 0x5fc94b: fn_005fc94b(c); return true;
    case 0x5fc94f: fn_005fc94f(c); return true;
    case 0x5fc95a: fn_005fc95a(c); return true;
    case 0x5fc95c: fn_005fc95c(c); return true;
    case 0x5fc964: fn_005fc964(c); return true;
    case 0x5fc981: fn_005fc981(c); return true;
    case 0x5fc98b: fn_005fc98b(c); return true;
    case 0x5fc99b: fn_005fc99b(c); return true;
    case 0x5fc9a2: fn_005fc9a2(c); return true;
    case 0x5fc9a4: fn_005fc9a4(c); return true;
    case 0x5fc9a6: fn_005fc9a6(c); return true;
    case 0x5fc9b9: fn_005fc9b9(c); return true;
    case 0x5fc9c4: fn_005fc9c4(c); return true;
    case 0x5fc9cd: fn_005fc9cd(c); return true;
    case 0x5fc9d1: fn_005fc9d1(c); return true;
    case 0x5fc9d8: fn_005fc9d8(c); return true;
    case 0x5fc9e0: fn_005fc9e0(c); return true;
    case 0x5fc9ec: fn_005fc9ec(c); return true;
    case 0x5fc9f3: fn_005fc9f3(c); return true;
    case 0x5fc9f7: fn_005fc9f7(c); return true;
    case 0x5fca03: fn_005fca03(c); return true;
    case 0x5fca0a: fn_005fca0a(c); return true;
    case 0x5fca16: fn_005fca16(c); return true;
    case 0x5fca41: fn_005fca41(c); return true;
    case 0x5fca45: fn_005fca45(c); return true;
    case 0x5fca4c: fn_005fca4c(c); return true;
    case 0x5fca58: fn_005fca58(c); return true;
    case 0x5fca60: fn_005fca60(c); return true;
    case 0x5fca67: fn_005fca67(c); return true;
    case 0x5fca6e: fn_005fca6e(c); return true;
    case 0x5fca83: fn_005fca83(c); return true;
    case 0x5fca8b: fn_005fca8b(c); return true;
    case 0x5fca8e: fn_005fca8e(c); return true;
    case 0x5fcab0: fn_005fcab0(c); return true;
    case 0x5fcac0: fn_005fcac0(c); return true;
    case 0x5fcad0: fn_005fcad0(c); return true;
    case 0x5fcb00: fn_005fcb00(c); return true;
    case 0x5fcb10: fn_005fcb10(c); return true;
    case 0x5fcb20: fn_005fcb20(c); return true;
    case 0x5fcb30: fn_005fcb30(c); return true;
    case 0x5fcb40: fn_005fcb40(c); return true;
    case 0x5fcb50: fn_005fcb50(c); return true;
    case 0x5fcb60: fn_005fcb60(c); return true;
    case 0x5fcb70: fn_005fcb70(c); return true;
    case 0x5fcb80: fn_005fcb80(c); return true;
    case 0x5fcb90: fn_005fcb90(c); return true;
    case 0x5fcba3: fn_005fcba3(c); return true;
    case 0x5fcbb9: fn_005fcbb9(c); return true;
    case 0x5fcbcf: fn_005fcbcf(c); return true;
    case 0x5fcbe5: fn_005fcbe5(c); return true;
    case 0x5fcbfd: fn_005fcbfd(c); return true;
    case 0x5fcc18: fn_005fcc18(c); return true;
    case 0x5fcc2e: fn_005fcc2e(c); return true;
    case 0x5fcc46: fn_005fcc46(c); return true;
    case 0x5fcc5e: fn_005fcc5e(c); return true;
    case 0x5fcc67: fn_005fcc67(c); return true;
    case 0x5fcc71: fn_005fcc71(c); return true;
    case 0x5fcc7e: fn_005fcc7e(c); return true;
    case 0x5fcc8a: fn_005fcc8a(c); return true;
    case 0x5fcc96: fn_005fcc96(c); return true;
    case 0x5fcc9a: fn_005fcc9a(c); return true;
    case 0x5fcca4: fn_005fcca4(c); return true;
    case 0x5fccb1: fn_005fccb1(c); return true;
    case 0x5fccbd: fn_005fccbd(c); return true;
    case 0x5fccc9: fn_005fccc9(c); return true;
    case 0x5fcccd: fn_005fcccd(c); return true;
    case 0x5fccd5: fn_005fccd5(c); return true;
    case 0x5fccdd: fn_005fccdd(c); return true;
    case 0x5fcce1: fn_005fcce1(c); return true;
    case 0x5fcce7: fn_005fcce7(c); return true;
    case 0x5fccf1: fn_005fccf1(c); return true;
    case 0x5fccf9: fn_005fccf9(c); return true;
    case 0x5fccff: fn_005fccff(c); return true;
    case 0x5fcd03: fn_005fcd03(c); return true;
    case 0x5fcd0b: fn_005fcd0b(c); return true;
    case 0x5fcd13: fn_005fcd13(c); return true;
    case 0x5fcd20: fn_005fcd20(c); return true;
    case 0x5fcd30: fn_005fcd30(c); return true;
    case 0x5fcd40: fn_005fcd40(c); return true;
    case 0x5fcd50: fn_005fcd50(c); return true;
    case 0x5fcd61: fn_005fcd61(c); return true;
    case 0x5fcd65: fn_005fcd65(c); return true;
    case 0x5fcd6a: fn_005fcd6a(c); return true;
    case 0x5fcd74: fn_005fcd74(c); return true;
    case 0x5fcd84: fn_005fcd84(c); return true;
    case 0x5fcd90: fn_005fcd90(c); return true;
    case 0x5fcd94: fn_005fcd94(c); return true;
    case 0x5fcd9d: fn_005fcd9d(c); return true;
    case 0x5fcda8: fn_005fcda8(c); return true;
    case 0x5fcdaa: fn_005fcdaa(c); return true;
    case 0x5fcdae: fn_005fcdae(c); return true;
    case 0x5fcdba: fn_005fcdba(c); return true;
    case 0x5fcdca: fn_005fcdca(c); return true;
    case 0x5fcdd2: fn_005fcdd2(c); return true;
    case 0x5fcded: fn_005fcded(c); return true;
    case 0x5fcdff: fn_005fcdff(c); return true;
    case 0x5fce0a: fn_005fce0a(c); return true;
    case 0x5fce22: fn_005fce22(c); return true;
    case 0x5fce25: fn_005fce25(c); return true;
    case 0x5fce30: fn_005fce30(c); return true;
    case 0x5fce5b: fn_005fce5b(c); return true;
    case 0x5fce5f: fn_005fce5f(c); return true;
    case 0x5fce79: fn_005fce79(c); return true;
    case 0x5fce92: fn_005fce92(c); return true;
    case 0x5fcea1: fn_005fcea1(c); return true;
    case 0x5fcea8: fn_005fcea8(c); return true;
    case 0x5fceba: fn_005fceba(c); return true;
    case 0x5fcec2: fn_005fcec2(c); return true;
    case 0x5fcece: fn_005fcece(c); return true;
    case 0x5fceda: fn_005fceda(c); return true;
    case 0x5fcede: fn_005fcede(c); return true;
    case 0x5fcefa: fn_005fcefa(c); return true;
    case 0x5fcf02: fn_005fcf02(c); return true;
    case 0x5fcf0d: fn_005fcf0d(c); return true;
    case 0x5fcf1e: fn_005fcf1e(c); return true;
    case 0x5fcf2f: fn_005fcf2f(c); return true;
    case 0x5fcf40: fn_005fcf40(c); return true;
    case 0x5fcf49: fn_005fcf49(c); return true;
    case 0x5fcf5b: fn_005fcf5b(c); return true;
    case 0x5fcf63: fn_005fcf63(c); return true;
    case 0x5fcf7e: fn_005fcf7e(c); return true;
    case 0x5fcf8f: fn_005fcf8f(c); return true;
    case 0x5fcf94: fn_005fcf94(c); return true;
    case 0x5fcfab: fn_005fcfab(c); return true;
    case 0x5fcfae: fn_005fcfae(c); return true;
    case 0x5fcfb9: fn_005fcfb9(c); return true;
    case 0x5fcfbd: fn_005fcfbd(c); return true;
    case 0x5fcfd4: fn_005fcfd4(c); return true;
    case 0x5fcfe8: fn_005fcfe8(c); return true;
    case 0x5fcfeb: fn_005fcfeb(c); return true;
    case 0x5fcff0: fn_005fcff0(c); return true;
    case 0x5fd000: fn_005fd000(c); return true;
    case 0x5fd019: fn_005fd019(c); return true;
    case 0x5fd021: fn_005fd021(c); return true;
    case 0x5fd033: fn_005fd033(c); return true;
    case 0x5fd03d: fn_005fd03d(c); return true;
    case 0x5fd04c: fn_005fd04c(c); return true;
    case 0x5fd054: fn_005fd054(c); return true;
    case 0x5fd06a: fn_005fd06a(c); return true;
    case 0x5fd082: fn_005fd082(c); return true;
    case 0x5fd087: fn_005fd087(c); return true;
    case 0x5fd0a3: fn_005fd0a3(c); return true;
    case 0x5fd0a6: fn_005fd0a6(c); return true;
    case 0x5fd0bb: fn_005fd0bb(c); return true;
    case 0x5fd0cd: fn_005fd0cd(c); return true;
    case 0x5fd0d8: fn_005fd0d8(c); return true;
    case 0x5fd0dd: fn_005fd0dd(c); return true;
    case 0x5fd0e1: fn_005fd0e1(c); return true;
    case 0x5fd0f0: fn_005fd0f0(c); return true;
    case 0x5fd10d: fn_005fd10d(c); return true;
    case 0x5fd11d: fn_005fd11d(c); return true;
    case 0x5fd129: fn_005fd129(c); return true;
    case 0x5fd131: fn_005fd131(c); return true;
    case 0x5fd143: fn_005fd143(c); return true;
    case 0x5fd14b: fn_005fd14b(c); return true;
    case 0x5fd15f: fn_005fd15f(c); return true;
    case 0x5fd168: fn_005fd168(c); return true;
    case 0x5fd178: fn_005fd178(c); return true;
    case 0x5fd18e: fn_005fd18e(c); return true;
    case 0x5fd19a: fn_005fd19a(c); return true;
    case 0x5fd1a3: fn_005fd1a3(c); return true;
    case 0x5fd1aa: fn_005fd1aa(c); return true;
    case 0x5fd1ac: fn_005fd1ac(c); return true;
    case 0x5fd1b5: fn_005fd1b5(c); return true;
    case 0x5fd1b9: fn_005fd1b9(c); return true;
    case 0x5fd1cd: fn_005fd1cd(c); return true;
    case 0x5fd1d6: fn_005fd1d6(c); return true;
    case 0x5fd1e0: fn_005fd1e0(c); return true;
    case 0x5fd1e7: fn_005fd1e7(c); return true;
    case 0x5fd1e9: fn_005fd1e9(c); return true;
    case 0x5fd1ee: fn_005fd1ee(c); return true;
    case 0x5fd1ff: fn_005fd1ff(c); return true;
    case 0x5fd207: fn_005fd207(c); return true;
    case 0x5fd212: fn_005fd212(c); return true;
    case 0x5fd21e: fn_005fd21e(c); return true;
    case 0x5fd229: fn_005fd229(c); return true;
    case 0x5fd22e: fn_005fd22e(c); return true;
    case 0x5fd236: fn_005fd236(c); return true;
    case 0x5fd243: fn_005fd243(c); return true;
    case 0x5fd24e: fn_005fd24e(c); return true;
    case 0x5fd259: fn_005fd259(c); return true;
    case 0x5fd264: fn_005fd264(c); return true;
    case 0x5fd267: fn_005fd267(c); return true;
    case 0x5fd26d: fn_005fd26d(c); return true;
    case 0x5fd27e: fn_005fd27e(c); return true;
    case 0x5fd28f: fn_005fd28f(c); return true;
    case 0x5fd29a: fn_005fd29a(c); return true;
    case 0x5fd2a3: fn_005fd2a3(c); return true;
    case 0x5fd2ba: fn_005fd2ba(c); return true;
    case 0x5fd2c2: fn_005fd2c2(c); return true;
    case 0x5fd2d2: fn_005fd2d2(c); return true;
    case 0x5fd2e3: fn_005fd2e3(c); return true;
    case 0x5fd305: fn_005fd305(c); return true;
    case 0x5fd311: fn_005fd311(c); return true;
    case 0x5fd317: fn_005fd317(c); return true;
    case 0x5fd328: fn_005fd328(c); return true;
    case 0x5fd34a: fn_005fd34a(c); return true;
    case 0x5fd356: fn_005fd356(c); return true;
    case 0x5fd362: fn_005fd362(c); return true;
    case 0x5fd383: fn_005fd383(c); return true;
    case 0x5fd38f: fn_005fd38f(c); return true;
    case 0x5fd391: fn_005fd391(c); return true;
    case 0x5fd3b2: fn_005fd3b2(c); return true;
    case 0x5fd3b5: fn_005fd3b5(c); return true;
    case 0x5fd3c0: fn_005fd3c0(c); return true;
    case 0x5fd3ca: fn_005fd3ca(c); return true;
    case 0x5fd3d6: fn_005fd3d6(c); return true;
    case 0x5fd3de: fn_005fd3de(c); return true;
    case 0x5fd3f2: fn_005fd3f2(c); return true;
    case 0x5fd3fb: fn_005fd3fb(c); return true;
    case 0x5fd403: fn_005fd403(c); return true;
    case 0x5fd412: fn_005fd412(c); return true;
    case 0x5fd416: fn_005fd416(c); return true;
    case 0x5fd421: fn_005fd421(c); return true;
    case 0x5fd428: fn_005fd428(c); return true;
    case 0x5fd431: fn_005fd431(c); return true;
    case 0x5fd43b: fn_005fd43b(c); return true;
    case 0x5fd43f: fn_005fd43f(c); return true;
    case 0x5fd450: fn_005fd450(c); return true;
    case 0x5fd46b: fn_005fd46b(c); return true;
    case 0x5fd472: fn_005fd472(c); return true;
    case 0x5fd47a: fn_005fd47a(c); return true;
    case 0x5fd481: fn_005fd481(c); return true;
    case 0x5fd487: fn_005fd487(c); return true;
    case 0x5fd495: fn_005fd495(c); return true;
    case 0x5fd4a0: fn_005fd4a0(c); return true;
    case 0x5fd4b0: fn_005fd4b0(c); return true;
    case 0x5fd4b7: fn_005fd4b7(c); return true;
    case 0x5fd4c6: fn_005fd4c6(c); return true;
    case 0x5fd4ca: fn_005fd4ca(c); return true;
    case 0x5fd4d2: fn_005fd4d2(c); return true;
    case 0x5fd4e1: fn_005fd4e1(c); return true;
    case 0x5fd4e8: fn_005fd4e8(c); return true;
    case 0x5fd4f0: fn_005fd4f0(c); return true;
    case 0x5fd500: fn_005fd500(c); return true;
    case 0x5fd520: fn_005fd520(c); return true;
    case 0x5fd528: fn_005fd528(c); return true;
    case 0x5fd52d: fn_005fd52d(c); return true;
    case 0x5fd530: fn_005fd530(c); return true;
    case 0x5fd540: fn_005fd540(c); return true;
    case 0x5fd546: fn_005fd546(c); return true;
    case 0x5fd549: fn_005fd549(c); return true;
    case 0x5fd550: fn_005fd550(c); return true;
    case 0x5fd55d: fn_005fd55d(c); return true;
    case 0x5fd590: fn_005fd590(c); return true;
    case 0x5fd5a0: fn_005fd5a0(c); return true;
    case 0x5fd5b0: fn_005fd5b0(c); return true;
    case 0x5fd5b8: fn_005fd5b8(c); return true;
    case 0x5fd5bf: fn_005fd5bf(c); return true;
    case 0x5fd5c3: fn_005fd5c3(c); return true;
    case 0x5fd5d6: fn_005fd5d6(c); return true;
    case 0x5fd5e0: fn_005fd5e0(c); return true;
    case 0x5fd5f0: fn_005fd5f0(c); return true;
    case 0x5fd603: fn_005fd603(c); return true;
    case 0x5fd60a: fn_005fd60a(c); return true;
    case 0x5fd610: fn_005fd610(c); return true;
    case 0x5fd615: fn_005fd615(c); return true;
    case 0x5fd629: fn_005fd629(c); return true;
    case 0x5fd639: fn_005fd639(c); return true;
    case 0x5fd644: fn_005fd644(c); return true;
    case 0x5fd64c: fn_005fd64c(c); return true;
    case 0x5fd658: fn_005fd658(c); return true;
    case 0x5fd660: fn_005fd660(c); return true;
    case 0x5fd667: fn_005fd667(c); return true;
    case 0x5fd66f: fn_005fd66f(c); return true;
    case 0x5fd673: fn_005fd673(c); return true;
    case 0x5fd67e: fn_005fd67e(c); return true;
    case 0x5fd687: fn_005fd687(c); return true;
    case 0x5fd691: fn_005fd691(c); return true;
    case 0x5fd696: fn_005fd696(c); return true;
    case 0x5fd6a0: fn_005fd6a0(c); return true;
    case 0x5fd6a5: fn_005fd6a5(c); return true;
    case 0x5fd6b4: fn_005fd6b4(c); return true;
    case 0x5fd6be: fn_005fd6be(c); return true;
    case 0x5fd6cc: fn_005fd6cc(c); return true;
    case 0x5fd6d7: fn_005fd6d7(c); return true;
    case 0x5fd6df: fn_005fd6df(c); return true;
    case 0x5fd6e3: fn_005fd6e3(c); return true;
    case 0x5fd6f5: fn_005fd6f5(c); return true;
    case 0x5fd704: fn_005fd704(c); return true;
    case 0x5fd713: fn_005fd713(c); return true;
    case 0x5fd71b: fn_005fd71b(c); return true;
    case 0x5fd730: fn_005fd730(c); return true;
    case 0x5fd73b: fn_005fd73b(c); return true;
    case 0x5fd763: fn_005fd763(c); return true;
    case 0x5fd76b: fn_005fd76b(c); return true;
    case 0x5fd773: fn_005fd773(c); return true;
    case 0x5fd777: fn_005fd777(c); return true;
    case 0x5fd77e: fn_005fd77e(c); return true;
    case 0x5fd786: fn_005fd786(c); return true;
    case 0x5fd791: fn_005fd791(c); return true;
    case 0x5fd79b: fn_005fd79b(c); return true;
    case 0x5fd7be: fn_005fd7be(c); return true;
    case 0x5fd7d0: fn_005fd7d0(c); return true;
    case 0x5fd7d8: fn_005fd7d8(c); return true;
    case 0x5fd7de: fn_005fd7de(c); return true;
    case 0x5fd7e5: fn_005fd7e5(c); return true;
    case 0x5fd7ea: fn_005fd7ea(c); return true;
    case 0x5fd7ec: fn_005fd7ec(c); return true;
    case 0x5fd803: fn_005fd803(c); return true;
    case 0x5fd80a: fn_005fd80a(c); return true;
    case 0x5fd814: fn_005fd814(c); return true;
    case 0x5fd81e: fn_005fd81e(c); return true;
    case 0x5fd838: fn_005fd838(c); return true;
    case 0x5fd840: fn_005fd840(c); return true;
    case 0x5fd84a: fn_005fd84a(c); return true;
    case 0x5fd851: fn_005fd851(c); return true;
    case 0x5fd85c: fn_005fd85c(c); return true;
    case 0x5fd86f: fn_005fd86f(c); return true;
    case 0x5fd872: fn_005fd872(c); return true;
    case 0x5fd880: fn_005fd880(c); return true;
    case 0x5fd890: fn_005fd890(c); return true;
    case 0x5fd8a0: fn_005fd8a0(c); return true;
    case 0x5fd8c3: fn_005fd8c3(c); return true;
    case 0x5fd8cb: fn_005fd8cb(c); return true;
    case 0x5fd8cf: fn_005fd8cf(c); return true;
    case 0x5fd8d6: fn_005fd8d6(c); return true;
    case 0x5fd8dc: fn_005fd8dc(c); return true;
    case 0x5fd8e8: fn_005fd8e8(c); return true;
    case 0x5fd8ec: fn_005fd8ec(c); return true;
    case 0x5fd905: fn_005fd905(c); return true;
    case 0x5fd90c: fn_005fd90c(c); return true;
    case 0x5fd921: fn_005fd921(c); return true;
    case 0x5fd928: fn_005fd928(c); return true;
    case 0x5fd934: fn_005fd934(c); return true;
    case 0x5fd936: fn_005fd936(c); return true;
    case 0x5fd946: fn_005fd946(c); return true;
    case 0x5fd94e: fn_005fd94e(c); return true;
    case 0x5fd960: fn_005fd960(c); return true;
    case 0x5fd967: fn_005fd967(c); return true;
    case 0x5fd96e: fn_005fd96e(c); return true;
    case 0x5fd974: fn_005fd974(c); return true;
    case 0x5fd980: fn_005fd980(c); return true;
    case 0x5fd988: fn_005fd988(c); return true;
    case 0x5fd98f: fn_005fd98f(c); return true;
    case 0x5fd995: fn_005fd995(c); return true;
    case 0x5fd998: fn_005fd998(c); return true;
    case 0x5fd9a0: fn_005fd9a0(c); return true;
    case 0x5fd9b2: fn_005fd9b2(c); return true;
    case 0x5fd9b9: fn_005fd9b9(c); return true;
    case 0x5fd9c2: fn_005fd9c2(c); return true;
    case 0x5fd9ca: fn_005fd9ca(c); return true;
    case 0x5fd9cf: fn_005fd9cf(c); return true;
    case 0x5fd9d5: fn_005fd9d5(c); return true;
    case 0x5fd9df: fn_005fd9df(c); return true;
    case 0x5fd9e9: fn_005fd9e9(c); return true;
    case 0x5fd9eb: fn_005fd9eb(c); return true;
    case 0x5fd9ed: fn_005fd9ed(c); return true;
    case 0x5fd9f5: fn_005fd9f5(c); return true;
    case 0x5fda04: fn_005fda04(c); return true;
    case 0x5fda0d: fn_005fda0d(c); return true;
    case 0x5fda1f: fn_005fda1f(c); return true;
    case 0x5fda23: fn_005fda23(c); return true;
    case 0x5fda2b: fn_005fda2b(c); return true;
    case 0x5fda31: fn_005fda31(c); return true;
    case 0x5fda3d: fn_005fda3d(c); return true;
    case 0x5fda41: fn_005fda41(c); return true;
    case 0x5fda47: fn_005fda47(c); return true;
    case 0x5fda51: fn_005fda51(c); return true;
    case 0x5fda5a: fn_005fda5a(c); return true;
    case 0x5fda69: fn_005fda69(c); return true;
    case 0x5fda74: fn_005fda74(c); return true;
    case 0x5fda7e: fn_005fda7e(c); return true;
    case 0x5fda7f: fn_005fda7f(c); return true;
    case 0x5fda80: fn_005fda80(c); return true;
    case 0x5fda90: fn_005fda90(c); return true;
    case 0x5fdaa0: fn_005fdaa0(c); return true;
    case 0x5fdaa4: fn_005fdaa4(c); return true;
    case 0x5fdaa8: fn_005fdaa8(c); return true;
    case 0x5fdab0: fn_005fdab0(c); return true;
    case 0x5fdab9: fn_005fdab9(c); return true;
    case 0x5fdad0: fn_005fdad0(c); return true;
    case 0x5fdad5: fn_005fdad5(c); return true;
    case 0x5fdadf: fn_005fdadf(c); return true;
    case 0x5fdae0: fn_005fdae0(c); return true;
    case 0x5fdae8: fn_005fdae8(c); return true;
    case 0x5fdaf3: fn_005fdaf3(c); return true;
    case 0x5fdb00: fn_005fdb00(c); return true;
    case 0x5fdb21: fn_005fdb21(c); return true;
    case 0x5fdb36: fn_005fdb36(c); return true;
    case 0x5fdb3d: fn_005fdb3d(c); return true;
    case 0x5fdb49: fn_005fdb49(c); return true;
    case 0x5fdb4b: fn_005fdb4b(c); return true;
    case 0x5fdb60: fn_005fdb60(c); return true;
    case 0x5fdb80: fn_005fdb80(c); return true;
    case 0x5fdb88: fn_005fdb88(c); return true;
    case 0x5fdba0: fn_005fdba0(c); return true;
    case 0x5fdbb0: fn_005fdbb0(c); return true;
    case 0x5fdbc0: fn_005fdbc0(c); return true;
    case 0x5fdbd0: fn_005fdbd0(c); return true;
    case 0x5fdbd8: fn_005fdbd8(c); return true;
    case 0x5fdbdf: fn_005fdbdf(c); return true;
    case 0x5fdbe5: fn_005fdbe5(c); return true;
    case 0x5fdbe8: fn_005fdbe8(c); return true;
    case 0x5fdbf0: fn_005fdbf0(c); return true;
    case 0x5fdc03: fn_005fdc03(c); return true;
    case 0x5fdc0a: fn_005fdc0a(c); return true;
    case 0x5fdc13: fn_005fdc13(c); return true;
    case 0x5fdc22: fn_005fdc22(c); return true;
    case 0x5fdc2b: fn_005fdc2b(c); return true;
    case 0x5fdc39: fn_005fdc39(c); return true;
    case 0x5fdc75: fn_005fdc75(c); return true;
    case 0x5fdc79: fn_005fdc79(c); return true;
    case 0x5fdc7c: fn_005fdc7c(c); return true;
    case 0x5fdc7d: fn_005fdc7d(c); return true;
    case 0x5fdc90: fn_005fdc90(c); return true;
    case 0x5fdcb1: fn_005fdcb1(c); return true;
    case 0x5fdcc6: fn_005fdcc6(c); return true;
    case 0x5fdccd: fn_005fdccd(c); return true;
    case 0x5fdce3: fn_005fdce3(c); return true;
    case 0x5fdce5: fn_005fdce5(c); return true;
    case 0x5fdd06: fn_005fdd06(c); return true;
    case 0x5fdd20: fn_005fdd20(c); return true;
    case 0x5fdd2b: fn_005fdd2b(c); return true;
    case 0x5fdd36: fn_005fdd36(c); return true;
    case 0x5fdd50: fn_005fdd50(c); return true;
    case 0x5fdd5b: fn_005fdd5b(c); return true;
    case 0x5fdd66: fn_005fdd66(c); return true;
    case 0x5fdd80: fn_005fdd80(c); return true;
    case 0x5fdd8b: fn_005fdd8b(c); return true;
    case 0x5fdd96: fn_005fdd96(c); return true;
    case 0x5fddb0: fn_005fddb0(c); return true;
    case 0x5fddbb: fn_005fddbb(c); return true;
    case 0x5fddc6: fn_005fddc6(c); return true;
    case 0x5fdde0: fn_005fdde0(c); return true;
    case 0x5fdded: fn_005fdded(c); return true;
    case 0x5fde20: fn_005fde20(c); return true;
    case 0x5fde30: fn_005fde30(c); return true;
    case 0x5fde59: fn_005fde59(c); return true;
    case 0x5fde69: fn_005fde69(c); return true;
    case 0x5fde76: fn_005fde76(c); return true;
    case 0x5fde83: fn_005fde83(c); return true;
    case 0x5fde89: fn_005fde89(c); return true;
    case 0x5fde95: fn_005fde95(c); return true;
    case 0x5fdea0: fn_005fdea0(c); return true;
    case 0x5fdeaf: fn_005fdeaf(c); return true;
    case 0x5fdeb5: fn_005fdeb5(c); return true;
    case 0x5fdebe: fn_005fdebe(c); return true;
    case 0x5fdec6: fn_005fdec6(c); return true;
    case 0x5fdeca: fn_005fdeca(c); return true;
    case 0x5fded0: fn_005fded0(c); return true;
    case 0x5fdee9: fn_005fdee9(c); return true;
    case 0x5fdeef: fn_005fdeef(c); return true;
    case 0x5fdefa: fn_005fdefa(c); return true;
    case 0x5fdf06: fn_005fdf06(c); return true;
    case 0x5fdf0e: fn_005fdf0e(c); return true;
    case 0x5fdf15: fn_005fdf15(c); return true;
    case 0x5fdf19: fn_005fdf19(c); return true;
    case 0x5fdf20: fn_005fdf20(c); return true;
    case 0x5fdf2c: fn_005fdf2c(c); return true;
    case 0x5fdf36: fn_005fdf36(c); return true;
    case 0x5fdf3a: fn_005fdf3a(c); return true;
    case 0x5fdf44: fn_005fdf44(c); return true;
    case 0x5fdf49: fn_005fdf49(c); return true;
    case 0x5fdf53: fn_005fdf53(c); return true;
    case 0x5fdf5c: fn_005fdf5c(c); return true;
    case 0x5fdf63: fn_005fdf63(c); return true;
    case 0x5fdf67: fn_005fdf67(c); return true;
    case 0x5fdf6e: fn_005fdf6e(c); return true;
    case 0x5fdf7c: fn_005fdf7c(c); return true;
    case 0x5fdf83: fn_005fdf83(c); return true;
    case 0x5fdf87: fn_005fdf87(c); return true;
    case 0x5fdf91: fn_005fdf91(c); return true;
    case 0x5fdf9e: fn_005fdf9e(c); return true;
    case 0x5fdfa9: fn_005fdfa9(c); return true;
    case 0x5fdfb5: fn_005fdfb5(c); return true;
    case 0x5fdfc5: fn_005fdfc5(c); return true;
    case 0x5fdfd1: fn_005fdfd1(c); return true;
    case 0x5fdfdd: fn_005fdfdd(c); return true;
    case 0x5fdfe8: fn_005fdfe8(c); return true;
    case 0x5fdfec: fn_005fdfec(c); return true;
    case 0x5fdff3: fn_005fdff3(c); return true;
    case 0x5fdff7: fn_005fdff7(c); return true;
    case 0x5fdfff: fn_005fdfff(c); return true;
    case 0x5fe005: fn_005fe005(c); return true;
    case 0x5fe018: fn_005fe018(c); return true;
    case 0x5fe01f: fn_005fe01f(c); return true;
    case 0x5fe027: fn_005fe027(c); return true;
    case 0x5fe02e: fn_005fe02e(c); return true;
    case 0x5fe036: fn_005fe036(c); return true;
    case 0x5fe03d: fn_005fe03d(c); return true;
    case 0x5fe045: fn_005fe045(c); return true;
    case 0x5fe049: fn_005fe049(c); return true;
    case 0x5fe054: fn_005fe054(c); return true;
    case 0x5fe05b: fn_005fe05b(c); return true;
    case 0x5fe05f: fn_005fe05f(c); return true;
    case 0x5fe066: fn_005fe066(c); return true;
    case 0x5fe070: fn_005fe070(c); return true;
    case 0x5fe082: fn_005fe082(c); return true;
    case 0x5fe08d: fn_005fe08d(c); return true;
    case 0x5fe098: fn_005fe098(c); return true;
    case 0x5fe0a9: fn_005fe0a9(c); return true;
    case 0x5fe0af: fn_005fe0af(c); return true;
    case 0x5fe0bb: fn_005fe0bb(c); return true;
    case 0x5fe0bc: fn_005fe0bc(c); return true;
    case 0x5fe0d0: fn_005fe0d0(c); return true;
    case 0x5fe0dd: fn_005fe0dd(c); return true;
    case 0x5fe0e5: fn_005fe0e5(c); return true;
    case 0x5fe0f1: fn_005fe0f1(c); return true;
    case 0x5fe0f9: fn_005fe0f9(c); return true;
    case 0x5fe100: fn_005fe100(c); return true;
    case 0x5fe108: fn_005fe108(c); return true;
    case 0x5fe111: fn_005fe111(c); return true;
    case 0x5fe119: fn_005fe119(c); return true;
    case 0x5fe123: fn_005fe123(c); return true;
    case 0x5fe12b: fn_005fe12b(c); return true;
    case 0x5fe134: fn_005fe134(c); return true;
    case 0x5fe13e: fn_005fe13e(c); return true;
    case 0x5fe148: fn_005fe148(c); return true;
    case 0x5fe14c: fn_005fe14c(c); return true;
    case 0x5fe156: fn_005fe156(c); return true;
    case 0x5fe15b: fn_005fe15b(c); return true;
    case 0x5fe165: fn_005fe165(c); return true;
    case 0x5fe16e: fn_005fe16e(c); return true;
    case 0x5fe17b: fn_005fe17b(c); return true;
    case 0x5fe186: fn_005fe186(c); return true;
    case 0x5fe18d: fn_005fe18d(c); return true;
    case 0x5fe191: fn_005fe191(c); return true;
    case 0x5fe198: fn_005fe198(c); return true;
    case 0x5fe19f: fn_005fe19f(c); return true;
    case 0x5fe1a3: fn_005fe1a3(c); return true;
    case 0x5fe1aa: fn_005fe1aa(c); return true;
    case 0x5fe1b2: fn_005fe1b2(c); return true;
    case 0x5fe1bc: fn_005fe1bc(c); return true;
    case 0x5fe1cc: fn_005fe1cc(c); return true;
    case 0x5fe1d7: fn_005fe1d7(c); return true;
    case 0x5fe1e2: fn_005fe1e2(c); return true;
    case 0x5fe1f3: fn_005fe1f3(c); return true;
    case 0x5fe1f9: fn_005fe1f9(c); return true;
    case 0x5fe205: fn_005fe205(c); return true;
    case 0x5fe217: fn_005fe217(c); return true;
    case 0x5fe218: fn_005fe218(c); return true;
    case 0x5fe220: fn_005fe220(c); return true;
    case 0x5fe236: fn_005fe236(c); return true;
    case 0x5fe23c: fn_005fe23c(c); return true;
    case 0x5fe250: fn_005fe250(c); return true;
    case 0x5fe271: fn_005fe271(c); return true;
    case 0x5fe279: fn_005fe279(c); return true;
    case 0x5fe284: fn_005fe284(c); return true;
    case 0x5fe28c: fn_005fe28c(c); return true;
    case 0x5fe2a6: fn_005fe2a6(c); return true;
    case 0x5fe2b0: fn_005fe2b0(c); return true;
    case 0x5fe2b4: fn_005fe2b4(c); return true;
    case 0x5fe2be: fn_005fe2be(c); return true;
    case 0x5fe2c3: fn_005fe2c3(c); return true;
    case 0x5fe2cd: fn_005fe2cd(c); return true;
    case 0x5fe2d6: fn_005fe2d6(c); return true;
    case 0x5fe2de: fn_005fe2de(c); return true;
    case 0x5fe2e5: fn_005fe2e5(c); return true;
    case 0x5fe2f4: fn_005fe2f4(c); return true;
    case 0x5fe303: fn_005fe303(c); return true;
    case 0x5fe305: fn_005fe305(c); return true;
    case 0x5fe307: fn_005fe307(c); return true;
    case 0x5fe313: fn_005fe313(c); return true;
    case 0x5fe31a: fn_005fe31a(c); return true;
    case 0x5fe325: fn_005fe325(c); return true;
    case 0x5fe331: fn_005fe331(c); return true;
    case 0x5fe33d: fn_005fe33d(c); return true;
    case 0x5fe341: fn_005fe341(c); return true;
    case 0x5fe34f: fn_005fe34f(c); return true;
    case 0x5fe357: fn_005fe357(c); return true;
    case 0x5fe360: fn_005fe360(c); return true;
    case 0x5fe368: fn_005fe368(c); return true;
    case 0x5fe370: fn_005fe370(c); return true;
    case 0x5fe384: fn_005fe384(c); return true;
    case 0x5fe38f: fn_005fe38f(c); return true;
    case 0x5fe39b: fn_005fe39b(c); return true;
    case 0x5fe3ae: fn_005fe3ae(c); return true;
    case 0x5fe3b2: fn_005fe3b2(c); return true;
    case 0x5fe3bd: fn_005fe3bd(c); return true;
    case 0x5fe3c9: fn_005fe3c9(c); return true;
    case 0x5fe3d4: fn_005fe3d4(c); return true;
    case 0x5fe3e0: fn_005fe3e0(c); return true;
    case 0x5fe3e7: fn_005fe3e7(c); return true;
    case 0x5fe3fa: fn_005fe3fa(c); return true;
    case 0x5fe408: fn_005fe408(c); return true;
    case 0x5fe40c: fn_005fe40c(c); return true;
    case 0x5fe40e: fn_005fe40e(c); return true;
    case 0x5fe421: fn_005fe421(c); return true;
    case 0x5fe434: fn_005fe434(c); return true;
    case 0x5fe448: fn_005fe448(c); return true;
    case 0x5fe45c: fn_005fe45c(c); return true;
    case 0x5fe46f: fn_005fe46f(c); return true;
    case 0x5fe478: fn_005fe478(c); return true;
    case 0x5fe488: fn_005fe488(c); return true;
    case 0x5fe49b: fn_005fe49b(c); return true;
    case 0x5fe4a2: fn_005fe4a2(c); return true;
    case 0x5fe4a6: fn_005fe4a6(c); return true;
    case 0x5fe4a8: fn_005fe4a8(c); return true;
    case 0x5fe4b9: fn_005fe4b9(c); return true;
    case 0x5fe4c1: fn_005fe4c1(c); return true;
    case 0x5fe4c9: fn_005fe4c9(c); return true;
    case 0x5fe4cd: fn_005fe4cd(c); return true;
    case 0x5fe4d4: fn_005fe4d4(c); return true;
    case 0x5fe4da: fn_005fe4da(c); return true;
    case 0x5fe4dd: fn_005fe4dd(c); return true;
    case 0x5fe4e4: fn_005fe4e4(c); return true;
    case 0x5fe4f7: fn_005fe4f7(c); return true;
    case 0x5fe4fe: fn_005fe4fe(c); return true;
    case 0x5fe502: fn_005fe502(c); return true;
    case 0x5fe504: fn_005fe504(c); return true;
    case 0x5fe514: fn_005fe514(c); return true;
    case 0x5fe518: fn_005fe518(c); return true;
    case 0x5fe51f: fn_005fe51f(c); return true;
    case 0x5fe525: fn_005fe525(c); return true;
    case 0x5fe528: fn_005fe528(c); return true;
    case 0x5fe539: fn_005fe539(c); return true;
    case 0x5fe542: fn_005fe542(c); return true;
    case 0x5fe54d: fn_005fe54d(c); return true;
    case 0x5fe555: fn_005fe555(c); return true;
    case 0x5fe55c: fn_005fe55c(c); return true;
    case 0x5fe55e: fn_005fe55e(c); return true;
    case 0x5fe563: fn_005fe563(c); return true;
    case 0x5fe56b: fn_005fe56b(c); return true;
    case 0x5fe577: fn_005fe577(c); return true;
    case 0x5fe57f: fn_005fe57f(c); return true;
    case 0x5fe585: fn_005fe585(c); return true;
    case 0x5fe59c: fn_005fe59c(c); return true;
    case 0x5fe5b3: fn_005fe5b3(c); return true;
    case 0x5fe5d0: fn_005fe5d0(c); return true;
    case 0x5fe5d8: fn_005fe5d8(c); return true;
    case 0x5fe5e5: fn_005fe5e5(c); return true;
    case 0x5fe5f2: fn_005fe5f2(c); return true;
    case 0x5fe5fa: fn_005fe5fa(c); return true;
    case 0x5fe600: fn_005fe600(c); return true;
    case 0x5fe610: fn_005fe610(c); return true;
    case 0x5fe621: fn_005fe621(c); return true;
    case 0x5fe62c: fn_005fe62c(c); return true;
    case 0x5fe635: fn_005fe635(c); return true;
    case 0x5fe63d: fn_005fe63d(c); return true;
    case 0x5fe653: fn_005fe653(c); return true;
    case 0x5fe659: fn_005fe659(c); return true;
    case 0x5fe665: fn_005fe665(c); return true;
    case 0x5fe670: fn_005fe670(c); return true;
    case 0x5fe67e: fn_005fe67e(c); return true;
    case 0x5fe683: fn_005fe683(c); return true;
    case 0x5fe68f: fn_005fe68f(c); return true;
    case 0x5fe690: fn_005fe690(c); return true;
    case 0x5fe69c: fn_005fe69c(c); return true;
    case 0x5fe6a0: fn_005fe6a0(c); return true;
    case 0x5fe6b5: fn_005fe6b5(c); return true;
    case 0x5fe6c0: fn_005fe6c0(c); return true;
    case 0x5fe6c8: fn_005fe6c8(c); return true;
    case 0x5fe6d7: fn_005fe6d7(c); return true;
    case 0x5fe6e1: fn_005fe6e1(c); return true;
    case 0x5fe6f6: fn_005fe6f6(c); return true;
    case 0x5fe707: fn_005fe707(c); return true;
    case 0x5fe70e: fn_005fe70e(c); return true;
    case 0x5fe715: fn_005fe715(c); return true;
    case 0x5fe71c: fn_005fe71c(c); return true;
    case 0x5fe725: fn_005fe725(c); return true;
    case 0x5fe732: fn_005fe732(c); return true;
    case 0x5fe73d: fn_005fe73d(c); return true;
    case 0x5fe741: fn_005fe741(c); return true;
    case 0x5fe74c: fn_005fe74c(c); return true;
    case 0x5fe750: fn_005fe750(c); return true;
    case 0x5fe75b: fn_005fe75b(c); return true;
    case 0x5fe75f: fn_005fe75f(c); return true;
    case 0x5fe763: fn_005fe763(c); return true;
    case 0x5fe76f: fn_005fe76f(c); return true;
    case 0x5fe77b: fn_005fe77b(c); return true;
    case 0x5fe799: fn_005fe799(c); return true;
    case 0x5fe7a6: fn_005fe7a6(c); return true;
    case 0x5fe7b0: fn_005fe7b0(c); return true;
    case 0x5fe7b4: fn_005fe7b4(c); return true;
    case 0x5fe7bf: fn_005fe7bf(c); return true;
    case 0x5fe7c9: fn_005fe7c9(c); return true;
    case 0x5fe7cd: fn_005fe7cd(c); return true;
    case 0x5fe7d8: fn_005fe7d8(c); return true;
    case 0x5fe7df: fn_005fe7df(c); return true;
    case 0x5fe7e9: fn_005fe7e9(c); return true;
    case 0x5fe7f0: fn_005fe7f0(c); return true;
    case 0x5fe7fa: fn_005fe7fa(c); return true;
    case 0x5fe802: fn_005fe802(c); return true;
    case 0x5fe809: fn_005fe809(c); return true;
    case 0x5fe815: fn_005fe815(c); return true;
    case 0x5fe81f: fn_005fe81f(c); return true;
    case 0x5fe82a: fn_005fe82a(c); return true;
    case 0x5fe835: fn_005fe835(c); return true;
    case 0x5fe84a: fn_005fe84a(c); return true;
    case 0x5fe858: fn_005fe858(c); return true;
    case 0x5fe872: fn_005fe872(c); return true;
    case 0x5fe87d: fn_005fe87d(c); return true;
    case 0x5fe886: fn_005fe886(c); return true;
    case 0x5fe88f: fn_005fe88f(c); return true;
    case 0x5fe89f: fn_005fe89f(c); return true;
    case 0x5fe8ac: fn_005fe8ac(c); return true;
    case 0x5fe8b4: fn_005fe8b4(c); return true;
    case 0x5fe8c4: fn_005fe8c4(c); return true;
    case 0x5fe8cf: fn_005fe8cf(c); return true;
    case 0x5fe8d3: fn_005fe8d3(c); return true;
    case 0x5fe8da: fn_005fe8da(c); return true;
    case 0x5fe8e2: fn_005fe8e2(c); return true;
    case 0x5fe8ee: fn_005fe8ee(c); return true;
    case 0x5fe8f8: fn_005fe8f8(c); return true;
    case 0x5fe900: fn_005fe900(c); return true;
    case 0x5fe90a: fn_005fe90a(c); return true;
    case 0x5fe91b: fn_005fe91b(c); return true;
    case 0x5fe925: fn_005fe925(c); return true;
    case 0x5fe938: fn_005fe938(c); return true;
    case 0x5fe943: fn_005fe943(c); return true;
    case 0x5fe94f: fn_005fe94f(c); return true;
    case 0x5fe958: fn_005fe958(c); return true;
    case 0x5fe969: fn_005fe969(c); return true;
    case 0x5fe976: fn_005fe976(c); return true;
    case 0x5fe97d: fn_005fe97d(c); return true;
    case 0x5fe982: fn_005fe982(c); return true;
    case 0x5fe999: fn_005fe999(c); return true;
    case 0x5fe9a4: fn_005fe9a4(c); return true;
    case 0x5fe9b0: fn_005fe9b0(c); return true;
    case 0x5fe9c4: fn_005fe9c4(c); return true;
    case 0x5fe9cf: fn_005fe9cf(c); return true;
    case 0x5fe9d4: fn_005fe9d4(c); return true;
    case 0x5fe9dd: fn_005fe9dd(c); return true;
    case 0x5fe9f2: fn_005fe9f2(c); return true;
    case 0x5fe9fd: fn_005fe9fd(c); return true;
    case 0x5fea09: fn_005fea09(c); return true;
    case 0x5fea10: fn_005fea10(c); return true;
    case 0x5fea1f: fn_005fea1f(c); return true;
    case 0x5fea27: fn_005fea27(c); return true;
    case 0x5fea32: fn_005fea32(c); return true;
    case 0x5fea37: fn_005fea37(c); return true;
    case 0x5fea47: fn_005fea47(c); return true;
    case 0x5fea49: fn_005fea49(c); return true;
    case 0x5fea4e: fn_005fea4e(c); return true;
    case 0x5fea59: fn_005fea59(c); return true;
    case 0x5fea60: fn_005fea60(c); return true;
    case 0x5fea6a: fn_005fea6a(c); return true;
    case 0x5fea77: fn_005fea77(c); return true;
    case 0x5fea83: fn_005fea83(c); return true;
    case 0x5feaa0: fn_005feaa0(c); return true;
    case 0x5feab1: fn_005feab1(c); return true;
    case 0x5feabb: fn_005feabb(c); return true;
    case 0x5feac4: fn_005feac4(c); return true;
    case 0x5feace: fn_005feace(c); return true;
    case 0x5fead2: fn_005fead2(c); return true;
    case 0x5feadd: fn_005feadd(c); return true;
    case 0x5feae4: fn_005feae4(c); return true;
    case 0x5feaef: fn_005feaef(c); return true;
    case 0x5feaf6: fn_005feaf6(c); return true;
    case 0x5feafa: fn_005feafa(c); return true;
    case 0x5feb03: fn_005feb03(c); return true;
    case 0x5feb0d: fn_005feb0d(c); return true;
    case 0x5feb19: fn_005feb19(c); return true;
    case 0x5feb22: fn_005feb22(c); return true;
    case 0x5feb30: fn_005feb30(c); return true;
    case 0x5feb3c: fn_005feb3c(c); return true;
    case 0x5feb44: fn_005feb44(c); return true;
    case 0x5feb51: fn_005feb51(c); return true;
    case 0x5feb5f: fn_005feb5f(c); return true;
    case 0x5feb66: fn_005feb66(c); return true;
    case 0x5feb72: fn_005feb72(c); return true;
    case 0x5feb76: fn_005feb76(c); return true;
    case 0x5feb88: fn_005feb88(c); return true;
    case 0x5feb98: fn_005feb98(c); return true;
    case 0x5feba6: fn_005feba6(c); return true;
    case 0x5febac: fn_005febac(c); return true;
    case 0x5febb3: fn_005febb3(c); return true;
    case 0x5febb7: fn_005febb7(c); return true;
    case 0x5febc3: fn_005febc3(c); return true;
    case 0x5febcd: fn_005febcd(c); return true;
    case 0x5febd8: fn_005febd8(c); return true;
    case 0x5febe2: fn_005febe2(c); return true;
    case 0x5febf0: fn_005febf0(c); return true;
    case 0x5febfb: fn_005febfb(c); return true;
    case 0x5febff: fn_005febff(c); return true;
    case 0x5fec07: fn_005fec07(c); return true;
    case 0x5fec0e: fn_005fec0e(c); return true;
    case 0x5fec11: fn_005fec11(c); return true;
    case 0x5fec20: fn_005fec20(c); return true;
    case 0x5fec3c: fn_005fec3c(c); return true;
    case 0x5fec42: fn_005fec42(c); return true;
    case 0x5fec49: fn_005fec49(c); return true;
    case 0x5fec50: fn_005fec50(c); return true;
    case 0x5fec54: fn_005fec54(c); return true;
    case 0x5fec5f: fn_005fec5f(c); return true;
    case 0x5fec65: fn_005fec65(c); return true;
    case 0x5fec69: fn_005fec69(c); return true;
    case 0x5fec70: fn_005fec70(c); return true;
    case 0x5fec7a: fn_005fec7a(c); return true;
    case 0x5fec80: fn_005fec80(c); return true;
    case 0x5fec83: fn_005fec83(c); return true;
    case 0x5fec90: fn_005fec90(c); return true;
    case 0x5fec99: fn_005fec99(c); return true;
    case 0x5feca7: fn_005feca7(c); return true;
    case 0x5fecab: fn_005fecab(c); return true;
    case 0x5fecb5: fn_005fecb5(c); return true;
    case 0x5fecbc: fn_005fecbc(c); return true;
    case 0x5fecc0: fn_005fecc0(c); return true;
    case 0x5fecc5: fn_005fecc5(c); return true;
    case 0x5feccf: fn_005feccf(c); return true;
    case 0x5fecdb: fn_005fecdb(c); return true;
    case 0x5fecf0: fn_005fecf0(c); return true;
    case 0x5fed12: fn_005fed12(c); return true;
    case 0x5fed16: fn_005fed16(c); return true;
    case 0x5fed20: fn_005fed20(c); return true;
    case 0x5fed2a: fn_005fed2a(c); return true;
    case 0x5fed36: fn_005fed36(c); return true;
    case 0x5fed42: fn_005fed42(c); return true;
    case 0x5fed49: fn_005fed49(c); return true;
    case 0x5fed5a: fn_005fed5a(c); return true;
    case 0x5fed62: fn_005fed62(c); return true;
    case 0x5fed73: fn_005fed73(c); return true;
    case 0x5fed7a: fn_005fed7a(c); return true;
    case 0x5fed7e: fn_005fed7e(c); return true;
    case 0x5fed80: fn_005fed80(c); return true;
    case 0x5fed91: fn_005fed91(c); return true;
    case 0x5feda4: fn_005feda4(c); return true;
    case 0x5fedb7: fn_005fedb7(c); return true;
    case 0x5fedbe: fn_005fedbe(c); return true;
    case 0x5fedc0: fn_005fedc0(c); return true;
    case 0x5fedd1: fn_005fedd1(c); return true;
    case 0x5fedd9: fn_005fedd9(c); return true;
    case 0x5fede1: fn_005fede1(c); return true;
    case 0x5fede5: fn_005fede5(c); return true;
    case 0x5fedec: fn_005fedec(c); return true;
    case 0x5fedf2: fn_005fedf2(c); return true;
    case 0x5fedf5: fn_005fedf5(c); return true;
    case 0x5fedfc: fn_005fedfc(c); return true;
    case 0x5fee08: fn_005fee08(c); return true;
    case 0x5fee09: fn_005fee09(c); return true;
    case 0x5fee20: fn_005fee20(c); return true;
    case 0x5fee43: fn_005fee43(c); return true;
    case 0x5fee4e: fn_005fee4e(c); return true;
    case 0x5fee58: fn_005fee58(c); return true;
    case 0x5fee60: fn_005fee60(c); return true;
    case 0x5fee6a: fn_005fee6a(c); return true;
    case 0x5fee74: fn_005fee74(c); return true;
    case 0x5fee79: fn_005fee79(c); return true;
    case 0x5fee7e: fn_005fee7e(c); return true;
    case 0x5fee83: fn_005fee83(c); return true;
    case 0x5fee9a: fn_005fee9a(c); return true;
    case 0x5feeb3: fn_005feeb3(c); return true;
    case 0x5feeba: fn_005feeba(c); return true;
    case 0x5feec1: fn_005feec1(c); return true;
    case 0x5feed7: fn_005feed7(c); return true;
    case 0x5feedb: fn_005feedb(c); return true;
    case 0x5feee2: fn_005feee2(c); return true;
    case 0x5feef8: fn_005feef8(c); return true;
    case 0x5fef0f: fn_005fef0f(c); return true;
    case 0x5fef16: fn_005fef16(c); return true;
    case 0x5fef1d: fn_005fef1d(c); return true;
    case 0x5fef31: fn_005fef31(c); return true;
    case 0x5fef39: fn_005fef39(c); return true;
    case 0x5fef40: fn_005fef40(c); return true;
    case 0x5fef46: fn_005fef46(c); return true;
    case 0x5fef49: fn_005fef49(c); return true;
    case 0x5fef53: fn_005fef53(c); return true;
    case 0x5fef66: fn_005fef66(c); return true;
    case 0x5fef72: fn_005fef72(c); return true;
    case 0x5fef80: fn_005fef80(c); return true;
    case 0x5fef90: fn_005fef90(c); return true;
    case 0x5fefa0: fn_005fefa0(c); return true;
    case 0x5fefb0: fn_005fefb0(c); return true;
    case 0x5fefc0: fn_005fefc0(c); return true;
    case 0x5fefcd: fn_005fefcd(c); return true;
    case 0x5fefdd: fn_005fefdd(c); return true;
    case 0x5fefe4: fn_005fefe4(c); return true;
    case 0x5fefee: fn_005fefee(c); return true;
    case 0x5ff000: fn_005ff000(c); return true;
    case 0x5ff00a: fn_005ff00a(c); return true;
    case 0x5ff014: fn_005ff014(c); return true;
    case 0x5ff018: fn_005ff018(c); return true;
    case 0x5ff025: fn_005ff025(c); return true;
    case 0x5ff036: fn_005ff036(c); return true;
    case 0x5ff040: fn_005ff040(c); return true;
    case 0x5ff052: fn_005ff052(c); return true;
    case 0x5ff05b: fn_005ff05b(c); return true;
    case 0x5ff066: fn_005ff066(c); return true;
    case 0x5ff06c: fn_005ff06c(c); return true;
    case 0x5ff074: fn_005ff074(c); return true;
    case 0x5ff083: fn_005ff083(c); return true;
    case 0x5ff089: fn_005ff089(c); return true;
    case 0x5ff08f: fn_005ff08f(c); return true;
    case 0x5ff0a0: fn_005ff0a0(c); return true;
    case 0x5ff0ab: fn_005ff0ab(c); return true;
    case 0x5ff0af: fn_005ff0af(c); return true;
    case 0x5ff0b9: fn_005ff0b9(c); return true;
    case 0x5ff0bd: fn_005ff0bd(c); return true;
    case 0x5ff0c4: fn_005ff0c4(c); return true;
    case 0x5ff0d7: fn_005ff0d7(c); return true;
    case 0x5ff0f0: fn_005ff0f0(c); return true;
    case 0x5ff0f8: fn_005ff0f8(c); return true;
    case 0x5ff130: fn_005ff130(c); return true;
    case 0x5ff13b: fn_005ff13b(c); return true;
    case 0x5ff13f: fn_005ff13f(c); return true;
    case 0x5ff148: fn_005ff148(c); return true;
    case 0x5ff14a: fn_005ff14a(c); return true;
    case 0x5ff150: fn_005ff150(c); return true;
    case 0x5ff174: fn_005ff174(c); return true;
    case 0x5ff18a: fn_005ff18a(c); return true;
    case 0x5ff196: fn_005ff196(c); return true;
    case 0x5ff1a0: fn_005ff1a0(c); return true;
    case 0x5ff1a4: fn_005ff1a4(c); return true;
    case 0x5ff1a9: fn_005ff1a9(c); return true;
    case 0x5ff1b4: fn_005ff1b4(c); return true;
    case 0x5ff1be: fn_005ff1be(c); return true;
    case 0x5ff1c8: fn_005ff1c8(c); return true;
    case 0x5ff1df: fn_005ff1df(c); return true;
    case 0x5ff1ea: fn_005ff1ea(c); return true;
    case 0x5ff1f1: fn_005ff1f1(c); return true;
    case 0x5ff1f8: fn_005ff1f8(c); return true;
    case 0x5ff1fd: fn_005ff1fd(c); return true;
    case 0x5ff20a: fn_005ff20a(c); return true;
    case 0x5ff20f: fn_005ff20f(c); return true;
    case 0x5ff21c: fn_005ff21c(c); return true;
    case 0x5ff226: fn_005ff226(c); return true;
    case 0x5ff230: fn_005ff230(c); return true;
    case 0x5ff247: fn_005ff247(c); return true;
    case 0x5ff250: fn_005ff250(c); return true;
    case 0x5ff256: fn_005ff256(c); return true;
    case 0x5ff25c: fn_005ff25c(c); return true;
    case 0x5ff260: fn_005ff260(c); return true;
    case 0x5ff264: fn_005ff264(c); return true;
    case 0x5ff270: fn_005ff270(c); return true;
    case 0x5ff274: fn_005ff274(c); return true;
    case 0x5ff27b: fn_005ff27b(c); return true;
    case 0x5ff282: fn_005ff282(c); return true;
    case 0x5ff287: fn_005ff287(c); return true;
    case 0x5ff291: fn_005ff291(c); return true;
    case 0x5ff296: fn_005ff296(c); return true;
    case 0x5ff29e: fn_005ff29e(c); return true;
    case 0x5ff2a3: fn_005ff2a3(c); return true;
    case 0x5ff2aa: fn_005ff2aa(c); return true;
    case 0x5ff2b0: fn_005ff2b0(c); return true;
    case 0x5ff2b3: fn_005ff2b3(c); return true;
    case 0x5ff2c5: fn_005ff2c5(c); return true;
    case 0x5ff2c7: fn_005ff2c7(c); return true;
    case 0x5ff2d5: fn_005ff2d5(c); return true;
    case 0x5ff2e8: fn_005ff2e8(c); return true;
    case 0x5ff2ed: fn_005ff2ed(c); return true;
    case 0x5ff2f6: fn_005ff2f6(c); return true;
    case 0x5ff2fa: fn_005ff2fa(c); return true;
    case 0x5ff302: fn_005ff302(c); return true;
    case 0x5ff30a: fn_005ff30a(c); return true;
    case 0x5ff318: fn_005ff318(c); return true;
    case 0x5ff31f: fn_005ff31f(c); return true;
    case 0x5ff338: fn_005ff338(c); return true;
    case 0x5ff345: fn_005ff345(c); return true;
    case 0x5ff34d: fn_005ff34d(c); return true;
    case 0x5ff360: fn_005ff360(c); return true;
    case 0x5ff370: fn_005ff370(c); return true;
    case 0x5ff37a: fn_005ff37a(c); return true;
    case 0x5ff38d: fn_005ff38d(c); return true;
    case 0x5ff395: fn_005ff395(c); return true;
    case 0x5ff397: fn_005ff397(c); return true;
    case 0x5ff39e: fn_005ff39e(c); return true;
    case 0x5ff3ad: fn_005ff3ad(c); return true;
    case 0x5ff3b1: fn_005ff3b1(c); return true;
    case 0x5ff3b9: fn_005ff3b9(c); return true;
    case 0x5ff3d0: fn_005ff3d0(c); return true;
    case 0x5ff3d7: fn_005ff3d7(c); return true;
    case 0x5ff3e0: fn_005ff3e0(c); return true;
    case 0x5ff3ed: fn_005ff3ed(c); return true;
    case 0x5ff3f1: fn_005ff3f1(c); return true;
    case 0x5ff3fb: fn_005ff3fb(c); return true;
    case 0x5ff401: fn_005ff401(c); return true;
    case 0x5ff408: fn_005ff408(c); return true;
    case 0x5ff40c: fn_005ff40c(c); return true;
    case 0x5ff40e: fn_005ff40e(c); return true;
    case 0x5ff416: fn_005ff416(c); return true;
    case 0x5ff418: fn_005ff418(c); return true;
    case 0x5ff429: fn_005ff429(c); return true;
    case 0x5ff440: fn_005ff440(c); return true;
    case 0x5ff465: fn_005ff465(c); return true;
    case 0x5ff46d: fn_005ff46d(c); return true;
    case 0x5ff474: fn_005ff474(c); return true;
    case 0x5ff478: fn_005ff478(c); return true;
    case 0x5ff47f: fn_005ff47f(c); return true;
    case 0x5ff48e: fn_005ff48e(c); return true;
    case 0x5ff49f: fn_005ff49f(c); return true;
    case 0x5ff4aa: fn_005ff4aa(c); return true;
    case 0x5ff4bb: fn_005ff4bb(c); return true;
    case 0x5ff4bf: fn_005ff4bf(c); return true;
    case 0x5ff4c6: fn_005ff4c6(c); return true;
    case 0x5ff4cd: fn_005ff4cd(c); return true;
    case 0x5ff4d1: fn_005ff4d1(c); return true;
    case 0x5ff4db: fn_005ff4db(c); return true;
    case 0x5ff4e2: fn_005ff4e2(c); return true;
    case 0x5ff4f1: fn_005ff4f1(c); return true;
    case 0x5ff4f8: fn_005ff4f8(c); return true;
    case 0x5ff4fc: fn_005ff4fc(c); return true;
    case 0x5ff4fe: fn_005ff4fe(c); return true;
    case 0x5ff50e: fn_005ff50e(c); return true;
    case 0x5ff51e: fn_005ff51e(c); return true;
    case 0x5ff531: fn_005ff531(c); return true;
    case 0x5ff538: fn_005ff538(c); return true;
    case 0x5ff53a: fn_005ff53a(c); return true;
    case 0x5ff547: fn_005ff547(c); return true;
    case 0x5ff54f: fn_005ff54f(c); return true;
    case 0x5ff557: fn_005ff557(c); return true;
    case 0x5ff55b: fn_005ff55b(c); return true;
    case 0x5ff562: fn_005ff562(c); return true;
    case 0x5ff568: fn_005ff568(c); return true;
    case 0x5ff56b: fn_005ff56b(c); return true;
    case 0x5ff572: fn_005ff572(c); return true;
    case 0x5ff585: fn_005ff585(c); return true;
    case 0x5ff58c: fn_005ff58c(c); return true;
    case 0x5ff590: fn_005ff590(c); return true;
    case 0x5ff592: fn_005ff592(c); return true;
    case 0x5ff59e: fn_005ff59e(c); return true;
    case 0x5ff5a2: fn_005ff5a2(c); return true;
    case 0x5ff5a9: fn_005ff5a9(c); return true;
    case 0x5ff5af: fn_005ff5af(c); return true;
    case 0x5ff5b2: fn_005ff5b2(c); return true;
    case 0x5ff5c3: fn_005ff5c3(c); return true;
    case 0x5ff5d0: fn_005ff5d0(c); return true;
    case 0x5ff5da: fn_005ff5da(c); return true;
    case 0x5ff5e2: fn_005ff5e2(c); return true;
    case 0x5ff5f0: fn_005ff5f0(c); return true;
    case 0x5ff5f8: fn_005ff5f8(c); return true;
    case 0x5ff5fe: fn_005ff5fe(c); return true;
    case 0x5ff60e: fn_005ff60e(c); return true;
    case 0x5ff615: fn_005ff615(c); return true;
    case 0x5ff61a: fn_005ff61a(c); return true;
    case 0x5ff61d: fn_005ff61d(c); return true;
    case 0x5ff625: fn_005ff625(c); return true;
    case 0x5ff62f: fn_005ff62f(c); return true;
    case 0x5ff641: fn_005ff641(c); return true;
    case 0x5ff64c: fn_005ff64c(c); return true;
    case 0x5ff658: fn_005ff658(c); return true;
    case 0x5ff66b: fn_005ff66b(c); return true;
    case 0x5ff685: fn_005ff685(c); return true;
    case 0x5ff691: fn_005ff691(c); return true;
    case 0x5ff69a: fn_005ff69a(c); return true;
    case 0x5ff69d: fn_005ff69d(c); return true;
    case 0x5ff6b0: fn_005ff6b0(c); return true;
    case 0x5ff6d2: fn_005ff6d2(c); return true;
    case 0x5ff6d9: fn_005ff6d9(c); return true;
    case 0x5ff6e3: fn_005ff6e3(c); return true;
    case 0x5ff6ef: fn_005ff6ef(c); return true;
    case 0x5ff6fb: fn_005ff6fb(c); return true;
    case 0x5ff702: fn_005ff702(c); return true;
    case 0x5ff714: fn_005ff714(c); return true;
    case 0x5ff71b: fn_005ff71b(c); return true;
    case 0x5ff72d: fn_005ff72d(c); return true;
    case 0x5ff734: fn_005ff734(c); return true;
    case 0x5ff746: fn_005ff746(c); return true;
    case 0x5ff74d: fn_005ff74d(c); return true;
    case 0x5ff75f: fn_005ff75f(c); return true;
    case 0x5ff766: fn_005ff766(c); return true;
    case 0x5ff778: fn_005ff778(c); return true;
    case 0x5ff77f: fn_005ff77f(c); return true;
    case 0x5ff791: fn_005ff791(c); return true;
    case 0x5ff796: fn_005ff796(c); return true;
    case 0x5ff7a0: fn_005ff7a0(c); return true;
    case 0x5ff7a3: fn_005ff7a3(c); return true;
    case 0x5ff7ad: fn_005ff7ad(c); return true;
    case 0x5ff7b1: fn_005ff7b1(c); return true;
    case 0x5ff7bc: fn_005ff7bc(c); return true;
    case 0x5ff7c0: fn_005ff7c0(c); return true;
    case 0x5ff7ca: fn_005ff7ca(c); return true;
    case 0x5ff7d6: fn_005ff7d6(c); return true;
    case 0x5ff7e2: fn_005ff7e2(c); return true;
    case 0x5ff7e9: fn_005ff7e9(c); return true;
    case 0x5ff7f1: fn_005ff7f1(c); return true;
    case 0x5ff7f9: fn_005ff7f9(c); return true;
    case 0x5ff7fd: fn_005ff7fd(c); return true;
    case 0x5ff804: fn_005ff804(c); return true;
    case 0x5ff813: fn_005ff813(c); return true;
    case 0x5ff81a: fn_005ff81a(c); return true;
    case 0x5ff823: fn_005ff823(c); return true;
    case 0x5ff825: fn_005ff825(c); return true;
    case 0x5ff827: fn_005ff827(c); return true;
    case 0x5ff82c: fn_005ff82c(c); return true;
    case 0x5ff82d: fn_005ff82d(c); return true;
    case 0x5ff834: fn_005ff834(c); return true;
    case 0x5ff83d: fn_005ff83d(c); return true;
    case 0x5ff848: fn_005ff848(c); return true;
    case 0x5ff854: fn_005ff854(c); return true;
    case 0x5ff85c: fn_005ff85c(c); return true;
    case 0x5ff864: fn_005ff864(c); return true;
    case 0x5ff86c: fn_005ff86c(c); return true;
    case 0x5ff877: fn_005ff877(c); return true;
    case 0x5ff883: fn_005ff883(c); return true;
    case 0x5ff888: fn_005ff888(c); return true;
    case 0x5ff88f: fn_005ff88f(c); return true;
    case 0x5ff896: fn_005ff896(c); return true;
    case 0x5ff89e: fn_005ff89e(c); return true;
    case 0x5ff8a7: fn_005ff8a7(c); return true;
    case 0x5ff8b1: fn_005ff8b1(c); return true;
    case 0x5ff8b5: fn_005ff8b5(c); return true;
    case 0x5ff8be: fn_005ff8be(c); return true;
    case 0x5ff8c0: fn_005ff8c0(c); return true;
    case 0x5ff8d4: fn_005ff8d4(c); return true;
    case 0x5ff8e0: fn_005ff8e0(c); return true;
    case 0x5ff8eb: fn_005ff8eb(c); return true;
    case 0x5ff903: fn_005ff903(c); return true;
    case 0x5ff91c: fn_005ff91c(c); return true;
    case 0x5ff929: fn_005ff929(c); return true;
    case 0x5ff937: fn_005ff937(c); return true;
    case 0x5ff93f: fn_005ff93f(c); return true;
    case 0x5ff947: fn_005ff947(c); return true;
    case 0x5ff94f: fn_005ff94f(c); return true;
    case 0x5ff95a: fn_005ff95a(c); return true;
    case 0x5ff966: fn_005ff966(c); return true;
    case 0x5ff96b: fn_005ff96b(c); return true;
    case 0x5ff972: fn_005ff972(c); return true;
    case 0x5ff979: fn_005ff979(c); return true;
    case 0x5ff97d: fn_005ff97d(c); return true;
    case 0x5ff986: fn_005ff986(c); return true;
    case 0x5ff990: fn_005ff990(c); return true;
    case 0x5ff994: fn_005ff994(c); return true;
    case 0x5ff99d: fn_005ff99d(c); return true;
    case 0x5ff99f: fn_005ff99f(c); return true;
    case 0x5ff9b3: fn_005ff9b3(c); return true;
    case 0x5ff9bf: fn_005ff9bf(c); return true;
    case 0x5ff9ca: fn_005ff9ca(c); return true;
    case 0x5ff9e2: fn_005ff9e2(c); return true;
    case 0x5ff9ea: fn_005ff9ea(c); return true;
    case 0x5ffa07: fn_005ffa07(c); return true;
    case 0x5ffa1c: fn_005ffa1c(c); return true;
    case 0x5ffa2c: fn_005ffa2c(c); return true;
    case 0x5ffa36: fn_005ffa36(c); return true;
    case 0x5ffa3b: fn_005ffa3b(c); return true;
    case 0x5ffa45: fn_005ffa45(c); return true;
    case 0x5ffa4e: fn_005ffa4e(c); return true;
    case 0x5ffa54: fn_005ffa54(c); return true;
    case 0x5ffa5b: fn_005ffa5b(c); return true;
    case 0x5ffa5f: fn_005ffa5f(c); return true;
    case 0x5ffa67: fn_005ffa67(c); return true;
    case 0x5ffa69: fn_005ffa69(c); return true;
    case 0x5ffa75: fn_005ffa75(c); return true;
    case 0x5ffa79: fn_005ffa79(c); return true;
    case 0x5ffa85: fn_005ffa85(c); return true;
    case 0x5ffa89: fn_005ffa89(c); return true;
    case 0x5ffa92: fn_005ffa92(c); return true;
    case 0x5ffa96: fn_005ffa96(c); return true;
    case 0x5ffa9e: fn_005ffa9e(c); return true;
    case 0x5ffaac: fn_005ffaac(c); return true;
    case 0x5ffab4: fn_005ffab4(c); return true;
    case 0x5ffac2: fn_005ffac2(c); return true;
    case 0x5ffaca: fn_005ffaca(c); return true;
    case 0x5ffad6: fn_005ffad6(c); return true;
    case 0x5ffade: fn_005ffade(c); return true;
    case 0x5ffae6: fn_005ffae6(c); return true;
    case 0x5ffaee: fn_005ffaee(c); return true;
    case 0x5ffaf9: fn_005ffaf9(c); return true;
    case 0x5ffb05: fn_005ffb05(c); return true;
    case 0x5ffb0a: fn_005ffb0a(c); return true;
    case 0x5ffb11: fn_005ffb11(c); return true;
    case 0x5ffb18: fn_005ffb18(c); return true;
    case 0x5ffb1c: fn_005ffb1c(c); return true;
    case 0x5ffb25: fn_005ffb25(c); return true;
    case 0x5ffb2f: fn_005ffb2f(c); return true;
    case 0x5ffb33: fn_005ffb33(c); return true;
    case 0x5ffb3c: fn_005ffb3c(c); return true;
    case 0x5ffb3e: fn_005ffb3e(c); return true;
    case 0x5ffb52: fn_005ffb52(c); return true;
    case 0x5ffb5e: fn_005ffb5e(c); return true;
    case 0x5ffb69: fn_005ffb69(c); return true;
    case 0x5ffb81: fn_005ffb81(c); return true;
    case 0x5ffb85: fn_005ffb85(c); return true;
    case 0x5ffb91: fn_005ffb91(c); return true;
    case 0x5ffb99: fn_005ffb99(c); return true;
    case 0x5ffba4: fn_005ffba4(c); return true;
    case 0x5ffbb5: fn_005ffbb5(c); return true;
    case 0x5ffbca: fn_005ffbca(c); return true;
    case 0x5ffbd7: fn_005ffbd7(c); return true;
    case 0x5ffbde: fn_005ffbde(c); return true;
    case 0x5ffbe2: fn_005ffbe2(c); return true;
    case 0x5ffbe9: fn_005ffbe9(c); return true;
    case 0x5ffbf1: fn_005ffbf1(c); return true;
    case 0x5ffbf6: fn_005ffbf6(c); return true;
    case 0x5ffbfa: fn_005ffbfa(c); return true;
    case 0x5ffbff: fn_005ffbff(c); return true;
    case 0x5ffc06: fn_005ffc06(c); return true;
    case 0x5ffc0a: fn_005ffc0a(c); return true;
    case 0x5ffc11: fn_005ffc11(c); return true;
    case 0x5ffc19: fn_005ffc19(c); return true;
    case 0x5ffc21: fn_005ffc21(c); return true;
    case 0x5ffc29: fn_005ffc29(c); return true;
    case 0x5ffc34: fn_005ffc34(c); return true;
    case 0x5ffc40: fn_005ffc40(c); return true;
    case 0x5ffc45: fn_005ffc45(c); return true;
    case 0x5ffc4c: fn_005ffc4c(c); return true;
    case 0x5ffc53: fn_005ffc53(c); return true;
    case 0x5ffc57: fn_005ffc57(c); return true;
    case 0x5ffc60: fn_005ffc60(c); return true;
    case 0x5ffc6a: fn_005ffc6a(c); return true;
    case 0x5ffc6e: fn_005ffc6e(c); return true;
    case 0x5ffc77: fn_005ffc77(c); return true;
    case 0x5ffc79: fn_005ffc79(c); return true;
    case 0x5ffc8d: fn_005ffc8d(c); return true;
    case 0x5ffc99: fn_005ffc99(c); return true;
    case 0x5ffca4: fn_005ffca4(c); return true;
    case 0x5ffcbc: fn_005ffcbc(c); return true;
    case 0x5ffcc0: fn_005ffcc0(c); return true;
    case 0x5ffcc7: fn_005ffcc7(c); return true;
    case 0x5ffcce: fn_005ffcce(c); return true;
    case 0x5ffcd6: fn_005ffcd6(c); return true;
    case 0x5ffce7: fn_005ffce7(c); return true;
    case 0x5ffcec: fn_005ffcec(c); return true;
    case 0x5ffcf0: fn_005ffcf0(c); return true;
    case 0x5ffcfd: fn_005ffcfd(c); return true;
    case 0x5ffd20: fn_005ffd20(c); return true;
    case 0x5ffd35: fn_005ffd35(c); return true;
    case 0x5ffd3d: fn_005ffd3d(c); return true;
    case 0x5ffd41: fn_005ffd41(c); return true;
    case 0x5ffd4c: fn_005ffd4c(c); return true;
    case 0x5ffd56: fn_005ffd56(c); return true;
    case 0x5ffd5a: fn_005ffd5a(c); return true;
    case 0x5ffd62: fn_005ffd62(c); return true;
    case 0x5ffd66: fn_005ffd66(c); return true;
    case 0x5ffd72: fn_005ffd72(c); return true;
    case 0x5ffd76: fn_005ffd76(c); return true;
    case 0x5ffd8a: fn_005ffd8a(c); return true;
    case 0x5ffd9f: fn_005ffd9f(c); return true;
    case 0x5ffda5: fn_005ffda5(c); return true;
    case 0x5ffdac: fn_005ffdac(c); return true;
    case 0x5ffdb4: fn_005ffdb4(c); return true;
    case 0x5ffdbc: fn_005ffdbc(c); return true;
    case 0x5ffdc9: fn_005ffdc9(c); return true;
    case 0x5ffddc: fn_005ffddc(c); return true;
    case 0x5ffde4: fn_005ffde4(c); return true;
    case 0x5ffde8: fn_005ffde8(c); return true;
    case 0x5ffdea: fn_005ffdea(c); return true;
    case 0x5ffdfb: fn_005ffdfb(c); return true;
    case 0x5ffdff: fn_005ffdff(c); return true;
    case 0x5ffe10: fn_005ffe10(c); return true;
    case 0x5ffe17: fn_005ffe17(c); return true;
    case 0x5ffe1c: fn_005ffe1c(c); return true;
    case 0x5ffe2e: fn_005ffe2e(c); return true;
    case 0x5ffe35: fn_005ffe35(c); return true;
    case 0x5ffe3a: fn_005ffe3a(c); return true;
    case 0x5ffe4c: fn_005ffe4c(c); return true;
    case 0x5ffe53: fn_005ffe53(c); return true;
    case 0x5ffe58: fn_005ffe58(c); return true;
    case 0x5ffe5b: fn_005ffe5b(c); return true;
    case 0x5ffe6b: fn_005ffe6b(c); return true;
    case 0x5ffe7e: fn_005ffe7e(c); return true;
    case 0x5ffe85: fn_005ffe85(c); return true;
    case 0x5ffe89: fn_005ffe89(c); return true;
    case 0x5ffe8b: fn_005ffe8b(c); return true;
    case 0x5ffe9c: fn_005ffe9c(c); return true;
    case 0x5ffea2: fn_005ffea2(c); return true;
    case 0x5ffea7: fn_005ffea7(c); return true;
    case 0x5ffeab: fn_005ffeab(c); return true;
    case 0x5ffeb1: fn_005ffeb1(c); return true;
    case 0x5ffeb9: fn_005ffeb9(c); return true;
    case 0x5ffebd: fn_005ffebd(c); return true;
    case 0x5ffec4: fn_005ffec4(c); return true;
    case 0x5ffeca: fn_005ffeca(c); return true;
    case 0x5ffecd: fn_005ffecd(c); return true;
    case 0x5ffed4: fn_005ffed4(c); return true;
    case 0x5ffee7: fn_005ffee7(c); return true;
    case 0x5ffeee: fn_005ffeee(c); return true;
    case 0x5ffef2: fn_005ffef2(c); return true;
    case 0x5ffef4: fn_005ffef4(c); return true;
    case 0x5fff04: fn_005fff04(c); return true;
    case 0x5fff08: fn_005fff08(c); return true;
    case 0x5fff0f: fn_005fff0f(c); return true;
    case 0x5fff15: fn_005fff15(c); return true;
    case 0x5fff18: fn_005fff18(c); return true;
    case 0x5fff29: fn_005fff29(c); return true;
    case 0x5fff2d: fn_005fff2d(c); return true;
    case 0x5fff33: fn_005fff33(c); return true;
    case 0x5fff38: fn_005fff38(c); return true;
    case 0x5fff40: fn_005fff40(c); return true;
    case 0x5fff48: fn_005fff48(c); return true;
    case 0x5fff52: fn_005fff52(c); return true;
    case 0x5fff68: fn_005fff68(c); return true;
    case 0x5fff73: fn_005fff73(c); return true;
    case 0x5fff7e: fn_005fff7e(c); return true;
    case 0x5fff91: fn_005fff91(c); return true;
    case 0x5fff9d: fn_005fff9d(c); return true;
    case 0x5fffa1: fn_005fffa1(c); return true;
    case 0x5fffa9: fn_005fffa9(c); return true;
    case 0x5fffb9: fn_005fffb9(c); return true;
    case 0x5fffce: fn_005fffce(c); return true;
    case 0x5fffd2: fn_005fffd2(c); return true;
    case 0x5fffdd: fn_005fffdd(c); return true;
    case 0x5fffe1: fn_005fffe1(c); return true;
    case 0x5fffe9: fn_005fffe9(c); return true;
    case 0x5fffed: fn_005fffed(c); return true;
    case 0x5ffff5: fn_005ffff5(c); return true;
    default: return false;
    }
}
