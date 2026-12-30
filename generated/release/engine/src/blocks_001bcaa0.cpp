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
__attribute__((noinline)) void fn_005bcaa0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf7d8u);  /* 005bcaa0 MOV EDX,dword ptr [0xadf7d8] */
    {   /* 005bcaa6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcaa8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcaaa PUSH 0x2f */
        uint32_t v_ = 0x2fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcaac SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcaaf MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcab1 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcab5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcab6 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcabbu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcab6u; recomp_jump(c, 0x5bcabbu); return;
}
__attribute__((noinline)) void fn_005bcabb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bcabb MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bcabe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcabf MOV ECX,ESI */
    {   /* 005bcac1 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcac6u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcac1u; recomp_jump(c, 0x5bcac6u); return;
}
__attribute__((noinline)) void fn_005bcac6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeaf0u);  /* 005bcac6 MOV EDX,dword ptr [0xadeaf0] */
    {   /* 005bcacc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcace PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcad0 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcad2 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcad5 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcad7 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcadb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcadc CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcae1u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcadcu; recomp_jump(c, 0x5bcae1u); return;
}
__attribute__((noinline)) void fn_005bcae1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bcae1 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bcae4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcae5 MOV ECX,ESI */
    {   /* 005bcae7 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcaecu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcae7u; recomp_jump(c, 0x5bcaecu); return;
}
__attribute__((noinline)) void fn_005bcaec(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadedb0u);  /* 005bcaec MOV EDX,dword ptr [0xadedb0] */
    {   /* 005bcaf2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcaf4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcaf6 PUSH 0x31 */
        uint32_t v_ = 0x31u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcaf8 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcafb MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcafd MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcb01 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb02 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb07u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcb02u; recomp_jump(c, 0x5bcb07u); return;
}
__attribute__((noinline)) void fn_005bcb07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bcb07 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bcb0a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcb0b MOV ECX,ESI */
    {   /* 005bcb0d CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb12u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcb0du; recomp_jump(c, 0x5bcb12u); return;
}
__attribute__((noinline)) void fn_005bcb12(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadea60u);  /* 005bcb12 MOV EDX,dword ptr [0xadea60] */
    {   /* 005bcb18 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb1a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb1c PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb1e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcb21 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcb23 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcb27 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb28 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb2du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcb28u; recomp_jump(c, 0x5bcb2du); return;
}
__attribute__((noinline)) void fn_005bcb2d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bcb2d MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bcb30 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcb31 MOV ECX,ESI */
    {   /* 005bcb33 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb38u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcb33u; recomp_jump(c, 0x5bcb38u); return;
}
__attribute__((noinline)) void fn_005bcb38(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade918u);  /* 005bcb38 MOV EDX,dword ptr [0xade918] */
    {   /* 005bcb3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb42 PUSH 0x33 */
        uint32_t v_ = 0x33u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb44 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcb47 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcb49 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcb4d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb4e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb53u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcb4eu; recomp_jump(c, 0x5bcb53u); return;
}
__attribute__((noinline)) void fn_005bcb53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bcb53 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bcb56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcb57 MOV ECX,ESI */
    {   /* 005bcb59 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb5eu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcb59u; recomp_jump(c, 0x5bcb5eu); return;
}
__attribute__((noinline)) void fn_005bcb5e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf148u);  /* 005bcb5e MOV EDX,dword ptr [0xadf148] */
    {   /* 005bcb64 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb66 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb68 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb6a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcb6d MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcb6f MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcb73 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb74 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb79u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcb74u; recomp_jump(c, 0x5bcb79u); return;
}
__attribute__((noinline)) void fn_005bcb79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bcb79 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bcb7c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcb7d MOV ECX,ESI */
    {   /* 005bcb7f CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb84u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcb7fu; recomp_jump(c, 0x5bcb84u); return;
}
__attribute__((noinline)) void fn_005bcb84(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeda8u);  /* 005bcb84 MOV EDX,dword ptr [0xadeda8] */
    {   /* 005bcb8a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb8c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb8e PUSH 0x35 */
        uint32_t v_ = 0x35u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb90 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcb93 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcb95 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcb99 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcb9a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcb9fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcb9au; recomp_jump(c, 0x5bcb9fu); return;
}
__attribute__((noinline)) void fn_005bcb9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bcb9f MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bcba2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcba3 MOV ECX,ESI */
    {   /* 005bcba5 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcbaau);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcba5u; recomp_jump(c, 0x5bcbaau); return;
}
__attribute__((noinline)) void fn_005bcbaa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf1c8u);  /* 005bcbaa MOV EDX,dword ptr [0xadf1c8] */
    {   /* 005bcbb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbb2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbb4 PUSH 0x36 */
        uint32_t v_ = 0x36u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbb6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcbb9 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcbbb MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcbbf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbc0 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcbc5u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcbc0u; recomp_jump(c, 0x5bcbc5u); return;
}
__attribute__((noinline)) void fn_005bcbc5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bcbc5 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bcbc8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcbc9 MOV ECX,ESI */
    {   /* 005bcbcb CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcbd0u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcbcbu; recomp_jump(c, 0x5bcbd0u); return;
}
__attribute__((noinline)) void fn_005bcbd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf880u);  /* 005bcbd0 MOV EDX,dword ptr [0xadf880] */
    {   /* 005bcbd6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbd8 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcbdb MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bcbdd MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bcbe1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbe2 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcbe7u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcbe2u; recomp_jump(c, 0x5bcbe7u); return;
}
__attribute__((noinline)) void fn_005bcbe7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bcbe7 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bcbea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcbeb MOV ECX,ESI */
    {   /* 005bcbed CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcbf2u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bcbedu; recomp_jump(c, 0x5bcbf2u); return;
}
__attribute__((noinline)) void fn_005bcbf2(X86 *RECOMP_CTX c) {
    {   /* 005bcbf2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbf4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbf6 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcbf8 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[0]));  /* 005bcbfb MOV dword ptr [ESI + 0x7c],EAX */
    c->r[2] = rd32(0xadebc8u);  /* 005bcbfe MOV EDX,dword ptr [0xadebc8] */
    c->r[1] = c->r[4];  /* 005bcc04 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcc06 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcc0a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc0b CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcc10u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcc0bu; recomp_jump(c, 0x5bcc10u); return;
}
__attribute__((noinline)) void fn_005bcc10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 005bcc10 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 005bcc13 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcc14 MOV ECX,ESI */
    {   /* 005bcc16 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcc1bu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcc16u; recomp_jump(c, 0x5bcc1bu); return;
}
__attribute__((noinline)) void fn_005bcc1b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8c8u);  /* 005bcc1b MOV EDX,dword ptr [0xade8c8] */
    {   /* 005bcc21 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc23 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc25 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc27 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcc2a MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcc2c MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcc30 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc31 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcc36u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcc31u; recomp_jump(c, 0x5bcc36u); return;
}
__attribute__((noinline)) void fn_005bcc36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 005bcc36 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 005bcc39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcc3a MOV ECX,ESI */
    {   /* 005bcc3c CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcc41u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcc3cu; recomp_jump(c, 0x5bcc41u); return;
}
__attribute__((noinline)) void fn_005bcc41(X86 *RECOMP_CTX c) {
    {   /* 005bcc41 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(0xadeaf8u);  /* 005bcc43 MOV EDX,dword ptr [0xadeaf8] */
    {   /* 005bcc49 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc4b PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc4d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcc50 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcc52 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcc56 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc57 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcc5cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcc57u; recomp_jump(c, 0x5bcc5cu); return;
}
__attribute__((noinline)) void fn_005bcc5c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 005bcc5c MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 005bcc5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcc60 MOV ECX,ESI */
    {   /* 005bcc62 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcc67u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcc62u; recomp_jump(c, 0x5bcc67u); return;
}
__attribute__((noinline)) void fn_005bcc67(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf748u);  /* 005bcc67 MOV EDX,dword ptr [0xadf748] */
    {   /* 005bcc6d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc6f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc71 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc73 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcc76 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcc78 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcc7c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc7d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcc82u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcc7du; recomp_jump(c, 0x5bcc82u); return;
}
__attribute__((noinline)) void fn_005bcc82(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 005bcc82 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 005bcc85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcc86 MOV ECX,ESI */
    {   /* 005bcc88 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcc8du);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcc88u; recomp_jump(c, 0x5bcc8du); return;
}
__attribute__((noinline)) void fn_005bcc8d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade898u);  /* 005bcc8d MOV EDX,dword ptr [0xade898] */
    {   /* 005bcc93 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc95 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc97 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcc99 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcc9c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcc9e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcca2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcca3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcca8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcca3u; recomp_jump(c, 0x5bcca8u); return;
}
__attribute__((noinline)) void fn_005bcca8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x7cu));  /* 005bcca8 MOV EAX,dword ptr [ESI + 0x7c] */
    {   /* 005bccab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bccac MOV ECX,ESI */
    {   /* 005bccae CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bccb3u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bccaeu; recomp_jump(c, 0x5bccb3u); return;
}
__attribute__((noinline)) void fn_005bccb3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadece0u);  /* 005bccb3 MOV EDX,dword ptr [0xadece0] */
    {   /* 005bccb9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bccba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bccbb SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bccbe MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bccc0 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bccc4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bccc5 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcccau);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bccc5u; recomp_jump(c, 0x5bcccau); return;
}
__attribute__((noinline)) void fn_005bccca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bccca MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bcccd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bccce MOV ECX,ESI */
    {   /* 005bccd0 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bccd5u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bccd0u; recomp_jump(c, 0x5bccd5u); return;
}
__attribute__((noinline)) void fn_005bccd5(X86 *RECOMP_CTX c) {
    {   /* 005bccd5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bccd7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bccd9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bccdb SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[0]));  /* 005bccde MOV dword ptr [ESI + 0x80],EAX */
    c->r[2] = rd32(0xadea30u);  /* 005bcce4 MOV EDX,dword ptr [0xadea30] */
    c->r[1] = c->r[4];  /* 005bccea MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bccec MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bccf0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bccf1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bccf6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bccf1u; recomp_jump(c, 0x5bccf6u); return;
}
__attribute__((noinline)) void fn_005bccf6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x80u));  /* 005bccf6 MOV EAX,dword ptr [ESI + 0x80] */
    {   /* 005bccfc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bccfd MOV ECX,ESI */
    {   /* 005bccff CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcd04u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bccffu; recomp_jump(c, 0x5bcd04u); return;
}
__attribute__((noinline)) void fn_005bcd04(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf370u);  /* 005bcd04 MOV EDX,dword ptr [0xadf370] */
    {   /* 005bcd0a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd0c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd0e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd10 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcd13 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcd15 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcd19 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd1a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcd1fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcd1au; recomp_jump(c, 0x5bcd1fu); return;
}
__attribute__((noinline)) void fn_005bcd1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x80u));  /* 005bcd1f MOV EAX,dword ptr [ESI + 0x80] */
    {   /* 005bcd25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcd26 MOV ECX,ESI */
    {   /* 005bcd28 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcd2du);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcd28u; recomp_jump(c, 0x5bcd2du); return;
}
__attribute__((noinline)) void fn_005bcd2d(X86 *RECOMP_CTX c) {
    {   /* 005bcd2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd2f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd31 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd33 SUB ESP,0x8 */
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
    c->r[2] = rd32(0xadf848u);  /* 005bcd36 MOV EDX,dword ptr [0xadf848] */
    c->r[1] = c->r[4];  /* 005bcd3c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcd3e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcd42 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd43 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcd48u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcd43u; recomp_jump(c, 0x5bcd48u); return;
}
__attribute__((noinline)) void fn_005bcd48(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x80u));  /* 005bcd48 MOV EAX,dword ptr [ESI + 0x80] */
    {   /* 005bcd4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcd4f MOV ECX,ESI */
    {   /* 005bcd51 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcd56u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcd51u; recomp_jump(c, 0x5bcd56u); return;
}
__attribute__((noinline)) void fn_005bcd56(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadee20u);  /* 005bcd56 MOV EDX,dword ptr [0xadee20] */
    {   /* 005bcd5c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd5e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd60 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd62 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcd65 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcd67 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcd6b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd6c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcd71u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcd6cu; recomp_jump(c, 0x5bcd71u); return;
}
__attribute__((noinline)) void fn_005bcd71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x80u));  /* 005bcd71 MOV EAX,dword ptr [ESI + 0x80] */
    {   /* 005bcd77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcd78 MOV ECX,ESI */
    {   /* 005bcd7a CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcd7fu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcd7au; recomp_jump(c, 0x5bcd7fu); return;
}
__attribute__((noinline)) void fn_005bcd7f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8c0u);  /* 005bcd7f MOV EDX,dword ptr [0xade8c0] */
    {   /* 005bcd85 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd87 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd89 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd8b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcd8e MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcd90 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcd94 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcd95 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcd9au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcd95u; recomp_jump(c, 0x5bcd9au); return;
}
__attribute__((noinline)) void fn_005bcd9a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x80u));  /* 005bcd9a MOV EAX,dword ptr [ESI + 0x80] */
    {   /* 005bcda0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcda1 MOV ECX,ESI */
    {   /* 005bcda3 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcda8u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcda3u; recomp_jump(c, 0x5bcda8u); return;
}
__attribute__((noinline)) void fn_005bcda8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadec88u);  /* 005bcda8 MOV EDX,dword ptr [0xadec88] */
    {   /* 005bcdae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdb2 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdb4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcdb7 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcdb9 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcdbd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdbe CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcdc3u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcdbeu; recomp_jump(c, 0x5bcdc3u); return;
}
__attribute__((noinline)) void fn_005bcdc3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x80u));  /* 005bcdc3 MOV EAX,dword ptr [ESI + 0x80] */
    {   /* 005bcdc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcdca MOV ECX,ESI */
    {   /* 005bcdcc CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcdd1u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcdccu; recomp_jump(c, 0x5bcdd1u); return;
}
__attribute__((noinline)) void fn_005bcdd1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf020u);  /* 005bcdd1 MOV EDX,dword ptr [0xadf020] */
    {   /* 005bcdd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdd8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdd9 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcddc MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bcdde MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bcde2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcde3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcde8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcde3u; recomp_jump(c, 0x5bcde8u); return;
}
__attribute__((noinline)) void fn_005bcde8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bcde8 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bcdeb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcdec MOV ECX,ESI */
    {   /* 005bcdee CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcdf3u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bcdeeu; recomp_jump(c, 0x5bcdf3u); return;
}
__attribute__((noinline)) void fn_005bcdf3(X86 *RECOMP_CTX c) {
    {   /* 005bcdf3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdf5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdf7 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcdf9 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[0]));  /* 005bcdfc MOV dword ptr [ESI + 0x84],EAX */
    c->r[2] = rd32(0xadecf0u);  /* 005bce02 MOV EDX,dword ptr [0xadecf0] */
    c->r[1] = c->r[4];  /* 005bce08 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bce0a MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bce0e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce0f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bce14u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bce0fu; recomp_jump(c, 0x5bce14u); return;
}
__attribute__((noinline)) void fn_005bce14(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005bce14 MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 005bce1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bce1b MOV ECX,ESI */
    {   /* 005bce1d CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bce22u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bce1du; recomp_jump(c, 0x5bce22u); return;
}
__attribute__((noinline)) void fn_005bce22(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf538u);  /* 005bce22 MOV EDX,dword ptr [0xadf538] */
    {   /* 005bce28 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce2a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce2c PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce2e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bce31 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bce33 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bce37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce38 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bce3du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bce38u; recomp_jump(c, 0x5bce3du); return;
}
__attribute__((noinline)) void fn_005bce3d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005bce3d MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 005bce43 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bce44 MOV ECX,ESI */
    {   /* 005bce46 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bce4bu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bce46u; recomp_jump(c, 0x5bce4bu); return;
}
__attribute__((noinline)) void fn_005bce4b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf828u);  /* 005bce4b MOV EDX,dword ptr [0xadf828] */
    {   /* 005bce51 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce53 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce55 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce57 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bce5a MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bce5c MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bce60 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce61 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bce66u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bce61u; recomp_jump(c, 0x5bce66u); return;
}
__attribute__((noinline)) void fn_005bce66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005bce66 MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 005bce6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bce6d MOV ECX,ESI */
    {   /* 005bce6f CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bce74u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bce6fu; recomp_jump(c, 0x5bce74u); return;
}
__attribute__((noinline)) void fn_005bce74(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadebd0u);  /* 005bce74 MOV EDX,dword ptr [0xadebd0] */
    {   /* 005bce7a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce7e PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce80 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bce83 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bce85 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bce89 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bce8a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bce8fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bce8au; recomp_jump(c, 0x5bce8fu); return;
}
__attribute__((noinline)) void fn_005bce8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005bce8f MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 005bce95 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bce96 MOV ECX,ESI */
    {   /* 005bce98 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bce9du);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bce98u; recomp_jump(c, 0x5bce9du); return;
}
__attribute__((noinline)) void fn_005bce9d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf9a0u);  /* 005bce9d MOV EDX,dword ptr [0xadf9a0] */
    {   /* 005bcea3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcea5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcea7 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcea9 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bceac MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bceae MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bceb2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bceb3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bceb8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bceb3u; recomp_jump(c, 0x5bceb8u); return;
}
__attribute__((noinline)) void fn_005bceb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005bceb8 MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 005bcebe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcebf MOV ECX,ESI */
    {   /* 005bcec1 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcec6u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcec1u; recomp_jump(c, 0x5bcec6u); return;
}
__attribute__((noinline)) void fn_005bcec6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadecb0u);  /* 005bcec6 MOV EDX,dword ptr [0xadecb0] */
    {   /* 005bcecc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcece PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bced0 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bced2 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bced5 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bced7 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcedb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcedc CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcee1u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcedcu; recomp_jump(c, 0x5bcee1u); return;
}
__attribute__((noinline)) void fn_005bcee1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005bcee1 MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 005bcee7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcee8 MOV ECX,ESI */
    {   /* 005bceea CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bceefu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bceeau; recomp_jump(c, 0x5bceefu); return;
}
__attribute__((noinline)) void fn_005bceef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade978u);  /* 005bceef MOV EDX,dword ptr [0xade978] */
    {   /* 005bcef5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcef6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcef7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcefa MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bcefc MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bcf00 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf01 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcf06u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcf01u; recomp_jump(c, 0x5bcf06u); return;
}
__attribute__((noinline)) void fn_005bcf06(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bcf06 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bcf09 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcf0a MOV ECX,ESI */
    {   /* 005bcf0c CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcf11u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bcf0cu; recomp_jump(c, 0x5bcf11u); return;
}
__attribute__((noinline)) void fn_005bcf11(X86 *RECOMP_CTX c) {
    {   /* 005bcf11 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf13 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf15 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf17 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[0]));  /* 005bcf1a MOV dword ptr [ESI + 0x88],EAX */
    c->r[2] = rd32(0xadf358u);  /* 005bcf20 MOV EDX,dword ptr [0xadf358] */
    c->r[1] = c->r[4];  /* 005bcf26 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcf28 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcf2c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf2d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcf32u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcf2du; recomp_jump(c, 0x5bcf32u); return;
}
__attribute__((noinline)) void fn_005bcf32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x88u));  /* 005bcf32 MOV EAX,dword ptr [ESI + 0x88] */
    {   /* 005bcf38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcf39 MOV ECX,ESI */
    {   /* 005bcf3b CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcf40u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcf3bu; recomp_jump(c, 0x5bcf40u); return;
}
__attribute__((noinline)) void fn_005bcf40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf018u);  /* 005bcf40 MOV EDX,dword ptr [0xadf018] */
    {   /* 005bcf46 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf48 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf4a PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf4c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcf4f MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcf51 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcf55 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf56 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcf5bu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcf56u; recomp_jump(c, 0x5bcf5bu); return;
}
__attribute__((noinline)) void fn_005bcf5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x88u));  /* 005bcf5b MOV EAX,dword ptr [ESI + 0x88] */
    {   /* 005bcf61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcf62 MOV ECX,ESI */
    {   /* 005bcf64 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcf69u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcf64u; recomp_jump(c, 0x5bcf69u); return;
}
__attribute__((noinline)) void fn_005bcf69(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadef70u);  /* 005bcf69 MOV EDX,dword ptr [0xadef70] */
    {   /* 005bcf6f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf71 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf73 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf75 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcf78 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcf7a MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcf7e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf7f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcf84u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcf7fu; recomp_jump(c, 0x5bcf84u); return;
}
__attribute__((noinline)) void fn_005bcf84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x88u));  /* 005bcf84 MOV EAX,dword ptr [ESI + 0x88] */
    {   /* 005bcf8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcf8b MOV ECX,ESI */
    {   /* 005bcf8d CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcf92u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcf8du; recomp_jump(c, 0x5bcf92u); return;
}
__attribute__((noinline)) void fn_005bcf92(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade958u);  /* 005bcf92 MOV EDX,dword ptr [0xade958] */
    {   /* 005bcf98 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf9a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf9c PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcf9e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcfa1 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcfa3 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcfa7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcfa8 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcfadu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcfa8u; recomp_jump(c, 0x5bcfadu); return;
}
__attribute__((noinline)) void fn_005bcfad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x88u));  /* 005bcfad MOV EAX,dword ptr [ESI + 0x88] */
    {   /* 005bcfb3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcfb4 MOV ECX,ESI */
    {   /* 005bcfb6 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcfbbu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcfb6u; recomp_jump(c, 0x5bcfbbu); return;
}
__attribute__((noinline)) void fn_005bcfbb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf318u);  /* 005bcfbb MOV EDX,dword ptr [0xadf318] */
    {   /* 005bcfc1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcfc3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcfc5 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcfc7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcfca MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcfcc MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcfd0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcfd1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcfd6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcfd1u; recomp_jump(c, 0x5bcfd6u); return;
}
__attribute__((noinline)) void fn_005bcfd6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x88u));  /* 005bcfd6 MOV EAX,dword ptr [ESI + 0x88] */
    {   /* 005bcfdc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bcfdd MOV ECX,ESI */
    {   /* 005bcfdf CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcfe4u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bcfdfu; recomp_jump(c, 0x5bcfe4u); return;
}
__attribute__((noinline)) void fn_005bcfe4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf4e0u);  /* 005bcfe4 MOV EDX,dword ptr [0xadf4e0] */
    {   /* 005bcfea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcfec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcfee PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcff0 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bcff3 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bcff5 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bcff9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bcffa CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bcfffu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bcffau; recomp_jump(c, 0x5bcfffu); return;
}
__attribute__((noinline)) void fn_005bcfff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x88u));  /* 005bcfff MOV EAX,dword ptr [ESI + 0x88] */
    {   /* 005bd005 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd006 MOV ECX,ESI */
    {   /* 005bd008 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd00du);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bd008u; recomp_jump(c, 0x5bd00du); return;
}
__attribute__((noinline)) void fn_005bd00d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf6b8u);  /* 005bd00d MOV EDX,dword ptr [0xadf6b8] */
    {   /* 005bd013 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd015 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd017 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd019 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd01c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd01e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd022 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd023 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd028u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd023u; recomp_jump(c, 0x5bd028u); return;
}
__attribute__((noinline)) void fn_005bd028(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x88u));  /* 005bd028 MOV EAX,dword ptr [ESI + 0x88] */
    {   /* 005bd02e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd02f MOV ECX,ESI */
    {   /* 005bd031 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd036u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bd031u; recomp_jump(c, 0x5bd036u); return;
}
__attribute__((noinline)) void fn_005bd036(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadec60u);  /* 005bd036 MOV EDX,dword ptr [0xadec60] */
    {   /* 005bd03c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd03d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd03e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd041 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd043 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd047 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd048 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd04du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd048u; recomp_jump(c, 0x5bd04du); return;
}
__attribute__((noinline)) void fn_005bd04d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bd04d MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bd050 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd051 MOV ECX,ESI */
    {   /* 005bd053 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd058u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bd053u; recomp_jump(c, 0x5bd058u); return;
}
__attribute__((noinline)) void fn_005bd058(X86 *RECOMP_CTX c) {
    {   /* 005bd058 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd05a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd05c PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd05e SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[0]));  /* 005bd061 MOV dword ptr [ESI + 0x8c],EAX */
    c->r[2] = rd32(0xadea00u);  /* 005bd067 MOV EDX,dword ptr [0xadea00] */
    c->r[1] = c->r[4];  /* 005bd06d MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd06f MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd073 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd074 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd079u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd074u; recomp_jump(c, 0x5bd079u); return;
}
__attribute__((noinline)) void fn_005bd079(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8cu));  /* 005bd079 MOV EAX,dword ptr [ESI + 0x8c] */
    {   /* 005bd07f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd080 MOV ECX,ESI */
    {   /* 005bd082 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd087u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bd082u; recomp_jump(c, 0x5bd087u); return;
}
__attribute__((noinline)) void fn_005bd087(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf768u);  /* 005bd087 MOV EDX,dword ptr [0xadf768] */
    {   /* 005bd08d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd08f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd091 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd093 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd096 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd098 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd09c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd09d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd0a2u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd09du; recomp_jump(c, 0x5bd0a2u); return;
}
__attribute__((noinline)) void fn_005bd0a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8cu));  /* 005bd0a2 MOV EAX,dword ptr [ESI + 0x8c] */
    {   /* 005bd0a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd0a9 MOV ECX,ESI */
    {   /* 005bd0ab CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd0b0u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bd0abu; recomp_jump(c, 0x5bd0b0u); return;
}
__attribute__((noinline)) void fn_005bd0b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf5c8u);  /* 005bd0b0 MOV EDX,dword ptr [0xadf5c8] */
    {   /* 005bd0b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0b8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0ba PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0bc SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd0bf MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd0c1 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd0c5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0c6 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd0cbu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd0c6u; recomp_jump(c, 0x5bd0cbu); return;
}
__attribute__((noinline)) void fn_005bd0cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8cu));  /* 005bd0cb MOV EAX,dword ptr [ESI + 0x8c] */
    {   /* 005bd0d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd0d2 MOV ECX,ESI */
    {   /* 005bd0d4 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd0d9u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bd0d4u; recomp_jump(c, 0x5bd0d9u); return;
}
__attribute__((noinline)) void fn_005bd0d9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf338u);  /* 005bd0d9 MOV EDX,dword ptr [0xadf338] */
    {   /* 005bd0df PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0e0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0e1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd0e4 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd0e6 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd0ea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0eb CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd0f0u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd0ebu; recomp_jump(c, 0x5bd0f0u); return;
}
__attribute__((noinline)) void fn_005bd0f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bd0f0 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bd0f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd0f4 MOV ECX,ESI */
    {   /* 005bd0f6 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd0fbu);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bd0f6u; recomp_jump(c, 0x5bd0fbu); return;
}
__attribute__((noinline)) void fn_005bd0fb(X86 *RECOMP_CTX c) {
    {   /* 005bd0fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0fd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd0ff PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd101 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[0]));  /* 005bd104 MOV dword ptr [ESI + 0x90],EAX */
    c->r[2] = rd32(0xadf210u);  /* 005bd10a MOV EDX,dword ptr [0xadf210] */
    c->r[1] = c->r[4];  /* 005bd110 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd112 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd116 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd117 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd11cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd117u; recomp_jump(c, 0x5bd11cu); return;
}
__attribute__((noinline)) void fn_005bd11c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 005bd11c MOV EAX,dword ptr [ESI + 0x90] */
    {   /* 005bd122 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd123 MOV ECX,ESI */
    {   /* 005bd125 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd12au);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bd125u; recomp_jump(c, 0x5bd12au); return;
}
__attribute__((noinline)) void fn_005bd12a(X86 *RECOMP_CTX c) {
    {   /* 005bd12a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd12c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd12e PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(0xadec18u);  /* 005bd130 MOV EDX,dword ptr [0xadec18] */
    {   /* 005bd136 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd139 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd13b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd13f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd140 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd145u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd140u; recomp_jump(c, 0x5bd145u); return;
}
__attribute__((noinline)) void fn_005bd145(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 005bd145 MOV EAX,dword ptr [ESI + 0x90] */
    {   /* 005bd14b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd14c MOV ECX,ESI */
    {   /* 005bd14e CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd153u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bd14eu; recomp_jump(c, 0x5bd153u); return;
}
__attribute__((noinline)) void fn_005bd153(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005bd153 MOV EDX,dword ptr [0xadf550] */
    {   /* 005bd159 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd15e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd161 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bd163 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bd167 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd168 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd16du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd168u; recomp_jump(c, 0x5bd16du); return;
}
__attribute__((noinline)) void fn_005bd16d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd16d MOV ECX,ESI */
    {   /* 005bd16f CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd174u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bd16fu; recomp_jump(c, 0x5bd174u); return;
}
__attribute__((noinline)) void fn_005bd174(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd174 MOV ECX,EAX */
    {   /* 005bd176 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd17bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd176u; recomp_jump(c, 0x5bd17bu); return;
}
__attribute__((noinline)) void fn_005bd17b(X86 *RECOMP_CTX c) {
    {   /* 005bd17b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005bd17c MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005bd180 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bd183 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd188 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd18du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bd188u; recomp_jump(c, 0x5bd18du); return;
}
__attribute__((noinline)) void fn_005bd18d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005bd18d MOV EAX,dword ptr [0xadf550] */
    {   /* 005bd192 PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd197 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd19a MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bd19c MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bd1a0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd1a1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd1a6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd1a1u; recomp_jump(c, 0x5bd1a6u); return;
}
__attribute__((noinline)) void fn_005bd1a6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd1a6 MOV ECX,ESI */
    {   /* 005bd1a8 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd1adu);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bd1a8u; recomp_jump(c, 0x5bd1adu); return;
}
__attribute__((noinline)) void fn_005bd1ad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd1ad MOV ECX,EAX */
    {   /* 005bd1af CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd1b4u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd1afu; recomp_jump(c, 0x5bd1b4u); return;
}
__attribute__((noinline)) void fn_005bd1b4(X86 *RECOMP_CTX c) {
    {   /* 005bd1b4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005bd1b5 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005bd1b9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bd1bc PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd1c1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd1c6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bd1c1u; recomp_jump(c, 0x5bd1c6u); return;
}
__attribute__((noinline)) void fn_005bd1c6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xabf940u)) & 0xffu);  /* 005bd1c6 MOV AL,byte ptr [0xabf940] */
    {   /* 005bd1cb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bd1cdu; recomp_jump(c, 0x5bd217u); return; }  /* 005bd1cd JNE 0x5bd217 */
    c->eip = 0x5bd1cdu; recomp_jump(c, 0x5bd1cfu); return;
}
__attribute__((noinline)) void fn_005bd1cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bd1cf MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bd1d5 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd1dau);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5bd1d5u; recomp_jump(c, 0x5bd1dau); return;
}
__attribute__((noinline)) void fn_005bd1da(X86 *RECOMP_CTX c) {
    {   /* 005bd1da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd1db PUSH 0xae3390 */
        uint32_t v_ = 0xae3390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd1e0 CALL 0x963037 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd1e5u);
        recomp_call(c, 0x963037u);
    }
    c->eip = 0x5bd1e0u; recomp_jump(c, 0x5bd1e5u); return;
}
__attribute__((noinline)) void fn_005bd1e5(X86 *RECOMP_CTX c) {
    {   /* 005bd1e5 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bd1e8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bd1eau; recomp_jump(c, 0x5bd217u); return; }  /* 005bd1ea JE 0x5bd217 */
    c->eip = 0x5bd1eau; recomp_jump(c, 0x5bd1ecu); return;
}
__attribute__((noinline)) void fn_005bd1ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bd1ec MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bd1f2 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd1f7u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5bd1f2u; recomp_jump(c, 0x5bd1f7u); return;
}
__attribute__((noinline)) void fn_005bd1f7(X86 *RECOMP_CTX c) {
    {   /* 005bd1f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd1f8 PUSH 0xa29b18 */
        uint32_t v_ = 0xa29b18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd1fd CALL 0x963037 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd202u);
        recomp_call(c, 0x963037u);
    }
    c->eip = 0x5bd1fdu; recomp_jump(c, 0x5bd202u); return;
}
__attribute__((noinline)) void fn_005bd202(X86 *RECOMP_CTX c) {
    {   /* 005bd202 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bd205 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bd207u; recomp_jump(c, 0x5bd217u); return; }  /* 005bd207 JE 0x5bd217 */
    c->eip = 0x5bd207u; recomp_jump(c, 0x5bd209u); return;
}
__attribute__((noinline)) void fn_005bd209(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bd209 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bd20f CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd214u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5bd20fu; recomp_jump(c, 0x5bd214u); return;
}
__attribute__((noinline)) void fn_005bd214(X86 *RECOMP_CTX c) {
    {   /* 005bd214 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5bd215u; recomp_jump(c, 0x5bd238u); return;  /* 005bd215 JMP 0x5bd238 */
}
__attribute__((noinline)) void fn_005bd217(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bd217 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bd21d CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd222u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5bd21du; recomp_jump(c, 0x5bd222u); return;
}
__attribute__((noinline)) void fn_005bd222(X86 *RECOMP_CTX c) {
    c->r[2] = 0xae3390u;  /* 005bd222 MOV EDX,0xae3390 */
    c->eip = 0x5bd222u; recomp_jump(c, 0x5bd227u); return;
}
__attribute__((noinline)) void fn_005bd227(X86 *RECOMP_CTX c) {
L_005bd227: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 005bd227 MOV CL,byte ptr [EAX] */
    {   /* 005bd229 INC EAX */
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
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[1]));  /* 005bd22a MOV byte ptr [EDX],CL */
    {   /* 005bd22c INC EDX */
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
    {   /* 005bd22d TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005bd227u); }  /* 005bd22f JNE 0x5bd227 */
    c->eip = 0x5bd22fu; recomp_jump(c, 0x5bd231u); return;
}
__attribute__((noinline)) void fn_005bd231(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf288u);  /* 005bd231 MOV ECX,dword ptr [0xadf288] */
    {   /* 005bd237 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5bd237u; recomp_jump(c, 0x5bd238u); return;
}
__attribute__((noinline)) void fn_005bd238(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bd238 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bd23b PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd240 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd245u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bd240u; recomp_jump(c, 0x5bd245u); return;
}
__attribute__((noinline)) void fn_005bd245(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bd245 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bd248 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd24d PUSH 0xff0 */
        uint32_t v_ = 0xff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd252 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd257u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bd252u; recomp_jump(c, 0x5bd257u); return;
}
__attribute__((noinline)) void fn_005bd257(X86 *RECOMP_CTX c) {
    {   /* 005bd257 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd259 MOV ECX,ESI */
    {   /* 005bd25b CALL 0x5b9310 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd260u);
        recomp_call(c, 0x5b9310u);
    }
    c->eip = 0x5bd25bu; recomp_jump(c, 0x5bd260u); return;
}
__attribute__((noinline)) void fn_005bd260(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xabf940u)) & 0xffu);  /* 005bd260 MOV AL,byte ptr [0xabf940] */
    {   /* 005bd265 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bd267u; recomp_jump(c, 0x5bd27cu); return; }  /* 005bd267 JE 0x5bd27c */
    c->eip = 0x5bd267u; recomp_jump(c, 0x5bd269u); return;
}
__attribute__((noinline)) void fn_005bd269(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd269 MOV ECX,ESI */
    {   /* 005bd26b CALL 0x5b8ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd270u);
        recomp_call(c, 0x5b8ec0u);
    }
    c->eip = 0x5bd26bu; recomp_jump(c, 0x5bd270u); return;
}
__attribute__((noinline)) void fn_005bd270(X86 *RECOMP_CTX c) {
    wr8(0xabf940u, (uint8_t)(0x0u));  /* 005bd270 MOV byte ptr [0xabf940],0x0 */
    c->eip = 0x5bd277u; recomp_jump(c, 0x5bd4a2u); return;  /* 005bd277 JMP 0x5bd4a2 */
}
__attribute__((noinline)) void fn_005bd27c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x1c8u));  /* 005bd27c MOV ECX,dword ptr [EBX + 0x1c8] */
    {   /* 005bd282 CALL 0x515400 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd287u);
        recomp_call(c, 0x515400u);
    }
    c->eip = 0x5bd282u; recomp_jump(c, 0x5bd287u); return;
}
__attribute__((noinline)) void fn_005bd287(X86 *RECOMP_CTX c) {
    {   /* 005bd287 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xadf280u);  /* 005bd289 MOV EDX,dword ptr [0xadf280] */
    if (!c->eflags_zf) { c->eip = 0x5bd28fu; recomp_jump(c, 0x5bd333u); return; }  /* 005bd28f JNE 0x5bd333 */
    c->eip = 0x5bd28fu; recomp_jump(c, 0x5bd295u); return;
}
__attribute__((noinline)) void fn_005bd295(X86 *RECOMP_CTX c) {
    {   /* 005bd295 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd29a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd29d MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bd29f MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bd2a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd2a4 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd2a9u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd2a4u; recomp_jump(c, 0x5bd2a9u); return;
}
__attribute__((noinline)) void fn_005bd2a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd2a9 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd2ae SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd2b1 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd2b3 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd2b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x16u));  /* 005bd2b8 MOV dword ptr [ESP + 0x44],0x16 */
    {   /* 005bd2c0 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd2c5u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd2c0u; recomp_jump(c, 0x5bd2c5u); return;
}
__attribute__((noinline)) void fn_005bd2c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd2c5 MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 005bd2c7 MOV dword ptr [ESP + 0x40],EDI */
    {   /* 005bd2cb CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd2d0u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd2cbu; recomp_jump(c, 0x5bd2d0u); return;
}
__attribute__((noinline)) void fn_005bd2d0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd2d0 MOV ECX,EAX */
    {   /* 005bd2d2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd2d7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd2d2u; recomp_jump(c, 0x5bd2d7u); return;
}
__attribute__((noinline)) void fn_005bd2d7(X86 *RECOMP_CTX c) {
    {   /* 005bd2d7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd2dcu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bd2d7u; recomp_jump(c, 0x5bd2dcu); return;
}
__attribute__((noinline)) void fn_005bd2dc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf280u);  /* 005bd2dc MOV EDX,dword ptr [0xadf280] */
    c->r[0] = (c->r[6] + c->r[0] * 8u + 0x930u);  /* 005bd2e2 LEA EAX,dword ptr [ESI + EAX*0x8 + 0x930] */
    c->r[0] = rd32(c->r[0]);  /* 005bd2e9 MOV EAX,dword ptr [EAX] */
    {   /* 005bd2eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd2ec PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd2f1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd2f4 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd2f6 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd2fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd2fb CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd300u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd2fbu; recomp_jump(c, 0x5bd300u); return;
}
__attribute__((noinline)) void fn_005bd300(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd300 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd305 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd308 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd30a MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd30e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x17u));  /* 005bd30f MOV dword ptr [ESP + 0x48],0x17 */
    {   /* 005bd317 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd31cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd317u; recomp_jump(c, 0x5bd31cu); return;
}
__attribute__((noinline)) void fn_005bd31c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd31c MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 005bd31e MOV dword ptr [ESP + 0x44],EDI */
    {   /* 005bd322 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd327u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd322u; recomp_jump(c, 0x5bd327u); return;
}
__attribute__((noinline)) void fn_005bd327(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd327 MOV ECX,EAX */
    {   /* 005bd329 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd32eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bd329u; recomp_jump(c, 0x5bd32eu); return;
}
__attribute__((noinline)) void fn_005bd32e(X86 *RECOMP_CTX c) {
    c->eip = 0x5bd32eu; recomp_jump(c, 0x5bd4a2u); return;  /* 005bd32e JMP 0x5bd4a2 */
}
__attribute__((noinline)) void fn_005bd333(X86 *RECOMP_CTX c) {
    {   /* 005bd333 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd335 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd33a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd33d MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd33f MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd343 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd344 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd349u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd344u; recomp_jump(c, 0x5bd349u); return;
}
__attribute__((noinline)) void fn_005bd349(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd349 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd34e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd351 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd353 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd357 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x18u));  /* 005bd358 MOV dword ptr [ESP + 0x48],0x18 */
    {   /* 005bd360 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd365u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd360u; recomp_jump(c, 0x5bd365u); return;
}
__attribute__((noinline)) void fn_005bd365(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd365 MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 005bd367 MOV dword ptr [ESP + 0x44],EDI */
    {   /* 005bd36b CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd370u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd36bu; recomp_jump(c, 0x5bd370u); return;
}
__attribute__((noinline)) void fn_005bd370(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd370 MOV ECX,EAX */
    {   /* 005bd372 CALL 0x56c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd377u);
        recomp_call(c, 0x56c220u);
    }
    c->eip = 0x5bd372u; recomp_jump(c, 0x5bd377u); return;
}
__attribute__((noinline)) void fn_005bd377(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf280u);  /* 005bd377 MOV EDX,dword ptr [0xadf280] */
    {   /* 005bd37d PUSH 0x9f23b8 */
        uint32_t v_ = 0x9f23b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd382 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd387 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd38a MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd38c MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd390 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd391 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd396u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd391u; recomp_jump(c, 0x5bd396u); return;
}
__attribute__((noinline)) void fn_005bd396(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd396 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd39b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd39e MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd3a0 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd3a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x19u));  /* 005bd3a5 MOV dword ptr [ESP + 0x48],0x19 */
    {   /* 005bd3ad CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd3b2u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd3adu; recomp_jump(c, 0x5bd3b2u); return;
}
__attribute__((noinline)) void fn_005bd3b2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd3b2 MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 005bd3b4 MOV dword ptr [ESP + 0x44],EDI */
    {   /* 005bd3b8 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd3bdu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd3b8u; recomp_jump(c, 0x5bd3bdu); return;
}
__attribute__((noinline)) void fn_005bd3bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd3bd MOV ECX,EAX */
    {   /* 005bd3bf CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd3c4u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bd3bfu; recomp_jump(c, 0x5bd3c4u); return;
}
__attribute__((noinline)) void fn_005bd3c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade9a8u);  /* 005bd3c4 MOV EDX,dword ptr [0xade9a8] */
    {   /* 005bd3ca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd3cc PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd3d1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd3d4 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd3d6 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd3da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd3db CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd3e0u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd3dbu; recomp_jump(c, 0x5bd3e0u); return;
}
__attribute__((noinline)) void fn_005bd3e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd3e0 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd3e5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd3e8 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd3ea MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd3ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1au));  /* 005bd3ef MOV dword ptr [ESP + 0x48],0x1a */
    {   /* 005bd3f7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd3fcu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd3f7u; recomp_jump(c, 0x5bd3fcu); return;
}
__attribute__((noinline)) void fn_005bd3fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd3fc MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 005bd3fe MOV dword ptr [ESP + 0x44],EDI */
    {   /* 005bd402 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd407u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd402u; recomp_jump(c, 0x5bd407u); return;
}
__attribute__((noinline)) void fn_005bd407(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd407 MOV ECX,EAX */
    {   /* 005bd409 CALL 0x56c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd40eu);
        recomp_call(c, 0x56c220u);
    }
    c->eip = 0x5bd409u; recomp_jump(c, 0x5bd40eu); return;
}
__attribute__((noinline)) void fn_005bd40e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf3d0u);  /* 005bd40e MOV EDX,dword ptr [0xadf3d0] */
    {   /* 005bd414 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd416 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd41b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd41e MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd420 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd424 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd425 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd42au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd425u; recomp_jump(c, 0x5bd42au); return;
}
__attribute__((noinline)) void fn_005bd42a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd42a MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd42f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd432 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd434 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd438 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1bu));  /* 005bd439 MOV dword ptr [ESP + 0x48],0x1b */
    {   /* 005bd441 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd446u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd441u; recomp_jump(c, 0x5bd446u); return;
}
__attribute__((noinline)) void fn_005bd446(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd446 MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 005bd448 MOV dword ptr [ESP + 0x44],EDI */
    {   /* 005bd44c CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd451u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd44cu; recomp_jump(c, 0x5bd451u); return;
}
__attribute__((noinline)) void fn_005bd451(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd451 MOV ECX,EAX */
    {   /* 005bd453 CALL 0x56c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd458u);
        recomp_call(c, 0x56c220u);
    }
    c->eip = 0x5bd453u; recomp_jump(c, 0x5bd458u); return;
}
__attribute__((noinline)) void fn_005bd458(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf6c8u);  /* 005bd458 MOV EDX,dword ptr [0xadf6c8] */
    {   /* 005bd45e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd460 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd465 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd468 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd46a MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd46e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd46f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd474u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd46fu; recomp_jump(c, 0x5bd474u); return;
}
__attribute__((noinline)) void fn_005bd474(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd474 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd479 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd47c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd47e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd482 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1cu));  /* 005bd483 MOV dword ptr [ESP + 0x48],0x1c */
    {   /* 005bd48b CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd490u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd48bu; recomp_jump(c, 0x5bd490u); return;
}
__attribute__((noinline)) void fn_005bd490(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd490 MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 005bd492 MOV dword ptr [ESP + 0x44],EDI */
    {   /* 005bd496 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd49bu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd496u; recomp_jump(c, 0x5bd49bu); return;
}
__attribute__((noinline)) void fn_005bd49b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd49b MOV ECX,EAX */
    {   /* 005bd49d CALL 0x56c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd4a2u);
        recomp_call(c, 0x56c220u);
    }
    c->eip = 0x5bd49du; recomp_jump(c, 0x5bd4a2u); return;
}
__attribute__((noinline)) void fn_005bd4a2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf280u);  /* 005bd4a2 MOV EDX,dword ptr [0xadf280] */
    {   /* 005bd4a8 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd4ad SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd4b0 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bd4b2 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bd4b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd4b7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd4bcu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd4b7u; recomp_jump(c, 0x5bd4bcu); return;
}
__attribute__((noinline)) void fn_005bd4bc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd4bc MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd4c1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd4c4 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd4c6 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd4ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x1du));  /* 005bd4cb MOV dword ptr [ESP + 0x44],0x1d */
    {   /* 005bd4d3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd4d8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd4d3u; recomp_jump(c, 0x5bd4d8u); return;
}
__attribute__((noinline)) void fn_005bd4d8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd4d8 MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 005bd4da MOV dword ptr [ESP + 0x40],EDI */
    {   /* 005bd4de CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd4e3u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd4deu; recomp_jump(c, 0x5bd4e3u); return;
}
__attribute__((noinline)) void fn_005bd4e3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd4e3 MOV ECX,EAX */
    {   /* 005bd4e5 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd4eau);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd4e5u; recomp_jump(c, 0x5bd4eau); return;
}
__attribute__((noinline)) void fn_005bd4ea(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 005bd4ea FLD float ptr [0x9f5b50] */
    {   /* 005bd4f0 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bd4f2 FNSTSW AX */
    {   /* 005bd4f4 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bd4f7u; recomp_jump(c, 0x5bd69bu); return; }  /* 005bd4f7 JP 0x5bd69b */
    c->eip = 0x5bd4f7u; recomp_jump(c, 0x5bd4fdu); return;
}
__attribute__((noinline)) void fn_005bd4fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade9a8u);  /* 005bd4fd MOV EDX,dword ptr [0xade9a8] */
    {   /* 005bd503 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd508 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd50b MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bd50d MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bd511 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd512 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd517u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd512u; recomp_jump(c, 0x5bd517u); return;
}
__attribute__((noinline)) void fn_005bd517(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd517 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd51c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd51f MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd521 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd525 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x1eu));  /* 005bd526 MOV dword ptr [ESP + 0x44],0x1e */
    {   /* 005bd52e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd533u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd52eu; recomp_jump(c, 0x5bd533u); return;
}
__attribute__((noinline)) void fn_005bd533(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd533 MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 005bd535 MOV dword ptr [ESP + 0x40],EDI */
    {   /* 005bd539 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd53eu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd539u; recomp_jump(c, 0x5bd53eu); return;
}
__attribute__((noinline)) void fn_005bd53e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd53e MOV ECX,EAX */
    {   /* 005bd540 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd545u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd540u; recomp_jump(c, 0x5bd545u); return;
}
__attribute__((noinline)) void fn_005bd545(X86 *RECOMP_CTX c) {
    {   /* 005bd545 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(0xadf3d0u);  /* 005bd549 MOV EDX,dword ptr [0xadf3d0] */
    {   /* 005bd54f PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd554 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd557 MOV ECX,ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 005bd559 MOV dword ptr [ESP + 0x20],ESP */
    {   /* 005bd55d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd55e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd563u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd55eu; recomp_jump(c, 0x5bd563u); return;
}
__attribute__((noinline)) void fn_005bd563(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd563 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd568 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd56b MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bd56d MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bd571 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x1fu));  /* 005bd572 MOV dword ptr [ESP + 0x44],0x1f */
    {   /* 005bd57a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd57fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd57au; recomp_jump(c, 0x5bd57fu); return;
}
__attribute__((noinline)) void fn_005bd57f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd57f MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 005bd581 MOV dword ptr [ESP + 0x40],EDI */
    {   /* 005bd585 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd58au);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd585u; recomp_jump(c, 0x5bd58au); return;
}
__attribute__((noinline)) void fn_005bd58a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd58a MOV ECX,EAX */
    {   /* 005bd58c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd591u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd58cu; recomp_jump(c, 0x5bd591u); return;
}
__attribute__((noinline)) void fn_005bd591(X86 *RECOMP_CTX c) {
    {   /* 005bd591 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(0xadf6c8u);  /* 005bd595 MOV EDX,dword ptr [0xadf6c8] */
    {   /* 005bd59b PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd5a0 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd5a3 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bd5a5 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bd5a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd5aa CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd5afu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd5aau; recomp_jump(c, 0x5bd5afu); return;
}
__attribute__((noinline)) void fn_005bd5af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd5af MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd5b4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd5b7 MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005bd5b9 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005bd5bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x20u));  /* 005bd5be MOV dword ptr [ESP + 0x44],0x20 */
    {   /* 005bd5c6 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd5cbu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd5c6u; recomp_jump(c, 0x5bd5cbu); return;
}
__attribute__((noinline)) void fn_005bd5cb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd5cb MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 005bd5cd MOV dword ptr [ESP + 0x40],EDI */
    {   /* 005bd5d1 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd5d6u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd5d1u; recomp_jump(c, 0x5bd5d6u); return;
}
__attribute__((noinline)) void fn_005bd5d6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bd5d6 MOV ECX,EAX */
    {   /* 005bd5d8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd5ddu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd5d8u; recomp_jump(c, 0x5bd5ddu); return;
}
__attribute__((noinline)) void fn_005bd5dd(X86 *RECOMP_CTX c) {
    {   /* 005bd5dd FMUL float ptr [0xa021d8] */
        double v_ = (double)rdf32(0xa021d8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005bd5e3 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd5e8u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bd5e3u; recomp_jump(c, 0x5bd5e8u); return;
}
__attribute__((noinline)) void fn_005bd5e8(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005bd5f2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffff00ffu) | ((((uint8_t)c->r[0]) & 0xffu) << 8);  /* 005bd5f4 MOV BH,AL */
    {   /* 005bd5f6 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd5fbu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bd5f6u; recomp_jump(c, 0x5bd5fbu); return;
}
__attribute__((noinline)) void fn_005bd5fb(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005bd605 MOV BL,AL */
    c->r[3] = shl32_f(c, c->r[3], 0x8u);  /* 005bd607 SHL EBX,0x8 */
    {   /* 005bd60a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd60fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bd60au; recomp_jump(c, 0x5bd60fu); return;
}
__attribute__((noinline)) void fn_005bd60f(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 005bd60f MOVZX ECX,AL */
    {   /* 005bd612 OR EBX,ECX */
        uint32_t r_ = (c->r[3] | c->r[1]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 005bd614 MOV dword ptr [ESP + 0x18],EBX */
    {   /* 005bd618 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005bd61a MOV dword ptr [ESP + 0x14],EBX */
    c->r[7] = c->r[7];  /* 005bd61e MOV EDI,EDI */
    c->eip = 0x5bd61eu; recomp_jump(c, 0x5bd620u); return;
}
__attribute__((noinline)) void fn_005bd620(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005bd620 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005bd624 CMP EDX,dword ptr [EBP] */
        uint32_t a_ = c->r[2], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bd627u; recomp_jump(c, 0x5bd68au); return; }  /* 005bd627 JNE 0x5bd68a */
    c->eip = 0x5bd627u; recomp_jump(c, 0x5bd629u); return;
}
__attribute__((noinline)) void fn_005bd629(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005bd629 FILD dword ptr [ESP + 0x14] */
    c->r[0] = rd32(0xadf280u);  /* 005bd62d MOV EAX,dword ptr [0xadf280] */
    {   /* 005bd632 SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 005bd635 MOV ECX,ESP */
    {   /* 005bd637 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd63b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd63f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd640 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bd641 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd643 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd647 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bd64b CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd650u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bd64bu; recomp_jump(c, 0x5bd650u); return;
}
__attribute__((noinline)) void fn_005bd650(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bd650 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bd655 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd658 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bd65a MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bd65e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd65f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x21u));  /* 005bd660 MOV dword ptr [ESP + 0x48],0x21 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bd668 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd66a MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd66e MOV word ptr [ECX + 0x6],BX */
    {   /* 005bd672 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd677u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bd672u; recomp_jump(c, 0x5bd677u); return;
}
__attribute__((noinline)) void fn_005bd677(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd677 MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 005bd679 MOV dword ptr [ESP + 0x40],EDI */
    {   /* 005bd67d CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd682u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd67du; recomp_jump(c, 0x5bd682u); return;
}
__attribute__((noinline)) void fn_005bd682(X86 *RECOMP_CTX c) {
    {   /* 005bd682 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd683 MOV ECX,ESI */
    {   /* 005bd685 CALL 0x5b4010 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd68au);
        recomp_call(c, 0x5b4010u);
    }
    c->eip = 0x5bd685u; recomp_jump(c, 0x5bd68au); return;
}
__attribute__((noinline)) void fn_005bd68a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005bd68a MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005bd68e INC EAX */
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
    {   /* 005bd68f ADD EBP,0x4 */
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
    {   /* 005bd692 CMP EAX,0x10 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005bd695 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5bd699u; recomp_jump(c, 0x5bd620u); return; }  /* 005bd699 JL 0x5bd620 */
    c->eip = 0x5bd699u; recomp_jump(c, 0x5bd69bu); return;
}
__attribute__((noinline)) void fn_005bd69b(X86 *RECOMP_CTX c) {
    {   /* 005bd69b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd69d CALL 0x5b6600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd6a2u);
        recomp_call(c, 0x5b6600u);
    }
    c->eip = 0x5bd69du; recomp_jump(c, 0x5bd6a2u); return;
}
__attribute__((noinline)) void fn_005bd6a2(X86 *RECOMP_CTX c) {
    {   /* 005bd6a2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd6a4 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd6a9 CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd6aeu);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x5bd6a9u; recomp_jump(c, 0x5bd6aeu); return;
}
__attribute__((noinline)) void fn_005bd6ae(X86 *RECOMP_CTX c) {
    {   /* 005bd6ae ADD ESP,0xc */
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
    {   /* 005bd6b1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bd6b3u; recomp_jump(c, 0x5bd6cau); return; }  /* 005bd6b3 JE 0x5bd6ca */
    c->eip = 0x5bd6b3u; recomp_jump(c, 0x5bd6b5u); return;
}
__attribute__((noinline)) void fn_005bd6b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005bd6b5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005bd6b9 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd6be PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd6c3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd6c8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bd6c3u; recomp_jump(c, 0x5bd6c8u); return;
}
__attribute__((noinline)) void fn_005bd6c8(X86 *RECOMP_CTX c) {
    c->eip = 0x5bd6c8u; recomp_jump(c, 0x5bd6d3u); return;  /* 005bd6c8 JMP 0x5bd6d3 */
}
__attribute__((noinline)) void fn_005bd6ca(X86 *RECOMP_CTX c) {
    {   /* 005bd6ca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd6cc MOV ECX,ESI */
    {   /* 005bd6ce CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd6d3u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5bd6ceu; recomp_jump(c, 0x5bd6d3u); return;
}
__attribute__((noinline)) void fn_005bd6d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005bd6d3 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x588u))) & 0xffu);  /* 005bd6d8 MOV CL,byte ptr [EAX + 0x588] */
    wr8((c->r[6] + 0x894u), (uint8_t)((uint8_t)c->r[1]));  /* 005bd6de MOV byte ptr [ESI + 0x894],CL */
    c->r[1] = rd32(0xad51d4u);  /* 005bd6e4 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bd6ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd6ec CALL 0x6557c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd6f1u);
        recomp_call(c, 0x6557c0u);
    }
    c->eip = 0x5bd6ecu; recomp_jump(c, 0x5bd6f1u); return;
}
__attribute__((noinline)) void fn_005bd6f1(X86 *RECOMP_CTX c) {
    {   /* 005bd6f1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd6f3 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd6f8 MOV ECX,ESI */
    {   /* 005bd6fa CALL 0x5b4370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd6ffu);
        recomp_call(c, 0x5b4370u);
    }
    c->eip = 0x5bd6fau; recomp_jump(c, 0x5bd6ffu); return;
}
__attribute__((noinline)) void fn_005bd6ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005bd6ff MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 005bd704 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005bd707 MOV EDX,dword ptr [ECX] */
    {   /* 005bd709 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd70a CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bd710u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bd70au; recomp_jump(c, 0x5bd710u); return;
}
__attribute__((noinline)) void fn_005bd710(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7ee8u);  /* 005bd710 MOV EAX,dword ptr [0xad7ee8] */
    wr32((c->r[6] + 0x890u), (uint32_t)(c->r[0]));  /* 005bd715 MOV dword ptr [ESI + 0x890],EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005bd71b MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005bd71f MOV ECX,dword ptr [ESP + 0x24] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bd723 MOV dword ptr FS:[0x0],ECX */
    {   /* 005bd72a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bd72b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bd72c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005bd72d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bd72e ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bd731 RET */
}
__attribute__((noinline)) void fn_005bd732(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005bd732 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005bd735 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bd737u; recomp_jump(c, 0x5bd741u); return; }  /* 005bd737 JE 0x5bd741 */
    c->eip = 0x5bd737u; recomp_jump(c, 0x5bd739u); return;
}
__attribute__((noinline)) void fn_005bd739(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005bd739 MOV EDX,dword ptr [ESI] */
    {   /* 005bd73b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bd73d MOV ECX,ESI */
    {   /* 005bd73f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5bd741u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bd73fu; recomp_jump(c, 0x5bd741u); return;
}
__attribute__((noinline)) void fn_005bd741(X86 *RECOMP_CTX c) {
    {   /* 005bd741 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5bd741u; recomp_jump(c, 0x5bd743u); return;
}
__attribute__((noinline)) void fn_005bd743(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005bd743 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 005bd747 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bd748 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bd749 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bd74a MOV dword ptr FS:[0x0],ECX */
    {   /* 005bd751 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bd752 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bd755 RET */
}
__attribute__((noinline)) void fn_005bd760(X86 *RECOMP_CTX c) {
    {   /* 005bd760 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd762 PUSH 0x983748 */
        uint32_t v_ = 0x983748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005bd767 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005bd76d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005bd76e MOV dword ptr FS:[0x0],ESP */
    {   /* 005bd775 SUB ESP,0x10 */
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
    {   /* 005bd778 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd779 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd77a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd77b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bd77c MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bd77e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bd781 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd786 PUSH 0xff0 */
        uint32_t v_ = 0xff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1bu), (uint8_t)(0x0u));  /* 005bd78b MOV byte ptr [ESP + 0x1b],0x0 */
    wr8((c->r[6] + 0x8d0u), (uint8_t)(0x0u));  /* 005bd790 MOV byte ptr [ESI + 0x8d0],0x0 */
    {   /* 005bd797 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd79cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bd797u; recomp_jump(c, 0x5bd79cu); return;
}
__attribute__((noinline)) void fn_005bd79c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8ecu));  /* 005bd79c MOV ECX,dword ptr [ESI + 0x8ec] */
    {   /* 005bd7a2 CALL 0x570f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd7a7u);
        recomp_call(c, 0x570f90u);
    }
    c->eip = 0x5bd7a2u; recomp_jump(c, 0x5bd7a7u); return;
}
__attribute__((noinline)) void fn_005bd7a7(X86 *RECOMP_CTX c) {
    {   /* 005bd7a7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[4] + 0x30u));  /* 005bd7a9 MOV EBP,dword ptr [ESP + 0x30] */
    if (c->eflags_zf) { c->eip = 0x5bd7adu; recomp_jump(c, 0x5bd7c9u); return; }  /* 005bd7ad JE 0x5bd7c9 */
    c->eip = 0x5bd7adu; recomp_jump(c, 0x5bd7afu); return;
}
__attribute__((noinline)) void fn_005bd7af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8ecu));  /* 005bd7af MOV ECX,dword ptr [ESI + 0x8ec] */
    {   /* 005bd7b5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bd7b7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd7b8 CALL 0x572600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd7bdu);
        recomp_call(c, 0x572600u);
    }
    c->eip = 0x5bd7b8u; recomp_jump(c, 0x5bd7bdu); return;
}
__attribute__((noinline)) void fn_005bd7bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd7bd MOV ECX,ESI */
    {   /* 005bd7bf CALL 0x5b4940 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd7c4u);
        recomp_call(c, 0x5b4940u);
    }
    c->eip = 0x5bd7bfu; recomp_jump(c, 0x5bd7c4u); return;
}
__attribute__((noinline)) void fn_005bd7c4(X86 *RECOMP_CTX c) {
    c->eip = 0x5bd7c4u; recomp_jump(c, 0x5bd89fu); return;  /* 005bd7c4 JMP 0x5bd89f */
}
__attribute__((noinline)) void fn_005bd7c9(X86 *RECOMP_CTX c) {
    {   /* 005bd7c9 CMP EBP,0xa */
        uint32_t a_ = c->r[5], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bd7ccu; recomp_jump(c, 0x5bd89du); return; }  /* 005bd7cc JNE 0x5bd89d */
    c->eip = 0x5bd7ccu; recomp_jump(c, 0x5bd7d2u); return;
}
__attribute__((noinline)) void fn_005bd7d2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd7d2 MOV ECX,ESI */
    {   /* 005bd7d4 CALL 0x5b3fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd7d9u);
        recomp_call(c, 0x5b3fb0u);
    }
    c->eip = 0x5bd7d4u; recomp_jump(c, 0x5bd7d9u); return;
}
__attribute__((noinline)) void fn_005bd7d9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd7d9 MOV ECX,ESI */
    {   /* 005bd7db CALL 0x5b4940 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd7e0u);
        recomp_call(c, 0x5b4940u);
    }
    c->eip = 0x5bd7dbu; recomp_jump(c, 0x5bd7e0u); return;
}
__attribute__((noinline)) void fn_005bd7e0(X86 *RECOMP_CTX c) {
    {   /* 005bd7e0 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5bd7e0u; recomp_jump(c, 0x5bd7e2u); return;
}
__attribute__((noinline)) void fn_005bd7e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade9c8u);  /* 005bd7e2 MOV EAX,dword ptr [0xade9c8] */
    {   /* 005bd7e7 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd7ec SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd7ef MOV ECX,ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 005bd7f1 MOV dword ptr [ESP + 0x20],ESP */
    {   /* 005bd7f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd7f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bd7f7 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd7f9 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd7fd MOV word ptr [ECX + 0x6],BX */
    {   /* 005bd801 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd806u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bd801u; recomp_jump(c, 0x5bd806u); return;
}
__attribute__((noinline)) void fn_005bd806(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf2e0u);  /* 005bd806 MOV EAX,dword ptr [0xadf2e0] */
    {   /* 005bd80b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd80e MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bd810 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bd814 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd815 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x1u));  /* 005bd816 MOV dword ptr [ESP + 0x44],0x1 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bd81e MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd820 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd824 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bd828 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd82du);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bd828u; recomp_jump(c, 0x5bd82du); return;
}
__attribute__((noinline)) void fn_005bd82d(X86 *RECOMP_CTX c) {
    {   /* 005bd82d OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 005bd830 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bd832 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005bd836 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd83bu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bd836u; recomp_jump(c, 0x5bd83bu); return;
}
__attribute__((noinline)) void fn_005bd83b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 005bd83b FILD dword ptr [ESP + 0x34] */
    c->r[1] = c->r[0];  /* 005bd83f MOV ECX,EAX */
    {   /* 005bd841 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bd845 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd84au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd845u; recomp_jump(c, 0x5bd84au); return;
}
__attribute__((noinline)) void fn_005bd84a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bd84a FLD float ptr [ESP + 0x30] */
    {   /* 005bd84e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bd850 FNSTSW AX */
    {   /* 005bd852 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bd855u; recomp_jump(c, 0x5be178u); return; }  /* 005bd855 JP 0x5be178 */
    c->eip = 0x5bd855u; recomp_jump(c, 0x5bd85bu); return;
}
__attribute__((noinline)) void fn_005bd85b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae3388u)) & 0xffu);  /* 005bd85b MOV AL,byte ptr [0xae3388] */
    {   /* 005bd860 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bd862u; recomp_jump(c, 0x5be169u); return; }  /* 005bd862 JNE 0x5be169 */
    c->eip = 0x5bd862u; recomp_jump(c, 0x5bd868u); return;
}
__attribute__((noinline)) void fn_005bd868(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf0c0u);  /* 005bd868 MOV EDX,dword ptr [0xadf0c0] */
    c->r[0] = rd32(0xadf130u);  /* 005bd86e MOV EAX,dword ptr [0xadf130] */
    c->r[1] = rd32(0xadefc0u);  /* 005bd873 MOV ECX,dword ptr [0xadefc0] */
    {   /* 005bd879 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd87a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd87b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd87c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd87e PUSH 0x5b92c0 */
        uint32_t v_ = 0x5b92c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd883 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd884 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd889u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5bd884u; recomp_jump(c, 0x5bd889u); return;
}
__attribute__((noinline)) void fn_005bd889(X86 *RECOMP_CTX c) {
    {   /* 005bd889 ADD ESP,0x18 */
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
    wr8(0xae3388u, (uint8_t)(0x1u));  /* 005bd88c MOV byte ptr [0xae3388],0x1 */
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 005bd893 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x5bd898u; recomp_jump(c, 0x5bee58u); return;  /* 005bd898 JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005bd89d(X86 *RECOMP_CTX c) {
    {   /* 005bd89d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5bd89du; recomp_jump(c, 0x5bd89fu); return;
}
__attribute__((noinline)) void fn_005bd89f(X86 *RECOMP_CTX c) {
    {   /* 005bd89f CMP EBP,0x5a */
        uint32_t a_ = c->r[5], b_ = 0x5au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bd8a2u; recomp_jump(c, 0x5bd7e2u); return; }  /* 005bd8a2 JNE 0x5bd7e2 */
    c->eip = 0x5bd8a2u; recomp_jump(c, 0x5bd8a8u); return;
}
__attribute__((noinline)) void fn_005bd8a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005bd8a8 MOV EAX,dword ptr [0xadf550] */
    {   /* 005bd8ad PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd8b2 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd8b5 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bd8b7 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bd8bb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd8bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bd8bd MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd8bf MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd8c3 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bd8c7 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd8ccu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bd8c7u; recomp_jump(c, 0x5bd8ccu); return;
}
__attribute__((noinline)) void fn_005bd8cc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd8cc MOV ECX,ESI */
    {   /* 005bd8ce CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd8d3u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bd8ceu; recomp_jump(c, 0x5bd8d3u); return;
}
__attribute__((noinline)) void fn_005bd8d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bd8d3 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bd8d6 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bd8db MOV EDI,EAX */
    {   /* 005bd8dd CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd8e2u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd8ddu; recomp_jump(c, 0x5bd8e2u); return;
}
__attribute__((noinline)) void fn_005bd8e2(X86 *RECOMP_CTX c) {
    {   /* 005bd8e2 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bd8e6 MOV ECX,EDI */
    {   /* 005bd8e8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd8edu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd8e8u; recomp_jump(c, 0x5bd8edu); return;
}
__attribute__((noinline)) void fn_005bd8ed(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bd8ed FLD float ptr [ESP + 0x30] */
    {   /* 005bd8f1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bd8f3 FNSTSW AX */
    {   /* 005bd8f5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bd8f8u; recomp_jump(c, 0x5be007u); return; }  /* 005bd8f8 JNP 0x5be007 */
    c->eip = 0x5bd8f8u; recomp_jump(c, 0x5bd8feu); return;
}
__attribute__((noinline)) void fn_005bd8fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade830u);  /* 005bd8fe MOV EAX,dword ptr [0xade830] */
    {   /* 005bd903 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd908 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd90b MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bd90d MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bd911 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd912 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bd913 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd915 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd919 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bd91d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd922u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bd91du; recomp_jump(c, 0x5bd922u); return;
}
__attribute__((noinline)) void fn_005bd922(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd922 MOV ECX,ESI */
    {   /* 005bd924 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd929u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bd924u; recomp_jump(c, 0x5bd929u); return;
}
__attribute__((noinline)) void fn_005bd929(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bd929 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bd92c PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bd931 MOV EDI,EAX */
    {   /* 005bd933 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd938u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd933u; recomp_jump(c, 0x5bd938u); return;
}
__attribute__((noinline)) void fn_005bd938(X86 *RECOMP_CTX c) {
    {   /* 005bd938 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bd93c MOV ECX,EDI */
    {   /* 005bd93e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd943u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd93eu; recomp_jump(c, 0x5bd943u); return;
}
__attribute__((noinline)) void fn_005bd943(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bd943 FLD float ptr [ESP + 0x30] */
    {   /* 005bd947 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bd949 FNSTSW AX */
    {   /* 005bd94b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bd94eu; recomp_jump(c, 0x5bdf78u); return; }  /* 005bd94e JNP 0x5bdf78 */
    c->eip = 0x5bd94eu; recomp_jump(c, 0x5bd954u); return;
}
__attribute__((noinline)) void fn_005bd954(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeed0u);  /* 005bd954 MOV EAX,dword ptr [0xadeed0] */
    {   /* 005bd959 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd95e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd961 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bd963 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bd967 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd968 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bd969 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd96b MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bd96f MOV word ptr [ECX + 0x6],BX */
    {   /* 005bd973 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd978u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bd973u; recomp_jump(c, 0x5bd978u); return;
}
__attribute__((noinline)) void fn_005bd978(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd978 MOV ECX,ESI */
    {   /* 005bd97a CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd97fu);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bd97au; recomp_jump(c, 0x5bd97fu); return;
}
__attribute__((noinline)) void fn_005bd97f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bd97f MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bd982 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bd987 MOV EDI,EAX */
    {   /* 005bd989 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd98eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd989u; recomp_jump(c, 0x5bd98eu); return;
}
__attribute__((noinline)) void fn_005bd98e(X86 *RECOMP_CTX c) {
    {   /* 005bd98e FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bd992 MOV ECX,EDI */
    {   /* 005bd994 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd999u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd994u; recomp_jump(c, 0x5bd999u); return;
}
__attribute__((noinline)) void fn_005bd999(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bd999 FLD float ptr [ESP + 0x30] */
    {   /* 005bd99d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bd99f FNSTSW AX */
    {   /* 005bd9a1 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bd9a4u; recomp_jump(c, 0x5bdf78u); return; }  /* 005bd9a4 JNP 0x5bdf78 */
    c->eip = 0x5bd9a4u; recomp_jump(c, 0x5bd9aau); return;
}
__attribute__((noinline)) void fn_005bd9aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeb28u);  /* 005bd9aa MOV EAX,dword ptr [0xadeb28] */
    {   /* 005bd9af PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd9b4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bd9b7 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bd9b9 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bd9bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bd9be CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd9c3u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bd9beu; recomp_jump(c, 0x5bd9c3u); return;
}
__attribute__((noinline)) void fn_005bd9c3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bd9c3 MOV ECX,ESI */
    {   /* 005bd9c5 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd9cau);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bd9c5u; recomp_jump(c, 0x5bd9cau); return;
}
__attribute__((noinline)) void fn_005bd9ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bd9ca MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bd9cd PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bd9d2 MOV EDI,EAX */
    {   /* 005bd9d4 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd9d9u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd9d4u; recomp_jump(c, 0x5bd9d9u); return;
}
__attribute__((noinline)) void fn_005bd9d9(X86 *RECOMP_CTX c) {
    {   /* 005bd9d9 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bd9dd MOV ECX,EDI */
    {   /* 005bd9df CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bd9e4u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bd9dfu; recomp_jump(c, 0x5bd9e4u); return;
}
__attribute__((noinline)) void fn_005bd9e4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bd9e4 FLD float ptr [ESP + 0x30] */
    {   /* 005bd9e8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bd9ea FNSTSW AX */
    {   /* 005bd9ec TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bd9efu; recomp_jump(c, 0x5bdf22u); return; }  /* 005bd9ef JNP 0x5bdf22 */
    c->eip = 0x5bd9efu; recomp_jump(c, 0x5bd9f5u); return;
}
__attribute__((noinline)) void fn_005bd9f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf5a0u);  /* 005bd9f5 MOV EDX,dword ptr [0xadf5a0] */
    {   /* 005bd9fb PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bda00 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bda03 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bda05 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bda09 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bda0a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bda0fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bda0au; recomp_jump(c, 0x5bda0fu); return;
}
__attribute__((noinline)) void fn_005bda0f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bda0f MOV ECX,ESI */
    {   /* 005bda11 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bda16u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bda11u; recomp_jump(c, 0x5bda16u); return;
}
__attribute__((noinline)) void fn_005bda16(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bda16 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bda19 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bda1e MOV EDI,EAX */
    {   /* 005bda20 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bda25u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bda20u; recomp_jump(c, 0x5bda25u); return;
}
__attribute__((noinline)) void fn_005bda25(X86 *RECOMP_CTX c) {
    {   /* 005bda25 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bda29 MOV ECX,EDI */
    {   /* 005bda2b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bda30u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bda2bu; recomp_jump(c, 0x5bda30u); return;
}
__attribute__((noinline)) void fn_005bda30(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bda30 FLD float ptr [ESP + 0x30] */
    {   /* 005bda34 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bda36 FNSTSW AX */
    {   /* 005bda38 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bda3bu; recomp_jump(c, 0x5bdf22u); return; }  /* 005bda3b JNP 0x5bdf22 */
    c->eip = 0x5bda3bu; recomp_jump(c, 0x5bda41u); return;
}
__attribute__((noinline)) void fn_005bda41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4f0u);  /* 005bda41 MOV EAX,dword ptr [0xadf4f0] */
    {   /* 005bda46 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bda4b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bda4e MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bda50 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bda54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bda55 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bda5au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bda55u; recomp_jump(c, 0x5bda5au); return;
}
__attribute__((noinline)) void fn_005bda5a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bda5a MOV ECX,ESI */
    {   /* 005bda5c CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bda61u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bda5cu; recomp_jump(c, 0x5bda61u); return;
}
__attribute__((noinline)) void fn_005bda61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bda61 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bda64 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bda69 MOV EDI,EAX */
    {   /* 005bda6b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bda70u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bda6bu; recomp_jump(c, 0x5bda70u); return;
}
__attribute__((noinline)) void fn_005bda70(X86 *RECOMP_CTX c) {
    {   /* 005bda70 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bda74 MOV ECX,EDI */
    {   /* 005bda76 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bda7bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bda76u; recomp_jump(c, 0x5bda7bu); return;
}
__attribute__((noinline)) void fn_005bda7b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bda7b FLD float ptr [ESP + 0x30] */
    {   /* 005bda7f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bda81 FNSTSW AX */
    {   /* 005bda83 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bda86u; recomp_jump(c, 0x5bdf22u); return; }  /* 005bda86 JNP 0x5bdf22 */
    c->eip = 0x5bda86u; recomp_jump(c, 0x5bda8cu); return;
}
__attribute__((noinline)) void fn_005bda8c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf570u);  /* 005bda8c MOV EDX,dword ptr [0xadf570] */
    {   /* 005bda92 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bda97 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bda9a MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bda9c MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdaa0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdaa1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdaa6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdaa1u; recomp_jump(c, 0x5bdaa6u); return;
}
__attribute__((noinline)) void fn_005bdaa6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdaa6 MOV ECX,ESI */
    {   /* 005bdaa8 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdaadu);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdaa8u; recomp_jump(c, 0x5bdaadu); return;
}
__attribute__((noinline)) void fn_005bdaad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdaad MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdab0 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdab5 MOV EDI,EAX */
    {   /* 005bdab7 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdabcu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdab7u; recomp_jump(c, 0x5bdabcu); return;
}
__attribute__((noinline)) void fn_005bdabc(X86 *RECOMP_CTX c) {
    {   /* 005bdabc FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdac0 MOV ECX,EDI */
    {   /* 005bdac2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdac7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdac2u; recomp_jump(c, 0x5bdac7u); return;
}
__attribute__((noinline)) void fn_005bdac7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdac7 FLD float ptr [ESP + 0x30] */
    {   /* 005bdacb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdacd FNSTSW AX */
    {   /* 005bdacf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdad2u; recomp_jump(c, 0x5bdf22u); return; }  /* 005bdad2 JNP 0x5bdf22 */
    c->eip = 0x5bdad2u; recomp_jump(c, 0x5bdad8u); return;
}
__attribute__((noinline)) void fn_005bdad8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005bdad8 MOV EAX,dword ptr [0xade8b8] */
    {   /* 005bdadd PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdae2 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdae5 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdae7 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdaeb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdaec CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdaf1u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdaecu; recomp_jump(c, 0x5bdaf1u); return;
}
__attribute__((noinline)) void fn_005bdaf1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdaf1 MOV ECX,ESI */
    {   /* 005bdaf3 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdaf8u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdaf3u; recomp_jump(c, 0x5bdaf8u); return;
}
__attribute__((noinline)) void fn_005bdaf8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdaf8 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdafb PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdb00 MOV EDI,EAX */
    {   /* 005bdb02 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb07u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdb02u; recomp_jump(c, 0x5bdb07u); return;
}
__attribute__((noinline)) void fn_005bdb07(X86 *RECOMP_CTX c) {
    {   /* 005bdb07 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdb0b MOV ECX,EDI */
    {   /* 005bdb0d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb12u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdb0du; recomp_jump(c, 0x5bdb12u); return;
}
__attribute__((noinline)) void fn_005bdb12(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdb12 FLD float ptr [ESP + 0x30] */
    {   /* 005bdb16 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdb18 FNSTSW AX */
    {   /* 005bdb1a TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdb1du; recomp_jump(c, 0x5bdf22u); return; }  /* 005bdb1d JNP 0x5bdf22 */
    c->eip = 0x5bdb1du; recomp_jump(c, 0x5bdb23u); return;
}
__attribute__((noinline)) void fn_005bdb23(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf640u);  /* 005bdb23 MOV EDX,dword ptr [0xadf640] */
    {   /* 005bdb29 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdb2e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdb31 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdb33 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdb37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdb38 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb3du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdb38u; recomp_jump(c, 0x5bdb3du); return;
}
__attribute__((noinline)) void fn_005bdb3d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdb3d MOV ECX,ESI */
    {   /* 005bdb3f CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb44u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdb3fu; recomp_jump(c, 0x5bdb44u); return;
}
__attribute__((noinline)) void fn_005bdb44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdb44 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdb47 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdb4c MOV EDI,EAX */
    {   /* 005bdb4e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb53u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdb4eu; recomp_jump(c, 0x5bdb53u); return;
}
__attribute__((noinline)) void fn_005bdb53(X86 *RECOMP_CTX c) {
    {   /* 005bdb53 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdb57 MOV ECX,EDI */
    {   /* 005bdb59 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb5eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdb59u; recomp_jump(c, 0x5bdb5eu); return;
}
__attribute__((noinline)) void fn_005bdb5e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdb5e FLD float ptr [ESP + 0x30] */
    {   /* 005bdb62 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdb64 FNSTSW AX */
    {   /* 005bdb66 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdb69u; recomp_jump(c, 0x5bdf22u); return; }  /* 005bdb69 JNP 0x5bdf22 */
    c->eip = 0x5bdb69u; recomp_jump(c, 0x5bdb6fu); return;
}
__attribute__((noinline)) void fn_005bdb6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf9d0u);  /* 005bdb6f MOV EAX,dword ptr [0xadf9d0] */
    {   /* 005bdb74 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdb79 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdb7c MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdb7e MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdb82 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdb83 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb88u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdb83u; recomp_jump(c, 0x5bdb88u); return;
}
__attribute__((noinline)) void fn_005bdb88(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdb88 MOV ECX,ESI */
    {   /* 005bdb8a CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb8fu);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdb8au; recomp_jump(c, 0x5bdb8fu); return;
}
__attribute__((noinline)) void fn_005bdb8f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdb8f MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdb92 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdb97 MOV EDI,EAX */
    {   /* 005bdb99 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdb9eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdb99u; recomp_jump(c, 0x5bdb9eu); return;
}
__attribute__((noinline)) void fn_005bdb9e(X86 *RECOMP_CTX c) {
    {   /* 005bdb9e FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdba2 MOV ECX,EDI */
    {   /* 005bdba4 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdba9u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdba4u; recomp_jump(c, 0x5bdba9u); return;
}
__attribute__((noinline)) void fn_005bdba9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdba9 FLD float ptr [ESP + 0x30] */
    {   /* 005bdbad FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdbaf FNSTSW AX */
    {   /* 005bdbb1 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdbb4u; recomp_jump(c, 0x5bdf22u); return; }  /* 005bdbb4 JNP 0x5bdf22 */
    c->eip = 0x5bdbb4u; recomp_jump(c, 0x5bdbbau); return;
}
__attribute__((noinline)) void fn_005bdbba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf5a0u);  /* 005bdbba MOV EDX,dword ptr [0xadf5a0] */
    {   /* 005bdbc0 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdbc5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdbc8 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdbca MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdbce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdbcf CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdbd4u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdbcfu; recomp_jump(c, 0x5bdbd4u); return;
}
__attribute__((noinline)) void fn_005bdbd4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdbd4 MOV ECX,ESI */
    {   /* 005bdbd6 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdbdbu);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdbd6u; recomp_jump(c, 0x5bdbdbu); return;
}
__attribute__((noinline)) void fn_005bdbdb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdbdb MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdbde PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdbe3 MOV EDI,EAX */
    {   /* 005bdbe5 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdbeau);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdbe5u; recomp_jump(c, 0x5bdbeau); return;
}
__attribute__((noinline)) void fn_005bdbea(X86 *RECOMP_CTX c) {
    {   /* 005bdbea FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdbee MOV ECX,EDI */
    {   /* 005bdbf0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdbf5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdbf0u; recomp_jump(c, 0x5bdbf5u); return;
}
__attribute__((noinline)) void fn_005bdbf5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdbf5 FLD float ptr [ESP + 0x30] */
    {   /* 005bdbf9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdbfb FNSTSW AX */
    {   /* 005bdbfd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdc00u; recomp_jump(c, 0x5bdf22u); return; }  /* 005bdc00 JNP 0x5bdf22 */
    c->eip = 0x5bdc00u; recomp_jump(c, 0x5bdc06u); return;
}
__attribute__((noinline)) void fn_005bdc06(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade818u);  /* 005bdc06 MOV EAX,dword ptr [0xade818] */
    {   /* 005bdc0b PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdc10 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdc13 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdc15 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdc19 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdc1a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdc1fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdc1au; recomp_jump(c, 0x5bdc1fu); return;
}
__attribute__((noinline)) void fn_005bdc1f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdc1f MOV ECX,ESI */
    {   /* 005bdc21 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdc26u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdc21u; recomp_jump(c, 0x5bdc26u); return;
}
__attribute__((noinline)) void fn_005bdc26(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdc26 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdc29 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdc2e MOV EDI,EAX */
    {   /* 005bdc30 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdc35u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdc30u; recomp_jump(c, 0x5bdc35u); return;
}
__attribute__((noinline)) void fn_005bdc35(X86 *RECOMP_CTX c) {
    {   /* 005bdc35 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdc39 MOV ECX,EDI */
    {   /* 005bdc3b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdc40u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdc3bu; recomp_jump(c, 0x5bdc40u); return;
}
__attribute__((noinline)) void fn_005bdc40(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdc40 FLD float ptr [ESP + 0x30] */
    {   /* 005bdc44 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdc46 FNSTSW AX */
    {   /* 005bdc48 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdc4bu; recomp_jump(c, 0x5bdf22u); return; }  /* 005bdc4b JNP 0x5bdf22 */
    c->eip = 0x5bdc4bu; recomp_jump(c, 0x5bdc51u); return;
}
__attribute__((noinline)) void fn_005bdc51(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf158u);  /* 005bdc51 MOV EDX,dword ptr [0xadf158] */
    {   /* 005bdc57 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdc5c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdc5f MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdc61 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdc65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdc66 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdc6bu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdc66u; recomp_jump(c, 0x5bdc6bu); return;
}
__attribute__((noinline)) void fn_005bdc6b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdc6b MOV ECX,ESI */
    {   /* 005bdc6d CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdc72u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdc6du; recomp_jump(c, 0x5bdc72u); return;
}
__attribute__((noinline)) void fn_005bdc72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdc72 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdc75 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdc7a MOV EDI,EAX */
    {   /* 005bdc7c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdc81u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdc7cu; recomp_jump(c, 0x5bdc81u); return;
}
__attribute__((noinline)) void fn_005bdc81(X86 *RECOMP_CTX c) {
    {   /* 005bdc81 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdc85 MOV ECX,EDI */
    {   /* 005bdc87 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdc8cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdc87u; recomp_jump(c, 0x5bdc8cu); return;
}
__attribute__((noinline)) void fn_005bdc8c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdc8c FLD float ptr [ESP + 0x30] */
    {   /* 005bdc90 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdc92 FNSTSW AX */
    {   /* 005bdc94 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdc97u; recomp_jump(c, 0x5bdf22u); return; }  /* 005bdc97 JNP 0x5bdf22 */
    c->eip = 0x5bdc97u; recomp_jump(c, 0x5bdc9du); return;
}
__attribute__((noinline)) void fn_005bdc9d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf880u);  /* 005bdc9d MOV EAX,dword ptr [0xadf880] */
    {   /* 005bdca2 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdca7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdcaa MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdcac MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdcb0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdcb1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdcb6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdcb1u; recomp_jump(c, 0x5bdcb6u); return;
}
__attribute__((noinline)) void fn_005bdcb6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdcb6 MOV ECX,ESI */
    {   /* 005bdcb8 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdcbdu);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdcb8u; recomp_jump(c, 0x5bdcbdu); return;
}
__attribute__((noinline)) void fn_005bdcbd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdcbd MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdcc0 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdcc5 MOV EDI,EAX */
    {   /* 005bdcc7 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdcccu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdcc7u; recomp_jump(c, 0x5bdcccu); return;
}
__attribute__((noinline)) void fn_005bdccc(X86 *RECOMP_CTX c) {
    {   /* 005bdccc FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdcd0 MOV ECX,EDI */
    {   /* 005bdcd2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdcd7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdcd2u; recomp_jump(c, 0x5bdcd7u); return;
}
__attribute__((noinline)) void fn_005bdcd7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdcd7 FLD float ptr [ESP + 0x30] */
    {   /* 005bdcdb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdcdd FNSTSW AX */
    {   /* 005bdcdf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdce2u; recomp_jump(c, 0x5bdec9u); return; }  /* 005bdce2 JNP 0x5bdec9 */
    c->eip = 0x5bdce2u; recomp_jump(c, 0x5bdce8u); return;
}
__attribute__((noinline)) void fn_005bdce8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadece0u);  /* 005bdce8 MOV EDX,dword ptr [0xadece0] */
    {   /* 005bdcee PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdcf3 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdcf6 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdcf8 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdcfc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdcfd CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd02u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdcfdu; recomp_jump(c, 0x5bdd02u); return;
}
__attribute__((noinline)) void fn_005bdd02(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdd02 MOV ECX,ESI */
    {   /* 005bdd04 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd09u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdd04u; recomp_jump(c, 0x5bdd09u); return;
}
__attribute__((noinline)) void fn_005bdd09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdd09 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdd0c PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdd11 MOV EDI,EAX */
    {   /* 005bdd13 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd18u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdd13u; recomp_jump(c, 0x5bdd18u); return;
}
__attribute__((noinline)) void fn_005bdd18(X86 *RECOMP_CTX c) {
    {   /* 005bdd18 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdd1c MOV ECX,EDI */
    {   /* 005bdd1e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd23u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdd1eu; recomp_jump(c, 0x5bdd23u); return;
}
__attribute__((noinline)) void fn_005bdd23(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdd23 FLD float ptr [ESP + 0x30] */
    {   /* 005bdd27 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdd29 FNSTSW AX */
    {   /* 005bdd2b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdd2eu; recomp_jump(c, 0x5bdec9u); return; }  /* 005bdd2e JNP 0x5bdec9 */
    c->eip = 0x5bdd2eu; recomp_jump(c, 0x5bdd34u); return;
}
__attribute__((noinline)) void fn_005bdd34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf020u);  /* 005bdd34 MOV EAX,dword ptr [0xadf020] */
    {   /* 005bdd39 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdd3e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdd41 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdd43 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdd47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdd48 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd4du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdd48u; recomp_jump(c, 0x5bdd4du); return;
}
__attribute__((noinline)) void fn_005bdd4d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdd4d MOV ECX,ESI */
    {   /* 005bdd4f CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd54u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdd4fu; recomp_jump(c, 0x5bdd54u); return;
}
__attribute__((noinline)) void fn_005bdd54(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdd54 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdd57 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdd5c MOV EDI,EAX */
    {   /* 005bdd5e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd63u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdd5eu; recomp_jump(c, 0x5bdd63u); return;
}
__attribute__((noinline)) void fn_005bdd63(X86 *RECOMP_CTX c) {
    {   /* 005bdd63 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bdd67 MOV ECX,EDI */
    {   /* 005bdd69 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd6eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdd69u; recomp_jump(c, 0x5bdd6eu); return;
}
__attribute__((noinline)) void fn_005bdd6e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bdd6e FLD float ptr [ESP + 0x30] */
    {   /* 005bdd72 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bdd74 FNSTSW AX */
    {   /* 005bdd76 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bdd79u; recomp_jump(c, 0x5bdec9u); return; }  /* 005bdd79 JNP 0x5bdec9 */
    c->eip = 0x5bdd79u; recomp_jump(c, 0x5bdd7fu); return;
}
__attribute__((noinline)) void fn_005bdd7f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade978u);  /* 005bdd7f MOV EDX,dword ptr [0xade978] */
    {   /* 005bdd85 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdd8a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdd8d MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdd8f MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdd93 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdd94 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdd99u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdd94u; recomp_jump(c, 0x5bdd99u); return;
}
__attribute__((noinline)) void fn_005bdd99(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdd99 MOV ECX,ESI */
    {   /* 005bdd9b CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdda0u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdd9bu; recomp_jump(c, 0x5bdda0u); return;
}
__attribute__((noinline)) void fn_005bdda0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bdda0 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bdda3 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bdda8 MOV EDI,EAX */
    {   /* 005bddaa CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bddafu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bddaau; recomp_jump(c, 0x5bddafu); return;
}
__attribute__((noinline)) void fn_005bddaf(X86 *RECOMP_CTX c) {
    {   /* 005bddaf FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bddb3 MOV ECX,EDI */
    {   /* 005bddb5 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bddbau);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bddb5u; recomp_jump(c, 0x5bddbau); return;
}
__attribute__((noinline)) void fn_005bddba(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bddba FLD float ptr [ESP + 0x30] */
    {   /* 005bddbe FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bddc0 FNSTSW AX */
    {   /* 005bddc2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bddc5u; recomp_jump(c, 0x5bdec9u); return; }  /* 005bddc5 JNP 0x5bdec9 */
    c->eip = 0x5bddc5u; recomp_jump(c, 0x5bddcbu); return;
}
__attribute__((noinline)) void fn_005bddcb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadec60u);  /* 005bddcb MOV EAX,dword ptr [0xadec60] */
    {   /* 005bddd0 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bddd5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bddd8 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bddda MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bddde PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdddf CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdde4u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdddfu; recomp_jump(c, 0x5bdde4u); return;
}
__attribute__((noinline)) void fn_005bdde4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdde4 MOV ECX,ESI */
    {   /* 005bdde6 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bddebu);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdde6u; recomp_jump(c, 0x5bddebu); return;
}
__attribute__((noinline)) void fn_005bddeb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bddeb MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bddee PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bddf3 MOV EDI,EAX */
    {   /* 005bddf5 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bddfau);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bddf5u; recomp_jump(c, 0x5bddfau); return;
}
__attribute__((noinline)) void fn_005bddfa(X86 *RECOMP_CTX c) {
    {   /* 005bddfa FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bddfe MOV ECX,EDI */
    {   /* 005bde00 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde05u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bde00u; recomp_jump(c, 0x5bde05u); return;
}
__attribute__((noinline)) void fn_005bde05(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bde05 FLD float ptr [ESP + 0x30] */
    {   /* 005bde09 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bde0b FNSTSW AX */
    {   /* 005bde0d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bde10u; recomp_jump(c, 0x5bdec9u); return; }  /* 005bde10 JNP 0x5bdec9 */
    c->eip = 0x5bde10u; recomp_jump(c, 0x5bde16u); return;
}
__attribute__((noinline)) void fn_005bde16(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf338u);  /* 005bde16 MOV EDX,dword ptr [0xadf338] */
    {   /* 005bde1c PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bde21 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bde24 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bde26 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bde2a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bde2b CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde30u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bde2bu; recomp_jump(c, 0x5bde30u); return;
}
__attribute__((noinline)) void fn_005bde30(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bde30 MOV ECX,ESI */
    {   /* 005bde32 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde37u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bde32u; recomp_jump(c, 0x5bde37u); return;
}
__attribute__((noinline)) void fn_005bde37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bde37 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bde3a PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bde3f MOV EDI,EAX */
    {   /* 005bde41 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde46u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bde41u; recomp_jump(c, 0x5bde46u); return;
}
__attribute__((noinline)) void fn_005bde46(X86 *RECOMP_CTX c) {
    {   /* 005bde46 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005bde4a MOV ECX,EDI */
    {   /* 005bde4c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde51u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bde4cu; recomp_jump(c, 0x5bde51u); return;
}
__attribute__((noinline)) void fn_005bde51(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bde51 FLD float ptr [ESP + 0x30] */
    {   /* 005bde55 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bde57 FNSTSW AX */
    {   /* 005bde59 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bde5cu; recomp_jump(c, 0x5bdec9u); return; }  /* 005bde5c JNP 0x5bdec9 */
    c->eip = 0x5bde5cu; recomp_jump(c, 0x5bde5eu); return;
}
__attribute__((noinline)) void fn_005bde5e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005bde5e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005bde61 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bde66 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bde6b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde70u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bde6bu; recomp_jump(c, 0x5bde70u); return;
}
__attribute__((noinline)) void fn_005bde70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005bde70 MOV EAX,dword ptr [0xadf550] */
    {   /* 005bde75 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bde7a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bde7d MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bde7f MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bde83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bde84 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde89u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bde84u; recomp_jump(c, 0x5bde89u); return;
}
__attribute__((noinline)) void fn_005bde89(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bde89 MOV ECX,ESI */
    {   /* 005bde8b CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde90u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bde8bu; recomp_jump(c, 0x5bde90u); return;
}
__attribute__((noinline)) void fn_005bde90(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 005bde90 MOV EDI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[0];  /* 005bde93 MOV ECX,EAX */
    {   /* 005bde95 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bde9au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bde95u; recomp_jump(c, 0x5bde9au); return;
}
__attribute__((noinline)) void fn_005bde9a(X86 *RECOMP_CTX c) {
    {   /* 005bde9a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bde9b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bde9e PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bdea3 MOV ECX,EDI */
    {   /* 005bdea5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdeaau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bdea5u; recomp_jump(c, 0x5bdeaau); return;
}
__attribute__((noinline)) void fn_005bdeaa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005bdeaa MOV EDX,dword ptr [0xadf550] */
    {   /* 005bdeb0 PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdeb5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdeb8 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdeba MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdebe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdebf CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdec4u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdebfu; recomp_jump(c, 0x5bdec4u); return;
}
__attribute__((noinline)) void fn_005bdec4(X86 *RECOMP_CTX c) {
    c->eip = 0x5bdec4u; recomp_jump(c, 0x5bdfe1u); return;  /* 005bdec4 JMP 0x5bdfe1 */
}
__attribute__((noinline)) void fn_005bdec9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeed0u);  /* 005bdec9 MOV EAX,dword ptr [0xadeed0] */
    {   /* 005bdece PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bded3 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bded6 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bded8 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdedc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdedd CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdee2u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdeddu; recomp_jump(c, 0x5bdee2u); return;
}
__attribute__((noinline)) void fn_005bdee2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdee2 MOV ECX,ESI */
    {   /* 005bdee4 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdee9u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdee4u; recomp_jump(c, 0x5bdee9u); return;
}
__attribute__((noinline)) void fn_005bdee9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 005bdee9 MOV EDI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[0];  /* 005bdeec MOV ECX,EAX */
    {   /* 005bdeee CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdef3u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdeeeu; recomp_jump(c, 0x5bdef3u); return;
}
__attribute__((noinline)) void fn_005bdef3(X86 *RECOMP_CTX c) {
    {   /* 005bdef3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdef4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bdef7 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bdefc MOV ECX,EDI */
    {   /* 005bdefe CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdf03u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bdefeu; recomp_jump(c, 0x5bdf03u); return;
}
__attribute__((noinline)) void fn_005bdf03(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bdf03 MOV EDX,dword ptr [0xadeed0] */
    {   /* 005bdf09 PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf0e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdf11 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdf13 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdf17 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf18 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdf1du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdf18u; recomp_jump(c, 0x5bdf1du); return;
}
__attribute__((noinline)) void fn_005bdf1d(X86 *RECOMP_CTX c) {
    c->eip = 0x5bdf1du; recomp_jump(c, 0x5bdfe1u); return;  /* 005bdf1d JMP 0x5bdfe1 */
}
__attribute__((noinline)) void fn_005bdf22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade830u);  /* 005bdf22 MOV EAX,dword ptr [0xade830] */
    {   /* 005bdf27 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf2c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdf2f MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdf31 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdf35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf36 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdf3bu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdf36u; recomp_jump(c, 0x5bdf3bu); return;
}
__attribute__((noinline)) void fn_005bdf3b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdf3b MOV ECX,ESI */
    {   /* 005bdf3d CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdf42u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdf3du; recomp_jump(c, 0x5bdf42u); return;
}
__attribute__((noinline)) void fn_005bdf42(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 005bdf42 MOV EDI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[0];  /* 005bdf45 MOV ECX,EAX */
    {   /* 005bdf47 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdf4cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdf47u; recomp_jump(c, 0x5bdf4cu); return;
}
__attribute__((noinline)) void fn_005bdf4c(X86 *RECOMP_CTX c) {
    {   /* 005bdf4c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf4d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bdf50 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bdf55 MOV ECX,EDI */
    {   /* 005bdf57 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdf5cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bdf57u; recomp_jump(c, 0x5bdf5cu); return;
}
__attribute__((noinline)) void fn_005bdf5c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005bdf5c MOV EDX,dword ptr [0xade830] */
    {   /* 005bdf62 PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf67 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdf6a MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdf6c MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdf70 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf71 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdf76u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bdf71u; recomp_jump(c, 0x5bdf76u); return;
}
__attribute__((noinline)) void fn_005bdf76(X86 *RECOMP_CTX c) {
    c->eip = 0x5bdf76u; recomp_jump(c, 0x5bdfe1u); return;  /* 005bdf76 JMP 0x5bdfe1 */
}
__attribute__((noinline)) void fn_005bdf78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf2e0u);  /* 005bdf78 MOV EAX,dword ptr [0xadf2e0] */
    {   /* 005bdf7d PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf82 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdf85 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdf87 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdf8b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdf8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bdf8d MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bdf8f MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bdf93 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bdf97 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdf9cu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bdf97u; recomp_jump(c, 0x5bdf9cu); return;
}
__attribute__((noinline)) void fn_005bdf9c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdf9c MOV ECX,ESI */
    {   /* 005bdf9e CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdfa3u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdf9eu; recomp_jump(c, 0x5bdfa3u); return;
}
__attribute__((noinline)) void fn_005bdfa3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 005bdfa3 MOV EDI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[0];  /* 005bdfa6 MOV ECX,EAX */
    {   /* 005bdfa8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdfadu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdfa8u; recomp_jump(c, 0x5bdfadu); return;
}
__attribute__((noinline)) void fn_005bdfad(X86 *RECOMP_CTX c) {
    {   /* 005bdfad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdfae FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bdfb1 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bdfb6 MOV ECX,EDI */
    {   /* 005bdfb8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdfbdu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bdfb8u; recomp_jump(c, 0x5bdfbdu); return;
}
__attribute__((noinline)) void fn_005bdfbd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf2e0u);  /* 005bdfbd MOV EAX,dword ptr [0xadf2e0] */
    {   /* 005bdfc2 PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdfc7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bdfca MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bdfcc MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bdfd0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdfd1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bdfd2 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bdfd4 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bdfd8 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bdfdc CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdfe1u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bdfdcu; recomp_jump(c, 0x5bdfe1u); return;
}
__attribute__((noinline)) void fn_005bdfe1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bdfe1 MOV ECX,ESI */
    {   /* 005bdfe3 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdfe8u);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bdfe3u; recomp_jump(c, 0x5bdfe8u); return;
}
__attribute__((noinline)) void fn_005bdfe8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 005bdfe8 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[0];  /* 005bdfeb MOV ECX,EAX */
    {   /* 005bdfed CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bdff2u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bdfedu; recomp_jump(c, 0x5bdff2u); return;
}
__attribute__((noinline)) void fn_005bdff2(X86 *RECOMP_CTX c) {
    {   /* 005bdff2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bdff3 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bdff6 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bdffb MOV ECX,ESI */
    {   /* 005bdffd CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be002u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bdffdu; recomp_jump(c, 0x5be002u); return;
}
__attribute__((noinline)) void fn_005be002(X86 *RECOMP_CTX c) {
    c->eip = 0x5be002u; recomp_jump(c, 0x5bee58u); return;  /* 005be002 JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005be007(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005be007 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005be00a PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005be00f MOV BL,0x1 */
    {   /* 005be011 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005be013 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005be015 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be01au);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5be015u; recomp_jump(c, 0x5be01au); return;
}
__attribute__((noinline)) void fn_005be01a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 005be01a LEA EDX,dword ptr [EAX + 0x1] */
    c->r[1] = c->r[1];  /* 005be01d LEA ECX,dword ptr [ECX] */
    c->eip = 0x5be01du; recomp_jump(c, 0x5be020u); return;
}
__attribute__((noinline)) void fn_005be020(X86 *RECOMP_CTX c) {
L_005be020: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 005be020 MOV CL,byte ptr [EAX] */
    {   /* 005be022 INC EAX */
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
    {   /* 005be023 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005be020u); }  /* 005be025 JNE 0x5be020 */
    c->eip = 0x5be025u; recomp_jump(c, 0x5be027u); return;
}
__attribute__((noinline)) void fn_005be027(X86 *RECOMP_CTX c) {
    {   /* 005be027 SUB EAX,EDX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 005be029 MOV dword ptr [ESP + 0x30],EAX */
    if (c->eflags_zf) { c->eip = 0x5be02du; recomp_jump(c, 0x5be063u); return; }  /* 005be02d JE 0x5be063 */
    c->eip = 0x5be02du; recomp_jump(c, 0x5be02fu); return;
}
__attribute__((noinline)) void fn_005be02f(X86 *RECOMP_CTX c) {
    ;  /* 005be02f NOP */
    c->eip = 0x5be02fu; recomp_jump(c, 0x5be030u); return;
}
__attribute__((noinline)) void fn_005be030(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005be030 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005be033 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be038 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be03du);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5be038u; recomp_jump(c, 0x5be03du); return;
}
__attribute__((noinline)) void fn_005be03d(X86 *RECOMP_CTX c) {
    {   /* 005be03d CMP byte ptr [EAX + EDI*0x1],0x20 */
        uint32_t ad_ = (c->r[0] + c->r[7]);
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
    if (c->eflags_zf) { c->eip = 0x5be041u; recomp_jump(c, 0x5be045u); return; }  /* 005be041 JE 0x5be045 */
    c->eip = 0x5be041u; recomp_jump(c, 0x5be043u); return;
}
__attribute__((noinline)) void fn_005be043(X86 *RECOMP_CTX c) {
    {   /* 005be043 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5be043u; recomp_jump(c, 0x5be045u); return;
}
__attribute__((noinline)) void fn_005be045(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005be045 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005be048 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be04d INC EDI */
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
    {   /* 005be04e CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be053u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5be04eu; recomp_jump(c, 0x5be053u); return;
}
__attribute__((noinline)) void fn_005be053(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 005be053 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x5be053u; recomp_jump(c, 0x5be056u); return;
}
__attribute__((noinline)) void fn_005be056(X86 *RECOMP_CTX c) {
L_005be056: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 005be056 MOV CL,byte ptr [EAX] */
    {   /* 005be058 INC EAX */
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
    {   /* 005be059 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005be056u); }  /* 005be05b JNE 0x5be056 */
    c->eip = 0x5be05bu; recomp_jump(c, 0x5be05du); return;
}
__attribute__((noinline)) void fn_005be05d(X86 *RECOMP_CTX c) {
    {   /* 005be05d SUB EAX,EDX */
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
    {   /* 005be05f CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x5be061u; recomp_jump(c, 0x5be030u); return; }  /* 005be061 JB 0x5be030 */
    c->eip = 0x5be061u; recomp_jump(c, 0x5be063u); return;
}
__attribute__((noinline)) void fn_005be063(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005be063 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[7] = rd32(0xadf288u);  /* 005be066 MOV EDI,dword ptr [0xadf288] */
    {   /* 005be06c PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be071 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be076u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5be071u; recomp_jump(c, 0x5be076u); return;
}
__attribute__((noinline)) void fn_005be076(X86 *RECOMP_CTX c) {
    {   /* 005be076 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be077 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be078 CALL 0x963037 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be07du);
        recomp_call(c, 0x963037u);
    }
    c->eip = 0x5be078u; recomp_jump(c, 0x5be07du); return;
}
__attribute__((noinline)) void fn_005be07d(X86 *RECOMP_CTX c) {
    {   /* 005be07d ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005be080 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be082u; recomp_jump(c, 0x5be13bu); return; }  /* 005be082 JE 0x5be13b */
    c->eip = 0x5be082u; recomp_jump(c, 0x5be088u); return;
}
__attribute__((noinline)) void fn_005be088(X86 *RECOMP_CTX c) {
    {   /* 005be088 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5be08au; recomp_jump(c, 0x5be13bu); return; }  /* 005be08a JNE 0x5be13b */
    c->eip = 0x5be08au; recomp_jump(c, 0x5be090u); return;
}
__attribute__((noinline)) void fn_005be090(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 005be090 MOV dword ptr [ESP + 0x18],EBP */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[5]));  /* 005be094 MOV word ptr [ESP + 0x1c],BP */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[5]));  /* 005be099 MOV word ptr [ESP + 0x1e],BP */
    c->r[1] = rd32(0xad51d4u);  /* 005be09e MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 005be0a4 MOV dword ptr [ESP + 0x28],EBP */
    {   /* 005be0a8 CALL 0x5d23a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be0adu);
        recomp_call(c, 0x5d23a0u);
    }
    c->eip = 0x5be0a8u; recomp_jump(c, 0x5be0adu); return;
}
__attribute__((noinline)) void fn_005be0ad(X86 *RECOMP_CTX c) {
    {   /* 005be0ad ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005be0b0 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 005be0b3 CMP EAX,EBP */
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
    c->r[1] = c->r[0];  /* 005be0b5 MOV ECX,EAX */
    if (!c->eflags_zf) { c->eip = 0x5be0b7u; recomp_jump(c, 0x5be0beu); return; }  /* 005be0b7 JNE 0x5be0be */
    c->eip = 0x5be0b7u; recomp_jump(c, 0x5be0b9u); return;
}
__attribute__((noinline)) void fn_005be0b9(X86 *RECOMP_CTX c) {
    c->r[1] = 0x9eb416u;  /* 005be0b9 MOV ECX,0x9eb416 */
    c->eip = 0x5be0b9u; recomp_jump(c, 0x5be0beu); return;
}
__attribute__((noinline)) void fn_005be0be(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 005be0be MOV AL,byte ptr [ECX] */
    {   /* 005be0c0 CMP AL,0x61 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x61u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0c2u; recomp_jump(c, 0x5be0edu); return; }  /* 005be0c2 JE 0x5be0ed */
    c->eip = 0x5be0c2u; recomp_jump(c, 0x5be0c4u); return;
}
__attribute__((noinline)) void fn_005be0c4(X86 *RECOMP_CTX c) {
    {   /* 005be0c4 CMP AL,0x65 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x65u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0c6u; recomp_jump(c, 0x5be0edu); return; }  /* 005be0c6 JE 0x5be0ed */
    c->eip = 0x5be0c6u; recomp_jump(c, 0x5be0c8u); return;
}
__attribute__((noinline)) void fn_005be0c8(X86 *RECOMP_CTX c) {
    {   /* 005be0c8 CMP AL,0x69 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x69u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0cau; recomp_jump(c, 0x5be0edu); return; }  /* 005be0ca JE 0x5be0ed */
    c->eip = 0x5be0cau; recomp_jump(c, 0x5be0ccu); return;
}
__attribute__((noinline)) void fn_005be0cc(X86 *RECOMP_CTX c) {
    {   /* 005be0cc CMP AL,0x6f */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x6fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0ceu; recomp_jump(c, 0x5be0edu); return; }  /* 005be0ce JE 0x5be0ed */
    c->eip = 0x5be0ceu; recomp_jump(c, 0x5be0d0u); return;
}
__attribute__((noinline)) void fn_005be0d0(X86 *RECOMP_CTX c) {
    {   /* 005be0d0 CMP AL,0x75 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x75u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0d2u; recomp_jump(c, 0x5be0edu); return; }  /* 005be0d2 JE 0x5be0ed */
    c->eip = 0x5be0d2u; recomp_jump(c, 0x5be0d4u); return;
}
__attribute__((noinline)) void fn_005be0d4(X86 *RECOMP_CTX c) {
    {   /* 005be0d4 CMP AL,0x41 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x41u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0d6u; recomp_jump(c, 0x5be0edu); return; }  /* 005be0d6 JE 0x5be0ed */
    c->eip = 0x5be0d6u; recomp_jump(c, 0x5be0d8u); return;
}
__attribute__((noinline)) void fn_005be0d8(X86 *RECOMP_CTX c) {
    {   /* 005be0d8 CMP AL,0x45 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x45u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0dau; recomp_jump(c, 0x5be0edu); return; }  /* 005be0da JE 0x5be0ed */
    c->eip = 0x5be0dau; recomp_jump(c, 0x5be0dcu); return;
}
__attribute__((noinline)) void fn_005be0dc(X86 *RECOMP_CTX c) {
    {   /* 005be0dc CMP AL,0x49 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x49u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0deu; recomp_jump(c, 0x5be0edu); return; }  /* 005be0de JE 0x5be0ed */
    c->eip = 0x5be0deu; recomp_jump(c, 0x5be0e0u); return;
}
__attribute__((noinline)) void fn_005be0e0(X86 *RECOMP_CTX c) {
    {   /* 005be0e0 CMP AL,0x4f */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5be0e2u; recomp_jump(c, 0x5be0edu); return; }  /* 005be0e2 JE 0x5be0ed */
    c->eip = 0x5be0e2u; recomp_jump(c, 0x5be0e4u); return;
}
__attribute__((noinline)) void fn_005be0e4(X86 *RECOMP_CTX c) {
    {   /* 005be0e4 CMP AL,0x55 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x55u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xadf780u);  /* 005be0e6 MOV EAX,dword ptr [0xadf780] */
    if (!c->eflags_zf) { c->eip = 0x5be0ebu; recomp_jump(c, 0x5be0f2u); return; }  /* 005be0eb JNE 0x5be0f2 */
    c->eip = 0x5be0ebu; recomp_jump(c, 0x5be0edu); return;
}
__attribute__((noinline)) void fn_005be0ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadefa8u);  /* 005be0ed MOV EAX,dword ptr [0xadefa8] */
    c->eip = 0x5be0edu; recomp_jump(c, 0x5be0f2u); return;
}
__attribute__((noinline)) void fn_005be0f2(X86 *RECOMP_CTX c) {
    {   /* 005be0f2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be0f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 005be0f4 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 005be0f8 PUSH 0xa27a30 */
        uint32_t v_ = 0xa27a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be0fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be0fe CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be103u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5be0feu; recomp_jump(c, 0x5be103u); return;
}
__attribute__((noinline)) void fn_005be103(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf0c0u);  /* 005be103 MOV ECX,dword ptr [0xadf0c0] */
    c->r[2] = rd32(0xadf130u);  /* 005be109 MOV EDX,dword ptr [0xadf130] */
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 005be10f MOV ESI,dword ptr [ESP + 0x28] */
    {   /* 005be113 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be114 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be115 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be116 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be118 PUSH 0x5b4730 */
        uint32_t v_ = 0x5b4730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be11d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be11e CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be123u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5be11eu; recomp_jump(c, 0x5be123u); return;
}
__attribute__((noinline)) void fn_005be123(X86 *RECOMP_CTX c) {
    {   /* 005be123 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0xffffffffu));  /* 005be124 MOV dword ptr [ESP + 0x54],0xffffffff */
    {   /* 005be12c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be131u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5be12cu; recomp_jump(c, 0x5be131u); return;
}
__attribute__((noinline)) void fn_005be131(X86 *RECOMP_CTX c) {
    {   /* 005be131 ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005be134 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5be136u; recomp_jump(c, 0x5bee58u); return;  /* 005be136 JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005be13b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade800u);  /* 005be13b MOV EAX,dword ptr [0xade800] */
    c->r[1] = rd32(0xadf1b8u);  /* 005be140 MOV ECX,dword ptr [0xadf1b8] */
    {   /* 005be146 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be147 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be148 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be14a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be14b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be14c CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be151u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5be14cu; recomp_jump(c, 0x5be151u); return;
}
__attribute__((noinline)) void fn_005be151(X86 *RECOMP_CTX c) {
    {   /* 005be151 ADD ESP,0x14 */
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
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005be154 MOV ECX,dword ptr [ESP + 0x20] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005be158 MOV dword ptr FS:[0x0],ECX */
    {   /* 005be15f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005be160 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005be161 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005be162 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005be163 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005be166 RET 0x8 */
}
__attribute__((noinline)) void fn_005be169(X86 *RECOMP_CTX c) {
    {   /* 005be169 CALL 0x5b9070 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be16eu);
        recomp_call(c, 0x5b9070u);
    }
    c->eip = 0x5be169u; recomp_jump(c, 0x5be16eu); return;
}
__attribute__((noinline)) void fn_005be16e(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 005be16e MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x5be173u; recomp_jump(c, 0x5bee58u); return;  /* 005be173 JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005be178(X86 *RECOMP_CTX c) {
    {   /* 005be178 CMP EBP,0x62 */
        uint32_t a_ = c->r[5], b_ = 0x62u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5be17bu; recomp_jump(c, 0x5be19eu); return; }  /* 005be17b JNE 0x5be19e */
    c->eip = 0x5be17bu; recomp_jump(c, 0x5be17du); return;
}
__attribute__((noinline)) void fn_005be17d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005be17d MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005be183 MOV EDX,dword ptr [ECX] */
    {   /* 005be185 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5be18bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5be185u; recomp_jump(c, 0x5be18bu); return;
}
__attribute__((noinline)) void fn_005be18b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be18b MOV ECX,EAX */
    {   /* 005be18d CALL 0x51c070 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be192u);
        recomp_call(c, 0x51c070u);
    }
    c->eip = 0x5be18du; recomp_jump(c, 0x5be192u); return;
}
__attribute__((noinline)) void fn_005be192(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be192 MOV ECX,ESI */
    {   /* 005be194 CALL 0x5b79f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be199u);
        recomp_call(c, 0x5b79f0u);
    }
    c->eip = 0x5be194u; recomp_jump(c, 0x5be199u); return;
}
__attribute__((noinline)) void fn_005be199(X86 *RECOMP_CTX c) {
    c->eip = 0x5be199u; recomp_jump(c, 0x5bee58u); return;  /* 005be199 JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005be19e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadee00u);  /* 005be19e MOV EAX,dword ptr [0xadee00] */
    {   /* 005be1a3 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be1a8 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be1ab MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be1ad MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be1b1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be1b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005be1b3 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005be1b5 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005be1b9 MOV word ptr [ECX + 0x6],BX */
    {   /* 005be1bd CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be1c2u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5be1bdu; recomp_jump(c, 0x5be1c2u); return;
}
__attribute__((noinline)) void fn_005be1c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf2e0u);  /* 005be1c2 MOV EAX,dword ptr [0xadf2e0] */
    {   /* 005be1c7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be1ca MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be1cc MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be1d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be1d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(0x2u));  /* 005be1d2 MOV dword ptr [ESP + 0x44],0x2 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005be1da MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005be1dc MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005be1e0 MOV word ptr [ECX + 0x6],BX */
    {   /* 005be1e4 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be1e9u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5be1e4u; recomp_jump(c, 0x5be1e9u); return;
}
__attribute__((noinline)) void fn_005be1e9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be1e9 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be1eb MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be1ef CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be1f4u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be1efu; recomp_jump(c, 0x5be1f4u); return;
}
__attribute__((noinline)) void fn_005be1f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be1f4 MOV ECX,EAX */
    {   /* 005be1f6 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be1fbu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be1f6u; recomp_jump(c, 0x5be1fbu); return;
}
__attribute__((noinline)) void fn_005be1fb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be1fb FLD float ptr [ESP + 0x30] */
    {   /* 005be1ff FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be201 FNSTSW AX */
    {   /* 005be203 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be206u; recomp_jump(c, 0x5be24bu); return; }  /* 005be206 JP 0x5be24b */
    c->eip = 0x5be206u; recomp_jump(c, 0x5be208u); return;
}
__attribute__((noinline)) void fn_005be208(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae3494u)) & 0xffu);  /* 005be208 MOV AL,byte ptr [0xae3494] */
    {   /* 005be20d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5be20fu; recomp_jump(c, 0x5be241u); return; }  /* 005be20f JNE 0x5be241 */
    c->eip = 0x5be20fu; recomp_jump(c, 0x5be211u); return;
}
__attribute__((noinline)) void fn_005be211(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf0c0u);  /* 005be211 MOV EAX,dword ptr [0xadf0c0] */
    c->r[1] = rd32(0xadf130u);  /* 005be216 MOV ECX,dword ptr [0xadf130] */
    c->r[2] = rd32(0xadf868u);  /* 005be21c MOV EDX,dword ptr [0xadf868] */
    {   /* 005be222 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be223 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be224 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be225 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be227 PUSH 0x5bb590 */
        uint32_t v_ = 0x5bb590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be22c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be22d CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be232u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5be22du; recomp_jump(c, 0x5be232u); return;
}
__attribute__((noinline)) void fn_005be232(X86 *RECOMP_CTX c) {
    {   /* 005be232 ADD ESP,0x18 */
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
    wr8(0xae3494u, (uint8_t)(0x1u));  /* 005be235 MOV byte ptr [0xae3494],0x1 */
    c->eip = 0x5be23cu; recomp_jump(c, 0x5bee67u); return;  /* 005be23c JMP 0x5bee67 */
}
__attribute__((noinline)) void fn_005be241(X86 *RECOMP_CTX c) {
    {   /* 005be241 CALL 0x5bb530 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be246u);
        recomp_call(c, 0x5bb530u);
    }
    c->eip = 0x5be241u; recomp_jump(c, 0x5be246u); return;
}
__attribute__((noinline)) void fn_005be246(X86 *RECOMP_CTX c) {
    c->eip = 0x5be246u; recomp_jump(c, 0x5bee67u); return;  /* 005be246 JMP 0x5bee67 */
}
__attribute__((noinline)) void fn_005be24b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadebe0u);  /* 005be24b MOV EAX,dword ptr [0xadebe0] */
    {   /* 005be250 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be255 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be258 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be25a MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be25e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be25f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be264u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be25fu; recomp_jump(c, 0x5be264u); return;
}
__attribute__((noinline)) void fn_005be264(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005be264 MOV EDX,dword ptr [0xadf550] */
    {   /* 005be26a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be26d MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be26f MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be273 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3u));  /* 005be274 MOV dword ptr [ESP + 0x40],0x3 */
    {   /* 005be27c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be281u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be27cu; recomp_jump(c, 0x5be281u); return;
}
__attribute__((noinline)) void fn_005be281(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be281 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be283 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be287 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be28cu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be287u; recomp_jump(c, 0x5be28cu); return;
}
__attribute__((noinline)) void fn_005be28c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be28c MOV ECX,EAX */
    {   /* 005be28e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be293u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be28eu; recomp_jump(c, 0x5be293u); return;
}
__attribute__((noinline)) void fn_005be293(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be293 FLD float ptr [ESP + 0x30] */
    {   /* 005be297 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be299 FNSTSW AX */
    {   /* 005be29b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be29eu; recomp_jump(c, 0x5be2b3u); return; }  /* 005be29e JP 0x5be2b3 */
    c->eip = 0x5be29eu; recomp_jump(c, 0x5be2a0u); return;
}
__attribute__((noinline)) void fn_005be2a0(X86 *RECOMP_CTX c) {
    {   /* 005be2a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be2a1 CALL 0x5b6600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be2a6u);
        recomp_call(c, 0x5b6600u);
    }
    c->eip = 0x5be2a1u; recomp_jump(c, 0x5be2a6u); return;
}
__attribute__((noinline)) void fn_005be2a6(X86 *RECOMP_CTX c) {
    {   /* 005be2a6 ADD ESP,0x4 */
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
    {   /* 005be2a9 CALL 0x5b4660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be2aeu);
        recomp_call(c, 0x5b4660u);
    }
    c->eip = 0x5be2a9u; recomp_jump(c, 0x5be2aeu); return;
}
__attribute__((noinline)) void fn_005be2ae(X86 *RECOMP_CTX c) {
    c->eip = 0x5be2aeu; recomp_jump(c, 0x5bee58u); return;  /* 005be2ae JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005be2b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade9a8u);  /* 005be2b3 MOV EAX,dword ptr [0xade9a8] */
    {   /* 005be2b8 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be2bd SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be2c0 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be2c2 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be2c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be2c7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be2ccu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be2c7u; recomp_jump(c, 0x5be2ccu); return;
}
__attribute__((noinline)) void fn_005be2cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeef0u);  /* 005be2cc MOV EDX,dword ptr [0xadeef0] */
    {   /* 005be2d2 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be2d5 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be2d7 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be2db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x4u));  /* 005be2dc MOV dword ptr [ESP + 0x40],0x4 */
    {   /* 005be2e4 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be2e9u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be2e4u; recomp_jump(c, 0x5be2e9u); return;
}
__attribute__((noinline)) void fn_005be2e9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be2e9 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be2eb MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be2ef CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be2f4u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be2efu; recomp_jump(c, 0x5be2f4u); return;
}
__attribute__((noinline)) void fn_005be2f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be2f4 MOV ECX,EAX */
    {   /* 005be2f6 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be2fbu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be2f6u; recomp_jump(c, 0x5be2fbu); return;
}
__attribute__((noinline)) void fn_005be2fb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be2fb FLD float ptr [ESP + 0x30] */
    {   /* 005be2ff FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be301 FNSTSW AX */
    {   /* 005be303 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5be306u; recomp_jump(c, 0x5bee4fu); return; }  /* 005be306 JNP 0x5bee4f */
    c->eip = 0x5be306u; recomp_jump(c, 0x5be30cu); return;
}
__attribute__((noinline)) void fn_005be30c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf3d0u);  /* 005be30c MOV EAX,dword ptr [0xadf3d0] */
    {   /* 005be311 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be316 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be319 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be31b MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be31f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be320 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be325u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be320u; recomp_jump(c, 0x5be325u); return;
}
__attribute__((noinline)) void fn_005be325(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeef0u);  /* 005be325 MOV EDX,dword ptr [0xadeef0] */
    {   /* 005be32b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be32e MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be330 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be334 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x5u));  /* 005be335 MOV dword ptr [ESP + 0x40],0x5 */
    {   /* 005be33d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be342u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be33du; recomp_jump(c, 0x5be342u); return;
}
__attribute__((noinline)) void fn_005be342(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be342 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be344 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be348 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be34du);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be348u; recomp_jump(c, 0x5be34du); return;
}
__attribute__((noinline)) void fn_005be34d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be34d MOV ECX,EAX */
    {   /* 005be34f CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be354u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be34fu; recomp_jump(c, 0x5be354u); return;
}
__attribute__((noinline)) void fn_005be354(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be354 FLD float ptr [ESP + 0x30] */
    {   /* 005be358 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be35a FNSTSW AX */
    {   /* 005be35c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5be35fu; recomp_jump(c, 0x5bee4fu); return; }  /* 005be35f JNP 0x5bee4f */
    c->eip = 0x5be35fu; recomp_jump(c, 0x5be365u); return;
}
__attribute__((noinline)) void fn_005be365(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf6c8u);  /* 005be365 MOV EAX,dword ptr [0xadf6c8] */
    {   /* 005be36a PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be36f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be372 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be374 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be378 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be379 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be37eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be379u; recomp_jump(c, 0x5be37eu); return;
}
__attribute__((noinline)) void fn_005be37e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeef0u);  /* 005be37e MOV EDX,dword ptr [0xadeef0] */
    {   /* 005be384 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be387 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be389 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be38d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x6u));  /* 005be38e MOV dword ptr [ESP + 0x40],0x6 */
    {   /* 005be396 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be39bu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be396u; recomp_jump(c, 0x5be39bu); return;
}
__attribute__((noinline)) void fn_005be39b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be39b MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be39d MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be3a1 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be3a6u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be3a1u; recomp_jump(c, 0x5be3a6u); return;
}
__attribute__((noinline)) void fn_005be3a6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be3a6 MOV ECX,EAX */
    {   /* 005be3a8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be3adu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be3a8u; recomp_jump(c, 0x5be3adu); return;
}
__attribute__((noinline)) void fn_005be3ad(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be3ad FLD float ptr [ESP + 0x30] */
    {   /* 005be3b1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be3b3 FNSTSW AX */
    {   /* 005be3b5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5be3b8u; recomp_jump(c, 0x5bee4fu); return; }  /* 005be3b8 JNP 0x5bee4f */
    c->eip = 0x5be3b8u; recomp_jump(c, 0x5be3beu); return;
}
__attribute__((noinline)) void fn_005be3be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf9d8u);  /* 005be3be MOV EAX,dword ptr [0xadf9d8] */
    {   /* 005be3c3 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be3c8 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be3cb MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be3cd MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be3d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be3d2 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be3d7u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be3d2u; recomp_jump(c, 0x5be3d7u); return;
}
__attribute__((noinline)) void fn_005be3d7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeef0u);  /* 005be3d7 MOV EDX,dword ptr [0xadeef0] */
    {   /* 005be3dd SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be3e0 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be3e2 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be3e6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x7u));  /* 005be3e7 MOV dword ptr [ESP + 0x40],0x7 */
    {   /* 005be3ef CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be3f4u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be3efu; recomp_jump(c, 0x5be3f4u); return;
}
__attribute__((noinline)) void fn_005be3f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be3f4 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be3f6 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be3fa CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be3ffu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be3fau; recomp_jump(c, 0x5be3ffu); return;
}
__attribute__((noinline)) void fn_005be3ff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be3ff MOV ECX,EAX */
    {   /* 005be401 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be406u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be401u; recomp_jump(c, 0x5be406u); return;
}
__attribute__((noinline)) void fn_005be406(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be406 FLD float ptr [ESP + 0x30] */
    {   /* 005be40a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be40c FNSTSW AX */
    {   /* 005be40e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be411u; recomp_jump(c, 0x5be41fu); return; }  /* 005be411 JP 0x5be41f */
    c->eip = 0x5be411u; recomp_jump(c, 0x5be413u); return;
}
__attribute__((noinline)) void fn_005be413(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be413 MOV ECX,ESI */
    {   /* 005be415 CALL 0x5b8310 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be41au);
        recomp_call(c, 0x5b8310u);
    }
    c->eip = 0x5be415u; recomp_jump(c, 0x5be41au); return;
}
__attribute__((noinline)) void fn_005be41a(X86 *RECOMP_CTX c) {
    c->eip = 0x5be41au; recomp_jump(c, 0x5bee58u); return;  /* 005be41a JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005be41f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf978u);  /* 005be41f MOV EAX,dword ptr [0xadf978] */
    {   /* 005be424 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be429 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be42c MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be42e MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be432 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be433 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be438u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be433u; recomp_jump(c, 0x5be438u); return;
}
__attribute__((noinline)) void fn_005be438(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf398u);  /* 005be438 MOV EDX,dword ptr [0xadf398] */
    {   /* 005be43e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be441 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be443 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be447 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x8u));  /* 005be448 MOV dword ptr [ESP + 0x40],0x8 */
    {   /* 005be450 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be455u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be450u; recomp_jump(c, 0x5be455u); return;
}
__attribute__((noinline)) void fn_005be455(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be455 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be457 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be45b CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be460u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be45bu; recomp_jump(c, 0x5be460u); return;
}
__attribute__((noinline)) void fn_005be460(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be460 MOV ECX,EAX */
    {   /* 005be462 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be467u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be462u; recomp_jump(c, 0x5be467u); return;
}
__attribute__((noinline)) void fn_005be467(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be467 FLD float ptr [ESP + 0x30] */
    {   /* 005be46b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be46d FNSTSW AX */
    {   /* 005be46f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be472u; recomp_jump(c, 0x5be480u); return; }  /* 005be472 JP 0x5be480 */
    c->eip = 0x5be472u; recomp_jump(c, 0x5be474u); return;
}
__attribute__((noinline)) void fn_005be474(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be474 MOV ECX,ESI */
    {   /* 005be476 CALL 0x5bacc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be47bu);
        recomp_call(c, 0x5bacc0u);
    }
    c->eip = 0x5be476u; recomp_jump(c, 0x5be47bu); return;
}
__attribute__((noinline)) void fn_005be47b(X86 *RECOMP_CTX c) {
    c->eip = 0x5be47bu; recomp_jump(c, 0x5bee58u); return;  /* 005be47b JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005be480(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf2e0u);  /* 005be480 MOV EAX,dword ptr [0xadf2e0] */
    {   /* 005be485 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be48a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be48d MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be48f MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be493 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be494 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be499u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be494u; recomp_jump(c, 0x5be499u); return;
}
__attribute__((noinline)) void fn_005be499(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005be499 MOV EDX,dword ptr [0xadf550] */
    {   /* 005be49f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be4a2 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be4a4 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be4a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x9u));  /* 005be4a9 MOV dword ptr [ESP + 0x40],0x9 */
    {   /* 005be4b1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be4b6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be4b1u; recomp_jump(c, 0x5be4b6u); return;
}
__attribute__((noinline)) void fn_005be4b6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be4b6 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be4b8 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be4bc CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be4c1u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be4bcu; recomp_jump(c, 0x5be4c1u); return;
}
__attribute__((noinline)) void fn_005be4c1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be4c1 MOV ECX,EAX */
    {   /* 005be4c3 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be4c8u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be4c3u; recomp_jump(c, 0x5be4c8u); return;
}
__attribute__((noinline)) void fn_005be4c8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be4c8 FLD float ptr [ESP + 0x30] */
    {   /* 005be4cc FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be4ce FNSTSW AX */
    {   /* 005be4d0 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be4d3u; recomp_jump(c, 0x5be4fdu); return; }  /* 005be4d3 JP 0x5be4fd */
    c->eip = 0x5be4d3u; recomp_jump(c, 0x5be4d5u); return;
}
__attribute__((noinline)) void fn_005be4d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf2e0u);  /* 005be4d5 MOV EAX,dword ptr [0xadf2e0] */
    {   /* 005be4da PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be4db SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be4de MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be4e0 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be4e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be4e5 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be4eau);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be4e5u; recomp_jump(c, 0x5be4eau); return;
}
__attribute__((noinline)) void fn_005be4ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005be4ea MOV EDX,dword ptr [0xadf550] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xau));  /* 005be4f0 MOV dword ptr [ESP + 0x34],0xa */
    c->eip = 0x5be4f8u; recomp_jump(c, 0x5bee33u); return;  /* 005be4f8 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be4fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade830u);  /* 005be4fd MOV EAX,dword ptr [0xade830] */
    {   /* 005be502 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be507 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be50a MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be50c MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be510 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be511 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be516u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be511u; recomp_jump(c, 0x5be516u); return;
}
__attribute__((noinline)) void fn_005be516(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf2e0u);  /* 005be516 MOV EDX,dword ptr [0xadf2e0] */
    {   /* 005be51c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be51f MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be521 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be525 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0xbu));  /* 005be526 MOV dword ptr [ESP + 0x40],0xb */
    {   /* 005be52e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be533u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be52eu; recomp_jump(c, 0x5be533u); return;
}
__attribute__((noinline)) void fn_005be533(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be533 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be535 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be539 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be53eu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be539u; recomp_jump(c, 0x5be53eu); return;
}
__attribute__((noinline)) void fn_005be53e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be53e MOV ECX,EAX */
    {   /* 005be540 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be545u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be540u; recomp_jump(c, 0x5be545u); return;
}
__attribute__((noinline)) void fn_005be545(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be545 FLD float ptr [ESP + 0x30] */
    {   /* 005be549 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be54b FNSTSW AX */
    {   /* 005be54d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be550u; recomp_jump(c, 0x5be57bu); return; }  /* 005be550 JP 0x5be57b */
    c->eip = 0x5be550u; recomp_jump(c, 0x5be552u); return;
}
__attribute__((noinline)) void fn_005be552(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade830u);  /* 005be552 MOV EAX,dword ptr [0xade830] */
    {   /* 005be557 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be559 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be55c MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be55e MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be562 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be563 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be568u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be563u; recomp_jump(c, 0x5be568u); return;
}
__attribute__((noinline)) void fn_005be568(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf2e0u);  /* 005be568 MOV EDX,dword ptr [0xadf2e0] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xcu));  /* 005be56e MOV dword ptr [ESP + 0x34],0xc */
    c->eip = 0x5be576u; recomp_jump(c, 0x5bee33u); return;  /* 005be576 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be57b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeed0u);  /* 005be57b MOV EAX,dword ptr [0xadeed0] */
    {   /* 005be580 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be585 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be588 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be58a MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be58e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be58f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be594u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be58fu; recomp_jump(c, 0x5be594u); return;
}
__attribute__((noinline)) void fn_005be594(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf2e0u);  /* 005be594 MOV EDX,dword ptr [0xadf2e0] */
    {   /* 005be59a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be59d MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be59f MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be5a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0xdu));  /* 005be5a4 MOV dword ptr [ESP + 0x40],0xd */
    {   /* 005be5ac CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be5b1u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be5acu; recomp_jump(c, 0x5be5b1u); return;
}
__attribute__((noinline)) void fn_005be5b1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be5b1 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be5b3 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be5b7 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be5bcu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be5b7u; recomp_jump(c, 0x5be5bcu); return;
}
__attribute__((noinline)) void fn_005be5bc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be5bc MOV ECX,EAX */
    {   /* 005be5be CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be5c3u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be5beu; recomp_jump(c, 0x5be5c3u); return;
}
__attribute__((noinline)) void fn_005be5c3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be5c3 FLD float ptr [ESP + 0x30] */
    {   /* 005be5c7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be5c9 FNSTSW AX */
    {   /* 005be5cb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be5ceu; recomp_jump(c, 0x5be5f9u); return; }  /* 005be5ce JP 0x5be5f9 */
    c->eip = 0x5be5ceu; recomp_jump(c, 0x5be5d0u); return;
}
__attribute__((noinline)) void fn_005be5d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeed0u);  /* 005be5d0 MOV EAX,dword ptr [0xadeed0] */
    {   /* 005be5d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be5d7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be5da MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be5dc MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be5e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be5e1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be5e6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be5e1u; recomp_jump(c, 0x5be5e6u); return;
}
__attribute__((noinline)) void fn_005be5e6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf2e0u);  /* 005be5e6 MOV EDX,dword ptr [0xadf2e0] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xeu));  /* 005be5ec MOV dword ptr [ESP + 0x34],0xe */
    c->eip = 0x5be5f4u; recomp_jump(c, 0x5bee33u); return;  /* 005be5f4 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be5f9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005be5f9 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005be5fe PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be603 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be606 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be608 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be60c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be60d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be612u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be60du; recomp_jump(c, 0x5be612u); return;
}
__attribute__((noinline)) void fn_005be612(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005be612 MOV EDX,dword ptr [0xadf550] */
    {   /* 005be618 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be61b MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be61d MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be621 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0xfu));  /* 005be622 MOV dword ptr [ESP + 0x40],0xf */
    {   /* 005be62a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be62fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be62au; recomp_jump(c, 0x5be62fu); return;
}
__attribute__((noinline)) void fn_005be62f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be62f MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be631 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be635 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be63au);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be635u; recomp_jump(c, 0x5be63au); return;
}
__attribute__((noinline)) void fn_005be63a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be63a MOV ECX,EAX */
    {   /* 005be63c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be641u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be63cu; recomp_jump(c, 0x5be641u); return;
}
__attribute__((noinline)) void fn_005be641(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be641 FLD float ptr [ESP + 0x30] */
    {   /* 005be645 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be647 FNSTSW AX */
    {   /* 005be649 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be64cu; recomp_jump(c, 0x5be676u); return; }  /* 005be64c JP 0x5be676 */
    c->eip = 0x5be64cu; recomp_jump(c, 0x5be64eu); return;
}
__attribute__((noinline)) void fn_005be64e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005be64e MOV EAX,dword ptr [0xadeef0] */
    {   /* 005be653 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be654 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be657 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be659 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be65d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be65e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be663u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be65eu; recomp_jump(c, 0x5be663u); return;
}
__attribute__((noinline)) void fn_005be663(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005be663 MOV EDX,dword ptr [0xadf550] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x10u));  /* 005be669 MOV dword ptr [ESP + 0x34],0x10 */
    c->eip = 0x5be671u; recomp_jump(c, 0x5bee33u); return;  /* 005be671 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be676(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005be676 MOV EAX,dword ptr [0xadf398] */
    {   /* 005be67b PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be680 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be683 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be685 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be689 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be68a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be68fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be68au; recomp_jump(c, 0x5be68fu); return;
}
__attribute__((noinline)) void fn_005be68f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005be68f MOV EDX,dword ptr [0xadf550] */
    {   /* 005be695 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be698 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be69a MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be69e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x11u));  /* 005be69f MOV dword ptr [ESP + 0x40],0x11 */
    {   /* 005be6a7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be6acu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be6a7u; recomp_jump(c, 0x5be6acu); return;
}
__attribute__((noinline)) void fn_005be6ac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be6ac MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be6ae MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be6b2 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be6b7u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be6b2u; recomp_jump(c, 0x5be6b7u); return;
}
__attribute__((noinline)) void fn_005be6b7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be6b7 MOV ECX,EAX */
    {   /* 005be6b9 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be6beu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be6b9u; recomp_jump(c, 0x5be6beu); return;
}
__attribute__((noinline)) void fn_005be6be(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be6be FLD float ptr [ESP + 0x30] */
    {   /* 005be6c2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be6c4 FNSTSW AX */
    {   /* 005be6c6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be6c9u; recomp_jump(c, 0x5be6f3u); return; }  /* 005be6c9 JP 0x5be6f3 */
    c->eip = 0x5be6c9u; recomp_jump(c, 0x5be6cbu); return;
}
__attribute__((noinline)) void fn_005be6cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005be6cb MOV EAX,dword ptr [0xadf398] */
    {   /* 005be6d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be6d1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be6d4 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be6d6 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be6da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be6db CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be6e0u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be6dbu; recomp_jump(c, 0x5be6e0u); return;
}
__attribute__((noinline)) void fn_005be6e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005be6e0 MOV EDX,dword ptr [0xadf550] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x12u));  /* 005be6e6 MOV dword ptr [ESP + 0x34],0x12 */
    c->eip = 0x5be6eeu; recomp_jump(c, 0x5bee33u); return;  /* 005be6ee JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be6f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeb28u);  /* 005be6f3 MOV EAX,dword ptr [0xadeb28] */
    {   /* 005be6f8 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be6fd SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be700 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be702 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be706 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be707 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be70cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be707u; recomp_jump(c, 0x5be70cu); return;
}
__attribute__((noinline)) void fn_005be70c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be70c MOV EDX,dword ptr [0xade830] */
    {   /* 005be712 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be715 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be717 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be71b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x13u));  /* 005be71c MOV dword ptr [ESP + 0x40],0x13 */
    {   /* 005be724 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be729u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be724u; recomp_jump(c, 0x5be729u); return;
}
__attribute__((noinline)) void fn_005be729(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be729 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be72b MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be72f CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be734u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be72fu; recomp_jump(c, 0x5be734u); return;
}
__attribute__((noinline)) void fn_005be734(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be734 MOV ECX,EAX */
    {   /* 005be736 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be73bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be736u; recomp_jump(c, 0x5be73bu); return;
}
__attribute__((noinline)) void fn_005be73b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be73b FLD float ptr [ESP + 0x30] */
    {   /* 005be73f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be741 FNSTSW AX */
    {   /* 005be743 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be746u; recomp_jump(c, 0x5be771u); return; }  /* 005be746 JP 0x5be771 */
    c->eip = 0x5be746u; recomp_jump(c, 0x5be748u); return;
}
__attribute__((noinline)) void fn_005be748(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeb28u);  /* 005be748 MOV EAX,dword ptr [0xadeb28] */
    {   /* 005be74d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be74f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be752 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be754 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be758 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be759 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be75eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be759u; recomp_jump(c, 0x5be75eu); return;
}
__attribute__((noinline)) void fn_005be75e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be75e MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x14u));  /* 005be764 MOV dword ptr [ESP + 0x34],0x14 */
    c->eip = 0x5be76cu; recomp_jump(c, 0x5bee33u); return;  /* 005be76c JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be771(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf5a0u);  /* 005be771 MOV EAX,dword ptr [0xadf5a0] */
    {   /* 005be776 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be77b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be77e MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be780 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be784 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be785 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be78au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be785u; recomp_jump(c, 0x5be78au); return;
}
__attribute__((noinline)) void fn_005be78a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be78a MOV EDX,dword ptr [0xade830] */
    {   /* 005be790 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be793 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be795 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be799 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x15u));  /* 005be79a MOV dword ptr [ESP + 0x40],0x15 */
    {   /* 005be7a2 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be7a7u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be7a2u; recomp_jump(c, 0x5be7a7u); return;
}
__attribute__((noinline)) void fn_005be7a7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be7a7 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be7a9 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be7ad CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be7b2u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be7adu; recomp_jump(c, 0x5be7b2u); return;
}
__attribute__((noinline)) void fn_005be7b2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be7b2 MOV ECX,EAX */
    {   /* 005be7b4 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be7b9u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be7b4u; recomp_jump(c, 0x5be7b9u); return;
}
__attribute__((noinline)) void fn_005be7b9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be7b9 FLD float ptr [ESP + 0x30] */
    {   /* 005be7bd FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be7bf FNSTSW AX */
    {   /* 005be7c1 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be7c4u; recomp_jump(c, 0x5be7efu); return; }  /* 005be7c4 JP 0x5be7ef */
    c->eip = 0x5be7c4u; recomp_jump(c, 0x5be7c6u); return;
}
__attribute__((noinline)) void fn_005be7c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf5a0u);  /* 005be7c6 MOV EAX,dword ptr [0xadf5a0] */
    {   /* 005be7cb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be7cd SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be7d0 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be7d2 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be7d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be7d7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be7dcu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be7d7u; recomp_jump(c, 0x5be7dcu); return;
}
__attribute__((noinline)) void fn_005be7dc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be7dc MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x16u));  /* 005be7e2 MOV dword ptr [ESP + 0x34],0x16 */
    c->eip = 0x5be7eau; recomp_jump(c, 0x5bee33u); return;  /* 005be7ea JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be7ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4f0u);  /* 005be7ef MOV EAX,dword ptr [0xadf4f0] */
    {   /* 005be7f4 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be7f9 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be7fc MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be7fe MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be802 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be803 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be808u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be803u; recomp_jump(c, 0x5be808u); return;
}
__attribute__((noinline)) void fn_005be808(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be808 MOV EDX,dword ptr [0xade830] */
    {   /* 005be80e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be811 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be813 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be817 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x17u));  /* 005be818 MOV dword ptr [ESP + 0x40],0x17 */
    {   /* 005be820 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be825u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be820u; recomp_jump(c, 0x5be825u); return;
}
__attribute__((noinline)) void fn_005be825(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be825 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be827 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be82b CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be830u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be82bu; recomp_jump(c, 0x5be830u); return;
}
__attribute__((noinline)) void fn_005be830(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be830 MOV ECX,EAX */
    {   /* 005be832 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be837u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be832u; recomp_jump(c, 0x5be837u); return;
}
__attribute__((noinline)) void fn_005be837(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be837 FLD float ptr [ESP + 0x30] */
    {   /* 005be83b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be83d FNSTSW AX */
    {   /* 005be83f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be842u; recomp_jump(c, 0x5be86du); return; }  /* 005be842 JP 0x5be86d */
    c->eip = 0x5be842u; recomp_jump(c, 0x5be844u); return;
}
__attribute__((noinline)) void fn_005be844(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4f0u);  /* 005be844 MOV EAX,dword ptr [0xadf4f0] */
    {   /* 005be849 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be84b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be84e MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be850 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be854 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be855 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be85au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be855u; recomp_jump(c, 0x5be85au); return;
}
__attribute__((noinline)) void fn_005be85a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be85a MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x18u));  /* 005be860 MOV dword ptr [ESP + 0x34],0x18 */
    c->eip = 0x5be868u; recomp_jump(c, 0x5bee33u); return;  /* 005be868 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be86d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf570u);  /* 005be86d MOV EAX,dword ptr [0xadf570] */
    {   /* 005be872 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be877 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be87a MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be87c MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be880 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be881 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be886u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be881u; recomp_jump(c, 0x5be886u); return;
}
__attribute__((noinline)) void fn_005be886(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be886 MOV EDX,dword ptr [0xade830] */
    {   /* 005be88c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be88f MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be891 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be895 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x19u));  /* 005be896 MOV dword ptr [ESP + 0x40],0x19 */
    {   /* 005be89e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be8a3u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be89eu; recomp_jump(c, 0x5be8a3u); return;
}
__attribute__((noinline)) void fn_005be8a3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be8a3 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be8a5 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be8a9 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be8aeu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be8a9u; recomp_jump(c, 0x5be8aeu); return;
}
__attribute__((noinline)) void fn_005be8ae(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be8ae MOV ECX,EAX */
    {   /* 005be8b0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be8b5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be8b0u; recomp_jump(c, 0x5be8b5u); return;
}
__attribute__((noinline)) void fn_005be8b5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be8b5 FLD float ptr [ESP + 0x30] */
    {   /* 005be8b9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be8bb FNSTSW AX */
    {   /* 005be8bd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be8c0u; recomp_jump(c, 0x5be8ebu); return; }  /* 005be8c0 JP 0x5be8eb */
    c->eip = 0x5be8c0u; recomp_jump(c, 0x5be8c2u); return;
}
__attribute__((noinline)) void fn_005be8c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf570u);  /* 005be8c2 MOV EAX,dword ptr [0xadf570] */
    {   /* 005be8c7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be8c9 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be8cc MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be8ce MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be8d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be8d3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be8d8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be8d3u; recomp_jump(c, 0x5be8d8u); return;
}
__attribute__((noinline)) void fn_005be8d8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be8d8 MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x1au));  /* 005be8de MOV dword ptr [ESP + 0x34],0x1a */
    c->eip = 0x5be8e6u; recomp_jump(c, 0x5bee33u); return;  /* 005be8e6 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be8eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005be8eb MOV EAX,dword ptr [0xade8b8] */
    {   /* 005be8f0 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be8f5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be8f8 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be8fa MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be8fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be8ff CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be904u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be8ffu; recomp_jump(c, 0x5be904u); return;
}
__attribute__((noinline)) void fn_005be904(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be904 MOV EDX,dword ptr [0xade830] */
    {   /* 005be90a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be90d MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be90f MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be913 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x1bu));  /* 005be914 MOV dword ptr [ESP + 0x40],0x1b */
    {   /* 005be91c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be921u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be91cu; recomp_jump(c, 0x5be921u); return;
}
__attribute__((noinline)) void fn_005be921(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be921 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be923 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be927 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be92cu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be927u; recomp_jump(c, 0x5be92cu); return;
}
__attribute__((noinline)) void fn_005be92c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be92c MOV ECX,EAX */
    {   /* 005be92e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be933u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be92eu; recomp_jump(c, 0x5be933u); return;
}
__attribute__((noinline)) void fn_005be933(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be933 FLD float ptr [ESP + 0x30] */
    {   /* 005be937 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be939 FNSTSW AX */
    {   /* 005be93b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be93eu; recomp_jump(c, 0x5be969u); return; }  /* 005be93e JP 0x5be969 */
    c->eip = 0x5be93eu; recomp_jump(c, 0x5be940u); return;
}
__attribute__((noinline)) void fn_005be940(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005be940 MOV EAX,dword ptr [0xade8b8] */
    {   /* 005be945 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be947 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be94a MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be94c MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be950 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be951 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be956u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be951u; recomp_jump(c, 0x5be956u); return;
}
__attribute__((noinline)) void fn_005be956(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be956 MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x1cu));  /* 005be95c MOV dword ptr [ESP + 0x34],0x1c */
    c->eip = 0x5be964u; recomp_jump(c, 0x5bee33u); return;  /* 005be964 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be969(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf640u);  /* 005be969 MOV EAX,dword ptr [0xadf640] */
    {   /* 005be96e PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be973 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be976 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be978 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be97c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be97d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be982u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be97du; recomp_jump(c, 0x5be982u); return;
}
__attribute__((noinline)) void fn_005be982(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be982 MOV EDX,dword ptr [0xade830] */
    {   /* 005be988 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be98b MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005be98d MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005be991 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x1du));  /* 005be992 MOV dword ptr [ESP + 0x40],0x1d */
    {   /* 005be99a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be99fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be99au; recomp_jump(c, 0x5be99fu); return;
}
__attribute__((noinline)) void fn_005be99f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005be99f MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005be9a1 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005be9a5 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be9aau);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5be9a5u; recomp_jump(c, 0x5be9aau); return;
}
__attribute__((noinline)) void fn_005be9aa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005be9aa MOV ECX,EAX */
    {   /* 005be9ac CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be9b1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5be9acu; recomp_jump(c, 0x5be9b1u); return;
}
__attribute__((noinline)) void fn_005be9b1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005be9b1 FLD float ptr [ESP + 0x30] */
    {   /* 005be9b5 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005be9b7 FNSTSW AX */
    {   /* 005be9b9 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5be9bcu; recomp_jump(c, 0x5be9e7u); return; }  /* 005be9bc JP 0x5be9e7 */
    c->eip = 0x5be9bcu; recomp_jump(c, 0x5be9beu); return;
}
__attribute__((noinline)) void fn_005be9be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf640u);  /* 005be9be MOV EAX,dword ptr [0xadf640] */
    {   /* 005be9c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be9c5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be9c8 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005be9ca MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005be9ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be9cf CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5be9d4u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be9cfu; recomp_jump(c, 0x5be9d4u); return;
}
__attribute__((noinline)) void fn_005be9d4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005be9d4 MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x1eu));  /* 005be9da MOV dword ptr [ESP + 0x34],0x1e */
    c->eip = 0x5be9e2u; recomp_jump(c, 0x5bee33u); return;  /* 005be9e2 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005be9e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf9d0u);  /* 005be9e7 MOV EAX,dword ptr [0xadf9d0] */
    {   /* 005be9ec PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be9f1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005be9f4 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005be9f6 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005be9fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005be9fb CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bea00u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5be9fbu; recomp_jump(c, 0x5bea00u); return;
}
__attribute__((noinline)) void fn_005bea00(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005bea00 MOV EDX,dword ptr [0xade830] */
    {   /* 005bea06 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bea09 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bea0b MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bea0f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x1fu));  /* 005bea10 MOV dword ptr [ESP + 0x40],0x1f */
    {   /* 005bea18 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bea1du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bea18u; recomp_jump(c, 0x5bea1du); return;
}
__attribute__((noinline)) void fn_005bea1d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bea1d MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bea1f MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005bea23 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bea28u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bea23u; recomp_jump(c, 0x5bea28u); return;
}
__attribute__((noinline)) void fn_005bea28(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bea28 MOV ECX,EAX */
    {   /* 005bea2a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bea2fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bea2au; recomp_jump(c, 0x5bea2fu); return;
}
__attribute__((noinline)) void fn_005bea2f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bea2f FLD float ptr [ESP + 0x30] */
    {   /* 005bea33 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bea35 FNSTSW AX */
    {   /* 005bea37 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bea3au; recomp_jump(c, 0x5bea65u); return; }  /* 005bea3a JP 0x5bea65 */
    c->eip = 0x5bea3au; recomp_jump(c, 0x5bea3cu); return;
}
__attribute__((noinline)) void fn_005bea3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf9d0u);  /* 005bea3c MOV EAX,dword ptr [0xadf9d0] */
    {   /* 005bea41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bea43 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bea46 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bea48 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bea4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bea4d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bea52u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bea4du; recomp_jump(c, 0x5bea52u); return;
}
__attribute__((noinline)) void fn_005bea52(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005bea52 MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x20u));  /* 005bea58 MOV dword ptr [ESP + 0x34],0x20 */
    c->eip = 0x5bea60u; recomp_jump(c, 0x5bee33u); return;  /* 005bea60 JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005bea65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade818u);  /* 005bea65 MOV EAX,dword ptr [0xade818] */
    {   /* 005bea6a PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bea6f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bea72 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bea74 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bea78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bea79 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bea7eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bea79u; recomp_jump(c, 0x5bea7eu); return;
}
__attribute__((noinline)) void fn_005bea7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005bea7e MOV EDX,dword ptr [0xade830] */
    {   /* 005bea84 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bea87 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bea89 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bea8d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x21u));  /* 005bea8e MOV dword ptr [ESP + 0x40],0x21 */
    {   /* 005bea96 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bea9bu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bea96u; recomp_jump(c, 0x5bea9bu); return;
}
__attribute__((noinline)) void fn_005bea9b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bea9b MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bea9d MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005beaa1 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beaa6u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5beaa1u; recomp_jump(c, 0x5beaa6u); return;
}
__attribute__((noinline)) void fn_005beaa6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005beaa6 MOV ECX,EAX */
    {   /* 005beaa8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beaadu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5beaa8u; recomp_jump(c, 0x5beaadu); return;
}
__attribute__((noinline)) void fn_005beaad(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005beaad FLD float ptr [ESP + 0x30] */
    {   /* 005beab1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005beab3 FNSTSW AX */
    {   /* 005beab5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5beab8u; recomp_jump(c, 0x5beae3u); return; }  /* 005beab8 JP 0x5beae3 */
    c->eip = 0x5beab8u; recomp_jump(c, 0x5beabau); return;
}
__attribute__((noinline)) void fn_005beaba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade818u);  /* 005beaba MOV EAX,dword ptr [0xade818] */
    {   /* 005beabf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beac1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beac4 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005beac6 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005beaca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beacb CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bead0u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5beacbu; recomp_jump(c, 0x5bead0u); return;
}
__attribute__((noinline)) void fn_005bead0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005bead0 MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x22u));  /* 005bead6 MOV dword ptr [ESP + 0x34],0x22 */
    c->eip = 0x5beadeu; recomp_jump(c, 0x5bee33u); return;  /* 005beade JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005beae3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf158u);  /* 005beae3 MOV EAX,dword ptr [0xadf158] */
    {   /* 005beae8 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beaed SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beaf0 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005beaf2 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005beaf6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beaf7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beafcu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5beaf7u; recomp_jump(c, 0x5beafcu); return;
}
__attribute__((noinline)) void fn_005beafc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005beafc MOV EDX,dword ptr [0xade830] */
    {   /* 005beb02 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beb05 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005beb07 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005beb0b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x23u));  /* 005beb0c MOV dword ptr [ESP + 0x40],0x23 */
    {   /* 005beb14 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beb19u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5beb14u; recomp_jump(c, 0x5beb19u); return;
}
__attribute__((noinline)) void fn_005beb19(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005beb19 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005beb1b MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005beb1f CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beb24u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5beb1fu; recomp_jump(c, 0x5beb24u); return;
}
__attribute__((noinline)) void fn_005beb24(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005beb24 MOV ECX,EAX */
    {   /* 005beb26 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beb2bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5beb26u; recomp_jump(c, 0x5beb2bu); return;
}
__attribute__((noinline)) void fn_005beb2b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005beb2b FLD float ptr [ESP + 0x30] */
    {   /* 005beb2f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005beb31 FNSTSW AX */
    {   /* 005beb33 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5beb36u; recomp_jump(c, 0x5beb61u); return; }  /* 005beb36 JP 0x5beb61 */
    c->eip = 0x5beb36u; recomp_jump(c, 0x5beb38u); return;
}
__attribute__((noinline)) void fn_005beb38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf158u);  /* 005beb38 MOV EAX,dword ptr [0xadf158] */
    {   /* 005beb3d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beb3f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beb42 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005beb44 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005beb48 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beb49 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beb4eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5beb49u; recomp_jump(c, 0x5beb4eu); return;
}
__attribute__((noinline)) void fn_005beb4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005beb4e MOV EDX,dword ptr [0xade830] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x24u));  /* 005beb54 MOV dword ptr [ESP + 0x34],0x24 */
    c->eip = 0x5beb5cu; recomp_jump(c, 0x5bee33u); return;  /* 005beb5c JMP 0x5bee33 */
}
__attribute__((noinline)) void fn_005beb61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf880u);  /* 005beb61 MOV EAX,dword ptr [0xadf880] */
    {   /* 005beb66 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beb6b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beb6e MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005beb70 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005beb74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beb75 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beb7au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5beb75u; recomp_jump(c, 0x5beb7au); return;
}
__attribute__((noinline)) void fn_005beb7a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005beb7a MOV EDX,dword ptr [0xadeed0] */
    {   /* 005beb80 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beb83 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005beb85 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005beb89 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x25u));  /* 005beb8a MOV dword ptr [ESP + 0x40],0x25 */
    {   /* 005beb92 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beb97u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5beb92u; recomp_jump(c, 0x5beb97u); return;
}
__attribute__((noinline)) void fn_005beb97(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005beb97 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005beb99 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005beb9d CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beba2u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5beb9du; recomp_jump(c, 0x5beba2u); return;
}
__attribute__((noinline)) void fn_005beba2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005beba2 MOV ECX,EAX */
    {   /* 005beba4 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beba9u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5beba4u; recomp_jump(c, 0x5beba9u); return;
}
__attribute__((noinline)) void fn_005beba9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005beba9 FLD float ptr [ESP + 0x30] */
    {   /* 005bebad FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bebaf FNSTSW AX */
    {   /* 005bebb1 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bebb4u; recomp_jump(c, 0x5bebd9u); return; }  /* 005bebb4 JP 0x5bebd9 */
    c->eip = 0x5bebb4u; recomp_jump(c, 0x5bebb6u); return;
}
__attribute__((noinline)) void fn_005bebb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf880u);  /* 005bebb6 MOV EAX,dword ptr [0xadf880] */
    {   /* 005bebbb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bebbd SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bebc0 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bebc2 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bebc6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bebc7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bebccu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bebc7u; recomp_jump(c, 0x5bebccu); return;
}
__attribute__((noinline)) void fn_005bebcc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x26u));  /* 005bebcc MOV dword ptr [ESP + 0x34],0x26 */
    c->eip = 0x5bebd4u; recomp_jump(c, 0x5bee2du); return;  /* 005bebd4 JMP 0x5bee2d */
}
__attribute__((noinline)) void fn_005bebd9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadece0u);  /* 005bebd9 MOV EAX,dword ptr [0xadece0] */
    {   /* 005bebde PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bebe3 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bebe6 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bebe8 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bebec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bebed CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bebf2u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bebedu; recomp_jump(c, 0x5bebf2u); return;
}
__attribute__((noinline)) void fn_005bebf2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bebf2 MOV EDX,dword ptr [0xadeed0] */
    {   /* 005bebf8 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bebfb MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bebfd MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bec01 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x27u));  /* 005bec02 MOV dword ptr [ESP + 0x40],0x27 */
    {   /* 005bec0a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bec0fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bec0au; recomp_jump(c, 0x5bec0fu); return;
}
__attribute__((noinline)) void fn_005bec0f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bec0f MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bec11 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005bec15 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bec1au);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bec15u; recomp_jump(c, 0x5bec1au); return;
}
__attribute__((noinline)) void fn_005bec1a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bec1a MOV ECX,EAX */
    {   /* 005bec1c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bec21u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bec1cu; recomp_jump(c, 0x5bec21u); return;
}
__attribute__((noinline)) void fn_005bec21(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bec21 FLD float ptr [ESP + 0x30] */
    {   /* 005bec25 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bec27 FNSTSW AX */
    {   /* 005bec29 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bec2cu; recomp_jump(c, 0x5bec51u); return; }  /* 005bec2c JP 0x5bec51 */
    c->eip = 0x5bec2cu; recomp_jump(c, 0x5bec2eu); return;
}
__attribute__((noinline)) void fn_005bec2e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadece0u);  /* 005bec2e MOV EAX,dword ptr [0xadece0] */
    {   /* 005bec33 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bec35 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bec38 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bec3a MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bec3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bec3f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bec44u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bec3fu; recomp_jump(c, 0x5bec44u); return;
}
__attribute__((noinline)) void fn_005bec44(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x28u));  /* 005bec44 MOV dword ptr [ESP + 0x34],0x28 */
    c->eip = 0x5bec4cu; recomp_jump(c, 0x5bee2du); return;  /* 005bec4c JMP 0x5bee2d */
}
__attribute__((noinline)) void fn_005bec51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf020u);  /* 005bec51 MOV EAX,dword ptr [0xadf020] */
    {   /* 005bec56 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bec5b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bec5e MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bec60 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bec64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bec65 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bec6au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bec65u; recomp_jump(c, 0x5bec6au); return;
}
__attribute__((noinline)) void fn_005bec6a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bec6a MOV EDX,dword ptr [0xadeed0] */
    {   /* 005bec70 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bec73 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bec75 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bec79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x29u));  /* 005bec7a MOV dword ptr [ESP + 0x40],0x29 */
    {   /* 005bec82 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bec87u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bec82u; recomp_jump(c, 0x5bec87u); return;
}
__attribute__((noinline)) void fn_005bec87(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bec87 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bec89 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005bec8d CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bec92u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bec8du; recomp_jump(c, 0x5bec92u); return;
}
__attribute__((noinline)) void fn_005bec92(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bec92 MOV ECX,EAX */
    {   /* 005bec94 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bec99u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bec94u; recomp_jump(c, 0x5bec99u); return;
}
__attribute__((noinline)) void fn_005bec99(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bec99 FLD float ptr [ESP + 0x30] */
    {   /* 005bec9d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bec9f FNSTSW AX */
    {   /* 005beca1 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5beca4u; recomp_jump(c, 0x5becc9u); return; }  /* 005beca4 JP 0x5becc9 */
    c->eip = 0x5beca4u; recomp_jump(c, 0x5beca6u); return;
}
__attribute__((noinline)) void fn_005beca6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf020u);  /* 005beca6 MOV EAX,dword ptr [0xadf020] */
    {   /* 005becab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005becad SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005becb0 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005becb2 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005becb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005becb7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5becbcu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5becb7u; recomp_jump(c, 0x5becbcu); return;
}
__attribute__((noinline)) void fn_005becbc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x2au));  /* 005becbc MOV dword ptr [ESP + 0x34],0x2a */
    c->eip = 0x5becc4u; recomp_jump(c, 0x5bee2du); return;  /* 005becc4 JMP 0x5bee2d */
}
__attribute__((noinline)) void fn_005becc9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade978u);  /* 005becc9 MOV EAX,dword ptr [0xade978] */
    {   /* 005becce PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005becd3 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005becd6 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005becd8 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005becdc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005becdd CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bece2u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5becddu; recomp_jump(c, 0x5bece2u); return;
}
__attribute__((noinline)) void fn_005bece2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bece2 MOV EDX,dword ptr [0xadeed0] */
    {   /* 005bece8 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beceb MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005beced MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005becf1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x2bu));  /* 005becf2 MOV dword ptr [ESP + 0x40],0x2b */
    {   /* 005becfa CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5becffu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5becfau; recomp_jump(c, 0x5becffu); return;
}
__attribute__((noinline)) void fn_005becff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005becff MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bed01 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005bed05 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bed0au);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bed05u; recomp_jump(c, 0x5bed0au); return;
}
__attribute__((noinline)) void fn_005bed0a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bed0a MOV ECX,EAX */
    {   /* 005bed0c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bed11u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bed0cu; recomp_jump(c, 0x5bed11u); return;
}
__attribute__((noinline)) void fn_005bed11(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bed11 FLD float ptr [ESP + 0x30] */
    {   /* 005bed15 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bed17 FNSTSW AX */
    {   /* 005bed19 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bed1cu; recomp_jump(c, 0x5bed41u); return; }  /* 005bed1c JP 0x5bed41 */
    c->eip = 0x5bed1cu; recomp_jump(c, 0x5bed1eu); return;
}
__attribute__((noinline)) void fn_005bed1e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade978u);  /* 005bed1e MOV EAX,dword ptr [0xade978] */
    {   /* 005bed23 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bed25 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bed28 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bed2a MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bed2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bed2f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bed34u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bed2fu; recomp_jump(c, 0x5bed34u); return;
}
__attribute__((noinline)) void fn_005bed34(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x2cu));  /* 005bed34 MOV dword ptr [ESP + 0x34],0x2c */
    c->eip = 0x5bed3cu; recomp_jump(c, 0x5bee2du); return;  /* 005bed3c JMP 0x5bee2d */
}
__attribute__((noinline)) void fn_005bed41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadec60u);  /* 005bed41 MOV EAX,dword ptr [0xadec60] */
    {   /* 005bed46 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bed4b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bed4e MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bed50 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bed54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bed55 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bed5au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bed55u; recomp_jump(c, 0x5bed5au); return;
}
__attribute__((noinline)) void fn_005bed5a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bed5a MOV EDX,dword ptr [0xadeed0] */
    {   /* 005bed60 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bed63 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bed65 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bed69 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x2du));  /* 005bed6a MOV dword ptr [ESP + 0x40],0x2d */
    {   /* 005bed72 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bed77u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bed72u; recomp_jump(c, 0x5bed77u); return;
}
__attribute__((noinline)) void fn_005bed77(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bed77 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bed79 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005bed7d CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bed82u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bed7du; recomp_jump(c, 0x5bed82u); return;
}
__attribute__((noinline)) void fn_005bed82(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bed82 MOV ECX,EAX */
    {   /* 005bed84 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bed89u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bed84u; recomp_jump(c, 0x5bed89u); return;
}
__attribute__((noinline)) void fn_005bed89(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bed89 FLD float ptr [ESP + 0x30] */
    {   /* 005bed8d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bed8f FNSTSW AX */
    {   /* 005bed91 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bed94u; recomp_jump(c, 0x5bedb6u); return; }  /* 005bed94 JP 0x5bedb6 */
    c->eip = 0x5bed94u; recomp_jump(c, 0x5bed96u); return;
}
__attribute__((noinline)) void fn_005bed96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadec60u);  /* 005bed96 MOV EAX,dword ptr [0xadec60] */
    {   /* 005bed9b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bed9d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beda0 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005beda2 MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005beda6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beda7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bedacu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5beda7u; recomp_jump(c, 0x5bedacu); return;
}
__attribute__((noinline)) void fn_005bedac(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x2eu));  /* 005bedac MOV dword ptr [ESP + 0x34],0x2e */
    c->eip = 0x5bedb4u; recomp_jump(c, 0x5bee2du); return;  /* 005bedb4 JMP 0x5bee2d */
}
__attribute__((noinline)) void fn_005bedb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf338u);  /* 005bedb6 MOV EAX,dword ptr [0xadf338] */
    {   /* 005bedbb PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bedc0 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bedc3 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bedc5 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bedc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bedca CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bedcfu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bedcau; recomp_jump(c, 0x5bedcfu); return;
}
__attribute__((noinline)) void fn_005bedcf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bedcf MOV EDX,dword ptr [0xadeed0] */
    {   /* 005bedd5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bedd8 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bedda MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bedde PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x2fu));  /* 005beddf MOV dword ptr [ESP + 0x40],0x2f */
    {   /* 005bede7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bedecu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bede7u; recomp_jump(c, 0x5bedecu); return;
}
__attribute__((noinline)) void fn_005bedec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bedec MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bedee MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005bedf2 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bedf7u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bedf2u; recomp_jump(c, 0x5bedf7u); return;
}
__attribute__((noinline)) void fn_005bedf7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bedf7 MOV ECX,EAX */
    {   /* 005bedf9 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bedfeu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bedf9u; recomp_jump(c, 0x5bedfeu); return;
}
__attribute__((noinline)) void fn_005bedfe(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 005bedfe FLD float ptr [ESP + 0x30] */
    {   /* 005bee02 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bee04 FNSTSW AX */
    {   /* 005bee06 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bee09u; recomp_jump(c, 0x5beea1u); return; }  /* 005bee09 JP 0x5beea1 */
    c->eip = 0x5bee09u; recomp_jump(c, 0x5bee0fu); return;
}
__attribute__((noinline)) void fn_005bee0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf338u);  /* 005bee0f MOV EAX,dword ptr [0xadf338] */
    {   /* 005bee14 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bee16 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bee19 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005bee1b MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005bee1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bee20 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bee25u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bee20u; recomp_jump(c, 0x5bee25u); return;
}
__attribute__((noinline)) void fn_005bee25(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x30u));  /* 005bee25 MOV dword ptr [ESP + 0x34],0x30 */
    c->eip = 0x5bee25u; recomp_jump(c, 0x5bee2du); return;
}
__attribute__((noinline)) void fn_005bee2d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bee2d MOV EDX,dword ptr [0xadeed0] */
    c->eip = 0x5bee2du; recomp_jump(c, 0x5bee33u); return;
}
__attribute__((noinline)) void fn_005bee33(X86 *RECOMP_CTX c) {
    {   /* 005bee33 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bee36 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bee38 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bee3c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bee3d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bee42u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bee3du; recomp_jump(c, 0x5bee42u); return;
}
__attribute__((noinline)) void fn_005bee42(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bee42 MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 005bee44 MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 005bee48 CALL 0x5babc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bee4du);
        recomp_call(c, 0x5babc0u);
    }
    c->eip = 0x5bee48u; recomp_jump(c, 0x5bee4du); return;
}
__attribute__((noinline)) void fn_005bee4d(X86 *RECOMP_CTX c) {
    c->eip = 0x5bee4du; recomp_jump(c, 0x5bee58u); return;  /* 005bee4d JMP 0x5bee58 */
}
__attribute__((noinline)) void fn_005bee4f(X86 *RECOMP_CTX c) {
    {   /* 005bee4f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bee51 MOV ECX,ESI */
    {   /* 005bee53 CALL 0x5b7d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bee58u);
        recomp_call(c, 0x5b7d10u);
    }
    c->eip = 0x5bee53u; recomp_jump(c, 0x5bee58u); return;
}
__attribute__((noinline)) void fn_005bee58(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 005bee58 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 005bee5c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xae3494u, (uint8_t)(0x0u));  /* 005bee5e MOV byte ptr [0xae3494],0x0 */
    if (!c->eflags_zf) { c->eip = 0x5bee65u; recomp_jump(c, 0x5bee6eu); return; }  /* 005bee65 JNE 0x5bee6e */
    c->eip = 0x5bee65u; recomp_jump(c, 0x5bee67u); return;
}
__attribute__((noinline)) void fn_005bee67(X86 *RECOMP_CTX c) {
    wr8(0xae3388u, (uint8_t)(0x0u));  /* 005bee67 MOV byte ptr [0xae3388],0x0 */
    c->eip = 0x5bee67u; recomp_jump(c, 0x5bee6eu); return;
}
__attribute__((noinline)) void fn_005bee6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bee6e MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005bee74 MOV EAX,dword ptr [ECX] */
    {   /* 005bee76 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bee7cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bee76u; recomp_jump(c, 0x5bee7cu); return;
}
__attribute__((noinline)) void fn_005bee7c(X86 *RECOMP_CTX c) {
    {   /* 005bee7c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bee7d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bee7e CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bee83u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x5bee7eu; recomp_jump(c, 0x5bee83u); return;
}
__attribute__((noinline)) void fn_005bee83(X86 *RECOMP_CTX c) {
    {   /* 005bee83 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 005bee86 MOV ECX,EAX */
    {   /* 005bee88 CALL 0x8647c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bee8du);
        recomp_call(c, 0x8647c0u);
    }
    c->eip = 0x5bee88u; recomp_jump(c, 0x5bee8du); return;
}
__attribute__((noinline)) void fn_005bee8d(X86 *RECOMP_CTX c) {
    {   /* 005bee8d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bee8f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bee91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bee92 CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bee97u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x5bee92u; recomp_jump(c, 0x5bee97u); return;
}
__attribute__((noinline)) void fn_005bee97(X86 *RECOMP_CTX c) {
    {   /* 005bee97 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 005bee9a MOV ECX,EAX */
    {   /* 005bee9c CALL 0x866470 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beea1u);
        recomp_call(c, 0x866470u);
    }
    c->eip = 0x5bee9cu; recomp_jump(c, 0x5beea1u); return;
}
__attribute__((noinline)) void fn_005beea1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005beea1 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005beea5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005beea6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005beea7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005beea8 MOV dword ptr FS:[0x0],ECX */
    {   /* 005beeaf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005beeb0 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005beeb3 RET 0x8 */
}
__attribute__((noinline)) void fn_005beec0(X86 *RECOMP_CTX c) {
    {   /* 005beec0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beec2 PUSH 0x9837c0 */
        uint32_t v_ = 0x9837c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005beec7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005beecd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005beece MOV dword ptr FS:[0x0],ESP */
    {   /* 005beed5 SUB ESP,0x14 */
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
    {   /* 005beed8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beed9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beeda PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beedb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005beedc MOV EDI,ECX */
    c->r[1] = rd32(0xad51d4u);  /* 005beede MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005beee4 MOV EAX,dword ptr [ECX] */
    {   /* 005beee6 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5beeecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5beee6u; recomp_jump(c, 0x5beeecu); return;
}
__attribute__((noinline)) void fn_005beeec(X86 *RECOMP_CTX c) {
    {   /* 005beeec PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005beef1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005beef4 MOV ECX,ESP */
    {   /* 005beef6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 005beef8 MOV dword ptr [ESP + 0x20],ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005beefc MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = rd32(0xade9a8u);  /* 005bef00 MOV EAX,dword ptr [0xade9a8] */
    {   /* 005bef05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bef06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bef07 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bef09 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bef0d MOV word ptr [ECX + 0x6],SI */
    {   /* 005bef11 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bef16u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bef11u; recomp_jump(c, 0x5bef16u); return;
}
__attribute__((noinline)) void fn_005bef16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bef16 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bef1b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bef1e MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bef20 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bef24 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bef25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 005bef26 MOV dword ptr [ESP + 0x48],ESI */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bef2a MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bef2c MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bef30 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bef34 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bef39u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bef34u; recomp_jump(c, 0x5bef39u); return;
}
__attribute__((noinline)) void fn_005bef39(X86 *RECOMP_CTX c) {
    {   /* 005bef39 OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 005bef3c MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bef3e MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bef42 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bef47u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bef42u; recomp_jump(c, 0x5bef47u); return;
}
__attribute__((noinline)) void fn_005bef47(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bef47 MOV ECX,EAX */
    {   /* 005bef49 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bef4eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bef49u; recomp_jump(c, 0x5bef4eu); return;
}
__attribute__((noinline)) void fn_005bef4e(X86 *RECOMP_CTX c) {
    {   /* 005bef4e FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xadf3d0u);  /* 005bef52 MOV EAX,dword ptr [0xadf3d0] */
    {   /* 005bef57 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bef5c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bef5f MOV ECX,ESP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[4]));  /* 005bef61 MOV dword ptr [ESP + 0x1c],ESP */
    {   /* 005bef65 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bef66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bef67 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bef69 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bef6d MOV word ptr [ECX + 0x6],SI */
    {   /* 005bef71 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bef76u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bef71u; recomp_jump(c, 0x5bef76u); return;
}
__attribute__((noinline)) void fn_005bef76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bef76 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bef7b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bef7e MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bef80 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bef84 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bef85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1u));  /* 005bef86 MOV dword ptr [ESP + 0x48],0x1 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bef8e MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bef90 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bef94 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bef98 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bef9du);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bef98u; recomp_jump(c, 0x5bef9du); return;
}
__attribute__((noinline)) void fn_005bef9d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bef9d MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bef9f MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005befa3 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5befa8u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5befa3u; recomp_jump(c, 0x5befa8u); return;
}
__attribute__((noinline)) void fn_005befa8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005befa8 MOV ECX,EAX */
    {   /* 005befaa CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5befafu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5befaau; recomp_jump(c, 0x5befafu); return;
}
__attribute__((noinline)) void fn_005befaf(X86 *RECOMP_CTX c) {
    {   /* 005befaf FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xadf6c8u);  /* 005befb3 MOV EAX,dword ptr [0xadf6c8] */
    {   /* 005befb8 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005befbd SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005befc0 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005befc2 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005befc6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005befc7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005befc8 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005befca MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005befce MOV word ptr [ECX + 0x6],SI */
    {   /* 005befd2 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5befd7u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5befd2u; recomp_jump(c, 0x5befd7u); return;
}
__attribute__((noinline)) void fn_005befd7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005befd7 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005befdc SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005befdf MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005befe1 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005befe5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005befe6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x2u));  /* 005befe7 MOV dword ptr [ESP + 0x48],0x2 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005befef MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005beff1 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005beff5 MOV word ptr [ECX + 0x6],SI */
    {   /* 005beff9 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5beffeu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5beff9u; recomp_jump(c, 0x5beffeu); return;
}
__attribute__((noinline)) void fn_005beffe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005beffe MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf000 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf004 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf009u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf004u; recomp_jump(c, 0x5bf009u); return;
}
__attribute__((noinline)) void fn_005bf009(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf009 MOV ECX,EAX */
    {   /* 005bf00b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf010u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf00bu; recomp_jump(c, 0x5bf010u); return;
}
__attribute__((noinline)) void fn_005bf010(X86 *RECOMP_CTX c) {
    {   /* 005bf010 FMUL float ptr [0xa021d8] */
        double v_ = (double)rdf32(0xa021d8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005bf016 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf01bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf016u; recomp_jump(c, 0x5bf01bu); return;
}
__attribute__((noinline)) void fn_005bf01b(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005bf025 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffff00ffu) | ((((uint8_t)c->r[0]) & 0xffu) << 8);  /* 005bf027 MOV BH,AL */
    {   /* 005bf029 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf02eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf029u; recomp_jump(c, 0x5bf02eu); return;
}
__attribute__((noinline)) void fn_005bf02e(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005bf038 MOV BL,AL */
    c->r[3] = shl32_f(c, c->r[3], 0x8u);  /* 005bf03a SHL EBX,0x8 */
    {   /* 005bf03d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf042u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf03du; recomp_jump(c, 0x5bf042u); return;
}
__attribute__((noinline)) void fn_005bf042(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 005bf042 MOVZX ECX,AL */
    {   /* 005bf045 OR EBX,ECX */
        uint32_t r_ = (c->r[3] | c->r[1]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[3];  /* 005bf047 MOV EAX,EBX */
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 005bf049 MOV EBX,dword ptr [ESP + 0x18] */
    {   /* 005bf04d CMP EAX,dword ptr [EBX + 0x1e8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[3] + 0x1e8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf053u; recomp_jump(c, 0x5bf05eu); return; }  /* 005bf053 JE 0x5bf05e */
    c->eip = 0x5bf053u; recomp_jump(c, 0x5bf055u); return;
}
__attribute__((noinline)) void fn_005bf055(X86 *RECOMP_CTX c) {
    {   /* 005bf055 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bf057 MOV ECX,EDI */
    {   /* 005bf059 CALL 0x5b7d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf05eu);
        recomp_call(c, 0x5b7d10u);
    }
    c->eip = 0x5bf059u; recomp_jump(c, 0x5bf05eu); return;
}
__attribute__((noinline)) void fn_005bf05e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf9d8u);  /* 005bf05e MOV EAX,dword ptr [0xadf9d8] */
    {   /* 005bf063 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf068 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf06b MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf06d MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf071 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf072 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf073 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf075 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf079 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf07d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf082u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf07du; recomp_jump(c, 0x5bf082u); return;
}
__attribute__((noinline)) void fn_005bf082(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bf082 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bf087 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf08a MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf08c MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf090 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf091 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3u));  /* 005bf092 MOV dword ptr [ESP + 0x48],0x3 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf09a MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf09c MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf0a0 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf0a4 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf0a9u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf0a4u; recomp_jump(c, 0x5bf0a9u); return;
}
__attribute__((noinline)) void fn_005bf0a9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf0a9 MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf0ab MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf0af CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf0b4u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf0afu; recomp_jump(c, 0x5bf0b4u); return;
}
__attribute__((noinline)) void fn_005bf0b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x1ccu));  /* 005bf0b4 MOV EDX,dword ptr [EBX + 0x1cc] */
    c->r[1] = c->r[0];  /* 005bf0ba MOV ECX,EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 005bf0bc MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 005bf0c0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf0c5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf0c0u; recomp_jump(c, 0x5bf0c5u); return;
}
__attribute__((noinline)) void fn_005bf0c5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 005bf0c5 FLD float ptr [ESP + 0x18] */
    {   /* 005bf0c9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bf0cb FNSTSW AX */
    {   /* 005bf0cd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bf0d0u; recomp_jump(c, 0x5bf0d9u); return; }  /* 005bf0d0 JNP 0x5bf0d9 */
    c->eip = 0x5bf0d0u; recomp_jump(c, 0x5bf0d2u); return;
}
__attribute__((noinline)) void fn_005bf0d2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf0d2 MOV ECX,EDI */
    {   /* 005bf0d4 CALL 0x5b8310 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf0d9u);
        recomp_call(c, 0x5b8310u);
    }
    c->eip = 0x5bf0d4u; recomp_jump(c, 0x5bf0d9u); return;
}
__attribute__((noinline)) void fn_005bf0d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf280u);  /* 005bf0d9 MOV EAX,dword ptr [0xadf280] */
    {   /* 005bf0de PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf0e3 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf0e6 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf0e8 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf0ec PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf0ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf0ee MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf0f0 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf0f4 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf0f8 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf0fdu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf0f8u; recomp_jump(c, 0x5bf0fdu); return;
}
__attribute__((noinline)) void fn_005bf0fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bf0fd MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bf102 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf105 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf107 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf10b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf10c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 005bf10d MOV dword ptr [ESP + 0x48],0x4 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf115 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf117 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf11b MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf11f CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf124u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf11fu; recomp_jump(c, 0x5bf124u); return;
}
__attribute__((noinline)) void fn_005bf124(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf124 MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf126 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf12a CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf12fu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf12au; recomp_jump(c, 0x5bf12fu); return;
}
__attribute__((noinline)) void fn_005bf12f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf12f MOV ECX,EAX */
    {   /* 005bf131 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf136u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf131u; recomp_jump(c, 0x5bf136u); return;
}
__attribute__((noinline)) void fn_005bf136(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[7] + 0x88cu)));  /* 005bf136 FILD dword ptr [EDI + 0x88c] */
    {   /* 005bf13c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bf13e FNSTSW AX */
    {   /* 005bf140 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bf143u; recomp_jump(c, 0x5bf1b4u); return; }  /* 005bf143 JNP 0x5bf1b4 */
    c->eip = 0x5bf143u; recomp_jump(c, 0x5bf145u); return;
}
__attribute__((noinline)) void fn_005bf145(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf145 MOV ECX,EDI */
    {   /* 005bf147 CALL 0x5b7f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf14cu);
        recomp_call(c, 0x5b7f80u);
    }
    c->eip = 0x5bf147u; recomp_jump(c, 0x5bf14cu); return;
}
__attribute__((noinline)) void fn_005bf14c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf280u);  /* 005bf14c MOV EAX,dword ptr [0xadf280] */
    {   /* 005bf151 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf156 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf159 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf15b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf15f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf160 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf161 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf163 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf167 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf16b CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf170u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf16bu; recomp_jump(c, 0x5bf170u); return;
}
__attribute__((noinline)) void fn_005bf170(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bf170 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bf175 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf178 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf17a MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf17e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf17f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x5u));  /* 005bf180 MOV dword ptr [ESP + 0x48],0x5 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf188 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf18a MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf18e MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf192 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf197u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf192u; recomp_jump(c, 0x5bf197u); return;
}
__attribute__((noinline)) void fn_005bf197(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf197 MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf199 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf19d CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf1a2u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf19du; recomp_jump(c, 0x5bf1a2u); return;
}
__attribute__((noinline)) void fn_005bf1a2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf1a2 MOV ECX,EAX */
    {   /* 005bf1a4 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf1a9u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf1a4u; recomp_jump(c, 0x5bf1a9u); return;
}
__attribute__((noinline)) void fn_005bf1a9(X86 *RECOMP_CTX c) {
    {   /* 005bf1a9 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf1aeu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf1a9u; recomp_jump(c, 0x5bf1aeu); return;
}
__attribute__((noinline)) void fn_005bf1ae(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x88cu), (uint32_t)(c->r[0]));  /* 005bf1ae MOV dword ptr [EDI + 0x88c],EAX */
    c->eip = 0x5bf1aeu; recomp_jump(c, 0x5bf1b4u); return;
}
__attribute__((noinline)) void fn_005bf1b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bf1b4 MOV EAX,dword ptr [0xadf398] */
    {   /* 005bf1b9 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf1be SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf1c1 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf1c3 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf1c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf1c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf1c9 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf1cb MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf1cf MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf1d3 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf1d8u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf1d3u; recomp_jump(c, 0x5bf1d8u); return;
}
__attribute__((noinline)) void fn_005bf1d8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bf1d8 MOV EAX,dword ptr [0xadf398] */
    {   /* 005bf1dd SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf1e0 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf1e2 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf1e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf1e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x6u));  /* 005bf1e8 MOV dword ptr [ESP + 0x48],0x6 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf1f0 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf1f2 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf1f6 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf1fa CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf1ffu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf1fau; recomp_jump(c, 0x5bf1ffu); return;
}
__attribute__((noinline)) void fn_005bf1ff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf1ff MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf201 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf205 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf20au);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf205u; recomp_jump(c, 0x5bf20au); return;
}
__attribute__((noinline)) void fn_005bf20a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf20a MOV ECX,EAX */
    {   /* 005bf20c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf211u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf20cu; recomp_jump(c, 0x5bf211u); return;
}
__attribute__((noinline)) void fn_005bf211(X86 *RECOMP_CTX c) {
    {   /* 005bf211 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf216u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf211u; recomp_jump(c, 0x5bf216u); return;
}
__attribute__((noinline)) void fn_005bf216(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005bf216 MOV EBX,EAX */
    {   /* 005bf218 CMP EBX,dword ptr [EDI + 0x86c] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[7] + 0x86cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf21eu; recomp_jump(c, 0x5bf22du); return; }  /* 005bf21e JE 0x5bf22d */
    c->eip = 0x5bf21eu; recomp_jump(c, 0x5bf220u); return;
}
__attribute__((noinline)) void fn_005bf220(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf220 MOV ECX,EDI */
    {   /* 005bf222 CALL 0x5baec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf227u);
        recomp_call(c, 0x5baec0u);
    }
    c->eip = 0x5bf222u; recomp_jump(c, 0x5bf227u); return;
}
__attribute__((noinline)) void fn_005bf227(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x86cu), (uint32_t)(c->r[3]));  /* 005bf227 MOV dword ptr [EDI + 0x86c],EBX */
    c->eip = 0x5bf227u; recomp_jump(c, 0x5bf22du); return;
}
__attribute__((noinline)) void fn_005bf22d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf978u);  /* 005bf22d MOV EAX,dword ptr [0xadf978] */
    {   /* 005bf232 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf237 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf23a MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf23c MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf240 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf241 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf242 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf244 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf248 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf24c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf251u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf24cu; recomp_jump(c, 0x5bf251u); return;
}
__attribute__((noinline)) void fn_005bf251(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bf251 MOV EAX,dword ptr [0xadf398] */
    {   /* 005bf256 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf259 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf25b MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf25f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf260 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x7u));  /* 005bf261 MOV dword ptr [ESP + 0x48],0x7 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf269 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf26b MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf26f MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf273 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf278u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf273u; recomp_jump(c, 0x5bf278u); return;
}
__attribute__((noinline)) void fn_005bf278(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf278 MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf27a MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf27e CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf283u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf27eu; recomp_jump(c, 0x5bf283u); return;
}
__attribute__((noinline)) void fn_005bf283(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf283 MOV ECX,EAX */
    {   /* 005bf285 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf28au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf285u; recomp_jump(c, 0x5bf28au); return;
}
__attribute__((noinline)) void fn_005bf28a(X86 *RECOMP_CTX c) {
    {   /* 005bf28a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf28fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf28au; recomp_jump(c, 0x5bf28fu); return;
}
__attribute__((noinline)) void fn_005bf28f(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005bf28f MOV EBX,EAX */
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x868u)));  /* 005bf291 MOVZX EAX,byte ptr [EDI + 0x868] */
    {   /* 005bf298 CMP EBX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x5bf29au; recomp_jump(c, 0x5bf2aeu); return; }  /* 005bf29a JE 0x5bf2ae */
    c->eip = 0x5bf29au; recomp_jump(c, 0x5bf29cu); return;
}
__attribute__((noinline)) void fn_005bf29c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf29c MOV ECX,EDI */
    {   /* 005bf29e CALL 0x5bacc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf2a3u);
        recomp_call(c, 0x5bacc0u);
    }
    c->eip = 0x5bf29eu; recomp_jump(c, 0x5bf2a3u); return;
}
__attribute__((noinline)) void fn_005bf2a3(X86 *RECOMP_CTX c) {
    {   /* 005bf2a3 CMP EBX,ESI */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 005bf2a5 SETG CL */
    wr8((c->r[7] + 0x868u), (uint8_t)((uint8_t)c->r[1]));  /* 005bf2a8 MOV byte ptr [EDI + 0x868],CL */
    c->eip = 0x5bf2a8u; recomp_jump(c, 0x5bf2aeu); return;
}
__attribute__((noinline)) void fn_005bf2ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadebe0u);  /* 005bf2ae MOV EAX,dword ptr [0xadebe0] */
    {   /* 005bf2b3 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf2b8 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf2bb MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf2bd MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf2c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf2c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf2c3 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf2c5 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf2c9 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf2cd CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf2d2u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf2cdu; recomp_jump(c, 0x5bf2d2u); return;
}
__attribute__((noinline)) void fn_005bf2d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005bf2d2 MOV EAX,dword ptr [0xadf550] */
    {   /* 005bf2d7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf2da MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf2dc MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf2e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf2e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x8u));  /* 005bf2e2 MOV dword ptr [ESP + 0x48],0x8 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf2ea MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf2ec MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf2f0 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf2f4 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf2f9u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf2f4u; recomp_jump(c, 0x5bf2f9u); return;
}
__attribute__((noinline)) void fn_005bf2f9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf2f9 MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf2fb MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf2ff CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf304u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf2ffu; recomp_jump(c, 0x5bf304u); return;
}
__attribute__((noinline)) void fn_005bf304(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf304 MOV ECX,EAX */
    {   /* 005bf306 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf30bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf306u; recomp_jump(c, 0x5bf30bu); return;
}
__attribute__((noinline)) void fn_005bf30b(X86 *RECOMP_CTX c) {
    {   /* 005bf30b FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xadec98u);  /* 005bf30f MOV EAX,dword ptr [0xadec98] */
    {   /* 005bf314 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf319 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf31c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf31e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf322 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf323 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf324 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf326 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf32a MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf32e CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf333u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf32eu; recomp_jump(c, 0x5bf333u); return;
}
__attribute__((noinline)) void fn_005bf333(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005bf333 MOV EAX,dword ptr [0xadf550] */
    {   /* 005bf338 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf33b MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf33d MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf341 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf342 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x9u));  /* 005bf343 MOV dword ptr [ESP + 0x48],0x9 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf34b MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf34d MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf351 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf355 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf35au);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf355u; recomp_jump(c, 0x5bf35au); return;
}
__attribute__((noinline)) void fn_005bf35a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf35a MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf35c MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf360 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf365u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf360u; recomp_jump(c, 0x5bf365u); return;
}
__attribute__((noinline)) void fn_005bf365(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf365 MOV ECX,EAX */
    {   /* 005bf367 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf36cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf367u; recomp_jump(c, 0x5bf36cu); return;
}
__attribute__((noinline)) void fn_005bf36c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x880u)));  /* 005bf36c FLD float ptr [EDI + 0x880] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 005bf372 FLD float ptr [ESP + 0x10] */
    {   /* 005bf376 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bf378 FNSTSW AX */
    {   /* 005bf37a TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bf37du; recomp_jump(c, 0x5bf390u); return; }  /* 005bf37d JP 0x5bf390 */
    c->eip = 0x5bf37du; recomp_jump(c, 0x5bf37fu); return;
}
__attribute__((noinline)) void fn_005bf37f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x884u)));  /* 005bf37f FLD float ptr [EDI + 0x884] */
    fpush_st(c, 1);  /* 005bf385 FLD ST1 */
    {   /* 005bf387 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bf389 FNSTSW AX */
    {   /* 005bf38b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bf38eu; recomp_jump(c, 0x5bf3b9u); return; }  /* 005bf38e JNP 0x5bf3b9 */
    c->eip = 0x5bf38eu; recomp_jump(c, 0x5bf390u); return;
}
__attribute__((noinline)) void fn_005bf390(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005bf390 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 005bf394 FSTP float ptr [EDI + 0x884] */
        wrf32((c->r[7] + 0x884u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf39a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bf39b MOV ECX,EDI */
    wr32((c->r[7] + 0x880u), (uint32_t)(c->r[2]));  /* 005bf39d MOV dword ptr [EDI + 0x880],EDX */
    {   /* 005bf3a3 CALL 0x5b7040 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf3a8u);
        recomp_call(c, 0x5b7040u);
    }
    c->eip = 0x5bf3a3u; recomp_jump(c, 0x5bf3a8u); return;
}
__attribute__((noinline)) void fn_005bf3a8(X86 *RECOMP_CTX c) {
    {   /* 005bf3a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf3aa CALL 0x5b6600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf3afu);
        recomp_call(c, 0x5b6600u);
    }
    c->eip = 0x5bf3aau; recomp_jump(c, 0x5bf3afu); return;
}
__attribute__((noinline)) void fn_005bf3af(X86 *RECOMP_CTX c) {
    {   /* 005bf3af ADD ESP,0x4 */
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
    {   /* 005bf3b2 CALL 0x5b4660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf3b7u);
        recomp_call(c, 0x5b4660u);
    }
    c->eip = 0x5bf3b2u; recomp_jump(c, 0x5bf3b7u); return;
}
__attribute__((noinline)) void fn_005bf3b7(X86 *RECOMP_CTX c) {
    c->eip = 0x5bf3b7u; recomp_jump(c, 0x5bf3bbu); return;  /* 005bf3b7 JMP 0x5bf3bb */
}
__attribute__((noinline)) void fn_005bf3b9(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005bf3b9 FSTP ST0 */
    c->eip = 0x5bf3b9u; recomp_jump(c, 0x5bf3bbu); return;
}
__attribute__((noinline)) void fn_005bf3bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005bf3bb MOV EAX,dword ptr [0xade8b8] */
    {   /* 005bf3c0 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf3c5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf3c8 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf3ca MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf3ce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf3cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf3d0 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf3d2 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf3d6 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf3da CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf3dfu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf3dau; recomp_jump(c, 0x5bf3dfu); return;
}
__attribute__((noinline)) void fn_005bf3df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005bf3df MOV EAX,dword ptr [0xadf550] */
    {   /* 005bf3e4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf3e7 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf3e9 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf3ed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf3ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xau));  /* 005bf3ef MOV dword ptr [ESP + 0x48],0xa */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf3f7 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf3f9 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf3fd MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf401 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf406u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf401u; recomp_jump(c, 0x5bf406u); return;
}
__attribute__((noinline)) void fn_005bf406(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf406 MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf408 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf40c CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf411u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf40cu; recomp_jump(c, 0x5bf411u); return;
}
__attribute__((noinline)) void fn_005bf411(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf411 MOV ECX,EAX */
    {   /* 005bf413 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf418u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf413u; recomp_jump(c, 0x5bf418u); return;
}
__attribute__((noinline)) void fn_005bf418(X86 *RECOMP_CTX c) {
    {   /* 005bf418 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf41du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf418u; recomp_jump(c, 0x5bf41du); return;
}
__attribute__((noinline)) void fn_005bf41d(X86 *RECOMP_CTX c) {
    {   /* 005bf41d CMP EAX,dword ptr [EDI + 0x87c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[7] + 0x87cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf423u; recomp_jump(c, 0x5bf434u); return; }  /* 005bf423 JE 0x5bf434 */
    c->eip = 0x5bf423u; recomp_jump(c, 0x5bf425u); return;
}
__attribute__((noinline)) void fn_005bf425(X86 *RECOMP_CTX c) {
    {   /* 005bf425 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bf427 MOV ECX,EDI */
    wr32((c->r[7] + 0x87cu), (uint32_t)(c->r[0]));  /* 005bf429 MOV dword ptr [EDI + 0x87c],EAX */
    {   /* 005bf42f CALL 0x5b83c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf434u);
        recomp_call(c, 0x5b83c0u);
    }
    c->eip = 0x5bf42fu; recomp_jump(c, 0x5bf434u); return;
}
__attribute__((noinline)) void fn_005bf434(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4c8u);  /* 005bf434 MOV EAX,dword ptr [0xadf4c8] */
    {   /* 005bf439 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf43e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf441 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bf443 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bf447 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf448 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf449 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf44b MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf44f MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf453 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf458u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf453u; recomp_jump(c, 0x5bf458u); return;
}
__attribute__((noinline)) void fn_005bf458(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005bf458 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005bf45d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bf460 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bf462 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bf466 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf467 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xbu));  /* 005bf468 MOV dword ptr [ESP + 0x48],0xb */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bf470 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf472 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bf476 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bf47a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf47fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bf47au; recomp_jump(c, 0x5bf47fu); return;
}
__attribute__((noinline)) void fn_005bf47f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf47f MOV ECX,EDI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bf481 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bf485 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf48au);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bf485u; recomp_jump(c, 0x5bf48au); return;
}
__attribute__((noinline)) void fn_005bf48a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf48a MOV ECX,EAX */
    {   /* 005bf48c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf491u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf48cu; recomp_jump(c, 0x5bf491u); return;
}
__attribute__((noinline)) void fn_005bf491(X86 *RECOMP_CTX c) {
    {   /* 005bf491 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf496u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf491u; recomp_jump(c, 0x5bf496u); return;
}
__attribute__((noinline)) void fn_005bf496(X86 *RECOMP_CTX c) {
    {   /* 005bf496 CMP EAX,dword ptr [EDI + 0x870] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[7] + 0x870u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf49cu; recomp_jump(c, 0x5bf4abu); return; }  /* 005bf49c JE 0x5bf4ab */
    c->eip = 0x5bf49cu; recomp_jump(c, 0x5bf49eu); return;
}
__attribute__((noinline)) void fn_005bf49e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf49e MOV ECX,EDI */
    wr32((c->r[7] + 0x870u), (uint32_t)(c->r[0]));  /* 005bf4a0 MOV dword ptr [EDI + 0x870],EAX */
    {   /* 005bf4a6 CALL 0x5b7bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf4abu);
        recomp_call(c, 0x5b7bf0u);
    }
    c->eip = 0x5bf4a6u; recomp_jump(c, 0x5bf4abu); return;
}
__attribute__((noinline)) void fn_005bf4ab(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf4ab MOV ECX,EDI */
    {   /* 005bf4ad CALL 0x5bb460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf4b2u);
        recomp_call(c, 0x5bb460u);
    }
    c->eip = 0x5bf4adu; recomp_jump(c, 0x5bf4b2u); return;
}
__attribute__((noinline)) void fn_005bf4b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005bf4b2 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 005bf4b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bf4b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bf4b8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bf4b9 MOV dword ptr FS:[0x0],ECX */
    {   /* 005bf4c0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bf4c1 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bf4c4 RET */
}
__attribute__((noinline)) void fn_005bf4d0(X86 *RECOMP_CTX c) {
    {   /* 005bf4d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf4d1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf4d3 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bf4d8 MOV ESI,ECX */
    {   /* 005bf4da CALL 0x56c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf4dfu);
        recomp_call(c, 0x56c460u);
    }
    c->eip = 0x5bf4dau; recomp_jump(c, 0x5bf4dfu); return;
}
__attribute__((noinline)) void fn_005bf4df(X86 *RECOMP_CTX c) {
    {   /* 005bf4df ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bf4e2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bf4e4u; recomp_jump(c, 0x5bf50du); return; }  /* 005bf4e4 JNE 0x5bf50d */
    c->eip = 0x5bf4e4u; recomp_jump(c, 0x5bf4e6u); return;
}
__attribute__((noinline)) void fn_005bf4e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bf4e6 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bf4e9 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf4ee CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf4f3u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf4eeu; recomp_jump(c, 0x5bf4f3u); return;
}
__attribute__((noinline)) void fn_005bf4f3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005bf4f3 FLD float ptr [0x9eb4e0] */
    {   /* 005bf4f9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bf4fb FNSTSW AX */
    {   /* 005bf4fd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bf500u; recomp_jump(c, 0x5bf50du); return; }  /* 005bf500 JP 0x5bf50d */
    c->eip = 0x5bf500u; recomp_jump(c, 0x5bf502u); return;
}
__attribute__((noinline)) void fn_005bf502(X86 *RECOMP_CTX c) {
    {   /* 005bf502 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bf504 MOV ECX,ESI */
    {   /* 005bf506 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf50bu);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5bf506u; recomp_jump(c, 0x5bf50bu); return;
}
__attribute__((noinline)) void fn_005bf50b(X86 *RECOMP_CTX c) {
    {   /* 005bf50b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bf50c RET */
}
__attribute__((noinline)) void fn_005bf50d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x8d0u))) & 0xffu);  /* 005bf50d MOV AL,byte ptr [ESI + 0x8d0] */
    {   /* 005bf513 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bf515u; recomp_jump(c, 0x5bf565u); return; }  /* 005bf515 JNE 0x5bf565 */
    c->eip = 0x5bf515u; recomp_jump(c, 0x5bf517u); return;
}
__attribute__((noinline)) void fn_005bf517(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae349cu)) & 0xffu);  /* 005bf517 MOV AL,byte ptr [0xae349c] */
    {   /* 005bf51c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bf51eu; recomp_jump(c, 0x5bf565u); return; }  /* 005bf51e JNE 0x5bf565 */
    c->eip = 0x5bf51eu; recomp_jump(c, 0x5bf520u); return;
}
__attribute__((noinline)) void fn_005bf520(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bf520 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005bf526 MOV EAX,dword ptr [ECX] */
    {   /* 005bf528 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf529 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bf52fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bf529u; recomp_jump(c, 0x5bf52fu); return;
}
__attribute__((noinline)) void fn_005bf52f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005bf52f MOV EDI,EAX */
    {   /* 005bf531 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf533u; recomp_jump(c, 0x5bf564u); return; }  /* 005bf533 JE 0x5bf564 */
    c->eip = 0x5bf533u; recomp_jump(c, 0x5bf535u); return;
}
__attribute__((noinline)) void fn_005bf535(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bf535 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bf53b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf540 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf545 CALL 0x5ef420 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf54au);
        recomp_call(c, 0x5ef420u);
    }
    c->eip = 0x5bf545u; recomp_jump(c, 0x5bf54au); return;
}
__attribute__((noinline)) void fn_005bf54a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7ee4u);  /* 005bf54a MOV ECX,dword ptr [0xad7ee4] */
    c->r[2] = rd32(0xad51d4u);  /* 005bf550 MOV EDX,dword ptr [0xad51d4] */
    {   /* 005bf556 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf55b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf55c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bf55d MOV ECX,EDI */
    {   /* 005bf55f CALL 0x470190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf564u);
        recomp_call(c, 0x470190u);
    }
    c->eip = 0x5bf55fu; recomp_jump(c, 0x5bf564u); return;
}
__attribute__((noinline)) void fn_005bf564(X86 *RECOMP_CTX c) {
    {   /* 005bf564 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5bf564u; recomp_jump(c, 0x5bf565u); return;
}
__attribute__((noinline)) void fn_005bf565(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bf565 MOV ECX,ESI */
    {   /* 005bf567 CALL 0x5beec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf56cu);
        recomp_call(c, 0x5beec0u);
    }
    c->eip = 0x5bf567u; recomp_jump(c, 0x5bf56cu); return;
}
__attribute__((noinline)) void fn_005bf56c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bf56c MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bf572 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf574 CALL 0x5f4550 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf579u);
        recomp_call(c, 0x5f4550u);
    }
    c->eip = 0x5bf574u; recomp_jump(c, 0x5bf579u); return;
}
__attribute__((noinline)) void fn_005bf579(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[6] + 0x8a0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f431cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005bf585 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bf586 MOV ECX,ESI */
    {   /* 005bf588 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf58b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf590 CALL 0x5b4370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf595u);
        recomp_call(c, 0x5b4370u);
    }
    c->eip = 0x5bf590u; recomp_jump(c, 0x5bf595u); return;
}
__attribute__((noinline)) void fn_005bf595(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8ecu));  /* 005bf595 MOV ECX,dword ptr [ESI + 0x8ec] */
    {   /* 005bf59b CALL 0x570f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf5a0u);
        recomp_call(c, 0x570f90u);
    }
    c->eip = 0x5bf59bu; recomp_jump(c, 0x5bf5a0u); return;
}
__attribute__((noinline)) void fn_005bf5a0(X86 *RECOMP_CTX c) {
    {   /* 005bf5a0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf5a2u; recomp_jump(c, 0x5bf50bu); return; }  /* 005bf5a2 JE 0x5bf50b */
    c->eip = 0x5bf5a2u; recomp_jump(c, 0x5bf5a8u); return;
}
__attribute__((noinline)) void fn_005bf5a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8ecu));  /* 005bf5a8 MOV ECX,dword ptr [ESI + 0x8ec] */
    {   /* 005bf5ae CALL 0x570fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf5b3u);
        recomp_call(c, 0x570fa0u);
    }
    c->eip = 0x5bf5aeu; recomp_jump(c, 0x5bf5b3u); return;
}
__attribute__((noinline)) void fn_005bf5b3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bf5b3 MOV ECX,ESI */
    {   /* 005bf5b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5bf5b6u; recomp_jump(c, 0x5b4940u); return;  /* 005bf5b6 JMP 0x5b4940 */
}
__attribute__((noinline)) void fn_005bf5c0(X86 *RECOMP_CTX c) {
    {   /* 005bf5c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bf5c1 MOV ESI,ECX */
    {   /* 005bf5c3 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf5c8u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5bf5c3u; recomp_jump(c, 0x5bf5c8u); return;
}
__attribute__((noinline)) void fn_005bf5c8(X86 *RECOMP_CTX c) {
    {   /* 005bf5c8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 005bf5ca MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005bf5cd MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005bf5d0 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005bf5d3 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 005bf5d6 MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 005bf5d9 MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 005bf5dc MOV dword ptr [ESI + 0x48],EAX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 005bf5df MOV dword ptr [ESI + 0x44],EAX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 005bf5e2 MOV dword ptr [ESI + 0x4c],EAX */
    wr32(c->r[6], (uint32_t)(0xa29b8cu));  /* 005bf5e5 MOV dword ptr [ESI],0xa29b8c */
    wr8((c->r[6] + 0x50u), (uint8_t)(0xffu));  /* 005bf5eb MOV byte ptr [ESI + 0x50],0xff */
    c->r[0] = c->r[6];  /* 005bf5ef MOV EAX,ESI */
    {   /* 005bf5f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bf5f2 RET */
}
__attribute__((noinline)) void fn_005bf600(X86 *RECOMP_CTX c) {
    c->r[0] = 0x419u;  /* 005bf600 MOV EAX,0x419 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bf605 RET */
}
__attribute__((noinline)) void fn_005bf610(X86 *RECOMP_CTX c) {
    {   /* 005bf610 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf612 PUSH 0x9837d8 */
        uint32_t v_ = 0x9837d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005bf617 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005bf61d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005bf61e MOV dword ptr FS:[0x0],ESP */
    {   /* 005bf625 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf626 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bf627 MOV ESI,ECX */
    {   /* 005bf629 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 005bf62a MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa29b8cu));  /* 005bf62e MOV dword ptr [ESI],0xa29b8c */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 005bf634 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 005bf637 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005bf639 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x5bf641u; recomp_jump(c, 0x5bf653u); return; }  /* 005bf641 JE 0x5bf653 */
    c->eip = 0x5bf641u; recomp_jump(c, 0x5bf643u); return;
}
__attribute__((noinline)) void fn_005bf643(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bf643 MOV ECX,EDI */
    {   /* 005bf645 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf64au);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5bf645u; recomp_jump(c, 0x5bf64au); return;
}
__attribute__((noinline)) void fn_005bf64a(X86 *RECOMP_CTX c) {
    {   /* 005bf64a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf64b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf650u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bf64bu; recomp_jump(c, 0x5bf650u); return;
}
__attribute__((noinline)) void fn_005bf650(X86 *RECOMP_CTX c) {
    {   /* 005bf650 ADD ESP,0x4 */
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
    c->eip = 0x5bf650u; recomp_jump(c, 0x5bf653u); return;
}
__attribute__((noinline)) void fn_005bf653(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bf653 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 005bf655 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 005bf65d CALL 0x578930 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf662u);
        recomp_call(c, 0x578930u);
    }
    c->eip = 0x5bf65du; recomp_jump(c, 0x5bf662u); return;
}
__attribute__((noinline)) void fn_005bf662(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005bf662 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005bf666 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bf667 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bf668 MOV dword ptr FS:[0x0],ECX */
    {   /* 005bf66f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bf672 RET */
}
__attribute__((noinline)) void fn_005bf680(X86 *RECOMP_CTX c) {
    {   /* 005bf680 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf681 PUSH 0x419 */
        uint32_t v_ = 0x419u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf686 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf68bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5bf686u; recomp_jump(c, 0x5bf68bu); return;
}
__attribute__((noinline)) void fn_005bf68b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005bf68b MOV EDI,EAX */
    {   /* 005bf68d ADD ESP,0x4 */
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
    {   /* 005bf690 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf692u; recomp_jump(c, 0x5bf73fu); return; }  /* 005bf692 JE 0x5bf73f */
    c->eip = 0x5bf692u; recomp_jump(c, 0x5bf698u); return;
}
__attribute__((noinline)) void fn_005bf698(X86 *RECOMP_CTX c) {
    {   /* 005bf698 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bf699 MOV ECX,EDI */
    {   /* 005bf69b CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf6a0u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5bf69bu; recomp_jump(c, 0x5bf6a0u); return;
}
__attribute__((noinline)) void fn_005bf6a0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005bf6a0 MOV ESI,EAX */
    {   /* 005bf6a2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf6a4u; recomp_jump(c, 0x5bf73eu); return; }  /* 005bf6a4 JE 0x5bf73e */
    c->eip = 0x5bf6a4u; recomp_jump(c, 0x5bf6aau); return;
}
__attribute__((noinline)) void fn_005bf6aa(X86 *RECOMP_CTX c) {
    {   /* 005bf6aa PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf6af PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bf6b4 MOV ECX,EDI */
    {   /* 005bf6b6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf6bbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bf6b6u; recomp_jump(c, 0x5bf6bbu); return;
}
__attribute__((noinline)) void fn_005bf6bb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bf6bb MOV ECX,ESI */
    {   /* 005bf6bd CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf6c2u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5bf6bdu; recomp_jump(c, 0x5bf6c2u); return;
}
__attribute__((noinline)) void fn_005bf6c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 005bf6c2 MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 005bf6c7 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 005bf6ca CALL 0x6929d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf6cfu);
        recomp_call(c, 0x6929d0u);
    }
    c->eip = 0x5bf6cau; recomp_jump(c, 0x5bf6cfu); return;
}
__attribute__((noinline)) void fn_005bf6cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 005bf6cf MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 005bf6d2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf6d4u; recomp_jump(c, 0x5bf6ecu); return; }  /* 005bf6d4 JE 0x5bf6ec */
    c->eip = 0x5bf6d4u; recomp_jump(c, 0x5bf6d6u); return;
}
__attribute__((noinline)) void fn_005bf6d6(X86 *RECOMP_CTX c) {
    {   /* 005bf6d6 CALL 0x56c360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf6dbu);
        recomp_call(c, 0x56c360u);
    }
    c->eip = 0x5bf6d6u; recomp_jump(c, 0x5bf6dbu); return;
}
__attribute__((noinline)) void fn_005bf6db(X86 *RECOMP_CTX c) {
    {   /* 005bf6db CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5bf6deu; recomp_jump(c, 0x5bf6ecu); return; }  /* 005bf6de JNE 0x5bf6ec */
    c->eip = 0x5bf6deu; recomp_jump(c, 0x5bf6e0u); return;
}
__attribute__((noinline)) void fn_005bf6e0(X86 *RECOMP_CTX c) {
    {   /* 005bf6e0 CALL 0x56fd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf6e5u);
        recomp_call(c, 0x56fd60u);
    }
    c->eip = 0x5bf6e0u; recomp_jump(c, 0x5bf6e5u); return;
}
__attribute__((noinline)) void fn_005bf6e5(X86 *RECOMP_CTX c) {
    {   /* 005bf6e5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bf6e6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5bf6e7u; recomp_jump(c, 0x56f340u); return;  /* 005bf6e7 JMP 0x56f340 */
}
__attribute__((noinline)) void fn_005bf6ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005bf6ec MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005bf6ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf6f1u; recomp_jump(c, 0x5bf737u); return; }  /* 005bf6f1 JE 0x5bf737 */
    c->eip = 0x5bf6f1u; recomp_jump(c, 0x5bf6f3u); return;
}
__attribute__((noinline)) void fn_005bf6f3(X86 *RECOMP_CTX c) {
    {   /* 005bf6f3 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf6f8 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf6fdu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5bf6f8u; recomp_jump(c, 0x5bf6fdu); return;
}
__attribute__((noinline)) void fn_005bf6fd(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005bf6fd MOV ESI,EAX */
    {   /* 005bf6ff ADD ESP,0x4 */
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
    {   /* 005bf702 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bf704u; recomp_jump(c, 0x5bf737u); return; }  /* 005bf704 JE 0x5bf737 */
    c->eip = 0x5bf704u; recomp_jump(c, 0x5bf706u); return;
}
__attribute__((noinline)) void fn_005bf706(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bf706 MOV ECX,ESI */
    {   /* 005bf708 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf70du);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5bf708u; recomp_jump(c, 0x5bf70du); return;
}
__attribute__((noinline)) void fn_005bf70d(X86 *RECOMP_CTX c) {
    {   /* 005bf70d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bf70f MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 005bf711 MOV EDI,EAX */
    {   /* 005bf713 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf718u);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x5bf713u; recomp_jump(c, 0x5bf718u); return;
}
__attribute__((noinline)) void fn_005bf718(X86 *RECOMP_CTX c) {
    {   /* 005bf718 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf71d PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bf722 MOV ECX,ESI */
    {   /* 005bf724 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf729u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bf724u; recomp_jump(c, 0x5bf729u); return;
}
__attribute__((noinline)) void fn_005bf729(X86 *RECOMP_CTX c) {
    {   /* 005bf729 CALL 0x59ceb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf72eu);
        recomp_call(c, 0x59ceb0u);
    }
    c->eip = 0x5bf729u; recomp_jump(c, 0x5bf72eu); return;
}
__attribute__((noinline)) void fn_005bf72e(X86 *RECOMP_CTX c) {
    {   /* 005bf72e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bf730 MOV ECX,EDI */
    {   /* 005bf732 CALL 0x590f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf737u);
        recomp_call(c, 0x590f00u);
    }
    c->eip = 0x5bf732u; recomp_jump(c, 0x5bf737u); return;
}
__attribute__((noinline)) void fn_005bf737(X86 *RECOMP_CTX c) {
    {   /* 005bf737 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bf738 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5bf739u; recomp_jump(c, 0x56f340u); return;  /* 005bf739 JMP 0x56f340 */
}
__attribute__((noinline)) void fn_005bf73e(X86 *RECOMP_CTX c) {
    {   /* 005bf73e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5bf73eu; recomp_jump(c, 0x5bf73fu); return;
}
__attribute__((noinline)) void fn_005bf73f(X86 *RECOMP_CTX c) {
    {   /* 005bf73f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bf740 RET */
}
__attribute__((noinline)) void fn_005bf750(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005bf750 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005bf754 DEC EAX */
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
    {   /* 005bf755 CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5bf758u; recomp_jump(c, 0x5bf790u); return; }  /* 005bf758 JA 0x5bf790 */
    c->eip = 0x5bf758u; recomp_jump(c, 0x5bf75au); return;
}
__attribute__((noinline)) void fn_005bf75a(X86 *RECOMP_CTX c) {
    {   /* 005bf75a JMP dword ptr [EAX*0x4 + 0x5bf794] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5bf794u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005bf761(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005bf761 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[0]));  /* 005bf765 MOV dword ptr [ECX + 0x2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005bf768 RET 0x8 */
}
__attribute__((noinline)) void fn_005bf76b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005bf76b MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[2]));  /* 005bf76f MOV dword ptr [ECX + 0x30],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005bf772 RET 0x8 */
}
__attribute__((noinline)) void fn_005bf775(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005bf775 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[0]));  /* 005bf779 MOV dword ptr [ECX + 0x34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005bf77c RET 0x8 */
}
__attribute__((noinline)) void fn_005bf77f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005bf77f MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[2]));  /* 005bf783 MOV dword ptr [ECX + 0x38],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005bf786 RET 0x8 */
}
__attribute__((noinline)) void fn_005bf789(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005bf789 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005bf78d MOV dword ptr [ECX + 0x28],EAX */
    c->eip = 0x5bf78du; recomp_jump(c, 0x5bf790u); return;
}
__attribute__((noinline)) void fn_005bf790(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005bf790 RET 0x8 */
}
__attribute__((noinline)) void fn_005bf7b0(X86 *RECOMP_CTX c) {
    {   /* 005bf7b0 SUB ESP,0x8 */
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
    {   /* 005bf7b3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005bf7b4 MOV EBX,ECX */
    {   /* 005bf7b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x30u));  /* 005bf7b7 MOV ESI,dword ptr [EBX + 0x30] */
    {   /* 005bf7ba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bf7bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x34u));  /* 005bf7bd MOV EDI,dword ptr [EBX + 0x34] */
    if (c->eflags_zf) { c->eip = 0x5bf7c0u; recomp_jump(c, 0x5bf870u); return; }  /* 005bf7c0 JE 0x5bf870 */
    c->eip = 0x5bf7c0u; recomp_jump(c, 0x5bf7c6u); return;
}
__attribute__((noinline)) void fn_005bf7c6(X86 *RECOMP_CTX c) {
    {   /* 005bf7c6 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bf7cb MOV ECX,ESI */
    {   /* 005bf7cd CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf7d2u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf7cdu; recomp_jump(c, 0x5bf7d2u); return;
}
__attribute__((noinline)) void fn_005bf7d2(X86 *RECOMP_CTX c) {
    {   /* 005bf7d2 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf7d7u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf7d2u; recomp_jump(c, 0x5bf7d7u); return;
}
__attribute__((noinline)) void fn_005bf7d7(X86 *RECOMP_CTX c) {
    {   /* 005bf7d7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf7d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005bf7db MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005bf7df CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf7e4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5bf7dfu; recomp_jump(c, 0x5bf7e4u); return;
}
__attribute__((noinline)) void fn_005bf7e4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x38u)));  /* 005bf7e4 FLD float ptr [EAX + 0x38] */
    {   /* 005bf7e7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf7ecu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf7e7u; recomp_jump(c, 0x5bf7ecu); return;
}
__attribute__((noinline)) void fn_005bf7ec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bf7ec MOV ECX,EAX */
    c->r[0] = 0x77777777u;  /* 005bf7ee MOV EAX,0x77777777 */
    imul32(c, (uint32_t)(c->r[1]));  /* 005bf7f3 IMUL ECX */
    {   /* 005bf7f5 SUB EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    c->r[2] = sar32_f(c, c->r[2], 0x6u);  /* 005bf7f7 SAR EDX,0x6 */
    c->r[0] = c->r[2];  /* 005bf7fa MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 005bf7fc SHR EAX,0x1f */
    {   /* 005bf7ff ADD EAX,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005bf801 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005bf805 ADD ESP,0x4 */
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
    c->r[1] = c->r[7];  /* 005bf808 MOV ECX,EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005bf80a FILD dword ptr [ESP + 0x10] */
    {   /* 005bf80e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf811 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf816 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf81bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bf816u; recomp_jump(c, 0x5bf81bu); return;
}
__attribute__((noinline)) void fn_005bf81b(X86 *RECOMP_CTX c) {
    {   /* 005bf81b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf81d PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bf822 MOV ECX,EDI */
    {   /* 005bf824 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf829u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bf824u; recomp_jump(c, 0x5bf829u); return;
}
__attribute__((noinline)) void fn_005bf829(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005bf829 FILD dword ptr [ESP + 0x10] */
    {   /* 005bf82d PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bf832 MOV ECX,ESI */
    {   /* 005bf834 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf838 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf83du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf838u; recomp_jump(c, 0x5bf83du); return;
}
__attribute__((noinline)) void fn_005bf83d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 005bf83d FLD float ptr [ESP + 0x10] */
    {   /* 005bf841 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bf843 FNSTSW AX */
    {   /* 005bf845 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bf848u; recomp_jump(c, 0x5bf870u); return; }  /* 005bf848 JNP 0x5bf870 */
    c->eip = 0x5bf848u; recomp_jump(c, 0x5bf84au); return;
}
__attribute__((noinline)) void fn_005bf84a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005bf84a MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005bf84e MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[3]);  /* 005bf852 MOV EDX,dword ptr [EBX] */
    {   /* 005bf854 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf855 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005bf856 MOV ECX,EBX */
    {   /* 005bf858 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bf85bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bf858u; recomp_jump(c, 0x5bf85bu); return;
}
__attribute__((noinline)) void fn_005bf85b(X86 *RECOMP_CTX c) {
    {   /* 005bf85b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf85d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf85f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf861 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf866u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5bf861u; recomp_jump(c, 0x5bf866u); return;
}
__attribute__((noinline)) void fn_005bf866(X86 *RECOMP_CTX c) {
    {   /* 005bf866 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 005bf869 MOV ECX,EAX */
    {   /* 005bf86b CALL 0x570ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf870u);
        recomp_call(c, 0x570ab0u);
    }
    c->eip = 0x5bf86bu; recomp_jump(c, 0x5bf870u); return;
}
__attribute__((noinline)) void fn_005bf870(X86 *RECOMP_CTX c) {
    {   /* 005bf870 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bf871 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bf872 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bf873 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005bf876 RET 0x8 */
}
__attribute__((noinline)) void fn_005bf880(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005bf880 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005bf884 DEC EAX */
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
    {   /* 005bf885 CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5bf888u; recomp_jump(c, 0x5bf8afu); return; }  /* 005bf888 JA 0x5bf8af */
    c->eip = 0x5bf888u; recomp_jump(c, 0x5bf88au); return;
}
__attribute__((noinline)) void fn_005bf88a(X86 *RECOMP_CTX c) {
    {   /* 005bf88a JMP dword ptr [EAX*0x4 + 0x5bf8b4] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5bf8b4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005bf891(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 005bf891 MOV EAX,dword ptr [ECX + 0x28] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bf894 RET 0x4 */
}
__attribute__((noinline)) void fn_005bf897(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x2cu));  /* 005bf897 MOV EAX,dword ptr [ECX + 0x2c] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bf89a RET 0x4 */
}
__attribute__((noinline)) void fn_005bf89d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 005bf89d MOV EAX,dword ptr [ECX + 0x30] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bf8a0 RET 0x4 */
}
__attribute__((noinline)) void fn_005bf8a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 005bf8a3 MOV EAX,dword ptr [ECX + 0x34] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bf8a6 RET 0x4 */
}
__attribute__((noinline)) void fn_005bf8a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 005bf8a9 MOV EAX,dword ptr [ECX + 0x38] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bf8ac RET 0x4 */
}
__attribute__((noinline)) void fn_005bf8af(X86 *RECOMP_CTX c) {
    {   /* 005bf8af XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bf8b1 RET 0x4 */
}
__attribute__((noinline)) void fn_005bf8d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005bf8d0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005bf8d4 SUB ESP,0x8 */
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
    {   /* 005bf8d7 CMP EAX,0x5 */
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
    {   /* 005bf8da PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bf8db MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5bf8ddu; recomp_jump(c, 0x5bfae1u); return; }  /* 005bf8dd JNE 0x5bfae1 */
    c->eip = 0x5bf8ddu; recomp_jump(c, 0x5bf8e3u); return;
}
__attribute__((noinline)) void fn_005bf8e3(X86 *RECOMP_CTX c) {
    {   /* 005bf8e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf8e4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf8e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf8e8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf8edu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5bf8e8u; recomp_jump(c, 0x5bf8edu); return;
}
__attribute__((noinline)) void fn_005bf8ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bf8ed MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bf8f0 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bf8f3 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bf8f8 MOV EDI,EAX */
    {   /* 005bf8fa CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf8ffu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf8fau; recomp_jump(c, 0x5bf8ffu); return;
}
__attribute__((noinline)) void fn_005bf8ff(X86 *RECOMP_CTX c) {
    {   /* 005bf8ff FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bf903 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bf906 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf90b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf910u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf90bu; recomp_jump(c, 0x5bf910u); return;
}
__attribute__((noinline)) void fn_005bf910(X86 *RECOMP_CTX c) {
    {   /* 005bf910 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf914 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf919u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5bf914u; recomp_jump(c, 0x5bf919u); return;
}
__attribute__((noinline)) void fn_005bf919(X86 *RECOMP_CTX c) {
    {   /* 005bf919 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf91d CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf922u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5bf91du; recomp_jump(c, 0x5bf922u); return;
}
__attribute__((noinline)) void fn_005bf922(X86 *RECOMP_CTX c) {
    {   /* 005bf922 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005bf928 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005bf92b FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005bf92f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf934u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf92fu; recomp_jump(c, 0x5bf934u); return;
}
__attribute__((noinline)) void fn_005bf934(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bf934 MOV ECX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005bf937 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005bf93b FILD dword ptr [ESP + 0x14] */
    {   /* 005bf93f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf943 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf948u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5bf943u; recomp_jump(c, 0x5bf948u); return;
}
__attribute__((noinline)) void fn_005bf948(X86 *RECOMP_CTX c) {
    {   /* 005bf948 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bf94c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bf94f PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf954 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf958 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf95du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf958u; recomp_jump(c, 0x5bf95du); return;
}
__attribute__((noinline)) void fn_005bf95d(X86 *RECOMP_CTX c) {
    {   /* 005bf95d FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005bf961 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bf967 FNSTSW AX */
    {   /* 005bf969 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bf96cu; recomp_jump(c, 0x5bf9ccu); return; }  /* 005bf96c JNP 0x5bf9cc */
    c->eip = 0x5bf96cu; recomp_jump(c, 0x5bf96eu); return;
}
__attribute__((noinline)) void fn_005bf96e(X86 *RECOMP_CTX c) {
    {   /* 005bf96e CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf973u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5bf96eu; recomp_jump(c, 0x5bf973u); return;
}
__attribute__((noinline)) void fn_005bf973(X86 *RECOMP_CTX c) {
    {   /* 005bf973 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf977 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf97cu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5bf977u; recomp_jump(c, 0x5bf97cu); return;
}
__attribute__((noinline)) void fn_005bf97c(X86 *RECOMP_CTX c) {
    {   /* 005bf97c FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005bf982 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005bf985 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005bf989 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf98eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf989u; recomp_jump(c, 0x5bf98eu); return;
}
__attribute__((noinline)) void fn_005bf98e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bf98e MOV ECX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005bf991 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005bf995 FILD dword ptr [ESP + 0x14] */
    {   /* 005bf999 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf99d CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf9a2u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5bf99du; recomp_jump(c, 0x5bf9a2u); return;
}
__attribute__((noinline)) void fn_005bf9a2(X86 *RECOMP_CTX c) {
    {   /* 005bf9a2 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bf9a6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bf9a9 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bf9ae FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf9b2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf9b7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bf9b2u; recomp_jump(c, 0x5bf9b7u); return;
}
__attribute__((noinline)) void fn_005bf9b7(X86 *RECOMP_CTX c) {
    {   /* 005bf9b7 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005bf9bb FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bf9c1 FNSTSW AX */
    {   /* 005bf9c3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bf9c6u; recomp_jump(c, 0x5bfa83u); return; }  /* 005bf9c6 JP 0x5bfa83 */
    c->eip = 0x5bf9c6u; recomp_jump(c, 0x5bf9ccu); return;
}
__attribute__((noinline)) void fn_005bf9cc(X86 *RECOMP_CTX c) {
    {   /* 005bf9cc CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf9d1u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5bf9ccu; recomp_jump(c, 0x5bf9d1u); return;
}
__attribute__((noinline)) void fn_005bf9d1(X86 *RECOMP_CTX c) {
    {   /* 005bf9d1 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf9d5 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf9dau);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5bf9d5u; recomp_jump(c, 0x5bf9dau); return;
}
__attribute__((noinline)) void fn_005bf9da(X86 *RECOMP_CTX c) {
    {   /* 005bf9da FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005bf9e0 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005bf9e3 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005bf9e7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bf9ecu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bf9e7u; recomp_jump(c, 0x5bf9ecu); return;
}
__attribute__((noinline)) void fn_005bf9ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bf9ec MOV ECX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005bf9ef MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005bf9f3 FILD dword ptr [ESP + 0x14] */
    {   /* 005bf9f7 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bf9fb CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfa00u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5bf9fbu; recomp_jump(c, 0x5bfa00u); return;
}
__attribute__((noinline)) void fn_005bfa00(X86 *RECOMP_CTX c) {
    {   /* 005bfa00 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bfa04 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bfa07 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfa0c FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bfa10 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfa15u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bfa10u; recomp_jump(c, 0x5bfa15u); return;
}
__attribute__((noinline)) void fn_005bfa15(X86 *RECOMP_CTX c) {
    {   /* 005bfa15 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005bfa19 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bfa1f FNSTSW AX */
    {   /* 005bfa21 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bfa24u; recomp_jump(c, 0x5bfa30u); return; }  /* 005bfa24 JP 0x5bfa30 */
    c->eip = 0x5bfa24u; recomp_jump(c, 0x5bfa26u); return;
}
__attribute__((noinline)) void fn_005bfa26(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005bfa26 MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x5bfa2eu; recomp_jump(c, 0x5bfa8bu); return;  /* 005bfa2e JMP 0x5bfa8b */
}
__attribute__((noinline)) void fn_005bfa30(X86 *RECOMP_CTX c) {
    {   /* 005bfa30 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfa35u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5bfa30u; recomp_jump(c, 0x5bfa35u); return;
}
__attribute__((noinline)) void fn_005bfa35(X86 *RECOMP_CTX c) {
    {   /* 005bfa35 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bfa39 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfa3eu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5bfa39u; recomp_jump(c, 0x5bfa3eu); return;
}
__attribute__((noinline)) void fn_005bfa3e(X86 *RECOMP_CTX c) {
    {   /* 005bfa3e FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005bfa44 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005bfa47 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005bfa4b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfa50u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bfa4bu; recomp_jump(c, 0x5bfa50u); return;
}
__attribute__((noinline)) void fn_005bfa50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bfa50 MOV ECX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005bfa53 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005bfa57 FILD dword ptr [ESP + 0x14] */
    {   /* 005bfa5b FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bfa5f CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfa64u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5bfa5fu; recomp_jump(c, 0x5bfa64u); return;
}
__attribute__((noinline)) void fn_005bfa64(X86 *RECOMP_CTX c) {
    {   /* 005bfa64 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bfa68 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bfa6b PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfa70 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bfa74 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfa79u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bfa74u; recomp_jump(c, 0x5bfa79u); return;
}
__attribute__((noinline)) void fn_005bfa79(X86 *RECOMP_CTX c) {
    {   /* 005bfa79 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005bfa7d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5bfa81u; recomp_jump(c, 0x5bfa8bu); return;  /* 005bfa81 JMP 0x5bfa8b */
}
__attribute__((noinline)) void fn_005bfa83(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 005bfa83 MOV dword ptr [ESP + 0x14],0x3f800000 */
    c->eip = 0x5bfa83u; recomp_jump(c, 0x5bfa8bu); return;
}
__attribute__((noinline)) void fn_005bfa8b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bfa8b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bfa8e PUSH 0xc97423f0 */
        uint32_t v_ = 0xc97423f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfa93 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfa98 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfa9du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bfa98u; recomp_jump(c, 0x5bfa9du); return;
}
__attribute__((noinline)) void fn_005bfa9d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005bfa9d FLD float ptr [ESP + 0xc] */
    {   /* 005bfaa1 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005bfaa5 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005bfaa9 FADD float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005bfaad FADD float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005bfab3 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfab8u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bfab3u; recomp_jump(c, 0x5bfab8u); return;
}
__attribute__((noinline)) void fn_005bfab8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005bfab8 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005bfabc FILD dword ptr [ESP + 0x14] */
    {   /* 005bfac0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bfac1 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bfac4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bfac7 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfacc CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfad1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bfaccu; recomp_jump(c, 0x5bfad1u); return;
}
__attribute__((noinline)) void fn_005bfad1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bfad1 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bfad4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfad6 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfadb CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfae0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bfadbu; recomp_jump(c, 0x5bfae0u); return;
}
__attribute__((noinline)) void fn_005bfae0(X86 *RECOMP_CTX c) {
    {   /* 005bfae0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5bfae0u; recomp_jump(c, 0x5bfae1u); return;
}
__attribute__((noinline)) void fn_005bfae1(X86 *RECOMP_CTX c) {
    {   /* 005bfae1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bfae2 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005bfae5 RET 0x8 */
}
__attribute__((noinline)) void fn_005bfb00(X86 *RECOMP_CTX c) {
    {   /* 005bfb00 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bfb05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bfb06 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa29bccu));  /* 005bfb08 MOV dword ptr [ESI],0xa29bcc */
    if (c->eflags_zf) { c->eip = 0x5bfb0eu; recomp_jump(c, 0x5bfb19u); return; }  /* 005bfb0e JE 0x5bfb19 */
    c->eip = 0x5bfb0eu; recomp_jump(c, 0x5bfb10u); return;
}
__attribute__((noinline)) void fn_005bfb10(X86 *RECOMP_CTX c) {
    {   /* 005bfb10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb11 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb16u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bfb11u; recomp_jump(c, 0x5bfb16u); return;
}
__attribute__((noinline)) void fn_005bfb16(X86 *RECOMP_CTX c) {
    {   /* 005bfb16 ADD ESP,0x4 */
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
    c->eip = 0x5bfb16u; recomp_jump(c, 0x5bfb19u); return;
}
__attribute__((noinline)) void fn_005bfb19(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005bfb19 MOV EAX,ESI */
    {   /* 005bfb1b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bfb1c RET 0x4 */
}
__attribute__((noinline)) void fn_005bfb20(X86 *RECOMP_CTX c) {
    {   /* 005bfb20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bfb21 MOV ESI,ECX */
    {   /* 005bfb23 CALL 0x5bf610 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb28u);
        recomp_call(c, 0x5bf610u);
    }
    c->eip = 0x5bfb23u; recomp_jump(c, 0x5bfb28u); return;
}
__attribute__((noinline)) void fn_005bfb28(X86 *RECOMP_CTX c) {
    {   /* 005bfb28 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfb2du; recomp_jump(c, 0x5bfb38u); return; }  /* 005bfb2d JE 0x5bfb38 */
    c->eip = 0x5bfb2du; recomp_jump(c, 0x5bfb2fu); return;
}
__attribute__((noinline)) void fn_005bfb2f(X86 *RECOMP_CTX c) {
    {   /* 005bfb2f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb30 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb35u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bfb30u; recomp_jump(c, 0x5bfb35u); return;
}
__attribute__((noinline)) void fn_005bfb35(X86 *RECOMP_CTX c) {
    {   /* 005bfb35 ADD ESP,0x4 */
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
    c->eip = 0x5bfb35u; recomp_jump(c, 0x5bfb38u); return;
}
__attribute__((noinline)) void fn_005bfb38(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005bfb38 MOV EAX,ESI */
    {   /* 005bfb3a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bfb3b RET 0x4 */
}
__attribute__((noinline)) void fn_005bfb40(X86 *RECOMP_CTX c) {
    {   /* 005bfb40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb41 PUSH 0x419 */
        uint32_t v_ = 0x419u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb46 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb4bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5bfb46u; recomp_jump(c, 0x5bfb4bu); return;
}
__attribute__((noinline)) void fn_005bfb4b(X86 *RECOMP_CTX c) {
    {   /* 005bfb4b ADD ESP,0x4 */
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
    {   /* 005bfb4e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfb50u; recomp_jump(c, 0x5bfb5au); return; }  /* 005bfb50 JE 0x5bfb5a */
    c->eip = 0x5bfb50u; recomp_jump(c, 0x5bfb52u); return;
}
__attribute__((noinline)) void fn_005bfb52(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005bfb52 MOV EDX,dword ptr [EAX] */
    {   /* 005bfb54 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005bfb56 MOV ECX,EAX */
    {   /* 005bfb58 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bfb58u; recomp_jump(c, 0x5bfb5au); return;
}
__attribute__((noinline)) void fn_005bfb5a(X86 *RECOMP_CTX c) {
    {   /* 005bfb5a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb5b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb5c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb5e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb60 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb65u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5bfb60u; recomp_jump(c, 0x5bfb65u); return;
}
__attribute__((noinline)) void fn_005bfb65(X86 *RECOMP_CTX c) {
    {   /* 005bfb65 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 005bfb68 MOV ESI,EAX */
    {   /* 005bfb6a CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb6fu);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5bfb6au; recomp_jump(c, 0x5bfb6fu); return;
}
__attribute__((noinline)) void fn_005bfb6f(X86 *RECOMP_CTX c) {
    {   /* 005bfb6f FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005bfb73 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005bfb76 PUSH 0xa29c28 */
        uint32_t v_ = 0xa29c28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfb7b CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb80u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5bfb7bu; recomp_jump(c, 0x5bfb80u); return;
}
__attribute__((noinline)) void fn_005bfb80(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005bfb80 MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 005bfb82 MOV ECX,EDI */
    {   /* 005bfb84 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb89u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5bfb84u; recomp_jump(c, 0x5bfb89u); return;
}
__attribute__((noinline)) void fn_005bfb89(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005bfb89 MOV ESI,EAX */
    {   /* 005bfb8b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfb8du; recomp_jump(c, 0x5bfc99u); return; }  /* 005bfb8d JE 0x5bfc99 */
    c->eip = 0x5bfb8du; recomp_jump(c, 0x5bfb93u); return;
}
__attribute__((noinline)) void fn_005bfb93(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005bfb93 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005bfb95 MOV ECX,ESI */
    {   /* 005bfb97 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bfb9au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bfb97u; recomp_jump(c, 0x5bfb9au); return;
}
__attribute__((noinline)) void fn_005bfb9a(X86 *RECOMP_CTX c) {
    {   /* 005bfb9a CMP EAX,0x419 */
        uint32_t a_ = c->r[0], b_ = 0x419u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bfb9fu; recomp_jump(c, 0x5bfc8au); return; }  /* 005bfb9f JNE 0x5bfc8a */
    c->eip = 0x5bfb9fu; recomp_jump(c, 0x5bfba5u); return;
}
__attribute__((noinline)) void fn_005bfba5(X86 *RECOMP_CTX c) {
    {   /* 005bfba5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfba7 PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbac PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbb1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbb3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbb4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfbb9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5bfbb4u; recomp_jump(c, 0x5bfbb9u); return;
}
__attribute__((noinline)) void fn_005bfbb9(X86 *RECOMP_CTX c) {
    {   /* 005bfbb9 ADD ESP,0x14 */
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
    {   /* 005bfbbc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bfbbd MOV ECX,ESI */
    {   /* 005bfbbf CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfbc4u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5bfbbfu; recomp_jump(c, 0x5bfbc4u); return;
}
__attribute__((noinline)) void fn_005bfbc4(X86 *RECOMP_CTX c) {
    {   /* 005bfbc4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbc6 PUSH 0xabf944 */
        uint32_t v_ = 0xabf944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbcb PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbd0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbd2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfbd3 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfbd8u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5bfbd3u; recomp_jump(c, 0x5bfbd8u); return;
}
__attribute__((noinline)) void fn_005bfbd8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005bfbd8 MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bfbda MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bfbdd ADD ESP,0x14 */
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
    {   /* 005bfbe0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfbe2u; recomp_jump(c, 0x5bfc00u); return; }  /* 005bfbe2 JE 0x5bfc00 */
    c->eip = 0x5bfbe2u; recomp_jump(c, 0x5bfbe4u); return;
}
__attribute__((noinline)) void fn_005bfbe4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 005bfbe4 MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 005bfbe7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfbe9u; recomp_jump(c, 0x5bfc00u); return; }  /* 005bfbe9 JE 0x5bfc00 */
    c->eip = 0x5bfbe9u; recomp_jump(c, 0x5bfbebu); return;
}
__attribute__((noinline)) void fn_005bfbeb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 005bfbeb MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 005bfbee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfbf0u; recomp_jump(c, 0x5bfc00u); return; }  /* 005bfbf0 JE 0x5bfc00 */
    c->eip = 0x5bfbf0u; recomp_jump(c, 0x5bfbf2u); return;
}
__attribute__((noinline)) void fn_005bfbf2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 005bfbf2 MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 005bfbf5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfbf7u; recomp_jump(c, 0x5bfc00u); return; }  /* 005bfbf7 JE 0x5bfc00 */
    c->eip = 0x5bfbf7u; recomp_jump(c, 0x5bfbf9u); return;
}
__attribute__((noinline)) void fn_005bfbf9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 005bfbf9 MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 005bfbfc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bfbfeu; recomp_jump(c, 0x5bfc13u); return; }  /* 005bfbfe JNE 0x5bfc13 */
    c->eip = 0x5bfbfeu; recomp_jump(c, 0x5bfc00u); return;
}
__attribute__((noinline)) void fn_005bfc00(X86 *RECOMP_CTX c) {
    {   /* 005bfc00 PUSH 0xa29bd8 */
        uint32_t v_ = 0xa29bd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfc05 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfc0au);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5bfc05u; recomp_jump(c, 0x5bfc0au); return;
}
__attribute__((noinline)) void fn_005bfc0a(X86 *RECOMP_CTX c) {
    {   /* 005bfc0a ADD ESP,0x4 */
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
    {   /* 005bfc0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bfc0e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bfc10 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bfc11 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bfc12 RET */
}
__attribute__((noinline)) void fn_005bfc13(X86 *RECOMP_CTX c) {
    {   /* 005bfc13 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bfc18 MOV ECX,EDI */
    {   /* 005bfc1a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfc1fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bfc1au; recomp_jump(c, 0x5bfc1fu); return;
}
__attribute__((noinline)) void fn_005bfc1f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005bfc1f FLD float ptr [0xa25b74] */
    {   /* 005bfc25 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bfc27 FNSTSW AX */
    {   /* 005bfc29 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bfc2cu; recomp_jump(c, 0x5bfc49u); return; }  /* 005bfc2c JNP 0x5bfc49 */
    c->eip = 0x5bfc2cu; recomp_jump(c, 0x5bfc2eu); return;
}
__attribute__((noinline)) void fn_005bfc2e(X86 *RECOMP_CTX c) {
    {   /* 005bfc2e PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bfc33 MOV ECX,EDI */
    {   /* 005bfc35 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfc3au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bfc35u; recomp_jump(c, 0x5bfc3au); return;
}
__attribute__((noinline)) void fn_005bfc3a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005bfc3a FLD float ptr [0xa25b78] */
    {   /* 005bfc40 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bfc42 FNSTSW AX */
    {   /* 005bfc44 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bfc47u; recomp_jump(c, 0x5bfc5au); return; }  /* 005bfc47 JP 0x5bfc5a */
    c->eip = 0x5bfc47u; recomp_jump(c, 0x5bfc49u); return;
}
__attribute__((noinline)) void fn_005bfc49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005bfc49 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005bfc4d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfc4e PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bfc53 MOV ECX,EDI */
    {   /* 005bfc55 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfc5au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bfc55u; recomp_jump(c, 0x5bfc5au); return;
}
__attribute__((noinline)) void fn_005bfc5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bfc5a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bfc5d PUSH 0xc97423f0 */
        uint32_t v_ = 0xc97423f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfc62 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfc67 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfc6cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bfc67u; recomp_jump(c, 0x5bfc6cu); return;
}
__attribute__((noinline)) void fn_005bfc6c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005bfc6c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005bfc6f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfc71 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfc76 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfc7bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bfc76u; recomp_jump(c, 0x5bfc7bu); return;
}
__attribute__((noinline)) void fn_005bfc7b(X86 *RECOMP_CTX c) {
    {   /* 005bfc7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bfc7d MOV ECX,ESI */
    {   /* 005bfc7f CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfc84u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5bfc7fu; recomp_jump(c, 0x5bfc84u); return;
}
__attribute__((noinline)) void fn_005bfc84(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 005bfc84 MOV EAX,EDI */
    {   /* 005bfc86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bfc87 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bfc88 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bfc89 RET */
}
__attribute__((noinline)) void fn_005bfc8a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005bfc8a MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005bfc8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfc8fu; recomp_jump(c, 0x5bfc99u); return; }  /* 005bfc8f JE 0x5bfc99 */
    c->eip = 0x5bfc8fu; recomp_jump(c, 0x5bfc91u); return;
}
__attribute__((noinline)) void fn_005bfc91(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005bfc91 MOV EDX,dword ptr [ESI] */
    {   /* 005bfc93 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bfc95 MOV ECX,ESI */
    {   /* 005bfc97 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5bfc99u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bfc97u; recomp_jump(c, 0x5bfc99u); return;
}
__attribute__((noinline)) void fn_005bfc99(X86 *RECOMP_CTX c) {
    {   /* 005bfc99 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bfc9a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bfc9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bfc9d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bfc9e RET */
}
__attribute__((noinline)) void fn_005bfca0(X86 *RECOMP_CTX c) {
    {   /* 005bfca0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfca2 PUSH 0x9837f8 */
        uint32_t v_ = 0x9837f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005bfca7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005bfcad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005bfcae MOV dword ptr FS:[0x0],ESP */
    {   /* 005bfcb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfcb6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bfcb7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 005bfcb9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa29c4cu));  /* 005bfcbd MOV dword ptr [ESI],0xa29c4c */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 005bfcc3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 005bfccb CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfcd0u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x5bfccbu; recomp_jump(c, 0x5bfcd0u); return;
}
__attribute__((noinline)) void fn_005bfcd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005bfcd0 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa29bccu));  /* 005bfcd4 MOV dword ptr [ESI],0xa29bcc */
    {   /* 005bfcda POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bfcdb MOV dword ptr FS:[0x0],ECX */
    {   /* 005bfce2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bfce5 RET */
}
__attribute__((noinline)) void fn_005bfcf0(X86 *RECOMP_CTX c) {
    {   /* 005bfcf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bfcf1 MOV ESI,ECX */
    {   /* 005bfcf3 CALL 0x5bfca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfcf8u);
        recomp_call(c, 0x5bfca0u);
    }
    c->eip = 0x5bfcf3u; recomp_jump(c, 0x5bfcf8u); return;
}
__attribute__((noinline)) void fn_005bfcf8(X86 *RECOMP_CTX c) {
    {   /* 005bfcf8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bfcfdu; recomp_jump(c, 0x5bfd08u); return; }  /* 005bfcfd JE 0x5bfd08 */
    c->eip = 0x5bfcfdu; recomp_jump(c, 0x5bfcffu); return;
}
__attribute__((noinline)) void fn_005bfcff(X86 *RECOMP_CTX c) {
    {   /* 005bfcff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfd00 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfd05u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bfd00u; recomp_jump(c, 0x5bfd05u); return;
}
__attribute__((noinline)) void fn_005bfd05(X86 *RECOMP_CTX c) {
    {   /* 005bfd05 ADD ESP,0x4 */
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
    c->eip = 0x5bfd05u; recomp_jump(c, 0x5bfd08u); return;
}
__attribute__((noinline)) void fn_005bfd08(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005bfd08 MOV EAX,ESI */
    {   /* 005bfd0a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bfd0b RET 0x4 */
}
__attribute__((noinline)) void fn_005bfd10(X86 *RECOMP_CTX c) {
    {   /* 005bfd10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfd12 PUSH 0x98381b */
        uint32_t v_ = 0x98381bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005bfd17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005bfd1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005bfd1e MOV dword ptr FS:[0x0],ESP */
    {   /* 005bfd25 SUB ESP,0x10c */
        uint32_t a_ = c->r[4], b_ = 0x10cu;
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
    c->r[0] = rd32(0xad3404u);  /* 005bfd2b MOV EAX,dword ptr [0xad3404] */
    {   /* 005bfd30 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfd31 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfd32 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bfd34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x114u), (uint32_t)(c->r[0]));  /* 005bfd35 MOV dword ptr [ESP + 0x114],EAX */
    c->r[0] = rd32((c->r[4] + 0x128u));  /* 005bfd3c MOV EAX,dword ptr [ESP + 0x128] */
    {   /* 005bfd43 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 005bfd44 MOV EBP,ECX */
    {   /* 005bfd46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 005bfd47 LEA ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005bfd4b MOV dword ptr [ESP + 0x14],EBX */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[3]));  /* 005bfd4f MOV word ptr [ESP + 0x18],BX */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[3]));  /* 005bfd54 MOV word ptr [ESP + 0x1a],BX */
    {   /* 005bfd59 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfd5eu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bfd59u; recomp_jump(c, 0x5bfd5eu); return;
}
__attribute__((noinline)) void fn_005bfd5e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x38u));  /* 005bfd5e MOV ECX,dword ptr [EBP + 0x38] */
    {   /* 005bfd61 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfd62 PUSH 0xa29c68 */
        uint32_t v_ = 0xa29c68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfd67 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005bfd68 MOV ECX,EBP */
    wr32((c->r[4] + 0x12cu), (uint32_t)(c->r[3]));  /* 005bfd6a MOV dword ptr [ESP + 0x12c],EBX */
    {   /* 005bfd71 CALL 0x578a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfd76u);
        recomp_call(c, 0x578a80u);
    }
    c->eip = 0x5bfd71u; recomp_jump(c, 0x5bfd76u); return;
}
__attribute__((noinline)) void fn_005bfd76(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005bfd76 MOV ESI,EAX */
    {   /* 005bfd78 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5bfd7au; recomp_jump(c, 0x5bfe16u); return; }  /* 005bfd7a JE 0x5bfe16 */
    c->eip = 0x5bfd7au; recomp_jump(c, 0x5bfd80u); return;
}
__attribute__((noinline)) void fn_005bfd80(X86 *RECOMP_CTX c) {
    {   /* 005bfd80 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x130u));  /* 005bfd81 MOV EDI,dword ptr [ESP + 0x130] */
    {   /* 005bfd88 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfd89 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bfd8e MOV ECX,ESI */
    {   /* 005bfd90 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfd95u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bfd90u; recomp_jump(c, 0x5bfd95u); return;
}
__attribute__((noinline)) void fn_005bfd95(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 005bfd95 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 005bfd99 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bfd9b SUB EDI,EAX */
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
    c->r[1] = c->r[1];  /* 005bfd9d LEA ECX,dword ptr [ECX] */
    c->eip = 0x5bfd9du; recomp_jump(c, 0x5bfda0u); return;
}
__attribute__((noinline)) void fn_005bfda0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + c->r[2] + 0x18u);  /* 005bfda0 LEA EAX,dword ptr [ESP + EDX*0x1 + 0x18] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + c->r[0]))) & 0xffu);  /* 005bfda4 MOV CL,byte ptr [EDI + EAX*0x1] */
    {   /* 005bfda7 CMP CL,0x20 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 005bfdaa MOV byte ptr [EAX],CL */
    if (!c->eflags_zf) { c->eip = 0x5bfdacu; recomp_jump(c, 0x5bfdb1u); return; }  /* 005bfdac JNE 0x5bfdb1 */
    c->eip = 0x5bfdacu; recomp_jump(c, 0x5bfdaeu); return;
}
__attribute__((noinline)) void fn_005bfdae(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)(0x5fu));  /* 005bfdae MOV byte ptr [EAX],0x5f */
    c->eip = 0x5bfdaeu; recomp_jump(c, 0x5bfdb1u); return;
}
__attribute__((noinline)) void fn_005bfdb1(X86 *RECOMP_CTX c) {
    {   /* 005bfdb1 CMP byte ptr [EAX],BL */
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
    if (c->eflags_zf) { c->eip = 0x5bfdb3u; recomp_jump(c, 0x5bfdbeu); return; }  /* 005bfdb3 JE 0x5bfdbe */
    c->eip = 0x5bfdb3u; recomp_jump(c, 0x5bfdb5u); return;
}
__attribute__((noinline)) void fn_005bfdb5(X86 *RECOMP_CTX c) {
    {   /* 005bfdb5 INC EDX */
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
    {   /* 005bfdb6 CMP EDX,0x100 */
        uint32_t a_ = c->r[2], b_ = 0x100u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5bfdbcu; recomp_jump(c, 0x5bfda0u); return; }  /* 005bfdbc JL 0x5bfda0 */
    c->eip = 0x5bfdbcu; recomp_jump(c, 0x5bfdbeu); return;
}
__attribute__((noinline)) void fn_005bfdbe(X86 *RECOMP_CTX c) {
    {   /* 005bfdbe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 005bfdbf LEA EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = (c->r[6] + 0x8u);  /* 005bfdc3 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 005bfdc6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x11fu), (uint8_t)((uint8_t)c->r[3]));  /* 005bfdc7 MOV byte ptr [ESP + 0x11f],BL */
    {   /* 005bfdce CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfdd3u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bfdceu; recomp_jump(c, 0x5bfdd3u); return;
}
__attribute__((noinline)) void fn_005bfdd3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005bfdd3 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005bfdd7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfdd8 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bfddd MOV ECX,ESI */
    {   /* 005bfddf CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfde4u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bfddfu; recomp_jump(c, 0x5bfde4u); return;
}
__attribute__((noinline)) void fn_005bfde4(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x134u)));  /* 005bfde4 FILD dword ptr [ESP + 0x134] */
    {   /* 005bfdeb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bfdec MOV ECX,ESI */
    {   /* 005bfdee FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bfdf1 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfdf6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfdfbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bfdf6u; recomp_jump(c, 0x5bfdfbu); return;
}
__attribute__((noinline)) void fn_005bfdfb(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x138u)));  /* 005bfdfb FILD dword ptr [ESP + 0x138] */
    {   /* 005bfe02 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bfe03 MOV ECX,ESI */
    {   /* 005bfe05 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bfe08 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfe0d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfe12u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bfe0du; recomp_jump(c, 0x5bfe12u); return;
}
__attribute__((noinline)) void fn_005bfe12(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[6]));  /* 005bfe12 MOV dword ptr [EBP + 0x10],ESI */
    {   /* 005bfe15 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5bfe15u; recomp_jump(c, 0x5bfe16u); return;
}
__attribute__((noinline)) void fn_005bfe16(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005bfe16 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005bfe1a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfe1b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfe20u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bfe1bu; recomp_jump(c, 0x5bfe20u); return;
}
__attribute__((noinline)) void fn_005bfe20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 005bfe20 MOV ECX,dword ptr [ESP + 0x11c] */
    {   /* 005bfe27 ADD ESP,0x4 */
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
    c->r[0] = c->r[6];  /* 005bfe2a MOV EAX,ESI */
    {   /* 005bfe2c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bfe2d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bfe2e MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 005bfe35 MOV ECX,dword ptr [ESP + 0x10c] */
    {   /* 005bfe3c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bfe3d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfe42u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5bfe3du; recomp_jump(c, 0x5bfe42u); return;
}
__attribute__((noinline)) void fn_005bfe42(X86 *RECOMP_CTX c) {
    {   /* 005bfe42 ADD ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005bfe48 RET 0x10 */
}
__attribute__((noinline)) void fn_005bfe50(X86 *RECOMP_CTX c) {
    {   /* 005bfe50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfe52 PUSH 0x983838 */
        uint32_t v_ = 0x983838u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005bfe57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005bfe5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005bfe5e MOV dword ptr FS:[0x0],ESP */
    {   /* 005bfe65 SUB ESP,0x8 */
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
    {   /* 005bfe68 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfe69 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfe6a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 005bfe6c MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 005bfe6e MOV dword ptr [ESP + 0x8],EDI */
    wr16((c->r[4] + 0xcu), (uint16_t)((uint16_t)c->r[7]));  /* 005bfe72 MOV word ptr [ESP + 0xc],DI */
    wr16((c->r[4] + 0xeu), (uint16_t)((uint16_t)c->r[7]));  /* 005bfe77 MOV word ptr [ESP + 0xe],DI */
    c->r[1] = rd32(0xad51d4u);  /* 005bfe7c MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 005bfe82 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 005bfe86 CALL 0x5d3470 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfe8bu);
        recomp_call(c, 0x5d3470u);
    }
    c->eip = 0x5bfe86u; recomp_jump(c, 0x5bfe8bu); return;
}
__attribute__((noinline)) void fn_005bfe8b(X86 *RECOMP_CTX c) {
    {   /* 005bfe8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 005bfe8c LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 005bfe90 PUSH 0x9eb468 */
        uint32_t v_ = 0x9eb468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfe95 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfe96 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfe9bu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bfe96u; recomp_jump(c, 0x5bfe9bu); return;
}
__attribute__((noinline)) void fn_005bfe9b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005bfe9b MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bfe9f MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005bfea2 ADD ESP,0xc */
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
    {   /* 005bfea5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfea6 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfeab CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfeb0u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bfeabu; recomp_jump(c, 0x5bfeb0u); return;
}
__attribute__((noinline)) void fn_005bfeb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 005bfeb0 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 005bfeb4 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x5bfeb6u; recomp_jump(c, 0x5bfecdu); return; }  /* 005bfeb6 JE 0x5bfecd */
    c->eip = 0x5bfeb6u; recomp_jump(c, 0x5bfeb8u); return;
}
__attribute__((noinline)) void fn_005bfeb8(X86 *RECOMP_CTX c) {
    {   /* 005bfeb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 005bfeb9 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 005bfebd PUSH 0x9eb468 */
        uint32_t v_ = 0x9eb468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfec2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfec3 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfec8u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bfec3u; recomp_jump(c, 0x5bfec8u); return;
}
__attribute__((noinline)) void fn_005bfec8(X86 *RECOMP_CTX c) {
    {   /* 005bfec8 ADD ESP,0xc */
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
    c->eip = 0x5bfecbu; recomp_jump(c, 0x5bfedcu); return;  /* 005bfecb JMP 0x5bfedc */
}
__attribute__((noinline)) void fn_005bfecd(X86 *RECOMP_CTX c) {
    {   /* 005bfecd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfece PUSH 0x9f5abc */
        uint32_t v_ = 0x9f5abcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 005bfed3 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 005bfed7 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfedcu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bfed7u; recomp_jump(c, 0x5bfedcu); return;
}
__attribute__((noinline)) void fn_005bfedc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005bfedc MOV ECX,dword ptr [ESI + 0x4] */
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 005bfedf MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 005bfee3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfee4 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfee9 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfeeeu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bfee9u; recomp_jump(c, 0x5bfeeeu); return;
}
__attribute__((noinline)) void fn_005bfeee(X86 *RECOMP_CTX c) {
    {   /* 005bfeee PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bfeef CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfef4u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bfeefu; recomp_jump(c, 0x5bfef4u); return;
}
__attribute__((noinline)) void fn_005bfef4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005bfef4 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005bfef8 ADD ESP,0x4 */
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
    {   /* 005bfefb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bfefc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bfefd MOV dword ptr FS:[0x0],ECX */
    {   /* 005bff04 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bff07 RET 0x4 */
}
__attribute__((noinline)) void fn_005bff10(X86 *RECOMP_CTX c) {
    {   /* 005bff10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bff12 PUSH 0x98387c */
        uint32_t v_ = 0x98387cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005bff17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005bff1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005bff1e MOV dword ptr FS:[0x0],ESP */
    {   /* 005bff25 SUB ESP,0x148 */
        uint32_t a_ = c->r[4], b_ = 0x148u;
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
    c->r[0] = rd32(0xad3404u);  /* 005bff2b MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x144u), (uint32_t)(c->r[0]));  /* 005bff30 MOV dword ptr [ESP + 0x144],EAX */
    c->r[0] = rd32(0xad51d4u);  /* 005bff37 MOV EAX,dword ptr [0xad51d4] */
    {   /* 005bff3c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bff3d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bff3f CMP EAX,ESI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 005bff41 MOV dword ptr [ESP + 0x2c],ECX */
    if (c->eflags_zf) { c->eip = 0x5bff45u; recomp_jump(c, 0x5c05cau); return; }  /* 005bff45 JE 0x5c05ca */
    c->eip = 0x5bff45u; recomp_jump(c, 0x5bff4bu); return;
}
__attribute__((noinline)) void fn_005bff4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x38u));  /* 005bff4b MOV ECX,dword ptr [ECX + 0x38] */
    {   /* 005bff4e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bff4f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bff50 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 005bff51 MOV dword ptr [ESP + 0x48],ECX */
    {   /* 005bff55 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005bff56 MOV ECX,EAX */
    {   /* 005bff58 CALL 0x4ced20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bff5du);
        recomp_call(c, 0x4ced20u);
    }
    c->eip = 0x5bff58u; recomp_jump(c, 0x5bff5du); return;
}
__attribute__((noinline)) void fn_005bff5d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 005bff5d MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 005bff61 MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 005bff65 MOV dword ptr [ESP + 0x18],ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 005bff69 MOV dword ptr [ESP + 0x1c],ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xa29c5cu));  /* 005bff6d MOV dword ptr [ESP + 0x14],0xa29c5c */
    {   /* 005bff75 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x160u), (uint32_t)(c->r[6]));  /* 005bff77 MOV dword ptr [ESP + 0x160],ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 005bff7e MOV dword ptr [ESP + 0x10],ESI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5bff82u; recomp_jump(c, 0x5c0197u); return; }  /* 005bff82 JLE 0x5c0197 */
    c->eip = 0x5bff82u; recomp_jump(c, 0x5bff88u); return;
}
__attribute__((noinline)) void fn_005bff88(X86 *RECOMP_CTX c) {
    c->eip = 0x5bff88u; recomp_jump(c, 0x5bff90u); return;  /* 005bff88 JMP 0x5bff90 */
}
__attribute__((noinline)) void fn_005bff90(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005bff90 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32(0xad51d4u);  /* 005bff94 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bff9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bff9c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bff9d CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bffa2u);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x5bff9du; recomp_jump(c, 0x5bffa2u); return;
}
__attribute__((noinline)) void fn_005bffa2(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005bffa2 MOV EDI,EAX */
    {   /* 005bffa4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bffa6u; recomp_jump(c, 0x5bffceu); return; }  /* 005bffa6 JE 0x5bffce */
    c->eip = 0x5bffa6u; recomp_jump(c, 0x5bffa8u); return;
}
__attribute__((noinline)) void fn_005bffa8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 005bffa8 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 005bffab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bffad PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bffb2 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bffb7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bffb9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bffba CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5bffbfu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5bffbau; recomp_jump(c, 0x5bffbfu); return;
}
__attribute__((noinline)) void fn_005bffbf(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005bffbf MOV EBX,EAX */
    {   /* 005bffc1 ADD ESP,0x14 */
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
    {   /* 005bffc4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bffc6u; recomp_jump(c, 0x5bffd0u); return; }  /* 005bffc6 JE 0x5bffd0 */
    c->eip = 0x5bffc6u; recomp_jump(c, 0x5bffc8u); return;
}
__attribute__((noinline)) void fn_005bffc8(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[5] & 0xffff0000u) | ((rd16((c->r[3] + 0x8u))) & 0xffffu);  /* 005bffc8 MOV BP,word ptr [EBX + 0x8] */
    c->eip = 0x5bffccu; recomp_jump(c, 0x5bffd5u); return;  /* 005bffcc JMP 0x5bffd5 */
}
__attribute__((noinline)) void fn_005bffce(X86 *RECOMP_CTX c) {
    {   /* 005bffce XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5bffceu; recomp_jump(c, 0x5bffd0u); return;
}
__attribute__((noinline)) void fn_005bffd0(X86 *RECOMP_CTX c) {
    c->r[5] = 0xffffu;  /* 005bffd0 MOV EBP,0xffff */
    c->eip = 0x5bffd0u; recomp_jump(c, 0x5bffd5u); return;
}
__attribute__((noinline)) void fn_005bffd5(X86 *RECOMP_CTX c) {
    {   /* 005bffd5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bffd7u; recomp_jump(c, 0x5c0022u); return; }  /* 005bffd7 JE 0x5c0022 */
    c->eip = 0x5bffd7u; recomp_jump(c, 0x5bffd9u); return;
}
__attribute__((noinline)) void fn_005bffd9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x38u));  /* 005bffd9 MOV ESI,dword ptr [ESP + 0x38] */
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 005bffdd MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 005bffe0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bffe2u; recomp_jump(c, 0x5c0022u); return; }  /* 005bffe2 JE 0x5c0022 */
    c->eip = 0x5bffe2u; recomp_jump(c, 0x5bffe4u); return;
}
__attribute__((noinline)) void fn_005bffe4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 005bffe4 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 005bffe7 CMP ECX,dword ptr [EAX + 0x8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bffeau; recomp_jump(c, 0x5c0022u); return; }  /* 005bffea JNE 0x5c0022 */
    c->eip = 0x5bffeau; recomp_jump(c, 0x5bffecu); return;
}
__attribute__((noinline)) void fn_005bffec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bffec MOV ECX,EDI */
    {   /* 005bffee CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bfff3u);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5bffeeu; recomp_jump(c, 0x5bfff3u); return;
}
__attribute__((noinline)) void fn_005bfff3(X86 *RECOMP_CTX c) {
    {   /* 005bfff3 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bfff9 FNSTSW AX */
    {   /* 005bfffb TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bfffeu; recomp_jump(c, 0x5c0022u); return; }  /* 005bfffe JNE 0x5c0022 */
    c->eip = 0x5bfffeu; recomp_jump(c, 0x5c0000u); return;
}
bool unit_005bcaa0(X86* c, uint32_t va) {
    switch (va) {
    case 0x5bcaa0: fn_005bcaa0(c); return true;
    case 0x5bcabb: fn_005bcabb(c); return true;
    case 0x5bcac6: fn_005bcac6(c); return true;
    case 0x5bcae1: fn_005bcae1(c); return true;
    case 0x5bcaec: fn_005bcaec(c); return true;
    case 0x5bcb07: fn_005bcb07(c); return true;
    case 0x5bcb12: fn_005bcb12(c); return true;
    case 0x5bcb2d: fn_005bcb2d(c); return true;
    case 0x5bcb38: fn_005bcb38(c); return true;
    case 0x5bcb53: fn_005bcb53(c); return true;
    case 0x5bcb5e: fn_005bcb5e(c); return true;
    case 0x5bcb79: fn_005bcb79(c); return true;
    case 0x5bcb84: fn_005bcb84(c); return true;
    case 0x5bcb9f: fn_005bcb9f(c); return true;
    case 0x5bcbaa: fn_005bcbaa(c); return true;
    case 0x5bcbc5: fn_005bcbc5(c); return true;
    case 0x5bcbd0: fn_005bcbd0(c); return true;
    case 0x5bcbe7: fn_005bcbe7(c); return true;
    case 0x5bcbf2: fn_005bcbf2(c); return true;
    case 0x5bcc10: fn_005bcc10(c); return true;
    case 0x5bcc1b: fn_005bcc1b(c); return true;
    case 0x5bcc36: fn_005bcc36(c); return true;
    case 0x5bcc41: fn_005bcc41(c); return true;
    case 0x5bcc5c: fn_005bcc5c(c); return true;
    case 0x5bcc67: fn_005bcc67(c); return true;
    case 0x5bcc82: fn_005bcc82(c); return true;
    case 0x5bcc8d: fn_005bcc8d(c); return true;
    case 0x5bcca8: fn_005bcca8(c); return true;
    case 0x5bccb3: fn_005bccb3(c); return true;
    case 0x5bccca: fn_005bccca(c); return true;
    case 0x5bccd5: fn_005bccd5(c); return true;
    case 0x5bccf6: fn_005bccf6(c); return true;
    case 0x5bcd04: fn_005bcd04(c); return true;
    case 0x5bcd1f: fn_005bcd1f(c); return true;
    case 0x5bcd2d: fn_005bcd2d(c); return true;
    case 0x5bcd48: fn_005bcd48(c); return true;
    case 0x5bcd56: fn_005bcd56(c); return true;
    case 0x5bcd71: fn_005bcd71(c); return true;
    case 0x5bcd7f: fn_005bcd7f(c); return true;
    case 0x5bcd9a: fn_005bcd9a(c); return true;
    case 0x5bcda8: fn_005bcda8(c); return true;
    case 0x5bcdc3: fn_005bcdc3(c); return true;
    case 0x5bcdd1: fn_005bcdd1(c); return true;
    case 0x5bcde8: fn_005bcde8(c); return true;
    case 0x5bcdf3: fn_005bcdf3(c); return true;
    case 0x5bce14: fn_005bce14(c); return true;
    case 0x5bce22: fn_005bce22(c); return true;
    case 0x5bce3d: fn_005bce3d(c); return true;
    case 0x5bce4b: fn_005bce4b(c); return true;
    case 0x5bce66: fn_005bce66(c); return true;
    case 0x5bce74: fn_005bce74(c); return true;
    case 0x5bce8f: fn_005bce8f(c); return true;
    case 0x5bce9d: fn_005bce9d(c); return true;
    case 0x5bceb8: fn_005bceb8(c); return true;
    case 0x5bcec6: fn_005bcec6(c); return true;
    case 0x5bcee1: fn_005bcee1(c); return true;
    case 0x5bceef: fn_005bceef(c); return true;
    case 0x5bcf06: fn_005bcf06(c); return true;
    case 0x5bcf11: fn_005bcf11(c); return true;
    case 0x5bcf32: fn_005bcf32(c); return true;
    case 0x5bcf40: fn_005bcf40(c); return true;
    case 0x5bcf5b: fn_005bcf5b(c); return true;
    case 0x5bcf69: fn_005bcf69(c); return true;
    case 0x5bcf84: fn_005bcf84(c); return true;
    case 0x5bcf92: fn_005bcf92(c); return true;
    case 0x5bcfad: fn_005bcfad(c); return true;
    case 0x5bcfbb: fn_005bcfbb(c); return true;
    case 0x5bcfd6: fn_005bcfd6(c); return true;
    case 0x5bcfe4: fn_005bcfe4(c); return true;
    case 0x5bcfff: fn_005bcfff(c); return true;
    case 0x5bd00d: fn_005bd00d(c); return true;
    case 0x5bd028: fn_005bd028(c); return true;
    case 0x5bd036: fn_005bd036(c); return true;
    case 0x5bd04d: fn_005bd04d(c); return true;
    case 0x5bd058: fn_005bd058(c); return true;
    case 0x5bd079: fn_005bd079(c); return true;
    case 0x5bd087: fn_005bd087(c); return true;
    case 0x5bd0a2: fn_005bd0a2(c); return true;
    case 0x5bd0b0: fn_005bd0b0(c); return true;
    case 0x5bd0cb: fn_005bd0cb(c); return true;
    case 0x5bd0d9: fn_005bd0d9(c); return true;
    case 0x5bd0f0: fn_005bd0f0(c); return true;
    case 0x5bd0fb: fn_005bd0fb(c); return true;
    case 0x5bd11c: fn_005bd11c(c); return true;
    case 0x5bd12a: fn_005bd12a(c); return true;
    case 0x5bd145: fn_005bd145(c); return true;
    case 0x5bd153: fn_005bd153(c); return true;
    case 0x5bd16d: fn_005bd16d(c); return true;
    case 0x5bd174: fn_005bd174(c); return true;
    case 0x5bd17b: fn_005bd17b(c); return true;
    case 0x5bd18d: fn_005bd18d(c); return true;
    case 0x5bd1a6: fn_005bd1a6(c); return true;
    case 0x5bd1ad: fn_005bd1ad(c); return true;
    case 0x5bd1b4: fn_005bd1b4(c); return true;
    case 0x5bd1c6: fn_005bd1c6(c); return true;
    case 0x5bd1cf: fn_005bd1cf(c); return true;
    case 0x5bd1da: fn_005bd1da(c); return true;
    case 0x5bd1e5: fn_005bd1e5(c); return true;
    case 0x5bd1ec: fn_005bd1ec(c); return true;
    case 0x5bd1f7: fn_005bd1f7(c); return true;
    case 0x5bd202: fn_005bd202(c); return true;
    case 0x5bd209: fn_005bd209(c); return true;
    case 0x5bd214: fn_005bd214(c); return true;
    case 0x5bd217: fn_005bd217(c); return true;
    case 0x5bd222: fn_005bd222(c); return true;
    case 0x5bd227: fn_005bd227(c); return true;
    case 0x5bd231: fn_005bd231(c); return true;
    case 0x5bd238: fn_005bd238(c); return true;
    case 0x5bd245: fn_005bd245(c); return true;
    case 0x5bd257: fn_005bd257(c); return true;
    case 0x5bd260: fn_005bd260(c); return true;
    case 0x5bd269: fn_005bd269(c); return true;
    case 0x5bd270: fn_005bd270(c); return true;
    case 0x5bd27c: fn_005bd27c(c); return true;
    case 0x5bd287: fn_005bd287(c); return true;
    case 0x5bd295: fn_005bd295(c); return true;
    case 0x5bd2a9: fn_005bd2a9(c); return true;
    case 0x5bd2c5: fn_005bd2c5(c); return true;
    case 0x5bd2d0: fn_005bd2d0(c); return true;
    case 0x5bd2d7: fn_005bd2d7(c); return true;
    case 0x5bd2dc: fn_005bd2dc(c); return true;
    case 0x5bd300: fn_005bd300(c); return true;
    case 0x5bd31c: fn_005bd31c(c); return true;
    case 0x5bd327: fn_005bd327(c); return true;
    case 0x5bd32e: fn_005bd32e(c); return true;
    case 0x5bd333: fn_005bd333(c); return true;
    case 0x5bd349: fn_005bd349(c); return true;
    case 0x5bd365: fn_005bd365(c); return true;
    case 0x5bd370: fn_005bd370(c); return true;
    case 0x5bd377: fn_005bd377(c); return true;
    case 0x5bd396: fn_005bd396(c); return true;
    case 0x5bd3b2: fn_005bd3b2(c); return true;
    case 0x5bd3bd: fn_005bd3bd(c); return true;
    case 0x5bd3c4: fn_005bd3c4(c); return true;
    case 0x5bd3e0: fn_005bd3e0(c); return true;
    case 0x5bd3fc: fn_005bd3fc(c); return true;
    case 0x5bd407: fn_005bd407(c); return true;
    case 0x5bd40e: fn_005bd40e(c); return true;
    case 0x5bd42a: fn_005bd42a(c); return true;
    case 0x5bd446: fn_005bd446(c); return true;
    case 0x5bd451: fn_005bd451(c); return true;
    case 0x5bd458: fn_005bd458(c); return true;
    case 0x5bd474: fn_005bd474(c); return true;
    case 0x5bd490: fn_005bd490(c); return true;
    case 0x5bd49b: fn_005bd49b(c); return true;
    case 0x5bd4a2: fn_005bd4a2(c); return true;
    case 0x5bd4bc: fn_005bd4bc(c); return true;
    case 0x5bd4d8: fn_005bd4d8(c); return true;
    case 0x5bd4e3: fn_005bd4e3(c); return true;
    case 0x5bd4ea: fn_005bd4ea(c); return true;
    case 0x5bd4fd: fn_005bd4fd(c); return true;
    case 0x5bd517: fn_005bd517(c); return true;
    case 0x5bd533: fn_005bd533(c); return true;
    case 0x5bd53e: fn_005bd53e(c); return true;
    case 0x5bd545: fn_005bd545(c); return true;
    case 0x5bd563: fn_005bd563(c); return true;
    case 0x5bd57f: fn_005bd57f(c); return true;
    case 0x5bd58a: fn_005bd58a(c); return true;
    case 0x5bd591: fn_005bd591(c); return true;
    case 0x5bd5af: fn_005bd5af(c); return true;
    case 0x5bd5cb: fn_005bd5cb(c); return true;
    case 0x5bd5d6: fn_005bd5d6(c); return true;
    case 0x5bd5dd: fn_005bd5dd(c); return true;
    case 0x5bd5e8: fn_005bd5e8(c); return true;
    case 0x5bd5fb: fn_005bd5fb(c); return true;
    case 0x5bd60f: fn_005bd60f(c); return true;
    case 0x5bd620: fn_005bd620(c); return true;
    case 0x5bd629: fn_005bd629(c); return true;
    case 0x5bd650: fn_005bd650(c); return true;
    case 0x5bd677: fn_005bd677(c); return true;
    case 0x5bd682: fn_005bd682(c); return true;
    case 0x5bd68a: fn_005bd68a(c); return true;
    case 0x5bd69b: fn_005bd69b(c); return true;
    case 0x5bd6a2: fn_005bd6a2(c); return true;
    case 0x5bd6ae: fn_005bd6ae(c); return true;
    case 0x5bd6b5: fn_005bd6b5(c); return true;
    case 0x5bd6c8: fn_005bd6c8(c); return true;
    case 0x5bd6ca: fn_005bd6ca(c); return true;
    case 0x5bd6d3: fn_005bd6d3(c); return true;
    case 0x5bd6f1: fn_005bd6f1(c); return true;
    case 0x5bd6ff: fn_005bd6ff(c); return true;
    case 0x5bd710: fn_005bd710(c); return true;
    case 0x5bd732: fn_005bd732(c); return true;
    case 0x5bd739: fn_005bd739(c); return true;
    case 0x5bd741: fn_005bd741(c); return true;
    case 0x5bd743: fn_005bd743(c); return true;
    case 0x5bd760: fn_005bd760(c); return true;
    case 0x5bd79c: fn_005bd79c(c); return true;
    case 0x5bd7a7: fn_005bd7a7(c); return true;
    case 0x5bd7af: fn_005bd7af(c); return true;
    case 0x5bd7bd: fn_005bd7bd(c); return true;
    case 0x5bd7c4: fn_005bd7c4(c); return true;
    case 0x5bd7c9: fn_005bd7c9(c); return true;
    case 0x5bd7d2: fn_005bd7d2(c); return true;
    case 0x5bd7d9: fn_005bd7d9(c); return true;
    case 0x5bd7e0: fn_005bd7e0(c); return true;
    case 0x5bd7e2: fn_005bd7e2(c); return true;
    case 0x5bd806: fn_005bd806(c); return true;
    case 0x5bd82d: fn_005bd82d(c); return true;
    case 0x5bd83b: fn_005bd83b(c); return true;
    case 0x5bd84a: fn_005bd84a(c); return true;
    case 0x5bd85b: fn_005bd85b(c); return true;
    case 0x5bd868: fn_005bd868(c); return true;
    case 0x5bd889: fn_005bd889(c); return true;
    case 0x5bd89d: fn_005bd89d(c); return true;
    case 0x5bd89f: fn_005bd89f(c); return true;
    case 0x5bd8a8: fn_005bd8a8(c); return true;
    case 0x5bd8cc: fn_005bd8cc(c); return true;
    case 0x5bd8d3: fn_005bd8d3(c); return true;
    case 0x5bd8e2: fn_005bd8e2(c); return true;
    case 0x5bd8ed: fn_005bd8ed(c); return true;
    case 0x5bd8fe: fn_005bd8fe(c); return true;
    case 0x5bd922: fn_005bd922(c); return true;
    case 0x5bd929: fn_005bd929(c); return true;
    case 0x5bd938: fn_005bd938(c); return true;
    case 0x5bd943: fn_005bd943(c); return true;
    case 0x5bd954: fn_005bd954(c); return true;
    case 0x5bd978: fn_005bd978(c); return true;
    case 0x5bd97f: fn_005bd97f(c); return true;
    case 0x5bd98e: fn_005bd98e(c); return true;
    case 0x5bd999: fn_005bd999(c); return true;
    case 0x5bd9aa: fn_005bd9aa(c); return true;
    case 0x5bd9c3: fn_005bd9c3(c); return true;
    case 0x5bd9ca: fn_005bd9ca(c); return true;
    case 0x5bd9d9: fn_005bd9d9(c); return true;
    case 0x5bd9e4: fn_005bd9e4(c); return true;
    case 0x5bd9f5: fn_005bd9f5(c); return true;
    case 0x5bda0f: fn_005bda0f(c); return true;
    case 0x5bda16: fn_005bda16(c); return true;
    case 0x5bda25: fn_005bda25(c); return true;
    case 0x5bda30: fn_005bda30(c); return true;
    case 0x5bda41: fn_005bda41(c); return true;
    case 0x5bda5a: fn_005bda5a(c); return true;
    case 0x5bda61: fn_005bda61(c); return true;
    case 0x5bda70: fn_005bda70(c); return true;
    case 0x5bda7b: fn_005bda7b(c); return true;
    case 0x5bda8c: fn_005bda8c(c); return true;
    case 0x5bdaa6: fn_005bdaa6(c); return true;
    case 0x5bdaad: fn_005bdaad(c); return true;
    case 0x5bdabc: fn_005bdabc(c); return true;
    case 0x5bdac7: fn_005bdac7(c); return true;
    case 0x5bdad8: fn_005bdad8(c); return true;
    case 0x5bdaf1: fn_005bdaf1(c); return true;
    case 0x5bdaf8: fn_005bdaf8(c); return true;
    case 0x5bdb07: fn_005bdb07(c); return true;
    case 0x5bdb12: fn_005bdb12(c); return true;
    case 0x5bdb23: fn_005bdb23(c); return true;
    case 0x5bdb3d: fn_005bdb3d(c); return true;
    case 0x5bdb44: fn_005bdb44(c); return true;
    case 0x5bdb53: fn_005bdb53(c); return true;
    case 0x5bdb5e: fn_005bdb5e(c); return true;
    case 0x5bdb6f: fn_005bdb6f(c); return true;
    case 0x5bdb88: fn_005bdb88(c); return true;
    case 0x5bdb8f: fn_005bdb8f(c); return true;
    case 0x5bdb9e: fn_005bdb9e(c); return true;
    case 0x5bdba9: fn_005bdba9(c); return true;
    case 0x5bdbba: fn_005bdbba(c); return true;
    case 0x5bdbd4: fn_005bdbd4(c); return true;
    case 0x5bdbdb: fn_005bdbdb(c); return true;
    case 0x5bdbea: fn_005bdbea(c); return true;
    case 0x5bdbf5: fn_005bdbf5(c); return true;
    case 0x5bdc06: fn_005bdc06(c); return true;
    case 0x5bdc1f: fn_005bdc1f(c); return true;
    case 0x5bdc26: fn_005bdc26(c); return true;
    case 0x5bdc35: fn_005bdc35(c); return true;
    case 0x5bdc40: fn_005bdc40(c); return true;
    case 0x5bdc51: fn_005bdc51(c); return true;
    case 0x5bdc6b: fn_005bdc6b(c); return true;
    case 0x5bdc72: fn_005bdc72(c); return true;
    case 0x5bdc81: fn_005bdc81(c); return true;
    case 0x5bdc8c: fn_005bdc8c(c); return true;
    case 0x5bdc9d: fn_005bdc9d(c); return true;
    case 0x5bdcb6: fn_005bdcb6(c); return true;
    case 0x5bdcbd: fn_005bdcbd(c); return true;
    case 0x5bdccc: fn_005bdccc(c); return true;
    case 0x5bdcd7: fn_005bdcd7(c); return true;
    case 0x5bdce8: fn_005bdce8(c); return true;
    case 0x5bdd02: fn_005bdd02(c); return true;
    case 0x5bdd09: fn_005bdd09(c); return true;
    case 0x5bdd18: fn_005bdd18(c); return true;
    case 0x5bdd23: fn_005bdd23(c); return true;
    case 0x5bdd34: fn_005bdd34(c); return true;
    case 0x5bdd4d: fn_005bdd4d(c); return true;
    case 0x5bdd54: fn_005bdd54(c); return true;
    case 0x5bdd63: fn_005bdd63(c); return true;
    case 0x5bdd6e: fn_005bdd6e(c); return true;
    case 0x5bdd7f: fn_005bdd7f(c); return true;
    case 0x5bdd99: fn_005bdd99(c); return true;
    case 0x5bdda0: fn_005bdda0(c); return true;
    case 0x5bddaf: fn_005bddaf(c); return true;
    case 0x5bddba: fn_005bddba(c); return true;
    case 0x5bddcb: fn_005bddcb(c); return true;
    case 0x5bdde4: fn_005bdde4(c); return true;
    case 0x5bddeb: fn_005bddeb(c); return true;
    case 0x5bddfa: fn_005bddfa(c); return true;
    case 0x5bde05: fn_005bde05(c); return true;
    case 0x5bde16: fn_005bde16(c); return true;
    case 0x5bde30: fn_005bde30(c); return true;
    case 0x5bde37: fn_005bde37(c); return true;
    case 0x5bde46: fn_005bde46(c); return true;
    case 0x5bde51: fn_005bde51(c); return true;
    case 0x5bde5e: fn_005bde5e(c); return true;
    case 0x5bde70: fn_005bde70(c); return true;
    case 0x5bde89: fn_005bde89(c); return true;
    case 0x5bde90: fn_005bde90(c); return true;
    case 0x5bde9a: fn_005bde9a(c); return true;
    case 0x5bdeaa: fn_005bdeaa(c); return true;
    case 0x5bdec4: fn_005bdec4(c); return true;
    case 0x5bdec9: fn_005bdec9(c); return true;
    case 0x5bdee2: fn_005bdee2(c); return true;
    case 0x5bdee9: fn_005bdee9(c); return true;
    case 0x5bdef3: fn_005bdef3(c); return true;
    case 0x5bdf03: fn_005bdf03(c); return true;
    case 0x5bdf1d: fn_005bdf1d(c); return true;
    case 0x5bdf22: fn_005bdf22(c); return true;
    case 0x5bdf3b: fn_005bdf3b(c); return true;
    case 0x5bdf42: fn_005bdf42(c); return true;
    case 0x5bdf4c: fn_005bdf4c(c); return true;
    case 0x5bdf5c: fn_005bdf5c(c); return true;
    case 0x5bdf76: fn_005bdf76(c); return true;
    case 0x5bdf78: fn_005bdf78(c); return true;
    case 0x5bdf9c: fn_005bdf9c(c); return true;
    case 0x5bdfa3: fn_005bdfa3(c); return true;
    case 0x5bdfad: fn_005bdfad(c); return true;
    case 0x5bdfbd: fn_005bdfbd(c); return true;
    case 0x5bdfe1: fn_005bdfe1(c); return true;
    case 0x5bdfe8: fn_005bdfe8(c); return true;
    case 0x5bdff2: fn_005bdff2(c); return true;
    case 0x5be002: fn_005be002(c); return true;
    case 0x5be007: fn_005be007(c); return true;
    case 0x5be01a: fn_005be01a(c); return true;
    case 0x5be020: fn_005be020(c); return true;
    case 0x5be027: fn_005be027(c); return true;
    case 0x5be02f: fn_005be02f(c); return true;
    case 0x5be030: fn_005be030(c); return true;
    case 0x5be03d: fn_005be03d(c); return true;
    case 0x5be043: fn_005be043(c); return true;
    case 0x5be045: fn_005be045(c); return true;
    case 0x5be053: fn_005be053(c); return true;
    case 0x5be056: fn_005be056(c); return true;
    case 0x5be05d: fn_005be05d(c); return true;
    case 0x5be063: fn_005be063(c); return true;
    case 0x5be076: fn_005be076(c); return true;
    case 0x5be07d: fn_005be07d(c); return true;
    case 0x5be088: fn_005be088(c); return true;
    case 0x5be090: fn_005be090(c); return true;
    case 0x5be0ad: fn_005be0ad(c); return true;
    case 0x5be0b9: fn_005be0b9(c); return true;
    case 0x5be0be: fn_005be0be(c); return true;
    case 0x5be0c4: fn_005be0c4(c); return true;
    case 0x5be0c8: fn_005be0c8(c); return true;
    case 0x5be0cc: fn_005be0cc(c); return true;
    case 0x5be0d0: fn_005be0d0(c); return true;
    case 0x5be0d4: fn_005be0d4(c); return true;
    case 0x5be0d8: fn_005be0d8(c); return true;
    case 0x5be0dc: fn_005be0dc(c); return true;
    case 0x5be0e0: fn_005be0e0(c); return true;
    case 0x5be0e4: fn_005be0e4(c); return true;
    case 0x5be0ed: fn_005be0ed(c); return true;
    case 0x5be0f2: fn_005be0f2(c); return true;
    case 0x5be103: fn_005be103(c); return true;
    case 0x5be123: fn_005be123(c); return true;
    case 0x5be131: fn_005be131(c); return true;
    case 0x5be13b: fn_005be13b(c); return true;
    case 0x5be151: fn_005be151(c); return true;
    case 0x5be169: fn_005be169(c); return true;
    case 0x5be16e: fn_005be16e(c); return true;
    case 0x5be178: fn_005be178(c); return true;
    case 0x5be17d: fn_005be17d(c); return true;
    case 0x5be18b: fn_005be18b(c); return true;
    case 0x5be192: fn_005be192(c); return true;
    case 0x5be199: fn_005be199(c); return true;
    case 0x5be19e: fn_005be19e(c); return true;
    case 0x5be1c2: fn_005be1c2(c); return true;
    case 0x5be1e9: fn_005be1e9(c); return true;
    case 0x5be1f4: fn_005be1f4(c); return true;
    case 0x5be1fb: fn_005be1fb(c); return true;
    case 0x5be208: fn_005be208(c); return true;
    case 0x5be211: fn_005be211(c); return true;
    case 0x5be232: fn_005be232(c); return true;
    case 0x5be241: fn_005be241(c); return true;
    case 0x5be246: fn_005be246(c); return true;
    case 0x5be24b: fn_005be24b(c); return true;
    case 0x5be264: fn_005be264(c); return true;
    case 0x5be281: fn_005be281(c); return true;
    case 0x5be28c: fn_005be28c(c); return true;
    case 0x5be293: fn_005be293(c); return true;
    case 0x5be2a0: fn_005be2a0(c); return true;
    case 0x5be2a6: fn_005be2a6(c); return true;
    case 0x5be2ae: fn_005be2ae(c); return true;
    case 0x5be2b3: fn_005be2b3(c); return true;
    case 0x5be2cc: fn_005be2cc(c); return true;
    case 0x5be2e9: fn_005be2e9(c); return true;
    case 0x5be2f4: fn_005be2f4(c); return true;
    case 0x5be2fb: fn_005be2fb(c); return true;
    case 0x5be30c: fn_005be30c(c); return true;
    case 0x5be325: fn_005be325(c); return true;
    case 0x5be342: fn_005be342(c); return true;
    case 0x5be34d: fn_005be34d(c); return true;
    case 0x5be354: fn_005be354(c); return true;
    case 0x5be365: fn_005be365(c); return true;
    case 0x5be37e: fn_005be37e(c); return true;
    case 0x5be39b: fn_005be39b(c); return true;
    case 0x5be3a6: fn_005be3a6(c); return true;
    case 0x5be3ad: fn_005be3ad(c); return true;
    case 0x5be3be: fn_005be3be(c); return true;
    case 0x5be3d7: fn_005be3d7(c); return true;
    case 0x5be3f4: fn_005be3f4(c); return true;
    case 0x5be3ff: fn_005be3ff(c); return true;
    case 0x5be406: fn_005be406(c); return true;
    case 0x5be413: fn_005be413(c); return true;
    case 0x5be41a: fn_005be41a(c); return true;
    case 0x5be41f: fn_005be41f(c); return true;
    case 0x5be438: fn_005be438(c); return true;
    case 0x5be455: fn_005be455(c); return true;
    case 0x5be460: fn_005be460(c); return true;
    case 0x5be467: fn_005be467(c); return true;
    case 0x5be474: fn_005be474(c); return true;
    case 0x5be47b: fn_005be47b(c); return true;
    case 0x5be480: fn_005be480(c); return true;
    case 0x5be499: fn_005be499(c); return true;
    case 0x5be4b6: fn_005be4b6(c); return true;
    case 0x5be4c1: fn_005be4c1(c); return true;
    case 0x5be4c8: fn_005be4c8(c); return true;
    case 0x5be4d5: fn_005be4d5(c); return true;
    case 0x5be4ea: fn_005be4ea(c); return true;
    case 0x5be4fd: fn_005be4fd(c); return true;
    case 0x5be516: fn_005be516(c); return true;
    case 0x5be533: fn_005be533(c); return true;
    case 0x5be53e: fn_005be53e(c); return true;
    case 0x5be545: fn_005be545(c); return true;
    case 0x5be552: fn_005be552(c); return true;
    case 0x5be568: fn_005be568(c); return true;
    case 0x5be57b: fn_005be57b(c); return true;
    case 0x5be594: fn_005be594(c); return true;
    case 0x5be5b1: fn_005be5b1(c); return true;
    case 0x5be5bc: fn_005be5bc(c); return true;
    case 0x5be5c3: fn_005be5c3(c); return true;
    case 0x5be5d0: fn_005be5d0(c); return true;
    case 0x5be5e6: fn_005be5e6(c); return true;
    case 0x5be5f9: fn_005be5f9(c); return true;
    case 0x5be612: fn_005be612(c); return true;
    case 0x5be62f: fn_005be62f(c); return true;
    case 0x5be63a: fn_005be63a(c); return true;
    case 0x5be641: fn_005be641(c); return true;
    case 0x5be64e: fn_005be64e(c); return true;
    case 0x5be663: fn_005be663(c); return true;
    case 0x5be676: fn_005be676(c); return true;
    case 0x5be68f: fn_005be68f(c); return true;
    case 0x5be6ac: fn_005be6ac(c); return true;
    case 0x5be6b7: fn_005be6b7(c); return true;
    case 0x5be6be: fn_005be6be(c); return true;
    case 0x5be6cb: fn_005be6cb(c); return true;
    case 0x5be6e0: fn_005be6e0(c); return true;
    case 0x5be6f3: fn_005be6f3(c); return true;
    case 0x5be70c: fn_005be70c(c); return true;
    case 0x5be729: fn_005be729(c); return true;
    case 0x5be734: fn_005be734(c); return true;
    case 0x5be73b: fn_005be73b(c); return true;
    case 0x5be748: fn_005be748(c); return true;
    case 0x5be75e: fn_005be75e(c); return true;
    case 0x5be771: fn_005be771(c); return true;
    case 0x5be78a: fn_005be78a(c); return true;
    case 0x5be7a7: fn_005be7a7(c); return true;
    case 0x5be7b2: fn_005be7b2(c); return true;
    case 0x5be7b9: fn_005be7b9(c); return true;
    case 0x5be7c6: fn_005be7c6(c); return true;
    case 0x5be7dc: fn_005be7dc(c); return true;
    case 0x5be7ef: fn_005be7ef(c); return true;
    case 0x5be808: fn_005be808(c); return true;
    case 0x5be825: fn_005be825(c); return true;
    case 0x5be830: fn_005be830(c); return true;
    case 0x5be837: fn_005be837(c); return true;
    case 0x5be844: fn_005be844(c); return true;
    case 0x5be85a: fn_005be85a(c); return true;
    case 0x5be86d: fn_005be86d(c); return true;
    case 0x5be886: fn_005be886(c); return true;
    case 0x5be8a3: fn_005be8a3(c); return true;
    case 0x5be8ae: fn_005be8ae(c); return true;
    case 0x5be8b5: fn_005be8b5(c); return true;
    case 0x5be8c2: fn_005be8c2(c); return true;
    case 0x5be8d8: fn_005be8d8(c); return true;
    case 0x5be8eb: fn_005be8eb(c); return true;
    case 0x5be904: fn_005be904(c); return true;
    case 0x5be921: fn_005be921(c); return true;
    case 0x5be92c: fn_005be92c(c); return true;
    case 0x5be933: fn_005be933(c); return true;
    case 0x5be940: fn_005be940(c); return true;
    case 0x5be956: fn_005be956(c); return true;
    case 0x5be969: fn_005be969(c); return true;
    case 0x5be982: fn_005be982(c); return true;
    case 0x5be99f: fn_005be99f(c); return true;
    case 0x5be9aa: fn_005be9aa(c); return true;
    case 0x5be9b1: fn_005be9b1(c); return true;
    case 0x5be9be: fn_005be9be(c); return true;
    case 0x5be9d4: fn_005be9d4(c); return true;
    case 0x5be9e7: fn_005be9e7(c); return true;
    case 0x5bea00: fn_005bea00(c); return true;
    case 0x5bea1d: fn_005bea1d(c); return true;
    case 0x5bea28: fn_005bea28(c); return true;
    case 0x5bea2f: fn_005bea2f(c); return true;
    case 0x5bea3c: fn_005bea3c(c); return true;
    case 0x5bea52: fn_005bea52(c); return true;
    case 0x5bea65: fn_005bea65(c); return true;
    case 0x5bea7e: fn_005bea7e(c); return true;
    case 0x5bea9b: fn_005bea9b(c); return true;
    case 0x5beaa6: fn_005beaa6(c); return true;
    case 0x5beaad: fn_005beaad(c); return true;
    case 0x5beaba: fn_005beaba(c); return true;
    case 0x5bead0: fn_005bead0(c); return true;
    case 0x5beae3: fn_005beae3(c); return true;
    case 0x5beafc: fn_005beafc(c); return true;
    case 0x5beb19: fn_005beb19(c); return true;
    case 0x5beb24: fn_005beb24(c); return true;
    case 0x5beb2b: fn_005beb2b(c); return true;
    case 0x5beb38: fn_005beb38(c); return true;
    case 0x5beb4e: fn_005beb4e(c); return true;
    case 0x5beb61: fn_005beb61(c); return true;
    case 0x5beb7a: fn_005beb7a(c); return true;
    case 0x5beb97: fn_005beb97(c); return true;
    case 0x5beba2: fn_005beba2(c); return true;
    case 0x5beba9: fn_005beba9(c); return true;
    case 0x5bebb6: fn_005bebb6(c); return true;
    case 0x5bebcc: fn_005bebcc(c); return true;
    case 0x5bebd9: fn_005bebd9(c); return true;
    case 0x5bebf2: fn_005bebf2(c); return true;
    case 0x5bec0f: fn_005bec0f(c); return true;
    case 0x5bec1a: fn_005bec1a(c); return true;
    case 0x5bec21: fn_005bec21(c); return true;
    case 0x5bec2e: fn_005bec2e(c); return true;
    case 0x5bec44: fn_005bec44(c); return true;
    case 0x5bec51: fn_005bec51(c); return true;
    case 0x5bec6a: fn_005bec6a(c); return true;
    case 0x5bec87: fn_005bec87(c); return true;
    case 0x5bec92: fn_005bec92(c); return true;
    case 0x5bec99: fn_005bec99(c); return true;
    case 0x5beca6: fn_005beca6(c); return true;
    case 0x5becbc: fn_005becbc(c); return true;
    case 0x5becc9: fn_005becc9(c); return true;
    case 0x5bece2: fn_005bece2(c); return true;
    case 0x5becff: fn_005becff(c); return true;
    case 0x5bed0a: fn_005bed0a(c); return true;
    case 0x5bed11: fn_005bed11(c); return true;
    case 0x5bed1e: fn_005bed1e(c); return true;
    case 0x5bed34: fn_005bed34(c); return true;
    case 0x5bed41: fn_005bed41(c); return true;
    case 0x5bed5a: fn_005bed5a(c); return true;
    case 0x5bed77: fn_005bed77(c); return true;
    case 0x5bed82: fn_005bed82(c); return true;
    case 0x5bed89: fn_005bed89(c); return true;
    case 0x5bed96: fn_005bed96(c); return true;
    case 0x5bedac: fn_005bedac(c); return true;
    case 0x5bedb6: fn_005bedb6(c); return true;
    case 0x5bedcf: fn_005bedcf(c); return true;
    case 0x5bedec: fn_005bedec(c); return true;
    case 0x5bedf7: fn_005bedf7(c); return true;
    case 0x5bedfe: fn_005bedfe(c); return true;
    case 0x5bee0f: fn_005bee0f(c); return true;
    case 0x5bee25: fn_005bee25(c); return true;
    case 0x5bee2d: fn_005bee2d(c); return true;
    case 0x5bee33: fn_005bee33(c); return true;
    case 0x5bee42: fn_005bee42(c); return true;
    case 0x5bee4d: fn_005bee4d(c); return true;
    case 0x5bee4f: fn_005bee4f(c); return true;
    case 0x5bee58: fn_005bee58(c); return true;
    case 0x5bee67: fn_005bee67(c); return true;
    case 0x5bee6e: fn_005bee6e(c); return true;
    case 0x5bee7c: fn_005bee7c(c); return true;
    case 0x5bee83: fn_005bee83(c); return true;
    case 0x5bee8d: fn_005bee8d(c); return true;
    case 0x5bee97: fn_005bee97(c); return true;
    case 0x5beea1: fn_005beea1(c); return true;
    case 0x5beec0: fn_005beec0(c); return true;
    case 0x5beeec: fn_005beeec(c); return true;
    case 0x5bef16: fn_005bef16(c); return true;
    case 0x5bef39: fn_005bef39(c); return true;
    case 0x5bef47: fn_005bef47(c); return true;
    case 0x5bef4e: fn_005bef4e(c); return true;
    case 0x5bef76: fn_005bef76(c); return true;
    case 0x5bef9d: fn_005bef9d(c); return true;
    case 0x5befa8: fn_005befa8(c); return true;
    case 0x5befaf: fn_005befaf(c); return true;
    case 0x5befd7: fn_005befd7(c); return true;
    case 0x5beffe: fn_005beffe(c); return true;
    case 0x5bf009: fn_005bf009(c); return true;
    case 0x5bf010: fn_005bf010(c); return true;
    case 0x5bf01b: fn_005bf01b(c); return true;
    case 0x5bf02e: fn_005bf02e(c); return true;
    case 0x5bf042: fn_005bf042(c); return true;
    case 0x5bf055: fn_005bf055(c); return true;
    case 0x5bf05e: fn_005bf05e(c); return true;
    case 0x5bf082: fn_005bf082(c); return true;
    case 0x5bf0a9: fn_005bf0a9(c); return true;
    case 0x5bf0b4: fn_005bf0b4(c); return true;
    case 0x5bf0c5: fn_005bf0c5(c); return true;
    case 0x5bf0d2: fn_005bf0d2(c); return true;
    case 0x5bf0d9: fn_005bf0d9(c); return true;
    case 0x5bf0fd: fn_005bf0fd(c); return true;
    case 0x5bf124: fn_005bf124(c); return true;
    case 0x5bf12f: fn_005bf12f(c); return true;
    case 0x5bf136: fn_005bf136(c); return true;
    case 0x5bf145: fn_005bf145(c); return true;
    case 0x5bf14c: fn_005bf14c(c); return true;
    case 0x5bf170: fn_005bf170(c); return true;
    case 0x5bf197: fn_005bf197(c); return true;
    case 0x5bf1a2: fn_005bf1a2(c); return true;
    case 0x5bf1a9: fn_005bf1a9(c); return true;
    case 0x5bf1ae: fn_005bf1ae(c); return true;
    case 0x5bf1b4: fn_005bf1b4(c); return true;
    case 0x5bf1d8: fn_005bf1d8(c); return true;
    case 0x5bf1ff: fn_005bf1ff(c); return true;
    case 0x5bf20a: fn_005bf20a(c); return true;
    case 0x5bf211: fn_005bf211(c); return true;
    case 0x5bf216: fn_005bf216(c); return true;
    case 0x5bf220: fn_005bf220(c); return true;
    case 0x5bf227: fn_005bf227(c); return true;
    case 0x5bf22d: fn_005bf22d(c); return true;
    case 0x5bf251: fn_005bf251(c); return true;
    case 0x5bf278: fn_005bf278(c); return true;
    case 0x5bf283: fn_005bf283(c); return true;
    case 0x5bf28a: fn_005bf28a(c); return true;
    case 0x5bf28f: fn_005bf28f(c); return true;
    case 0x5bf29c: fn_005bf29c(c); return true;
    case 0x5bf2a3: fn_005bf2a3(c); return true;
    case 0x5bf2ae: fn_005bf2ae(c); return true;
    case 0x5bf2d2: fn_005bf2d2(c); return true;
    case 0x5bf2f9: fn_005bf2f9(c); return true;
    case 0x5bf304: fn_005bf304(c); return true;
    case 0x5bf30b: fn_005bf30b(c); return true;
    case 0x5bf333: fn_005bf333(c); return true;
    case 0x5bf35a: fn_005bf35a(c); return true;
    case 0x5bf365: fn_005bf365(c); return true;
    case 0x5bf36c: fn_005bf36c(c); return true;
    case 0x5bf37f: fn_005bf37f(c); return true;
    case 0x5bf390: fn_005bf390(c); return true;
    case 0x5bf3a8: fn_005bf3a8(c); return true;
    case 0x5bf3af: fn_005bf3af(c); return true;
    case 0x5bf3b7: fn_005bf3b7(c); return true;
    case 0x5bf3b9: fn_005bf3b9(c); return true;
    case 0x5bf3bb: fn_005bf3bb(c); return true;
    case 0x5bf3df: fn_005bf3df(c); return true;
    case 0x5bf406: fn_005bf406(c); return true;
    case 0x5bf411: fn_005bf411(c); return true;
    case 0x5bf418: fn_005bf418(c); return true;
    case 0x5bf41d: fn_005bf41d(c); return true;
    case 0x5bf425: fn_005bf425(c); return true;
    case 0x5bf434: fn_005bf434(c); return true;
    case 0x5bf458: fn_005bf458(c); return true;
    case 0x5bf47f: fn_005bf47f(c); return true;
    case 0x5bf48a: fn_005bf48a(c); return true;
    case 0x5bf491: fn_005bf491(c); return true;
    case 0x5bf496: fn_005bf496(c); return true;
    case 0x5bf49e: fn_005bf49e(c); return true;
    case 0x5bf4ab: fn_005bf4ab(c); return true;
    case 0x5bf4b2: fn_005bf4b2(c); return true;
    case 0x5bf4d0: fn_005bf4d0(c); return true;
    case 0x5bf4df: fn_005bf4df(c); return true;
    case 0x5bf4e6: fn_005bf4e6(c); return true;
    case 0x5bf4f3: fn_005bf4f3(c); return true;
    case 0x5bf502: fn_005bf502(c); return true;
    case 0x5bf50b: fn_005bf50b(c); return true;
    case 0x5bf50d: fn_005bf50d(c); return true;
    case 0x5bf517: fn_005bf517(c); return true;
    case 0x5bf520: fn_005bf520(c); return true;
    case 0x5bf52f: fn_005bf52f(c); return true;
    case 0x5bf535: fn_005bf535(c); return true;
    case 0x5bf54a: fn_005bf54a(c); return true;
    case 0x5bf564: fn_005bf564(c); return true;
    case 0x5bf565: fn_005bf565(c); return true;
    case 0x5bf56c: fn_005bf56c(c); return true;
    case 0x5bf579: fn_005bf579(c); return true;
    case 0x5bf595: fn_005bf595(c); return true;
    case 0x5bf5a0: fn_005bf5a0(c); return true;
    case 0x5bf5a8: fn_005bf5a8(c); return true;
    case 0x5bf5b3: fn_005bf5b3(c); return true;
    case 0x5bf5c0: fn_005bf5c0(c); return true;
    case 0x5bf5c8: fn_005bf5c8(c); return true;
    case 0x5bf600: fn_005bf600(c); return true;
    case 0x5bf610: fn_005bf610(c); return true;
    case 0x5bf643: fn_005bf643(c); return true;
    case 0x5bf64a: fn_005bf64a(c); return true;
    case 0x5bf650: fn_005bf650(c); return true;
    case 0x5bf653: fn_005bf653(c); return true;
    case 0x5bf662: fn_005bf662(c); return true;
    case 0x5bf680: fn_005bf680(c); return true;
    case 0x5bf68b: fn_005bf68b(c); return true;
    case 0x5bf698: fn_005bf698(c); return true;
    case 0x5bf6a0: fn_005bf6a0(c); return true;
    case 0x5bf6aa: fn_005bf6aa(c); return true;
    case 0x5bf6bb: fn_005bf6bb(c); return true;
    case 0x5bf6c2: fn_005bf6c2(c); return true;
    case 0x5bf6cf: fn_005bf6cf(c); return true;
    case 0x5bf6d6: fn_005bf6d6(c); return true;
    case 0x5bf6db: fn_005bf6db(c); return true;
    case 0x5bf6e0: fn_005bf6e0(c); return true;
    case 0x5bf6e5: fn_005bf6e5(c); return true;
    case 0x5bf6ec: fn_005bf6ec(c); return true;
    case 0x5bf6f3: fn_005bf6f3(c); return true;
    case 0x5bf6fd: fn_005bf6fd(c); return true;
    case 0x5bf706: fn_005bf706(c); return true;
    case 0x5bf70d: fn_005bf70d(c); return true;
    case 0x5bf718: fn_005bf718(c); return true;
    case 0x5bf729: fn_005bf729(c); return true;
    case 0x5bf72e: fn_005bf72e(c); return true;
    case 0x5bf737: fn_005bf737(c); return true;
    case 0x5bf73e: fn_005bf73e(c); return true;
    case 0x5bf73f: fn_005bf73f(c); return true;
    case 0x5bf750: fn_005bf750(c); return true;
    case 0x5bf75a: fn_005bf75a(c); return true;
    case 0x5bf761: fn_005bf761(c); return true;
    case 0x5bf76b: fn_005bf76b(c); return true;
    case 0x5bf775: fn_005bf775(c); return true;
    case 0x5bf77f: fn_005bf77f(c); return true;
    case 0x5bf789: fn_005bf789(c); return true;
    case 0x5bf790: fn_005bf790(c); return true;
    case 0x5bf7b0: fn_005bf7b0(c); return true;
    case 0x5bf7c6: fn_005bf7c6(c); return true;
    case 0x5bf7d2: fn_005bf7d2(c); return true;
    case 0x5bf7d7: fn_005bf7d7(c); return true;
    case 0x5bf7e4: fn_005bf7e4(c); return true;
    case 0x5bf7ec: fn_005bf7ec(c); return true;
    case 0x5bf81b: fn_005bf81b(c); return true;
    case 0x5bf829: fn_005bf829(c); return true;
    case 0x5bf83d: fn_005bf83d(c); return true;
    case 0x5bf84a: fn_005bf84a(c); return true;
    case 0x5bf85b: fn_005bf85b(c); return true;
    case 0x5bf866: fn_005bf866(c); return true;
    case 0x5bf870: fn_005bf870(c); return true;
    case 0x5bf880: fn_005bf880(c); return true;
    case 0x5bf88a: fn_005bf88a(c); return true;
    case 0x5bf891: fn_005bf891(c); return true;
    case 0x5bf897: fn_005bf897(c); return true;
    case 0x5bf89d: fn_005bf89d(c); return true;
    case 0x5bf8a3: fn_005bf8a3(c); return true;
    case 0x5bf8a9: fn_005bf8a9(c); return true;
    case 0x5bf8af: fn_005bf8af(c); return true;
    case 0x5bf8d0: fn_005bf8d0(c); return true;
    case 0x5bf8e3: fn_005bf8e3(c); return true;
    case 0x5bf8ed: fn_005bf8ed(c); return true;
    case 0x5bf8ff: fn_005bf8ff(c); return true;
    case 0x5bf910: fn_005bf910(c); return true;
    case 0x5bf919: fn_005bf919(c); return true;
    case 0x5bf922: fn_005bf922(c); return true;
    case 0x5bf934: fn_005bf934(c); return true;
    case 0x5bf948: fn_005bf948(c); return true;
    case 0x5bf95d: fn_005bf95d(c); return true;
    case 0x5bf96e: fn_005bf96e(c); return true;
    case 0x5bf973: fn_005bf973(c); return true;
    case 0x5bf97c: fn_005bf97c(c); return true;
    case 0x5bf98e: fn_005bf98e(c); return true;
    case 0x5bf9a2: fn_005bf9a2(c); return true;
    case 0x5bf9b7: fn_005bf9b7(c); return true;
    case 0x5bf9cc: fn_005bf9cc(c); return true;
    case 0x5bf9d1: fn_005bf9d1(c); return true;
    case 0x5bf9da: fn_005bf9da(c); return true;
    case 0x5bf9ec: fn_005bf9ec(c); return true;
    case 0x5bfa00: fn_005bfa00(c); return true;
    case 0x5bfa15: fn_005bfa15(c); return true;
    case 0x5bfa26: fn_005bfa26(c); return true;
    case 0x5bfa30: fn_005bfa30(c); return true;
    case 0x5bfa35: fn_005bfa35(c); return true;
    case 0x5bfa3e: fn_005bfa3e(c); return true;
    case 0x5bfa50: fn_005bfa50(c); return true;
    case 0x5bfa64: fn_005bfa64(c); return true;
    case 0x5bfa79: fn_005bfa79(c); return true;
    case 0x5bfa83: fn_005bfa83(c); return true;
    case 0x5bfa8b: fn_005bfa8b(c); return true;
    case 0x5bfa9d: fn_005bfa9d(c); return true;
    case 0x5bfab8: fn_005bfab8(c); return true;
    case 0x5bfad1: fn_005bfad1(c); return true;
    case 0x5bfae0: fn_005bfae0(c); return true;
    case 0x5bfae1: fn_005bfae1(c); return true;
    case 0x5bfb00: fn_005bfb00(c); return true;
    case 0x5bfb10: fn_005bfb10(c); return true;
    case 0x5bfb16: fn_005bfb16(c); return true;
    case 0x5bfb19: fn_005bfb19(c); return true;
    case 0x5bfb20: fn_005bfb20(c); return true;
    case 0x5bfb28: fn_005bfb28(c); return true;
    case 0x5bfb2f: fn_005bfb2f(c); return true;
    case 0x5bfb35: fn_005bfb35(c); return true;
    case 0x5bfb38: fn_005bfb38(c); return true;
    case 0x5bfb40: fn_005bfb40(c); return true;
    case 0x5bfb4b: fn_005bfb4b(c); return true;
    case 0x5bfb52: fn_005bfb52(c); return true;
    case 0x5bfb5a: fn_005bfb5a(c); return true;
    case 0x5bfb65: fn_005bfb65(c); return true;
    case 0x5bfb6f: fn_005bfb6f(c); return true;
    case 0x5bfb80: fn_005bfb80(c); return true;
    case 0x5bfb89: fn_005bfb89(c); return true;
    case 0x5bfb93: fn_005bfb93(c); return true;
    case 0x5bfb9a: fn_005bfb9a(c); return true;
    case 0x5bfba5: fn_005bfba5(c); return true;
    case 0x5bfbb9: fn_005bfbb9(c); return true;
    case 0x5bfbc4: fn_005bfbc4(c); return true;
    case 0x5bfbd8: fn_005bfbd8(c); return true;
    case 0x5bfbe4: fn_005bfbe4(c); return true;
    case 0x5bfbeb: fn_005bfbeb(c); return true;
    case 0x5bfbf2: fn_005bfbf2(c); return true;
    case 0x5bfbf9: fn_005bfbf9(c); return true;
    case 0x5bfc00: fn_005bfc00(c); return true;
    case 0x5bfc0a: fn_005bfc0a(c); return true;
    case 0x5bfc13: fn_005bfc13(c); return true;
    case 0x5bfc1f: fn_005bfc1f(c); return true;
    case 0x5bfc2e: fn_005bfc2e(c); return true;
    case 0x5bfc3a: fn_005bfc3a(c); return true;
    case 0x5bfc49: fn_005bfc49(c); return true;
    case 0x5bfc5a: fn_005bfc5a(c); return true;
    case 0x5bfc6c: fn_005bfc6c(c); return true;
    case 0x5bfc7b: fn_005bfc7b(c); return true;
    case 0x5bfc84: fn_005bfc84(c); return true;
    case 0x5bfc8a: fn_005bfc8a(c); return true;
    case 0x5bfc91: fn_005bfc91(c); return true;
    case 0x5bfc99: fn_005bfc99(c); return true;
    case 0x5bfca0: fn_005bfca0(c); return true;
    case 0x5bfcd0: fn_005bfcd0(c); return true;
    case 0x5bfcf0: fn_005bfcf0(c); return true;
    case 0x5bfcf8: fn_005bfcf8(c); return true;
    case 0x5bfcff: fn_005bfcff(c); return true;
    case 0x5bfd05: fn_005bfd05(c); return true;
    case 0x5bfd08: fn_005bfd08(c); return true;
    case 0x5bfd10: fn_005bfd10(c); return true;
    case 0x5bfd5e: fn_005bfd5e(c); return true;
    case 0x5bfd76: fn_005bfd76(c); return true;
    case 0x5bfd80: fn_005bfd80(c); return true;
    case 0x5bfd95: fn_005bfd95(c); return true;
    case 0x5bfda0: fn_005bfda0(c); return true;
    case 0x5bfdae: fn_005bfdae(c); return true;
    case 0x5bfdb1: fn_005bfdb1(c); return true;
    case 0x5bfdb5: fn_005bfdb5(c); return true;
    case 0x5bfdbe: fn_005bfdbe(c); return true;
    case 0x5bfdd3: fn_005bfdd3(c); return true;
    case 0x5bfde4: fn_005bfde4(c); return true;
    case 0x5bfdfb: fn_005bfdfb(c); return true;
    case 0x5bfe12: fn_005bfe12(c); return true;
    case 0x5bfe16: fn_005bfe16(c); return true;
    case 0x5bfe20: fn_005bfe20(c); return true;
    case 0x5bfe42: fn_005bfe42(c); return true;
    case 0x5bfe50: fn_005bfe50(c); return true;
    case 0x5bfe8b: fn_005bfe8b(c); return true;
    case 0x5bfe9b: fn_005bfe9b(c); return true;
    case 0x5bfeb0: fn_005bfeb0(c); return true;
    case 0x5bfeb8: fn_005bfeb8(c); return true;
    case 0x5bfec8: fn_005bfec8(c); return true;
    case 0x5bfecd: fn_005bfecd(c); return true;
    case 0x5bfedc: fn_005bfedc(c); return true;
    case 0x5bfeee: fn_005bfeee(c); return true;
    case 0x5bfef4: fn_005bfef4(c); return true;
    case 0x5bff10: fn_005bff10(c); return true;
    case 0x5bff4b: fn_005bff4b(c); return true;
    case 0x5bff5d: fn_005bff5d(c); return true;
    case 0x5bff88: fn_005bff88(c); return true;
    case 0x5bff90: fn_005bff90(c); return true;
    case 0x5bffa2: fn_005bffa2(c); return true;
    case 0x5bffa8: fn_005bffa8(c); return true;
    case 0x5bffbf: fn_005bffbf(c); return true;
    case 0x5bffc8: fn_005bffc8(c); return true;
    case 0x5bffce: fn_005bffce(c); return true;
    case 0x5bffd0: fn_005bffd0(c); return true;
    case 0x5bffd5: fn_005bffd5(c); return true;
    case 0x5bffd9: fn_005bffd9(c); return true;
    case 0x5bffe4: fn_005bffe4(c); return true;
    case 0x5bffec: fn_005bffec(c); return true;
    case 0x5bfff3: fn_005bfff3(c); return true;
    default: return false;
    }
}
