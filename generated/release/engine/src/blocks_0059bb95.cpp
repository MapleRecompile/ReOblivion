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
__attribute__((noinline)) void fn_0099bb95(X86 *RECOMP_CTX c) {
    wr32(0xad7990u, (uint32_t)(c->r[0]));  /* 0099bb95 MOV dword ptr [0xad7990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bb9a RET */
}
__attribute__((noinline)) void fn_0099bba0(X86 *RECOMP_CTX c) {
    {   /* 0099bba0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bba5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99bba0u; recomp_jump(c, 0x99bba5u); return;
}
__attribute__((noinline)) void fn_0099bba5(X86 *RECOMP_CTX c) {
    wr32(0xad79d8u, (uint32_t)(c->r[0]));  /* 0099bba5 MOV dword ptr [0xad79d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bbaa RET */
}
__attribute__((noinline)) void fn_0099bbb0(X86 *RECOMP_CTX c) {
    {   /* 0099bbb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bbb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99bbb0u; recomp_jump(c, 0x99bbb5u); return;
}
__attribute__((noinline)) void fn_0099bbb5(X86 *RECOMP_CTX c) {
    wr32(0xad79c0u, (uint32_t)(c->r[0]));  /* 0099bbb5 MOV dword ptr [0xad79c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bbba RET */
}
__attribute__((noinline)) void fn_0099bbc0(X86 *RECOMP_CTX c) {
    {   /* 0099bbc0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bbc5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99bbc0u; recomp_jump(c, 0x99bbc5u); return;
}
__attribute__((noinline)) void fn_0099bbc5(X86 *RECOMP_CTX c) {
    wr32(0xad798cu, (uint32_t)(c->r[0]));  /* 0099bbc5 MOV dword ptr [0xad798c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bbca RET */
}
__attribute__((noinline)) void fn_0099bbd0(X86 *RECOMP_CTX c) {
    {   /* 0099bbd0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bbd5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99bbd0u; recomp_jump(c, 0x99bbd5u); return;
}
__attribute__((noinline)) void fn_0099bbd5(X86 *RECOMP_CTX c) {
    wr32(0xad79d0u, (uint32_t)(c->r[0]));  /* 0099bbd5 MOV dword ptr [0xad79d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bbda RET */
}
__attribute__((noinline)) void fn_0099bbe0(X86 *RECOMP_CTX c) {
    {   /* 0099bbe0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bbe5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99bbe0u; recomp_jump(c, 0x99bbe5u); return;
}
__attribute__((noinline)) void fn_0099bbe5(X86 *RECOMP_CTX c) {
    wr32(0xad7984u, (uint32_t)(c->r[0]));  /* 0099bbe5 MOV dword ptr [0xad7984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bbea RET */
}
__attribute__((noinline)) void fn_0099bbf0(X86 *RECOMP_CTX c) {
    {   /* 0099bbf0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bbf5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99bbf0u; recomp_jump(c, 0x99bbf5u); return;
}
__attribute__((noinline)) void fn_0099bbf5(X86 *RECOMP_CTX c) {
    wr32(0xad79a0u, (uint32_t)(c->r[0]));  /* 0099bbf5 MOV dword ptr [0xad79a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bbfa RET */
}
__attribute__((noinline)) void fn_0099bc00(X86 *RECOMP_CTX c) {
    {   /* 0099bc00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99bc00u; recomp_jump(c, 0x99bc05u); return;
}
__attribute__((noinline)) void fn_0099bc05(X86 *RECOMP_CTX c) {
    wr32(0xad79b0u, (uint32_t)(c->r[0]));  /* 0099bc05 MOV dword ptr [0xad79b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bc0a RET */
}
__attribute__((noinline)) void fn_0099bc10(X86 *RECOMP_CTX c) {
    {   /* 0099bc10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99bc10u; recomp_jump(c, 0x99bc15u); return;
}
__attribute__((noinline)) void fn_0099bc15(X86 *RECOMP_CTX c) {
    wr32(0xad79acu, (uint32_t)(c->r[0]));  /* 0099bc15 MOV dword ptr [0xad79ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bc1a RET */
}
__attribute__((noinline)) void fn_0099bc20(X86 *RECOMP_CTX c) {
    {   /* 0099bc20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99bc20u; recomp_jump(c, 0x99bc25u); return;
}
__attribute__((noinline)) void fn_0099bc25(X86 *RECOMP_CTX c) {
    wr32(0xad79bcu, (uint32_t)(c->r[0]));  /* 0099bc25 MOV dword ptr [0xad79bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bc2a RET */
}
__attribute__((noinline)) void fn_0099bc30(X86 *RECOMP_CTX c) {
    {   /* 0099bc30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99bc30u; recomp_jump(c, 0x99bc35u); return;
}
__attribute__((noinline)) void fn_0099bc35(X86 *RECOMP_CTX c) {
    wr32(0xad79a8u, (uint32_t)(c->r[0]));  /* 0099bc35 MOV dword ptr [0xad79a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bc3a RET */
}
__attribute__((noinline)) void fn_0099bc40(X86 *RECOMP_CTX c) {
    {   /* 0099bc40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99bc40u; recomp_jump(c, 0x99bc45u); return;
}
__attribute__((noinline)) void fn_0099bc45(X86 *RECOMP_CTX c) {
    wr32(0xad7994u, (uint32_t)(c->r[0]));  /* 0099bc45 MOV dword ptr [0xad7994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bc4a RET */
}
__attribute__((noinline)) void fn_0099bc50(X86 *RECOMP_CTX c) {
    {   /* 0099bc50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99bc50u; recomp_jump(c, 0x99bc55u); return;
}
__attribute__((noinline)) void fn_0099bc55(X86 *RECOMP_CTX c) {
    wr32(0xad79c4u, (uint32_t)(c->r[0]));  /* 0099bc55 MOV dword ptr [0xad79c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bc5a RET */
}
__attribute__((noinline)) void fn_0099bc60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad79ccu;  /* 0099bc60 MOV ECX,0xad79cc */
    c->eip = 0x99bc65u; recomp_jump(c, 0x6f0c20u); return;  /* 0099bc65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099bc70(X86 *RECOMP_CTX c) {
    {   /* 0099bc70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bc72 PUSH 0x9f72bc */
        uint32_t v_ = 0x9f72bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad79b4u;  /* 0099bc77 MOV ECX,0xad79b4 */
    {   /* 0099bc7c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc81u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99bc7cu; recomp_jump(c, 0x99bc81u); return;
}
__attribute__((noinline)) void fn_0099bc81(X86 *RECOMP_CTX c) {
    {   /* 0099bc81 PUSH 0x9dea50 */
        uint32_t v_ = 0x9dea50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bc86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99bc86u; recomp_jump(c, 0x99bc8bu); return;
}
__attribute__((noinline)) void fn_0099bc8b(X86 *RECOMP_CTX c) {
    {   /* 0099bc8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bc8c RET */
}
__attribute__((noinline)) void fn_0099bc90(X86 *RECOMP_CTX c) {
    {   /* 0099bc90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bc95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99bc90u; recomp_jump(c, 0x99bc95u); return;
}
__attribute__((noinline)) void fn_0099bc95(X86 *RECOMP_CTX c) {
    wr32(0xad79fcu, (uint32_t)(c->r[0]));  /* 0099bc95 MOV dword ptr [0xad79fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bc9a RET */
}
__attribute__((noinline)) void fn_0099bca0(X86 *RECOMP_CTX c) {
    {   /* 0099bca0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bca5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99bca0u; recomp_jump(c, 0x99bca5u); return;
}
__attribute__((noinline)) void fn_0099bca5(X86 *RECOMP_CTX c) {
    wr32(0xad79e0u, (uint32_t)(c->r[0]));  /* 0099bca5 MOV dword ptr [0xad79e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bcaa RET */
}
__attribute__((noinline)) void fn_0099bcb0(X86 *RECOMP_CTX c) {
    {   /* 0099bcb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bcb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99bcb0u; recomp_jump(c, 0x99bcb5u); return;
}
__attribute__((noinline)) void fn_0099bcb5(X86 *RECOMP_CTX c) {
    wr32(0xad79f8u, (uint32_t)(c->r[0]));  /* 0099bcb5 MOV dword ptr [0xad79f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bcba RET */
}
__attribute__((noinline)) void fn_0099bcc0(X86 *RECOMP_CTX c) {
    {   /* 0099bcc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bcc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99bcc0u; recomp_jump(c, 0x99bcc5u); return;
}
__attribute__((noinline)) void fn_0099bcc5(X86 *RECOMP_CTX c) {
    wr32(0xad7a20u, (uint32_t)(c->r[0]));  /* 0099bcc5 MOV dword ptr [0xad7a20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bcca RET */
}
__attribute__((noinline)) void fn_0099bcd0(X86 *RECOMP_CTX c) {
    {   /* 0099bcd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bcd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99bcd0u; recomp_jump(c, 0x99bcd5u); return;
}
__attribute__((noinline)) void fn_0099bcd5(X86 *RECOMP_CTX c) {
    wr32(0xad7a04u, (uint32_t)(c->r[0]));  /* 0099bcd5 MOV dword ptr [0xad7a04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bcda RET */
}
__attribute__((noinline)) void fn_0099bce0(X86 *RECOMP_CTX c) {
    {   /* 0099bce0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bce5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99bce0u; recomp_jump(c, 0x99bce5u); return;
}
__attribute__((noinline)) void fn_0099bce5(X86 *RECOMP_CTX c) {
    wr32(0xad79dcu, (uint32_t)(c->r[0]));  /* 0099bce5 MOV dword ptr [0xad79dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bcea RET */
}
__attribute__((noinline)) void fn_0099bcf0(X86 *RECOMP_CTX c) {
    {   /* 0099bcf0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bcf5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99bcf0u; recomp_jump(c, 0x99bcf5u); return;
}
__attribute__((noinline)) void fn_0099bcf5(X86 *RECOMP_CTX c) {
    wr32(0xad7a2cu, (uint32_t)(c->r[0]));  /* 0099bcf5 MOV dword ptr [0xad7a2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bcfa RET */
}
__attribute__((noinline)) void fn_0099bd00(X86 *RECOMP_CTX c) {
    {   /* 0099bd00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99bd00u; recomp_jump(c, 0x99bd05u); return;
}
__attribute__((noinline)) void fn_0099bd05(X86 *RECOMP_CTX c) {
    wr32(0xad79e8u, (uint32_t)(c->r[0]));  /* 0099bd05 MOV dword ptr [0xad79e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd0a RET */
}
__attribute__((noinline)) void fn_0099bd10(X86 *RECOMP_CTX c) {
    {   /* 0099bd10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99bd10u; recomp_jump(c, 0x99bd15u); return;
}
__attribute__((noinline)) void fn_0099bd15(X86 *RECOMP_CTX c) {
    wr32(0xad79f0u, (uint32_t)(c->r[0]));  /* 0099bd15 MOV dword ptr [0xad79f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd1a RET */
}
__attribute__((noinline)) void fn_0099bd20(X86 *RECOMP_CTX c) {
    {   /* 0099bd20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99bd20u; recomp_jump(c, 0x99bd25u); return;
}
__attribute__((noinline)) void fn_0099bd25(X86 *RECOMP_CTX c) {
    wr32(0xad7a30u, (uint32_t)(c->r[0]));  /* 0099bd25 MOV dword ptr [0xad7a30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd2a RET */
}
__attribute__((noinline)) void fn_0099bd30(X86 *RECOMP_CTX c) {
    {   /* 0099bd30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99bd30u; recomp_jump(c, 0x99bd35u); return;
}
__attribute__((noinline)) void fn_0099bd35(X86 *RECOMP_CTX c) {
    wr32(0xad7a18u, (uint32_t)(c->r[0]));  /* 0099bd35 MOV dword ptr [0xad7a18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd3a RET */
}
__attribute__((noinline)) void fn_0099bd40(X86 *RECOMP_CTX c) {
    {   /* 0099bd40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99bd40u; recomp_jump(c, 0x99bd45u); return;
}
__attribute__((noinline)) void fn_0099bd45(X86 *RECOMP_CTX c) {
    wr32(0xad79ecu, (uint32_t)(c->r[0]));  /* 0099bd45 MOV dword ptr [0xad79ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd4a RET */
}
__attribute__((noinline)) void fn_0099bd50(X86 *RECOMP_CTX c) {
    {   /* 0099bd50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99bd50u; recomp_jump(c, 0x99bd55u); return;
}
__attribute__((noinline)) void fn_0099bd55(X86 *RECOMP_CTX c) {
    wr32(0xad7a28u, (uint32_t)(c->r[0]));  /* 0099bd55 MOV dword ptr [0xad7a28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd5a RET */
}
__attribute__((noinline)) void fn_0099bd60(X86 *RECOMP_CTX c) {
    {   /* 0099bd60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99bd60u; recomp_jump(c, 0x99bd65u); return;
}
__attribute__((noinline)) void fn_0099bd65(X86 *RECOMP_CTX c) {
    wr32(0xad79e4u, (uint32_t)(c->r[0]));  /* 0099bd65 MOV dword ptr [0xad79e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd6a RET */
}
__attribute__((noinline)) void fn_0099bd70(X86 *RECOMP_CTX c) {
    {   /* 0099bd70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99bd70u; recomp_jump(c, 0x99bd75u); return;
}
__attribute__((noinline)) void fn_0099bd75(X86 *RECOMP_CTX c) {
    wr32(0xad7a00u, (uint32_t)(c->r[0]));  /* 0099bd75 MOV dword ptr [0xad7a00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd7a RET */
}
__attribute__((noinline)) void fn_0099bd80(X86 *RECOMP_CTX c) {
    {   /* 0099bd80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99bd80u; recomp_jump(c, 0x99bd85u); return;
}
__attribute__((noinline)) void fn_0099bd85(X86 *RECOMP_CTX c) {
    wr32(0xad7a10u, (uint32_t)(c->r[0]));  /* 0099bd85 MOV dword ptr [0xad7a10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd8a RET */
}
__attribute__((noinline)) void fn_0099bd90(X86 *RECOMP_CTX c) {
    {   /* 0099bd90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bd95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99bd90u; recomp_jump(c, 0x99bd95u); return;
}
__attribute__((noinline)) void fn_0099bd95(X86 *RECOMP_CTX c) {
    wr32(0xad7a0cu, (uint32_t)(c->r[0]));  /* 0099bd95 MOV dword ptr [0xad7a0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bd9a RET */
}
__attribute__((noinline)) void fn_0099bda0(X86 *RECOMP_CTX c) {
    {   /* 0099bda0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bda5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99bda0u; recomp_jump(c, 0x99bda5u); return;
}
__attribute__((noinline)) void fn_0099bda5(X86 *RECOMP_CTX c) {
    wr32(0xad7a14u, (uint32_t)(c->r[0]));  /* 0099bda5 MOV dword ptr [0xad7a14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bdaa RET */
}
__attribute__((noinline)) void fn_0099bdb0(X86 *RECOMP_CTX c) {
    {   /* 0099bdb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bdb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99bdb0u; recomp_jump(c, 0x99bdb5u); return;
}
__attribute__((noinline)) void fn_0099bdb5(X86 *RECOMP_CTX c) {
    wr32(0xad7a08u, (uint32_t)(c->r[0]));  /* 0099bdb5 MOV dword ptr [0xad7a08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bdba RET */
}
__attribute__((noinline)) void fn_0099bdc0(X86 *RECOMP_CTX c) {
    {   /* 0099bdc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bdc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99bdc0u; recomp_jump(c, 0x99bdc5u); return;
}
__attribute__((noinline)) void fn_0099bdc5(X86 *RECOMP_CTX c) {
    wr32(0xad79f4u, (uint32_t)(c->r[0]));  /* 0099bdc5 MOV dword ptr [0xad79f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bdca RET */
}
__attribute__((noinline)) void fn_0099bdd0(X86 *RECOMP_CTX c) {
    {   /* 0099bdd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bdd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99bdd0u; recomp_jump(c, 0x99bdd5u); return;
}
__attribute__((noinline)) void fn_0099bdd5(X86 *RECOMP_CTX c) {
    wr32(0xad7a1cu, (uint32_t)(c->r[0]));  /* 0099bdd5 MOV dword ptr [0xad7a1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bdda RET */
}
__attribute__((noinline)) void fn_0099bde0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7a24u;  /* 0099bde0 MOV ECX,0xad7a24 */
    c->eip = 0x99bde5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099bde5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099bdf0(X86 *RECOMP_CTX c) {
    {   /* 0099bdf0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bdf5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99bdf0u; recomp_jump(c, 0x99bdf5u); return;
}
__attribute__((noinline)) void fn_0099bdf5(X86 *RECOMP_CTX c) {
    wr32(0xad7a54u, (uint32_t)(c->r[0]));  /* 0099bdf5 MOV dword ptr [0xad7a54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bdfa RET */
}
__attribute__((noinline)) void fn_0099be00(X86 *RECOMP_CTX c) {
    {   /* 0099be00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99be00u; recomp_jump(c, 0x99be05u); return;
}
__attribute__((noinline)) void fn_0099be05(X86 *RECOMP_CTX c) {
    wr32(0xad7a38u, (uint32_t)(c->r[0]));  /* 0099be05 MOV dword ptr [0xad7a38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be0a RET */
}
__attribute__((noinline)) void fn_0099be10(X86 *RECOMP_CTX c) {
    {   /* 0099be10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99be10u; recomp_jump(c, 0x99be15u); return;
}
__attribute__((noinline)) void fn_0099be15(X86 *RECOMP_CTX c) {
    wr32(0xad7a50u, (uint32_t)(c->r[0]));  /* 0099be15 MOV dword ptr [0xad7a50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be1a RET */
}
__attribute__((noinline)) void fn_0099be20(X86 *RECOMP_CTX c) {
    {   /* 0099be20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99be20u; recomp_jump(c, 0x99be25u); return;
}
__attribute__((noinline)) void fn_0099be25(X86 *RECOMP_CTX c) {
    wr32(0xad7a78u, (uint32_t)(c->r[0]));  /* 0099be25 MOV dword ptr [0xad7a78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be2a RET */
}
__attribute__((noinline)) void fn_0099be30(X86 *RECOMP_CTX c) {
    {   /* 0099be30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99be30u; recomp_jump(c, 0x99be35u); return;
}
__attribute__((noinline)) void fn_0099be35(X86 *RECOMP_CTX c) {
    wr32(0xad7a5cu, (uint32_t)(c->r[0]));  /* 0099be35 MOV dword ptr [0xad7a5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be3a RET */
}
__attribute__((noinline)) void fn_0099be40(X86 *RECOMP_CTX c) {
    {   /* 0099be40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99be40u; recomp_jump(c, 0x99be45u); return;
}
__attribute__((noinline)) void fn_0099be45(X86 *RECOMP_CTX c) {
    wr32(0xad7a34u, (uint32_t)(c->r[0]));  /* 0099be45 MOV dword ptr [0xad7a34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be4a RET */
}
__attribute__((noinline)) void fn_0099be50(X86 *RECOMP_CTX c) {
    {   /* 0099be50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99be50u; recomp_jump(c, 0x99be55u); return;
}
__attribute__((noinline)) void fn_0099be55(X86 *RECOMP_CTX c) {
    wr32(0xad7a84u, (uint32_t)(c->r[0]));  /* 0099be55 MOV dword ptr [0xad7a84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be5a RET */
}
__attribute__((noinline)) void fn_0099be60(X86 *RECOMP_CTX c) {
    {   /* 0099be60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99be60u; recomp_jump(c, 0x99be65u); return;
}
__attribute__((noinline)) void fn_0099be65(X86 *RECOMP_CTX c) {
    wr32(0xad7a40u, (uint32_t)(c->r[0]));  /* 0099be65 MOV dword ptr [0xad7a40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be6a RET */
}
__attribute__((noinline)) void fn_0099be70(X86 *RECOMP_CTX c) {
    {   /* 0099be70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99be70u; recomp_jump(c, 0x99be75u); return;
}
__attribute__((noinline)) void fn_0099be75(X86 *RECOMP_CTX c) {
    wr32(0xad7a48u, (uint32_t)(c->r[0]));  /* 0099be75 MOV dword ptr [0xad7a48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be7a RET */
}
__attribute__((noinline)) void fn_0099be80(X86 *RECOMP_CTX c) {
    {   /* 0099be80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99be80u; recomp_jump(c, 0x99be85u); return;
}
__attribute__((noinline)) void fn_0099be85(X86 *RECOMP_CTX c) {
    wr32(0xad7a88u, (uint32_t)(c->r[0]));  /* 0099be85 MOV dword ptr [0xad7a88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be8a RET */
}
__attribute__((noinline)) void fn_0099be90(X86 *RECOMP_CTX c) {
    {   /* 0099be90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99be95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99be90u; recomp_jump(c, 0x99be95u); return;
}
__attribute__((noinline)) void fn_0099be95(X86 *RECOMP_CTX c) {
    wr32(0xad7a70u, (uint32_t)(c->r[0]));  /* 0099be95 MOV dword ptr [0xad7a70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099be9a RET */
}
__attribute__((noinline)) void fn_0099bea0(X86 *RECOMP_CTX c) {
    {   /* 0099bea0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bea5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99bea0u; recomp_jump(c, 0x99bea5u); return;
}
__attribute__((noinline)) void fn_0099bea5(X86 *RECOMP_CTX c) {
    wr32(0xad7a44u, (uint32_t)(c->r[0]));  /* 0099bea5 MOV dword ptr [0xad7a44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099beaa RET */
}
__attribute__((noinline)) void fn_0099beb0(X86 *RECOMP_CTX c) {
    {   /* 0099beb0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99beb5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99beb0u; recomp_jump(c, 0x99beb5u); return;
}
__attribute__((noinline)) void fn_0099beb5(X86 *RECOMP_CTX c) {
    wr32(0xad7a80u, (uint32_t)(c->r[0]));  /* 0099beb5 MOV dword ptr [0xad7a80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099beba RET */
}
__attribute__((noinline)) void fn_0099bec0(X86 *RECOMP_CTX c) {
    {   /* 0099bec0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bec5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99bec0u; recomp_jump(c, 0x99bec5u); return;
}
__attribute__((noinline)) void fn_0099bec5(X86 *RECOMP_CTX c) {
    wr32(0xad7a3cu, (uint32_t)(c->r[0]));  /* 0099bec5 MOV dword ptr [0xad7a3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099beca RET */
}
__attribute__((noinline)) void fn_0099bed0(X86 *RECOMP_CTX c) {
    {   /* 0099bed0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bed5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99bed0u; recomp_jump(c, 0x99bed5u); return;
}
__attribute__((noinline)) void fn_0099bed5(X86 *RECOMP_CTX c) {
    wr32(0xad7a58u, (uint32_t)(c->r[0]));  /* 0099bed5 MOV dword ptr [0xad7a58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099beda RET */
}
__attribute__((noinline)) void fn_0099bee0(X86 *RECOMP_CTX c) {
    {   /* 0099bee0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bee5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99bee0u; recomp_jump(c, 0x99bee5u); return;
}
__attribute__((noinline)) void fn_0099bee5(X86 *RECOMP_CTX c) {
    wr32(0xad7a68u, (uint32_t)(c->r[0]));  /* 0099bee5 MOV dword ptr [0xad7a68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099beea RET */
}
__attribute__((noinline)) void fn_0099bef0(X86 *RECOMP_CTX c) {
    {   /* 0099bef0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bef5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99bef0u; recomp_jump(c, 0x99bef5u); return;
}
__attribute__((noinline)) void fn_0099bef5(X86 *RECOMP_CTX c) {
    wr32(0xad7a64u, (uint32_t)(c->r[0]));  /* 0099bef5 MOV dword ptr [0xad7a64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099befa RET */
}
__attribute__((noinline)) void fn_0099bf00(X86 *RECOMP_CTX c) {
    {   /* 0099bf00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99bf00u; recomp_jump(c, 0x99bf05u); return;
}
__attribute__((noinline)) void fn_0099bf05(X86 *RECOMP_CTX c) {
    wr32(0xad7a6cu, (uint32_t)(c->r[0]));  /* 0099bf05 MOV dword ptr [0xad7a6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bf0a RET */
}
__attribute__((noinline)) void fn_0099bf10(X86 *RECOMP_CTX c) {
    {   /* 0099bf10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99bf10u; recomp_jump(c, 0x99bf15u); return;
}
__attribute__((noinline)) void fn_0099bf15(X86 *RECOMP_CTX c) {
    wr32(0xad7a60u, (uint32_t)(c->r[0]));  /* 0099bf15 MOV dword ptr [0xad7a60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bf1a RET */
}
__attribute__((noinline)) void fn_0099bf20(X86 *RECOMP_CTX c) {
    {   /* 0099bf20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99bf20u; recomp_jump(c, 0x99bf25u); return;
}
__attribute__((noinline)) void fn_0099bf25(X86 *RECOMP_CTX c) {
    wr32(0xad7a4cu, (uint32_t)(c->r[0]));  /* 0099bf25 MOV dword ptr [0xad7a4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bf2a RET */
}
__attribute__((noinline)) void fn_0099bf30(X86 *RECOMP_CTX c) {
    {   /* 0099bf30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99bf30u; recomp_jump(c, 0x99bf35u); return;
}
__attribute__((noinline)) void fn_0099bf35(X86 *RECOMP_CTX c) {
    wr32(0xad7a74u, (uint32_t)(c->r[0]));  /* 0099bf35 MOV dword ptr [0xad7a74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bf3a RET */
}
__attribute__((noinline)) void fn_0099bf40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7a7cu;  /* 0099bf40 MOV ECX,0xad7a7c */
    c->eip = 0x99bf45u; recomp_jump(c, 0x6f0c20u); return;  /* 0099bf45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099bf50(X86 *RECOMP_CTX c) {
    {   /* 0099bf50 PUSH 0x9dea60 */
        uint32_t v_ = 0x9dea60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bf55 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf5au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99bf55u; recomp_jump(c, 0x99bf5au); return;
}
__attribute__((noinline)) void fn_0099bf5a(X86 *RECOMP_CTX c) {
    {   /* 0099bf5a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bf5b RET */
}
__attribute__((noinline)) void fn_0099bf60(X86 *RECOMP_CTX c) {
    {   /* 0099bf60 PUSH 0x2008d */
        uint32_t v_ = 0x2008du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7aa4u;  /* 0099bf65 MOV ECX,0xad7aa4 */
    {   /* 0099bf6a CALL 0x4352f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf6fu);
        recomp_call(c, 0x4352f0u);
    }
    c->eip = 0x99bf6au; recomp_jump(c, 0x99bf6fu); return;
}
__attribute__((noinline)) void fn_0099bf6f(X86 *RECOMP_CTX c) {
    {   /* 0099bf6f PUSH 0x9deab0 */
        uint32_t v_ = 0x9deab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bf74 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf79u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99bf74u; recomp_jump(c, 0x99bf79u); return;
}
__attribute__((noinline)) void fn_0099bf79(X86 *RECOMP_CTX c) {
    {   /* 0099bf79 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bf7a RET */
}
__attribute__((noinline)) void fn_0099bf80(X86 *RECOMP_CTX c) {
    {   /* 0099bf80 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bf85 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf8au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x99bf85u; recomp_jump(c, 0x99bf8au); return;
}
__attribute__((noinline)) void fn_0099bf8a(X86 *RECOMP_CTX c) {
    {   /* 0099bf8a PUSH 0x9dea90 */
        uint32_t v_ = 0x9dea90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xab2728u, (uint32_t)(c->r[0]));  /* 0099bf8f MOV dword ptr [0xab2728],EAX */
    {   /* 0099bf94 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99bf99u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99bf94u; recomp_jump(c, 0x99bf99u); return;
}
__attribute__((noinline)) void fn_0099bf99(X86 *RECOMP_CTX c) {
    {   /* 0099bf99 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bf9c RET */
}
__attribute__((noinline)) void fn_0099bfa0(X86 *RECOMP_CTX c) {
    {   /* 0099bfa0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bfa2 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ab4u;  /* 0099bfa7 MOV ECX,0xad7ab4 */
    {   /* 0099bfac CALL 0x466290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bfb1u);
        recomp_call(c, 0x466290u);
    }
    c->eip = 0x99bfacu; recomp_jump(c, 0x99bfb1u); return;
}
__attribute__((noinline)) void fn_0099bfb1(X86 *RECOMP_CTX c) {
    {   /* 0099bfb1 PUSH 0x9deac0 */
        uint32_t v_ = 0x9deac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bfb6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99bfbbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99bfb6u; recomp_jump(c, 0x99bfbbu); return;
}
__attribute__((noinline)) void fn_0099bfbb(X86 *RECOMP_CTX c) {
    {   /* 0099bfbb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bfbc RET */
}
__attribute__((noinline)) void fn_0099bfc0(X86 *RECOMP_CTX c) {
    {   /* 0099bfc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bfc2 PUSH 0x9f7e0c */
        uint32_t v_ = 0x9f7e0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ad0u;  /* 0099bfc7 MOV ECX,0xad7ad0 */
    {   /* 0099bfcc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bfd1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99bfccu; recomp_jump(c, 0x99bfd1u); return;
}
__attribute__((noinline)) void fn_0099bfd1(X86 *RECOMP_CTX c) {
    {   /* 0099bfd1 PUSH 0x9dead0 */
        uint32_t v_ = 0x9dead0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099bfd6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99bfdbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99bfd6u; recomp_jump(c, 0x99bfdbu); return;
}
__attribute__((noinline)) void fn_0099bfdb(X86 *RECOMP_CTX c) {
    {   /* 0099bfdb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bfdc RET */
}
__attribute__((noinline)) void fn_0099bfe0(X86 *RECOMP_CTX c) {
    {   /* 0099bfe0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bfe5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99bfe0u; recomp_jump(c, 0x99bfe5u); return;
}
__attribute__((noinline)) void fn_0099bfe5(X86 *RECOMP_CTX c) {
    wr32(0xad7af8u, (uint32_t)(c->r[0]));  /* 0099bfe5 MOV dword ptr [0xad7af8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bfea RET */
}
__attribute__((noinline)) void fn_0099bff0(X86 *RECOMP_CTX c) {
    {   /* 0099bff0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99bff5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99bff0u; recomp_jump(c, 0x99bff5u); return;
}
__attribute__((noinline)) void fn_0099bff5(X86 *RECOMP_CTX c) {
    wr32(0xad7adcu, (uint32_t)(c->r[0]));  /* 0099bff5 MOV dword ptr [0xad7adc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099bffa RET */
}
__attribute__((noinline)) void fn_0099c000(X86 *RECOMP_CTX c) {
    {   /* 0099c000 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c005u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99c000u; recomp_jump(c, 0x99c005u); return;
}
__attribute__((noinline)) void fn_0099c005(X86 *RECOMP_CTX c) {
    wr32(0xad7af4u, (uint32_t)(c->r[0]));  /* 0099c005 MOV dword ptr [0xad7af4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c00a RET */
}
__attribute__((noinline)) void fn_0099c010(X86 *RECOMP_CTX c) {
    {   /* 0099c010 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c015u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99c010u; recomp_jump(c, 0x99c015u); return;
}
__attribute__((noinline)) void fn_0099c015(X86 *RECOMP_CTX c) {
    wr32(0xad7b1cu, (uint32_t)(c->r[0]));  /* 0099c015 MOV dword ptr [0xad7b1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c01a RET */
}
__attribute__((noinline)) void fn_0099c020(X86 *RECOMP_CTX c) {
    {   /* 0099c020 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c025u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99c020u; recomp_jump(c, 0x99c025u); return;
}
__attribute__((noinline)) void fn_0099c025(X86 *RECOMP_CTX c) {
    wr32(0xad7b00u, (uint32_t)(c->r[0]));  /* 0099c025 MOV dword ptr [0xad7b00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c02a RET */
}
__attribute__((noinline)) void fn_0099c030(X86 *RECOMP_CTX c) {
    {   /* 0099c030 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c035u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99c030u; recomp_jump(c, 0x99c035u); return;
}
__attribute__((noinline)) void fn_0099c035(X86 *RECOMP_CTX c) {
    wr32(0xad7ad8u, (uint32_t)(c->r[0]));  /* 0099c035 MOV dword ptr [0xad7ad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c03a RET */
}
__attribute__((noinline)) void fn_0099c040(X86 *RECOMP_CTX c) {
    {   /* 0099c040 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c045u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99c040u; recomp_jump(c, 0x99c045u); return;
}
__attribute__((noinline)) void fn_0099c045(X86 *RECOMP_CTX c) {
    wr32(0xad7b28u, (uint32_t)(c->r[0]));  /* 0099c045 MOV dword ptr [0xad7b28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c04a RET */
}
__attribute__((noinline)) void fn_0099c050(X86 *RECOMP_CTX c) {
    {   /* 0099c050 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c055u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99c050u; recomp_jump(c, 0x99c055u); return;
}
__attribute__((noinline)) void fn_0099c055(X86 *RECOMP_CTX c) {
    wr32(0xad7ae4u, (uint32_t)(c->r[0]));  /* 0099c055 MOV dword ptr [0xad7ae4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c05a RET */
}
__attribute__((noinline)) void fn_0099c060(X86 *RECOMP_CTX c) {
    {   /* 0099c060 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c065u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99c060u; recomp_jump(c, 0x99c065u); return;
}
__attribute__((noinline)) void fn_0099c065(X86 *RECOMP_CTX c) {
    wr32(0xad7aecu, (uint32_t)(c->r[0]));  /* 0099c065 MOV dword ptr [0xad7aec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c06a RET */
}
__attribute__((noinline)) void fn_0099c070(X86 *RECOMP_CTX c) {
    {   /* 0099c070 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c075u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99c070u; recomp_jump(c, 0x99c075u); return;
}
__attribute__((noinline)) void fn_0099c075(X86 *RECOMP_CTX c) {
    wr32(0xad7b2cu, (uint32_t)(c->r[0]));  /* 0099c075 MOV dword ptr [0xad7b2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c07a RET */
}
__attribute__((noinline)) void fn_0099c080(X86 *RECOMP_CTX c) {
    {   /* 0099c080 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c085u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99c080u; recomp_jump(c, 0x99c085u); return;
}
__attribute__((noinline)) void fn_0099c085(X86 *RECOMP_CTX c) {
    wr32(0xad7b14u, (uint32_t)(c->r[0]));  /* 0099c085 MOV dword ptr [0xad7b14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c08a RET */
}
__attribute__((noinline)) void fn_0099c090(X86 *RECOMP_CTX c) {
    {   /* 0099c090 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c095u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99c090u; recomp_jump(c, 0x99c095u); return;
}
__attribute__((noinline)) void fn_0099c095(X86 *RECOMP_CTX c) {
    wr32(0xad7ae8u, (uint32_t)(c->r[0]));  /* 0099c095 MOV dword ptr [0xad7ae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c09a RET */
}
__attribute__((noinline)) void fn_0099c0a0(X86 *RECOMP_CTX c) {
    {   /* 0099c0a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c0a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99c0a0u; recomp_jump(c, 0x99c0a5u); return;
}
__attribute__((noinline)) void fn_0099c0a5(X86 *RECOMP_CTX c) {
    wr32(0xad7b24u, (uint32_t)(c->r[0]));  /* 0099c0a5 MOV dword ptr [0xad7b24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c0aa RET */
}
__attribute__((noinline)) void fn_0099c0b0(X86 *RECOMP_CTX c) {
    {   /* 0099c0b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c0b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99c0b0u; recomp_jump(c, 0x99c0b5u); return;
}
__attribute__((noinline)) void fn_0099c0b5(X86 *RECOMP_CTX c) {
    wr32(0xad7ae0u, (uint32_t)(c->r[0]));  /* 0099c0b5 MOV dword ptr [0xad7ae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c0ba RET */
}
__attribute__((noinline)) void fn_0099c0c0(X86 *RECOMP_CTX c) {
    {   /* 0099c0c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c0c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99c0c0u; recomp_jump(c, 0x99c0c5u); return;
}
__attribute__((noinline)) void fn_0099c0c5(X86 *RECOMP_CTX c) {
    wr32(0xad7afcu, (uint32_t)(c->r[0]));  /* 0099c0c5 MOV dword ptr [0xad7afc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c0ca RET */
}
__attribute__((noinline)) void fn_0099c0d0(X86 *RECOMP_CTX c) {
    {   /* 0099c0d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c0d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99c0d0u; recomp_jump(c, 0x99c0d5u); return;
}
__attribute__((noinline)) void fn_0099c0d5(X86 *RECOMP_CTX c) {
    wr32(0xad7b0cu, (uint32_t)(c->r[0]));  /* 0099c0d5 MOV dword ptr [0xad7b0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c0da RET */
}
__attribute__((noinline)) void fn_0099c0e0(X86 *RECOMP_CTX c) {
    {   /* 0099c0e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c0e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99c0e0u; recomp_jump(c, 0x99c0e5u); return;
}
__attribute__((noinline)) void fn_0099c0e5(X86 *RECOMP_CTX c) {
    wr32(0xad7b08u, (uint32_t)(c->r[0]));  /* 0099c0e5 MOV dword ptr [0xad7b08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c0ea RET */
}
__attribute__((noinline)) void fn_0099c0f0(X86 *RECOMP_CTX c) {
    {   /* 0099c0f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c0f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99c0f0u; recomp_jump(c, 0x99c0f5u); return;
}
__attribute__((noinline)) void fn_0099c0f5(X86 *RECOMP_CTX c) {
    wr32(0xad7b10u, (uint32_t)(c->r[0]));  /* 0099c0f5 MOV dword ptr [0xad7b10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c0fa RET */
}
__attribute__((noinline)) void fn_0099c100(X86 *RECOMP_CTX c) {
    {   /* 0099c100 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c105u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99c100u; recomp_jump(c, 0x99c105u); return;
}
__attribute__((noinline)) void fn_0099c105(X86 *RECOMP_CTX c) {
    wr32(0xad7b04u, (uint32_t)(c->r[0]));  /* 0099c105 MOV dword ptr [0xad7b04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c10a RET */
}
__attribute__((noinline)) void fn_0099c110(X86 *RECOMP_CTX c) {
    {   /* 0099c110 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c115u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99c110u; recomp_jump(c, 0x99c115u); return;
}
__attribute__((noinline)) void fn_0099c115(X86 *RECOMP_CTX c) {
    wr32(0xad7af0u, (uint32_t)(c->r[0]));  /* 0099c115 MOV dword ptr [0xad7af0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c11a RET */
}
__attribute__((noinline)) void fn_0099c120(X86 *RECOMP_CTX c) {
    {   /* 0099c120 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c125u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99c120u; recomp_jump(c, 0x99c125u); return;
}
__attribute__((noinline)) void fn_0099c125(X86 *RECOMP_CTX c) {
    wr32(0xad7b18u, (uint32_t)(c->r[0]));  /* 0099c125 MOV dword ptr [0xad7b18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c12a RET */
}
__attribute__((noinline)) void fn_0099c130(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7b20u;  /* 0099c130 MOV ECX,0xad7b20 */
    c->eip = 0x99c135u; recomp_jump(c, 0x6f0c20u); return;  /* 0099c135 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099c140(X86 *RECOMP_CTX c) {
    {   /* 0099c140 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c145u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99c140u; recomp_jump(c, 0x99c145u); return;
}
__attribute__((noinline)) void fn_0099c145(X86 *RECOMP_CTX c) {
    wr32(0xad7b50u, (uint32_t)(c->r[0]));  /* 0099c145 MOV dword ptr [0xad7b50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c14a RET */
}
__attribute__((noinline)) void fn_0099c150(X86 *RECOMP_CTX c) {
    {   /* 0099c150 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c155u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99c150u; recomp_jump(c, 0x99c155u); return;
}
__attribute__((noinline)) void fn_0099c155(X86 *RECOMP_CTX c) {
    wr32(0xad7b34u, (uint32_t)(c->r[0]));  /* 0099c155 MOV dword ptr [0xad7b34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c15a RET */
}
__attribute__((noinline)) void fn_0099c160(X86 *RECOMP_CTX c) {
    {   /* 0099c160 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c165u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99c160u; recomp_jump(c, 0x99c165u); return;
}
__attribute__((noinline)) void fn_0099c165(X86 *RECOMP_CTX c) {
    wr32(0xad7b4cu, (uint32_t)(c->r[0]));  /* 0099c165 MOV dword ptr [0xad7b4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c16a RET */
}
__attribute__((noinline)) void fn_0099c170(X86 *RECOMP_CTX c) {
    {   /* 0099c170 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c175u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99c170u; recomp_jump(c, 0x99c175u); return;
}
__attribute__((noinline)) void fn_0099c175(X86 *RECOMP_CTX c) {
    wr32(0xad7b74u, (uint32_t)(c->r[0]));  /* 0099c175 MOV dword ptr [0xad7b74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c17a RET */
}
__attribute__((noinline)) void fn_0099c180(X86 *RECOMP_CTX c) {
    {   /* 0099c180 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c185u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99c180u; recomp_jump(c, 0x99c185u); return;
}
__attribute__((noinline)) void fn_0099c185(X86 *RECOMP_CTX c) {
    wr32(0xad7b58u, (uint32_t)(c->r[0]));  /* 0099c185 MOV dword ptr [0xad7b58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c18a RET */
}
__attribute__((noinline)) void fn_0099c190(X86 *RECOMP_CTX c) {
    {   /* 0099c190 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c195u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99c190u; recomp_jump(c, 0x99c195u); return;
}
__attribute__((noinline)) void fn_0099c195(X86 *RECOMP_CTX c) {
    wr32(0xad7b30u, (uint32_t)(c->r[0]));  /* 0099c195 MOV dword ptr [0xad7b30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c19a RET */
}
__attribute__((noinline)) void fn_0099c1a0(X86 *RECOMP_CTX c) {
    {   /* 0099c1a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c1a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99c1a0u; recomp_jump(c, 0x99c1a5u); return;
}
__attribute__((noinline)) void fn_0099c1a5(X86 *RECOMP_CTX c) {
    wr32(0xad7b80u, (uint32_t)(c->r[0]));  /* 0099c1a5 MOV dword ptr [0xad7b80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c1aa RET */
}
__attribute__((noinline)) void fn_0099c1b0(X86 *RECOMP_CTX c) {
    {   /* 0099c1b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c1b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99c1b0u; recomp_jump(c, 0x99c1b5u); return;
}
__attribute__((noinline)) void fn_0099c1b5(X86 *RECOMP_CTX c) {
    wr32(0xad7b3cu, (uint32_t)(c->r[0]));  /* 0099c1b5 MOV dword ptr [0xad7b3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c1ba RET */
}
__attribute__((noinline)) void fn_0099c1c0(X86 *RECOMP_CTX c) {
    {   /* 0099c1c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c1c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99c1c0u; recomp_jump(c, 0x99c1c5u); return;
}
__attribute__((noinline)) void fn_0099c1c5(X86 *RECOMP_CTX c) {
    wr32(0xad7b44u, (uint32_t)(c->r[0]));  /* 0099c1c5 MOV dword ptr [0xad7b44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c1ca RET */
}
__attribute__((noinline)) void fn_0099c1d0(X86 *RECOMP_CTX c) {
    {   /* 0099c1d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c1d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99c1d0u; recomp_jump(c, 0x99c1d5u); return;
}
__attribute__((noinline)) void fn_0099c1d5(X86 *RECOMP_CTX c) {
    wr32(0xad7b84u, (uint32_t)(c->r[0]));  /* 0099c1d5 MOV dword ptr [0xad7b84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c1da RET */
}
__attribute__((noinline)) void fn_0099c1e0(X86 *RECOMP_CTX c) {
    {   /* 0099c1e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c1e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99c1e0u; recomp_jump(c, 0x99c1e5u); return;
}
__attribute__((noinline)) void fn_0099c1e5(X86 *RECOMP_CTX c) {
    wr32(0xad7b6cu, (uint32_t)(c->r[0]));  /* 0099c1e5 MOV dword ptr [0xad7b6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c1ea RET */
}
__attribute__((noinline)) void fn_0099c1f0(X86 *RECOMP_CTX c) {
    {   /* 0099c1f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c1f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99c1f0u; recomp_jump(c, 0x99c1f5u); return;
}
__attribute__((noinline)) void fn_0099c1f5(X86 *RECOMP_CTX c) {
    wr32(0xad7b40u, (uint32_t)(c->r[0]));  /* 0099c1f5 MOV dword ptr [0xad7b40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c1fa RET */
}
__attribute__((noinline)) void fn_0099c200(X86 *RECOMP_CTX c) {
    {   /* 0099c200 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c205u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99c200u; recomp_jump(c, 0x99c205u); return;
}
__attribute__((noinline)) void fn_0099c205(X86 *RECOMP_CTX c) {
    wr32(0xad7b7cu, (uint32_t)(c->r[0]));  /* 0099c205 MOV dword ptr [0xad7b7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c20a RET */
}
__attribute__((noinline)) void fn_0099c210(X86 *RECOMP_CTX c) {
    {   /* 0099c210 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c215u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99c210u; recomp_jump(c, 0x99c215u); return;
}
__attribute__((noinline)) void fn_0099c215(X86 *RECOMP_CTX c) {
    wr32(0xad7b38u, (uint32_t)(c->r[0]));  /* 0099c215 MOV dword ptr [0xad7b38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c21a RET */
}
__attribute__((noinline)) void fn_0099c220(X86 *RECOMP_CTX c) {
    {   /* 0099c220 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c225u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99c220u; recomp_jump(c, 0x99c225u); return;
}
__attribute__((noinline)) void fn_0099c225(X86 *RECOMP_CTX c) {
    wr32(0xad7b54u, (uint32_t)(c->r[0]));  /* 0099c225 MOV dword ptr [0xad7b54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c22a RET */
}
__attribute__((noinline)) void fn_0099c230(X86 *RECOMP_CTX c) {
    {   /* 0099c230 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c235u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99c230u; recomp_jump(c, 0x99c235u); return;
}
__attribute__((noinline)) void fn_0099c235(X86 *RECOMP_CTX c) {
    wr32(0xad7b64u, (uint32_t)(c->r[0]));  /* 0099c235 MOV dword ptr [0xad7b64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c23a RET */
}
__attribute__((noinline)) void fn_0099c240(X86 *RECOMP_CTX c) {
    {   /* 0099c240 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c245u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99c240u; recomp_jump(c, 0x99c245u); return;
}
__attribute__((noinline)) void fn_0099c245(X86 *RECOMP_CTX c) {
    wr32(0xad7b60u, (uint32_t)(c->r[0]));  /* 0099c245 MOV dword ptr [0xad7b60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c24a RET */
}
__attribute__((noinline)) void fn_0099c250(X86 *RECOMP_CTX c) {
    {   /* 0099c250 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c255u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99c250u; recomp_jump(c, 0x99c255u); return;
}
__attribute__((noinline)) void fn_0099c255(X86 *RECOMP_CTX c) {
    wr32(0xad7b68u, (uint32_t)(c->r[0]));  /* 0099c255 MOV dword ptr [0xad7b68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c25a RET */
}
__attribute__((noinline)) void fn_0099c260(X86 *RECOMP_CTX c) {
    {   /* 0099c260 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c265u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99c260u; recomp_jump(c, 0x99c265u); return;
}
__attribute__((noinline)) void fn_0099c265(X86 *RECOMP_CTX c) {
    wr32(0xad7b5cu, (uint32_t)(c->r[0]));  /* 0099c265 MOV dword ptr [0xad7b5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c26a RET */
}
__attribute__((noinline)) void fn_0099c270(X86 *RECOMP_CTX c) {
    {   /* 0099c270 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c275u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99c270u; recomp_jump(c, 0x99c275u); return;
}
__attribute__((noinline)) void fn_0099c275(X86 *RECOMP_CTX c) {
    wr32(0xad7b48u, (uint32_t)(c->r[0]));  /* 0099c275 MOV dword ptr [0xad7b48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c27a RET */
}
__attribute__((noinline)) void fn_0099c280(X86 *RECOMP_CTX c) {
    {   /* 0099c280 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c285u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99c280u; recomp_jump(c, 0x99c285u); return;
}
__attribute__((noinline)) void fn_0099c285(X86 *RECOMP_CTX c) {
    wr32(0xad7b70u, (uint32_t)(c->r[0]));  /* 0099c285 MOV dword ptr [0xad7b70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c28a RET */
}
__attribute__((noinline)) void fn_0099c290(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7b78u;  /* 0099c290 MOV ECX,0xad7b78 */
    c->eip = 0x99c295u; recomp_jump(c, 0x6f0c20u); return;  /* 0099c295 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099c2a0(X86 *RECOMP_CTX c) {
    {   /* 0099c2a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c2a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99c2a0u; recomp_jump(c, 0x99c2a5u); return;
}
__attribute__((noinline)) void fn_0099c2a5(X86 *RECOMP_CTX c) {
    wr32(0xad7bb0u, (uint32_t)(c->r[0]));  /* 0099c2a5 MOV dword ptr [0xad7bb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c2aa RET */
}
__attribute__((noinline)) void fn_0099c2b0(X86 *RECOMP_CTX c) {
    {   /* 0099c2b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c2b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99c2b0u; recomp_jump(c, 0x99c2b5u); return;
}
__attribute__((noinline)) void fn_0099c2b5(X86 *RECOMP_CTX c) {
    wr32(0xad7b94u, (uint32_t)(c->r[0]));  /* 0099c2b5 MOV dword ptr [0xad7b94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c2ba RET */
}
__attribute__((noinline)) void fn_0099c2c0(X86 *RECOMP_CTX c) {
    {   /* 0099c2c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c2c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99c2c0u; recomp_jump(c, 0x99c2c5u); return;
}
__attribute__((noinline)) void fn_0099c2c5(X86 *RECOMP_CTX c) {
    wr32(0xad7bacu, (uint32_t)(c->r[0]));  /* 0099c2c5 MOV dword ptr [0xad7bac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c2ca RET */
}
__attribute__((noinline)) void fn_0099c2d0(X86 *RECOMP_CTX c) {
    {   /* 0099c2d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c2d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99c2d0u; recomp_jump(c, 0x99c2d5u); return;
}
__attribute__((noinline)) void fn_0099c2d5(X86 *RECOMP_CTX c) {
    wr32(0xad7bf4u, (uint32_t)(c->r[0]));  /* 0099c2d5 MOV dword ptr [0xad7bf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c2da RET */
}
__attribute__((noinline)) void fn_0099c2e0(X86 *RECOMP_CTX c) {
    {   /* 0099c2e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c2e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99c2e0u; recomp_jump(c, 0x99c2e5u); return;
}
__attribute__((noinline)) void fn_0099c2e5(X86 *RECOMP_CTX c) {
    wr32(0xad7bc8u, (uint32_t)(c->r[0]));  /* 0099c2e5 MOV dword ptr [0xad7bc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c2ea RET */
}
__attribute__((noinline)) void fn_0099c2f0(X86 *RECOMP_CTX c) {
    {   /* 0099c2f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c2f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99c2f0u; recomp_jump(c, 0x99c2f5u); return;
}
__attribute__((noinline)) void fn_0099c2f5(X86 *RECOMP_CTX c) {
    wr32(0xad7b90u, (uint32_t)(c->r[0]));  /* 0099c2f5 MOV dword ptr [0xad7b90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c2fa RET */
}
__attribute__((noinline)) void fn_0099c300(X86 *RECOMP_CTX c) {
    {   /* 0099c300 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c305u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99c300u; recomp_jump(c, 0x99c305u); return;
}
__attribute__((noinline)) void fn_0099c305(X86 *RECOMP_CTX c) {
    wr32(0xad7c00u, (uint32_t)(c->r[0]));  /* 0099c305 MOV dword ptr [0xad7c00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c30a RET */
}
__attribute__((noinline)) void fn_0099c310(X86 *RECOMP_CTX c) {
    {   /* 0099c310 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c315u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99c310u; recomp_jump(c, 0x99c315u); return;
}
__attribute__((noinline)) void fn_0099c315(X86 *RECOMP_CTX c) {
    wr32(0xad7b9cu, (uint32_t)(c->r[0]));  /* 0099c315 MOV dword ptr [0xad7b9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c31a RET */
}
__attribute__((noinline)) void fn_0099c320(X86 *RECOMP_CTX c) {
    {   /* 0099c320 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c325u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99c320u; recomp_jump(c, 0x99c325u); return;
}
__attribute__((noinline)) void fn_0099c325(X86 *RECOMP_CTX c) {
    wr32(0xad7ba4u, (uint32_t)(c->r[0]));  /* 0099c325 MOV dword ptr [0xad7ba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c32a RET */
}
__attribute__((noinline)) void fn_0099c330(X86 *RECOMP_CTX c) {
    {   /* 0099c330 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c335u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99c330u; recomp_jump(c, 0x99c335u); return;
}
__attribute__((noinline)) void fn_0099c335(X86 *RECOMP_CTX c) {
    wr32(0xad7c04u, (uint32_t)(c->r[0]));  /* 0099c335 MOV dword ptr [0xad7c04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c33a RET */
}
__attribute__((noinline)) void fn_0099c340(X86 *RECOMP_CTX c) {
    {   /* 0099c340 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c345u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99c340u; recomp_jump(c, 0x99c345u); return;
}
__attribute__((noinline)) void fn_0099c345(X86 *RECOMP_CTX c) {
    wr32(0xad7be4u, (uint32_t)(c->r[0]));  /* 0099c345 MOV dword ptr [0xad7be4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c34a RET */
}
__attribute__((noinline)) void fn_0099c350(X86 *RECOMP_CTX c) {
    {   /* 0099c350 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c355u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99c350u; recomp_jump(c, 0x99c355u); return;
}
__attribute__((noinline)) void fn_0099c355(X86 *RECOMP_CTX c) {
    wr32(0xad7ba0u, (uint32_t)(c->r[0]));  /* 0099c355 MOV dword ptr [0xad7ba0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c35a RET */
}
__attribute__((noinline)) void fn_0099c360(X86 *RECOMP_CTX c) {
    {   /* 0099c360 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c365u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99c360u; recomp_jump(c, 0x99c365u); return;
}
__attribute__((noinline)) void fn_0099c365(X86 *RECOMP_CTX c) {
    wr32(0xad7bfcu, (uint32_t)(c->r[0]));  /* 0099c365 MOV dword ptr [0xad7bfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c36a RET */
}
__attribute__((noinline)) void fn_0099c370(X86 *RECOMP_CTX c) {
    {   /* 0099c370 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c375u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99c370u; recomp_jump(c, 0x99c375u); return;
}
__attribute__((noinline)) void fn_0099c375(X86 *RECOMP_CTX c) {
    wr32(0xad7b98u, (uint32_t)(c->r[0]));  /* 0099c375 MOV dword ptr [0xad7b98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c37a RET */
}
__attribute__((noinline)) void fn_0099c380(X86 *RECOMP_CTX c) {
    {   /* 0099c380 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c385u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99c380u; recomp_jump(c, 0x99c385u); return;
}
__attribute__((noinline)) void fn_0099c385(X86 *RECOMP_CTX c) {
    wr32(0xad7bb4u, (uint32_t)(c->r[0]));  /* 0099c385 MOV dword ptr [0xad7bb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c38a RET */
}
__attribute__((noinline)) void fn_0099c390(X86 *RECOMP_CTX c) {
    {   /* 0099c390 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c395u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99c390u; recomp_jump(c, 0x99c395u); return;
}
__attribute__((noinline)) void fn_0099c395(X86 *RECOMP_CTX c) {
    wr32(0xad7bd4u, (uint32_t)(c->r[0]));  /* 0099c395 MOV dword ptr [0xad7bd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c39a RET */
}
__attribute__((noinline)) void fn_0099c3a0(X86 *RECOMP_CTX c) {
    {   /* 0099c3a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c3a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99c3a0u; recomp_jump(c, 0x99c3a5u); return;
}
__attribute__((noinline)) void fn_0099c3a5(X86 *RECOMP_CTX c) {
    wr32(0xad7bd0u, (uint32_t)(c->r[0]));  /* 0099c3a5 MOV dword ptr [0xad7bd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c3aa RET */
}
__attribute__((noinline)) void fn_0099c3b0(X86 *RECOMP_CTX c) {
    {   /* 0099c3b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c3b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99c3b0u; recomp_jump(c, 0x99c3b5u); return;
}
__attribute__((noinline)) void fn_0099c3b5(X86 *RECOMP_CTX c) {
    wr32(0xad7be0u, (uint32_t)(c->r[0]));  /* 0099c3b5 MOV dword ptr [0xad7be0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c3ba RET */
}
__attribute__((noinline)) void fn_0099c3c0(X86 *RECOMP_CTX c) {
    {   /* 0099c3c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c3c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99c3c0u; recomp_jump(c, 0x99c3c5u); return;
}
__attribute__((noinline)) void fn_0099c3c5(X86 *RECOMP_CTX c) {
    wr32(0xad7bccu, (uint32_t)(c->r[0]));  /* 0099c3c5 MOV dword ptr [0xad7bcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c3ca RET */
}
__attribute__((noinline)) void fn_0099c3d0(X86 *RECOMP_CTX c) {
    {   /* 0099c3d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c3d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99c3d0u; recomp_jump(c, 0x99c3d5u); return;
}
__attribute__((noinline)) void fn_0099c3d5(X86 *RECOMP_CTX c) {
    wr32(0xad7ba8u, (uint32_t)(c->r[0]));  /* 0099c3d5 MOV dword ptr [0xad7ba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c3da RET */
}
__attribute__((noinline)) void fn_0099c3e0(X86 *RECOMP_CTX c) {
    {   /* 0099c3e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c3e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99c3e0u; recomp_jump(c, 0x99c3e5u); return;
}
__attribute__((noinline)) void fn_0099c3e5(X86 *RECOMP_CTX c) {
    wr32(0xad7bf0u, (uint32_t)(c->r[0]));  /* 0099c3e5 MOV dword ptr [0xad7bf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c3ea RET */
}
__attribute__((noinline)) void fn_0099c3f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7bf8u;  /* 0099c3f0 MOV ECX,0xad7bf8 */
    c->eip = 0x99c3f5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099c3f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099c400(X86 *RECOMP_CTX c) {
    {   /* 0099c400 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c405 PUSH 0x9f8720 */
        uint32_t v_ = 0x9f8720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7bd8u;  /* 0099c40a MOV ECX,0xad7bd8 */
    {   /* 0099c40f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c414u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c40fu; recomp_jump(c, 0x99c414u); return;
}
__attribute__((noinline)) void fn_0099c414(X86 *RECOMP_CTX c) {
    {   /* 0099c414 PUSH 0x9deae0 */
        uint32_t v_ = 0x9deae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c41eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c419u; recomp_jump(c, 0x99c41eu); return;
}
__attribute__((noinline)) void fn_0099c41e(X86 *RECOMP_CTX c) {
    {   /* 0099c41e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c41f RET */
}
__attribute__((noinline)) void fn_0099c420(X86 *RECOMP_CTX c) {
    {   /* 0099c420 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c425 PUSH 0x9f8738 */
        uint32_t v_ = 0x9f8738u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7bb8u;  /* 0099c42a MOV ECX,0xad7bb8 */
    {   /* 0099c42f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c434u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c42fu; recomp_jump(c, 0x99c434u); return;
}
__attribute__((noinline)) void fn_0099c434(X86 *RECOMP_CTX c) {
    {   /* 0099c434 PUSH 0x9deaf0 */
        uint32_t v_ = 0x9deaf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c439u; recomp_jump(c, 0x99c43eu); return;
}
__attribute__((noinline)) void fn_0099c43e(X86 *RECOMP_CTX c) {
    {   /* 0099c43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c43f RET */
}
__attribute__((noinline)) void fn_0099c440(X86 *RECOMP_CTX c) {
    {   /* 0099c440 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c442 PUSH 0x9f8758 */
        uint32_t v_ = 0x9f8758u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7bc0u;  /* 0099c447 MOV ECX,0xad7bc0 */
    {   /* 0099c44c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c451u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c44cu; recomp_jump(c, 0x99c451u); return;
}
__attribute__((noinline)) void fn_0099c451(X86 *RECOMP_CTX c) {
    {   /* 0099c451 PUSH 0x9deb00 */
        uint32_t v_ = 0x9deb00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c456 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c45bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c456u; recomp_jump(c, 0x99c45bu); return;
}
__attribute__((noinline)) void fn_0099c45b(X86 *RECOMP_CTX c) {
    {   /* 0099c45b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c45c RET */
}
__attribute__((noinline)) void fn_0099c460(X86 *RECOMP_CTX c) {
    {   /* 0099c460 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c462 PUSH 0x9f8778 */
        uint32_t v_ = 0x9f8778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7be8u;  /* 0099c467 MOV ECX,0xad7be8 */
    {   /* 0099c46c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c471u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c46cu; recomp_jump(c, 0x99c471u); return;
}
__attribute__((noinline)) void fn_0099c471(X86 *RECOMP_CTX c) {
    {   /* 0099c471 PUSH 0x9deb10 */
        uint32_t v_ = 0x9deb10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c476 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c47bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c476u; recomp_jump(c, 0x99c47bu); return;
}
__attribute__((noinline)) void fn_0099c47b(X86 *RECOMP_CTX c) {
    {   /* 0099c47b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c47c RET */
}
__attribute__((noinline)) void fn_0099c480(X86 *RECOMP_CTX c) {
    {   /* 0099c480 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c485u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99c480u; recomp_jump(c, 0x99c485u); return;
}
__attribute__((noinline)) void fn_0099c485(X86 *RECOMP_CTX c) {
    wr32(0xad7da4u, (uint32_t)(c->r[0]));  /* 0099c485 MOV dword ptr [0xad7da4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c48a RET */
}
__attribute__((noinline)) void fn_0099c490(X86 *RECOMP_CTX c) {
    {   /* 0099c490 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c495u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99c490u; recomp_jump(c, 0x99c495u); return;
}
__attribute__((noinline)) void fn_0099c495(X86 *RECOMP_CTX c) {
    wr32(0xad7d88u, (uint32_t)(c->r[0]));  /* 0099c495 MOV dword ptr [0xad7d88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c49a RET */
}
__attribute__((noinline)) void fn_0099c4a0(X86 *RECOMP_CTX c) {
    {   /* 0099c4a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c4a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99c4a0u; recomp_jump(c, 0x99c4a5u); return;
}
__attribute__((noinline)) void fn_0099c4a5(X86 *RECOMP_CTX c) {
    wr32(0xad7da0u, (uint32_t)(c->r[0]));  /* 0099c4a5 MOV dword ptr [0xad7da0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c4aa RET */
}
__attribute__((noinline)) void fn_0099c4b0(X86 *RECOMP_CTX c) {
    {   /* 0099c4b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c4b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99c4b0u; recomp_jump(c, 0x99c4b5u); return;
}
__attribute__((noinline)) void fn_0099c4b5(X86 *RECOMP_CTX c) {
    wr32(0xad7eacu, (uint32_t)(c->r[0]));  /* 0099c4b5 MOV dword ptr [0xad7eac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c4ba RET */
}
__attribute__((noinline)) void fn_0099c4c0(X86 *RECOMP_CTX c) {
    {   /* 0099c4c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c4c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99c4c0u; recomp_jump(c, 0x99c4c5u); return;
}
__attribute__((noinline)) void fn_0099c4c5(X86 *RECOMP_CTX c) {
    wr32(0xad7e80u, (uint32_t)(c->r[0]));  /* 0099c4c5 MOV dword ptr [0xad7e80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c4ca RET */
}
__attribute__((noinline)) void fn_0099c4d0(X86 *RECOMP_CTX c) {
    {   /* 0099c4d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c4d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99c4d0u; recomp_jump(c, 0x99c4d5u); return;
}
__attribute__((noinline)) void fn_0099c4d5(X86 *RECOMP_CTX c) {
    wr32(0xad7d84u, (uint32_t)(c->r[0]));  /* 0099c4d5 MOV dword ptr [0xad7d84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c4da RET */
}
__attribute__((noinline)) void fn_0099c4e0(X86 *RECOMP_CTX c) {
    {   /* 0099c4e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c4e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99c4e0u; recomp_jump(c, 0x99c4e5u); return;
}
__attribute__((noinline)) void fn_0099c4e5(X86 *RECOMP_CTX c) {
    wr32(0xad7eb8u, (uint32_t)(c->r[0]));  /* 0099c4e5 MOV dword ptr [0xad7eb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c4ea RET */
}
__attribute__((noinline)) void fn_0099c4f0(X86 *RECOMP_CTX c) {
    {   /* 0099c4f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c4f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99c4f0u; recomp_jump(c, 0x99c4f5u); return;
}
__attribute__((noinline)) void fn_0099c4f5(X86 *RECOMP_CTX c) {
    wr32(0xad7d90u, (uint32_t)(c->r[0]));  /* 0099c4f5 MOV dword ptr [0xad7d90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c4fa RET */
}
__attribute__((noinline)) void fn_0099c500(X86 *RECOMP_CTX c) {
    {   /* 0099c500 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c505u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99c500u; recomp_jump(c, 0x99c505u); return;
}
__attribute__((noinline)) void fn_0099c505(X86 *RECOMP_CTX c) {
    wr32(0xad7d98u, (uint32_t)(c->r[0]));  /* 0099c505 MOV dword ptr [0xad7d98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c50a RET */
}
__attribute__((noinline)) void fn_0099c510(X86 *RECOMP_CTX c) {
    {   /* 0099c510 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c515u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99c510u; recomp_jump(c, 0x99c515u); return;
}
__attribute__((noinline)) void fn_0099c515(X86 *RECOMP_CTX c) {
    wr32(0xad7ebcu, (uint32_t)(c->r[0]));  /* 0099c515 MOV dword ptr [0xad7ebc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c51a RET */
}
__attribute__((noinline)) void fn_0099c520(X86 *RECOMP_CTX c) {
    {   /* 0099c520 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c525u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99c520u; recomp_jump(c, 0x99c525u); return;
}
__attribute__((noinline)) void fn_0099c525(X86 *RECOMP_CTX c) {
    wr32(0xad7ea4u, (uint32_t)(c->r[0]));  /* 0099c525 MOV dword ptr [0xad7ea4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c52a RET */
}
__attribute__((noinline)) void fn_0099c530(X86 *RECOMP_CTX c) {
    {   /* 0099c530 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c535u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99c530u; recomp_jump(c, 0x99c535u); return;
}
__attribute__((noinline)) void fn_0099c535(X86 *RECOMP_CTX c) {
    wr32(0xad7d94u, (uint32_t)(c->r[0]));  /* 0099c535 MOV dword ptr [0xad7d94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c53a RET */
}
__attribute__((noinline)) void fn_0099c540(X86 *RECOMP_CTX c) {
    {   /* 0099c540 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c545u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99c540u; recomp_jump(c, 0x99c545u); return;
}
__attribute__((noinline)) void fn_0099c545(X86 *RECOMP_CTX c) {
    wr32(0xad7eb4u, (uint32_t)(c->r[0]));  /* 0099c545 MOV dword ptr [0xad7eb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c54a RET */
}
__attribute__((noinline)) void fn_0099c550(X86 *RECOMP_CTX c) {
    {   /* 0099c550 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c555u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99c550u; recomp_jump(c, 0x99c555u); return;
}
__attribute__((noinline)) void fn_0099c555(X86 *RECOMP_CTX c) {
    wr32(0xad7d8cu, (uint32_t)(c->r[0]));  /* 0099c555 MOV dword ptr [0xad7d8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c55a RET */
}
__attribute__((noinline)) void fn_0099c560(X86 *RECOMP_CTX c) {
    {   /* 0099c560 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c565u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99c560u; recomp_jump(c, 0x99c565u); return;
}
__attribute__((noinline)) void fn_0099c565(X86 *RECOMP_CTX c) {
    wr32(0xad7da8u, (uint32_t)(c->r[0]));  /* 0099c565 MOV dword ptr [0xad7da8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c56a RET */
}
__attribute__((noinline)) void fn_0099c570(X86 *RECOMP_CTX c) {
    {   /* 0099c570 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c575u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99c570u; recomp_jump(c, 0x99c575u); return;
}
__attribute__((noinline)) void fn_0099c575(X86 *RECOMP_CTX c) {
    wr32(0xad7e8cu, (uint32_t)(c->r[0]));  /* 0099c575 MOV dword ptr [0xad7e8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c57a RET */
}
__attribute__((noinline)) void fn_0099c580(X86 *RECOMP_CTX c) {
    {   /* 0099c580 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c585u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99c580u; recomp_jump(c, 0x99c585u); return;
}
__attribute__((noinline)) void fn_0099c585(X86 *RECOMP_CTX c) {
    wr32(0xad7e88u, (uint32_t)(c->r[0]));  /* 0099c585 MOV dword ptr [0xad7e88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c58a RET */
}
__attribute__((noinline)) void fn_0099c590(X86 *RECOMP_CTX c) {
    {   /* 0099c590 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c595u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99c590u; recomp_jump(c, 0x99c595u); return;
}
__attribute__((noinline)) void fn_0099c595(X86 *RECOMP_CTX c) {
    wr32(0xad7ea0u, (uint32_t)(c->r[0]));  /* 0099c595 MOV dword ptr [0xad7ea0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c59a RET */
}
__attribute__((noinline)) void fn_0099c5a0(X86 *RECOMP_CTX c) {
    {   /* 0099c5a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c5a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99c5a0u; recomp_jump(c, 0x99c5a5u); return;
}
__attribute__((noinline)) void fn_0099c5a5(X86 *RECOMP_CTX c) {
    wr32(0xad7e84u, (uint32_t)(c->r[0]));  /* 0099c5a5 MOV dword ptr [0xad7e84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c5aa RET */
}
__attribute__((noinline)) void fn_0099c5b0(X86 *RECOMP_CTX c) {
    {   /* 0099c5b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c5b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99c5b0u; recomp_jump(c, 0x99c5b5u); return;
}
__attribute__((noinline)) void fn_0099c5b5(X86 *RECOMP_CTX c) {
    wr32(0xad7d9cu, (uint32_t)(c->r[0]));  /* 0099c5b5 MOV dword ptr [0xad7d9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c5ba RET */
}
__attribute__((noinline)) void fn_0099c5c0(X86 *RECOMP_CTX c) {
    {   /* 0099c5c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c5c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99c5c0u; recomp_jump(c, 0x99c5c5u); return;
}
__attribute__((noinline)) void fn_0099c5c5(X86 *RECOMP_CTX c) {
    wr32(0xad7ea8u, (uint32_t)(c->r[0]));  /* 0099c5c5 MOV dword ptr [0xad7ea8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c5ca RET */
}
__attribute__((noinline)) void fn_0099c5d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7eb0u;  /* 0099c5d0 MOV ECX,0xad7eb0 */
    c->eip = 0x99c5d5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099c5d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099c5e0(X86 *RECOMP_CTX c) {
    {   /* 0099c5e0 PUSH 0x9f8c88 */
        uint32_t v_ = 0x9f8c88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c5e5 PUSH 0x9f8c78 */
        uint32_t v_ = 0x9f8c78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7e98u;  /* 0099c5ea MOV ECX,0xad7e98 */
    {   /* 0099c5ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c5f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99c5efu; recomp_jump(c, 0x99c5f4u); return;
}
__attribute__((noinline)) void fn_0099c5f4(X86 *RECOMP_CTX c) {
    {   /* 0099c5f4 PUSH 0x9deb30 */
        uint32_t v_ = 0x9deb30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c5f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c5feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c5f9u; recomp_jump(c, 0x99c5feu); return;
}
__attribute__((noinline)) void fn_0099c5fe(X86 *RECOMP_CTX c) {
    {   /* 0099c5fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c5ff RET */
}
__attribute__((noinline)) void fn_0099c600(X86 *RECOMP_CTX c) {
    {   /* 0099c600 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c602 PUSH 0x9f8ca8 */
        uint32_t v_ = 0x9f8ca8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7e90u;  /* 0099c607 MOV ECX,0xad7e90 */
    {   /* 0099c60c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c611u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99c60cu; recomp_jump(c, 0x99c611u); return;
}
__attribute__((noinline)) void fn_0099c611(X86 *RECOMP_CTX c) {
    {   /* 0099c611 PUSH 0x9deb40 */
        uint32_t v_ = 0x9deb40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c616 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c61bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c616u; recomp_jump(c, 0x99c61bu); return;
}
__attribute__((noinline)) void fn_0099c61b(X86 *RECOMP_CTX c) {
    {   /* 0099c61b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c61c RET */
}
__attribute__((noinline)) void fn_0099c620(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad7e00u;  /* 0099c620 MOV ECX,0xad7e00 */
    {   /* 0099c625 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c62au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x99c625u; recomp_jump(c, 0x99c62au); return;
}
__attribute__((noinline)) void fn_0099c62a(X86 *RECOMP_CTX c) {
    {   /* 0099c62a PUSH 0x9deb20 */
        uint32_t v_ = 0x9deb20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c62f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c634u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c62fu; recomp_jump(c, 0x99c634u); return;
}
__attribute__((noinline)) void fn_0099c634(X86 *RECOMP_CTX c) {
    {   /* 0099c634 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c635 RET */
}
__attribute__((noinline)) void fn_0099c640(X86 *RECOMP_CTX c) {
    {   /* 0099c640 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c645 PUSH 0x9f8ce8 */
        uint32_t v_ = 0x9f8ce8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ec8u;  /* 0099c64a MOV ECX,0xad7ec8 */
    {   /* 0099c64f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c654u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99c64fu; recomp_jump(c, 0x99c654u); return;
}
__attribute__((noinline)) void fn_0099c654(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c654 RET */
}
__attribute__((noinline)) void fn_0099c660(X86 *RECOMP_CTX c) {
    {   /* 0099c660 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c665 PUSH 0x9f8cfc */
        uint32_t v_ = 0x9f8cfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ec0u;  /* 0099c66a MOV ECX,0xad7ec0 */
    {   /* 0099c66f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c674u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99c66fu; recomp_jump(c, 0x99c674u); return;
}
__attribute__((noinline)) void fn_0099c674(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c674 RET */
}
__attribute__((noinline)) void fn_0099c680(X86 *RECOMP_CTX c) {
    {   /* 0099c680 CALL dword ptr [0x9eb0bc] */
        uint32_t t_ = rd32(0x9eb0bcu);
        c->r[4] -= 4; wr32(c->r[4], 0x99c686u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x99c680u; recomp_jump(c, 0x99c686u); return;
}
__attribute__((noinline)) void fn_0099c686(X86 *RECOMP_CTX c) {
    {   /* 0099c686 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xad7ed8u, (uint8_t)((uint8_t)c->r[1]));  /* 0099c688 MOV byte ptr [0xad7ed8],CL */
    wr32(0xad7edcu, (uint32_t)(c->r[1]));  /* 0099c68e MOV dword ptr [0xad7edc],ECX */
    wr32(0xad7ee0u, (uint32_t)(c->r[1]));  /* 0099c694 MOV dword ptr [0xad7ee0],ECX */
    wr32(0xad7ee4u, (uint32_t)(c->r[1]));  /* 0099c69a MOV dword ptr [0xad7ee4],ECX */
    wr32(0xad7ee8u, (uint32_t)(c->r[1]));  /* 0099c6a0 MOV dword ptr [0xad7ee8],ECX */
    wr32(0xad7eecu, (uint32_t)(c->r[0]));  /* 0099c6a6 MOV dword ptr [0xad7eec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c6ab RET */
}
__attribute__((noinline)) void fn_0099c6b0(X86 *RECOMP_CTX c) {
    {   /* 0099c6b0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c6b5 PUSH 0x9f8d6c */
        uint32_t v_ = 0x9f8d6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7ed0u;  /* 0099c6ba MOV ECX,0xad7ed0 */
    {   /* 0099c6bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c6c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c6bfu; recomp_jump(c, 0x99c6c4u); return;
}
__attribute__((noinline)) void fn_0099c6c4(X86 *RECOMP_CTX c) {
    {   /* 0099c6c4 PUSH 0x9deb50 */
        uint32_t v_ = 0x9deb50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c6c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c6ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c6c9u; recomp_jump(c, 0x99c6ceu); return;
}
__attribute__((noinline)) void fn_0099c6ce(X86 *RECOMP_CTX c) {
    {   /* 0099c6ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c6cf RET */
}
__attribute__((noinline)) void fn_0099c6d0(X86 *RECOMP_CTX c) {
    {   /* 0099c6d0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad7f80u;  /* 0099c6d2 MOV ECX,0xad7f80 */
    {   /* 0099c6d7 CALL 0x48cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c6dcu);
        recomp_call(c, 0x48cd10u);
    }
    c->eip = 0x99c6d7u; recomp_jump(c, 0x99c6dcu); return;
}
__attribute__((noinline)) void fn_0099c6dc(X86 *RECOMP_CTX c) {
    {   /* 0099c6dc PUSH 0x9deb60 */
        uint32_t v_ = 0x9deb60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c6e1 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c6e6u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c6e1u; recomp_jump(c, 0x99c6e6u); return;
}
__attribute__((noinline)) void fn_0099c6e6(X86 *RECOMP_CTX c) {
    {   /* 0099c6e6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c6e7 RET */
}
__attribute__((noinline)) void fn_0099c6f0(X86 *RECOMP_CTX c) {
    {   /* 0099c6f0 PUSH 0xad7f00 */
        uint32_t v_ = 0xad7f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c6f5 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x99c6fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x99c6f5u; recomp_jump(c, 0x99c6fbu); return;
}
__attribute__((noinline)) void fn_0099c6fb(X86 *RECOMP_CTX c) {
    {   /* 0099c6fb PUSH 0x9deb70 */
        uint32_t v_ = 0x9deb70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c700 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c705u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c700u; recomp_jump(c, 0x99c705u); return;
}
__attribute__((noinline)) void fn_0099c705(X86 *RECOMP_CTX c) {
    {   /* 0099c705 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c706 RET */
}
__attribute__((noinline)) void fn_0099c710(X86 *RECOMP_CTX c) {
    {   /* 0099c710 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c715u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99c710u; recomp_jump(c, 0x99c715u); return;
}
__attribute__((noinline)) void fn_0099c715(X86 *RECOMP_CTX c) {
    wr32(0xad83b4u, (uint32_t)(c->r[0]));  /* 0099c715 MOV dword ptr [0xad83b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c71a RET */
}
__attribute__((noinline)) void fn_0099c720(X86 *RECOMP_CTX c) {
    {   /* 0099c720 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c725u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99c720u; recomp_jump(c, 0x99c725u); return;
}
__attribute__((noinline)) void fn_0099c725(X86 *RECOMP_CTX c) {
    wr32(0xad8398u, (uint32_t)(c->r[0]));  /* 0099c725 MOV dword ptr [0xad8398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c72a RET */
}
__attribute__((noinline)) void fn_0099c730(X86 *RECOMP_CTX c) {
    {   /* 0099c730 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c735u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99c730u; recomp_jump(c, 0x99c735u); return;
}
__attribute__((noinline)) void fn_0099c735(X86 *RECOMP_CTX c) {
    wr32(0xad83b0u, (uint32_t)(c->r[0]));  /* 0099c735 MOV dword ptr [0xad83b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c73a RET */
}
__attribute__((noinline)) void fn_0099c740(X86 *RECOMP_CTX c) {
    {   /* 0099c740 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c745u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99c740u; recomp_jump(c, 0x99c745u); return;
}
__attribute__((noinline)) void fn_0099c745(X86 *RECOMP_CTX c) {
    wr32(0xad83f0u, (uint32_t)(c->r[0]));  /* 0099c745 MOV dword ptr [0xad83f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c74a RET */
}
__attribute__((noinline)) void fn_0099c750(X86 *RECOMP_CTX c) {
    {   /* 0099c750 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c755u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99c750u; recomp_jump(c, 0x99c755u); return;
}
__attribute__((noinline)) void fn_0099c755(X86 *RECOMP_CTX c) {
    wr32(0xad83ccu, (uint32_t)(c->r[0]));  /* 0099c755 MOV dword ptr [0xad83cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c75a RET */
}
__attribute__((noinline)) void fn_0099c760(X86 *RECOMP_CTX c) {
    {   /* 0099c760 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c765u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99c760u; recomp_jump(c, 0x99c765u); return;
}
__attribute__((noinline)) void fn_0099c765(X86 *RECOMP_CTX c) {
    wr32(0xad8394u, (uint32_t)(c->r[0]));  /* 0099c765 MOV dword ptr [0xad8394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c76a RET */
}
__attribute__((noinline)) void fn_0099c770(X86 *RECOMP_CTX c) {
    {   /* 0099c770 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c775u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99c770u; recomp_jump(c, 0x99c775u); return;
}
__attribute__((noinline)) void fn_0099c775(X86 *RECOMP_CTX c) {
    wr32(0xad8404u, (uint32_t)(c->r[0]));  /* 0099c775 MOV dword ptr [0xad8404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c77a RET */
}
__attribute__((noinline)) void fn_0099c780(X86 *RECOMP_CTX c) {
    {   /* 0099c780 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c785u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99c780u; recomp_jump(c, 0x99c785u); return;
}
__attribute__((noinline)) void fn_0099c785(X86 *RECOMP_CTX c) {
    wr32(0xad83a0u, (uint32_t)(c->r[0]));  /* 0099c785 MOV dword ptr [0xad83a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c78a RET */
}
__attribute__((noinline)) void fn_0099c790(X86 *RECOMP_CTX c) {
    {   /* 0099c790 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c795u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99c790u; recomp_jump(c, 0x99c795u); return;
}
__attribute__((noinline)) void fn_0099c795(X86 *RECOMP_CTX c) {
    wr32(0xad83a8u, (uint32_t)(c->r[0]));  /* 0099c795 MOV dword ptr [0xad83a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c79a RET */
}
__attribute__((noinline)) void fn_0099c7a0(X86 *RECOMP_CTX c) {
    {   /* 0099c7a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c7a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99c7a0u; recomp_jump(c, 0x99c7a5u); return;
}
__attribute__((noinline)) void fn_0099c7a5(X86 *RECOMP_CTX c) {
    wr32(0xad8408u, (uint32_t)(c->r[0]));  /* 0099c7a5 MOV dword ptr [0xad8408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c7aa RET */
}
__attribute__((noinline)) void fn_0099c7b0(X86 *RECOMP_CTX c) {
    {   /* 0099c7b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c7b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99c7b0u; recomp_jump(c, 0x99c7b5u); return;
}
__attribute__((noinline)) void fn_0099c7b5(X86 *RECOMP_CTX c) {
    wr32(0xad83e8u, (uint32_t)(c->r[0]));  /* 0099c7b5 MOV dword ptr [0xad83e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c7ba RET */
}
__attribute__((noinline)) void fn_0099c7c0(X86 *RECOMP_CTX c) {
    {   /* 0099c7c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c7c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99c7c0u; recomp_jump(c, 0x99c7c5u); return;
}
__attribute__((noinline)) void fn_0099c7c5(X86 *RECOMP_CTX c) {
    wr32(0xad83a4u, (uint32_t)(c->r[0]));  /* 0099c7c5 MOV dword ptr [0xad83a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c7ca RET */
}
__attribute__((noinline)) void fn_0099c7d0(X86 *RECOMP_CTX c) {
    {   /* 0099c7d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c7d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99c7d0u; recomp_jump(c, 0x99c7d5u); return;
}
__attribute__((noinline)) void fn_0099c7d5(X86 *RECOMP_CTX c) {
    wr32(0xad8400u, (uint32_t)(c->r[0]));  /* 0099c7d5 MOV dword ptr [0xad8400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c7da RET */
}
__attribute__((noinline)) void fn_0099c7e0(X86 *RECOMP_CTX c) {
    {   /* 0099c7e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c7e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99c7e0u; recomp_jump(c, 0x99c7e5u); return;
}
__attribute__((noinline)) void fn_0099c7e5(X86 *RECOMP_CTX c) {
    wr32(0xad839cu, (uint32_t)(c->r[0]));  /* 0099c7e5 MOV dword ptr [0xad839c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c7ea RET */
}
__attribute__((noinline)) void fn_0099c7f0(X86 *RECOMP_CTX c) {
    {   /* 0099c7f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c7f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99c7f0u; recomp_jump(c, 0x99c7f5u); return;
}
__attribute__((noinline)) void fn_0099c7f5(X86 *RECOMP_CTX c) {
    wr32(0xad83b8u, (uint32_t)(c->r[0]));  /* 0099c7f5 MOV dword ptr [0xad83b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c7fa RET */
}
__attribute__((noinline)) void fn_0099c800(X86 *RECOMP_CTX c) {
    {   /* 0099c800 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c805u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99c800u; recomp_jump(c, 0x99c805u); return;
}
__attribute__((noinline)) void fn_0099c805(X86 *RECOMP_CTX c) {
    wr32(0xad83d8u, (uint32_t)(c->r[0]));  /* 0099c805 MOV dword ptr [0xad83d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c80a RET */
}
__attribute__((noinline)) void fn_0099c810(X86 *RECOMP_CTX c) {
    {   /* 0099c810 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c815u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99c810u; recomp_jump(c, 0x99c815u); return;
}
__attribute__((noinline)) void fn_0099c815(X86 *RECOMP_CTX c) {
    wr32(0xad83d4u, (uint32_t)(c->r[0]));  /* 0099c815 MOV dword ptr [0xad83d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c81a RET */
}
__attribute__((noinline)) void fn_0099c820(X86 *RECOMP_CTX c) {
    {   /* 0099c820 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c825u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99c820u; recomp_jump(c, 0x99c825u); return;
}
__attribute__((noinline)) void fn_0099c825(X86 *RECOMP_CTX c) {
    wr32(0xad83e4u, (uint32_t)(c->r[0]));  /* 0099c825 MOV dword ptr [0xad83e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c82a RET */
}
__attribute__((noinline)) void fn_0099c830(X86 *RECOMP_CTX c) {
    {   /* 0099c830 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c835u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99c830u; recomp_jump(c, 0x99c835u); return;
}
__attribute__((noinline)) void fn_0099c835(X86 *RECOMP_CTX c) {
    wr32(0xad83d0u, (uint32_t)(c->r[0]));  /* 0099c835 MOV dword ptr [0xad83d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c83a RET */
}
__attribute__((noinline)) void fn_0099c840(X86 *RECOMP_CTX c) {
    {   /* 0099c840 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c845u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99c840u; recomp_jump(c, 0x99c845u); return;
}
__attribute__((noinline)) void fn_0099c845(X86 *RECOMP_CTX c) {
    wr32(0xad83acu, (uint32_t)(c->r[0]));  /* 0099c845 MOV dword ptr [0xad83ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c84a RET */
}
__attribute__((noinline)) void fn_0099c850(X86 *RECOMP_CTX c) {
    {   /* 0099c850 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c855u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99c850u; recomp_jump(c, 0x99c855u); return;
}
__attribute__((noinline)) void fn_0099c855(X86 *RECOMP_CTX c) {
    wr32(0xad83ecu, (uint32_t)(c->r[0]));  /* 0099c855 MOV dword ptr [0xad83ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c85a RET */
}
__attribute__((noinline)) void fn_0099c860(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad83fcu;  /* 0099c860 MOV ECX,0xad83fc */
    c->eip = 0x99c865u; recomp_jump(c, 0x6f0c20u); return;  /* 0099c865 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099c870(X86 *RECOMP_CTX c) {
    {   /* 0099c870 PUSH 0x3f7ae148 */
        uint32_t v_ = 0x3f7ae148u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c875 PUSH 0x9f936c */
        uint32_t v_ = 0x9f936cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad83dcu;  /* 0099c87a MOV ECX,0xad83dc */
    {   /* 0099c87f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c884u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c87fu; recomp_jump(c, 0x99c884u); return;
}
__attribute__((noinline)) void fn_0099c884(X86 *RECOMP_CTX c) {
    {   /* 0099c884 PUSH 0x9deb80 */
        uint32_t v_ = 0x9deb80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c889 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c88eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c889u; recomp_jump(c, 0x99c88eu); return;
}
__attribute__((noinline)) void fn_0099c88e(X86 *RECOMP_CTX c) {
    {   /* 0099c88e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c88f RET */
}
__attribute__((noinline)) void fn_0099c890(X86 *RECOMP_CTX c) {
    {   /* 0099c890 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c895 PUSH 0x9f9378 */
        uint32_t v_ = 0x9f9378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad83c4u;  /* 0099c89a MOV ECX,0xad83c4 */
    {   /* 0099c89f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c8a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c89fu; recomp_jump(c, 0x99c8a4u); return;
}
__attribute__((noinline)) void fn_0099c8a4(X86 *RECOMP_CTX c) {
    {   /* 0099c8a4 PUSH 0x9deb90 */
        uint32_t v_ = 0x9deb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c8a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c8aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c8a9u; recomp_jump(c, 0x99c8aeu); return;
}
__attribute__((noinline)) void fn_0099c8ae(X86 *RECOMP_CTX c) {
    {   /* 0099c8ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c8af RET */
}
__attribute__((noinline)) void fn_0099c8b0(X86 *RECOMP_CTX c) {
    {   /* 0099c8b0 PUSH 0x3f666666 */
        uint32_t v_ = 0x3f666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c8b5 PUSH 0x9f9384 */
        uint32_t v_ = 0x9f9384u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad83bcu;  /* 0099c8ba MOV ECX,0xad83bc */
    {   /* 0099c8bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c8c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c8bfu; recomp_jump(c, 0x99c8c4u); return;
}
__attribute__((noinline)) void fn_0099c8c4(X86 *RECOMP_CTX c) {
    {   /* 0099c8c4 PUSH 0x9deba0 */
        uint32_t v_ = 0x9deba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c8c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c8ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c8c9u; recomp_jump(c, 0x99c8ceu); return;
}
__attribute__((noinline)) void fn_0099c8ce(X86 *RECOMP_CTX c) {
    {   /* 0099c8ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c8cf RET */
}
__attribute__((noinline)) void fn_0099c8d0(X86 *RECOMP_CTX c) {
    {   /* 0099c8d0 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c8d5 PUSH 0x9f9390 */
        uint32_t v_ = 0x9f9390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad83f4u;  /* 0099c8da MOV ECX,0xad83f4 */
    {   /* 0099c8df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c8e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99c8dfu; recomp_jump(c, 0x99c8e4u); return;
}
__attribute__((noinline)) void fn_0099c8e4(X86 *RECOMP_CTX c) {
    {   /* 0099c8e4 PUSH 0x9debb0 */
        uint32_t v_ = 0x9debb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099c8e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99c8eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99c8e9u; recomp_jump(c, 0x99c8eeu); return;
}
__attribute__((noinline)) void fn_0099c8ee(X86 *RECOMP_CTX c) {
    {   /* 0099c8ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c8ef RET */
}
__attribute__((noinline)) void fn_0099c8f0(X86 *RECOMP_CTX c) {
    {   /* 0099c8f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c8f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99c8f0u; recomp_jump(c, 0x99c8f5u); return;
}
__attribute__((noinline)) void fn_0099c8f5(X86 *RECOMP_CTX c) {
    wr32(0xad84a8u, (uint32_t)(c->r[0]));  /* 0099c8f5 MOV dword ptr [0xad84a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c8fa RET */
}
__attribute__((noinline)) void fn_0099c900(X86 *RECOMP_CTX c) {
    {   /* 0099c900 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c905u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99c900u; recomp_jump(c, 0x99c905u); return;
}
__attribute__((noinline)) void fn_0099c905(X86 *RECOMP_CTX c) {
    wr32(0xad848cu, (uint32_t)(c->r[0]));  /* 0099c905 MOV dword ptr [0xad848c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c90a RET */
}
__attribute__((noinline)) void fn_0099c910(X86 *RECOMP_CTX c) {
    {   /* 0099c910 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c915u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99c910u; recomp_jump(c, 0x99c915u); return;
}
__attribute__((noinline)) void fn_0099c915(X86 *RECOMP_CTX c) {
    wr32(0xad84a4u, (uint32_t)(c->r[0]));  /* 0099c915 MOV dword ptr [0xad84a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c91a RET */
}
__attribute__((noinline)) void fn_0099c920(X86 *RECOMP_CTX c) {
    {   /* 0099c920 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c925u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99c920u; recomp_jump(c, 0x99c925u); return;
}
__attribute__((noinline)) void fn_0099c925(X86 *RECOMP_CTX c) {
    wr32(0xad84d4u, (uint32_t)(c->r[0]));  /* 0099c925 MOV dword ptr [0xad84d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c92a RET */
}
__attribute__((noinline)) void fn_0099c930(X86 *RECOMP_CTX c) {
    {   /* 0099c930 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c935u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99c930u; recomp_jump(c, 0x99c935u); return;
}
__attribute__((noinline)) void fn_0099c935(X86 *RECOMP_CTX c) {
    wr32(0xad84b0u, (uint32_t)(c->r[0]));  /* 0099c935 MOV dword ptr [0xad84b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c93a RET */
}
__attribute__((noinline)) void fn_0099c940(X86 *RECOMP_CTX c) {
    {   /* 0099c940 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c945u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99c940u; recomp_jump(c, 0x99c945u); return;
}
__attribute__((noinline)) void fn_0099c945(X86 *RECOMP_CTX c) {
    wr32(0xad8488u, (uint32_t)(c->r[0]));  /* 0099c945 MOV dword ptr [0xad8488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c94a RET */
}
__attribute__((noinline)) void fn_0099c950(X86 *RECOMP_CTX c) {
    {   /* 0099c950 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c955u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99c950u; recomp_jump(c, 0x99c955u); return;
}
__attribute__((noinline)) void fn_0099c955(X86 *RECOMP_CTX c) {
    wr32(0xad84e0u, (uint32_t)(c->r[0]));  /* 0099c955 MOV dword ptr [0xad84e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c95a RET */
}
__attribute__((noinline)) void fn_0099c960(X86 *RECOMP_CTX c) {
    {   /* 0099c960 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c965u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99c960u; recomp_jump(c, 0x99c965u); return;
}
__attribute__((noinline)) void fn_0099c965(X86 *RECOMP_CTX c) {
    wr32(0xad8494u, (uint32_t)(c->r[0]));  /* 0099c965 MOV dword ptr [0xad8494],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c96a RET */
}
__attribute__((noinline)) void fn_0099c970(X86 *RECOMP_CTX c) {
    {   /* 0099c970 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c975u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99c970u; recomp_jump(c, 0x99c975u); return;
}
__attribute__((noinline)) void fn_0099c975(X86 *RECOMP_CTX c) {
    wr32(0xad849cu, (uint32_t)(c->r[0]));  /* 0099c975 MOV dword ptr [0xad849c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c97a RET */
}
__attribute__((noinline)) void fn_0099c980(X86 *RECOMP_CTX c) {
    {   /* 0099c980 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c985u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99c980u; recomp_jump(c, 0x99c985u); return;
}
__attribute__((noinline)) void fn_0099c985(X86 *RECOMP_CTX c) {
    wr32(0xad84e4u, (uint32_t)(c->r[0]));  /* 0099c985 MOV dword ptr [0xad84e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c98a RET */
}
__attribute__((noinline)) void fn_0099c990(X86 *RECOMP_CTX c) {
    {   /* 0099c990 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c995u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99c990u; recomp_jump(c, 0x99c995u); return;
}
__attribute__((noinline)) void fn_0099c995(X86 *RECOMP_CTX c) {
    wr32(0xad84ccu, (uint32_t)(c->r[0]));  /* 0099c995 MOV dword ptr [0xad84cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c99a RET */
}
__attribute__((noinline)) void fn_0099c9a0(X86 *RECOMP_CTX c) {
    {   /* 0099c9a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c9a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99c9a0u; recomp_jump(c, 0x99c9a5u); return;
}
__attribute__((noinline)) void fn_0099c9a5(X86 *RECOMP_CTX c) {
    wr32(0xad8498u, (uint32_t)(c->r[0]));  /* 0099c9a5 MOV dword ptr [0xad8498],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c9aa RET */
}
__attribute__((noinline)) void fn_0099c9b0(X86 *RECOMP_CTX c) {
    {   /* 0099c9b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c9b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99c9b0u; recomp_jump(c, 0x99c9b5u); return;
}
__attribute__((noinline)) void fn_0099c9b5(X86 *RECOMP_CTX c) {
    wr32(0xad84dcu, (uint32_t)(c->r[0]));  /* 0099c9b5 MOV dword ptr [0xad84dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c9ba RET */
}
__attribute__((noinline)) void fn_0099c9c0(X86 *RECOMP_CTX c) {
    {   /* 0099c9c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c9c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99c9c0u; recomp_jump(c, 0x99c9c5u); return;
}
__attribute__((noinline)) void fn_0099c9c5(X86 *RECOMP_CTX c) {
    wr32(0xad8490u, (uint32_t)(c->r[0]));  /* 0099c9c5 MOV dword ptr [0xad8490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c9ca RET */
}
__attribute__((noinline)) void fn_0099c9d0(X86 *RECOMP_CTX c) {
    {   /* 0099c9d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c9d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99c9d0u; recomp_jump(c, 0x99c9d5u); return;
}
__attribute__((noinline)) void fn_0099c9d5(X86 *RECOMP_CTX c) {
    wr32(0xad84acu, (uint32_t)(c->r[0]));  /* 0099c9d5 MOV dword ptr [0xad84ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c9da RET */
}
__attribute__((noinline)) void fn_0099c9e0(X86 *RECOMP_CTX c) {
    {   /* 0099c9e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c9e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99c9e0u; recomp_jump(c, 0x99c9e5u); return;
}
__attribute__((noinline)) void fn_0099c9e5(X86 *RECOMP_CTX c) {
    wr32(0xad84bcu, (uint32_t)(c->r[0]));  /* 0099c9e5 MOV dword ptr [0xad84bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c9ea RET */
}
__attribute__((noinline)) void fn_0099c9f0(X86 *RECOMP_CTX c) {
    {   /* 0099c9f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99c9f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99c9f0u; recomp_jump(c, 0x99c9f5u); return;
}
__attribute__((noinline)) void fn_0099c9f5(X86 *RECOMP_CTX c) {
    wr32(0xad84b8u, (uint32_t)(c->r[0]));  /* 0099c9f5 MOV dword ptr [0xad84b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099c9fa RET */
}
__attribute__((noinline)) void fn_0099ca00(X86 *RECOMP_CTX c) {
    {   /* 0099ca00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99ca00u; recomp_jump(c, 0x99ca05u); return;
}
__attribute__((noinline)) void fn_0099ca05(X86 *RECOMP_CTX c) {
    wr32(0xad84c8u, (uint32_t)(c->r[0]));  /* 0099ca05 MOV dword ptr [0xad84c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ca0a RET */
}
__attribute__((noinline)) void fn_0099ca10(X86 *RECOMP_CTX c) {
    {   /* 0099ca10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99ca10u; recomp_jump(c, 0x99ca15u); return;
}
__attribute__((noinline)) void fn_0099ca15(X86 *RECOMP_CTX c) {
    wr32(0xad84b4u, (uint32_t)(c->r[0]));  /* 0099ca15 MOV dword ptr [0xad84b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ca1a RET */
}
__attribute__((noinline)) void fn_0099ca20(X86 *RECOMP_CTX c) {
    {   /* 0099ca20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99ca20u; recomp_jump(c, 0x99ca25u); return;
}
__attribute__((noinline)) void fn_0099ca25(X86 *RECOMP_CTX c) {
    wr32(0xad84a0u, (uint32_t)(c->r[0]));  /* 0099ca25 MOV dword ptr [0xad84a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ca2a RET */
}
__attribute__((noinline)) void fn_0099ca30(X86 *RECOMP_CTX c) {
    {   /* 0099ca30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99ca30u; recomp_jump(c, 0x99ca35u); return;
}
__attribute__((noinline)) void fn_0099ca35(X86 *RECOMP_CTX c) {
    wr32(0xad84d0u, (uint32_t)(c->r[0]));  /* 0099ca35 MOV dword ptr [0xad84d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ca3a RET */
}
__attribute__((noinline)) void fn_0099ca40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad84d8u;  /* 0099ca40 MOV ECX,0xad84d8 */
    c->eip = 0x99ca45u; recomp_jump(c, 0x6f0c20u); return;  /* 0099ca45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099ca50(X86 *RECOMP_CTX c) {
    {   /* 0099ca50 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ca52 PUSH 0x9f945c */
        uint32_t v_ = 0x9f945cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad84c0u;  /* 0099ca57 MOV ECX,0xad84c0 */
    {   /* 0099ca5c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca61u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99ca5cu; recomp_jump(c, 0x99ca61u); return;
}
__attribute__((noinline)) void fn_0099ca61(X86 *RECOMP_CTX c) {
    {   /* 0099ca61 PUSH 0x9debc0 */
        uint32_t v_ = 0x9debc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ca66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ca66u; recomp_jump(c, 0x99ca6bu); return;
}
__attribute__((noinline)) void fn_0099ca6b(X86 *RECOMP_CTX c) {
    {   /* 0099ca6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ca6c RET */
}
__attribute__((noinline)) void fn_0099ca70(X86 *RECOMP_CTX c) {
    {   /* 0099ca70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99ca70u; recomp_jump(c, 0x99ca75u); return;
}
__attribute__((noinline)) void fn_0099ca75(X86 *RECOMP_CTX c) {
    wr32(0xad852cu, (uint32_t)(c->r[0]));  /* 0099ca75 MOV dword ptr [0xad852c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ca7a RET */
}
__attribute__((noinline)) void fn_0099ca80(X86 *RECOMP_CTX c) {
    {   /* 0099ca80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99ca80u; recomp_jump(c, 0x99ca85u); return;
}
__attribute__((noinline)) void fn_0099ca85(X86 *RECOMP_CTX c) {
    wr32(0xad8508u, (uint32_t)(c->r[0]));  /* 0099ca85 MOV dword ptr [0xad8508],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ca8a RET */
}
__attribute__((noinline)) void fn_0099ca90(X86 *RECOMP_CTX c) {
    {   /* 0099ca90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ca95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99ca90u; recomp_jump(c, 0x99ca95u); return;
}
__attribute__((noinline)) void fn_0099ca95(X86 *RECOMP_CTX c) {
    wr32(0xad8528u, (uint32_t)(c->r[0]));  /* 0099ca95 MOV dword ptr [0xad8528],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ca9a RET */
}
__attribute__((noinline)) void fn_0099caa0(X86 *RECOMP_CTX c) {
    {   /* 0099caa0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99caa5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99caa0u; recomp_jump(c, 0x99caa5u); return;
}
__attribute__((noinline)) void fn_0099caa5(X86 *RECOMP_CTX c) {
    wr32(0xad8570u, (uint32_t)(c->r[0]));  /* 0099caa5 MOV dword ptr [0xad8570],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099caaa RET */
}
__attribute__((noinline)) void fn_0099cab0(X86 *RECOMP_CTX c) {
    {   /* 0099cab0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cab5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99cab0u; recomp_jump(c, 0x99cab5u); return;
}
__attribute__((noinline)) void fn_0099cab5(X86 *RECOMP_CTX c) {
    wr32(0xad8534u, (uint32_t)(c->r[0]));  /* 0099cab5 MOV dword ptr [0xad8534],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099caba RET */
}
__attribute__((noinline)) void fn_0099cac0(X86 *RECOMP_CTX c) {
    {   /* 0099cac0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cac5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99cac0u; recomp_jump(c, 0x99cac5u); return;
}
__attribute__((noinline)) void fn_0099cac5(X86 *RECOMP_CTX c) {
    wr32(0xad84fcu, (uint32_t)(c->r[0]));  /* 0099cac5 MOV dword ptr [0xad84fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099caca RET */
}
__attribute__((noinline)) void fn_0099cad0(X86 *RECOMP_CTX c) {
    {   /* 0099cad0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cad5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99cad0u; recomp_jump(c, 0x99cad5u); return;
}
__attribute__((noinline)) void fn_0099cad5(X86 *RECOMP_CTX c) {
    wr32(0xad8580u, (uint32_t)(c->r[0]));  /* 0099cad5 MOV dword ptr [0xad8580],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cada RET */
}
__attribute__((noinline)) void fn_0099cae0(X86 *RECOMP_CTX c) {
    {   /* 0099cae0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cae5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99cae0u; recomp_jump(c, 0x99cae5u); return;
}
__attribute__((noinline)) void fn_0099cae5(X86 *RECOMP_CTX c) {
    wr32(0xad8518u, (uint32_t)(c->r[0]));  /* 0099cae5 MOV dword ptr [0xad8518],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099caea RET */
}
__attribute__((noinline)) void fn_0099caf0(X86 *RECOMP_CTX c) {
    {   /* 0099caf0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99caf5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99caf0u; recomp_jump(c, 0x99caf5u); return;
}
__attribute__((noinline)) void fn_0099caf5(X86 *RECOMP_CTX c) {
    wr32(0xad8520u, (uint32_t)(c->r[0]));  /* 0099caf5 MOV dword ptr [0xad8520],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cafa RET */
}
__attribute__((noinline)) void fn_0099cb00(X86 *RECOMP_CTX c) {
    {   /* 0099cb00 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb05u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99cb00u; recomp_jump(c, 0x99cb05u); return;
}
__attribute__((noinline)) void fn_0099cb05(X86 *RECOMP_CTX c) {
    wr32(0xad8584u, (uint32_t)(c->r[0]));  /* 0099cb05 MOV dword ptr [0xad8584],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb0a RET */
}
__attribute__((noinline)) void fn_0099cb10(X86 *RECOMP_CTX c) {
    {   /* 0099cb10 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb15u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99cb10u; recomp_jump(c, 0x99cb15u); return;
}
__attribute__((noinline)) void fn_0099cb15(X86 *RECOMP_CTX c) {
    wr32(0xad8560u, (uint32_t)(c->r[0]));  /* 0099cb15 MOV dword ptr [0xad8560],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb1a RET */
}
__attribute__((noinline)) void fn_0099cb20(X86 *RECOMP_CTX c) {
    {   /* 0099cb20 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb25u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99cb20u; recomp_jump(c, 0x99cb25u); return;
}
__attribute__((noinline)) void fn_0099cb25(X86 *RECOMP_CTX c) {
    wr32(0xad851cu, (uint32_t)(c->r[0]));  /* 0099cb25 MOV dword ptr [0xad851c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb2a RET */
}
__attribute__((noinline)) void fn_0099cb30(X86 *RECOMP_CTX c) {
    {   /* 0099cb30 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb35u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99cb30u; recomp_jump(c, 0x99cb35u); return;
}
__attribute__((noinline)) void fn_0099cb35(X86 *RECOMP_CTX c) {
    wr32(0xad857cu, (uint32_t)(c->r[0]));  /* 0099cb35 MOV dword ptr [0xad857c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb3a RET */
}
__attribute__((noinline)) void fn_0099cb40(X86 *RECOMP_CTX c) {
    {   /* 0099cb40 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb45u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99cb40u; recomp_jump(c, 0x99cb45u); return;
}
__attribute__((noinline)) void fn_0099cb45(X86 *RECOMP_CTX c) {
    wr32(0xad850cu, (uint32_t)(c->r[0]));  /* 0099cb45 MOV dword ptr [0xad850c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb4a RET */
}
__attribute__((noinline)) void fn_0099cb50(X86 *RECOMP_CTX c) {
    {   /* 0099cb50 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb55u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99cb50u; recomp_jump(c, 0x99cb55u); return;
}
__attribute__((noinline)) void fn_0099cb55(X86 *RECOMP_CTX c) {
    wr32(0xad8530u, (uint32_t)(c->r[0]));  /* 0099cb55 MOV dword ptr [0xad8530],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb5a RET */
}
__attribute__((noinline)) void fn_0099cb60(X86 *RECOMP_CTX c) {
    {   /* 0099cb60 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb65u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99cb60u; recomp_jump(c, 0x99cb65u); return;
}
__attribute__((noinline)) void fn_0099cb65(X86 *RECOMP_CTX c) {
    wr32(0xad8540u, (uint32_t)(c->r[0]));  /* 0099cb65 MOV dword ptr [0xad8540],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb6a RET */
}
__attribute__((noinline)) void fn_0099cb70(X86 *RECOMP_CTX c) {
    {   /* 0099cb70 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb75u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99cb70u; recomp_jump(c, 0x99cb75u); return;
}
__attribute__((noinline)) void fn_0099cb75(X86 *RECOMP_CTX c) {
    wr32(0xad853cu, (uint32_t)(c->r[0]));  /* 0099cb75 MOV dword ptr [0xad853c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb7a RET */
}
__attribute__((noinline)) void fn_0099cb80(X86 *RECOMP_CTX c) {
    {   /* 0099cb80 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb85u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99cb80u; recomp_jump(c, 0x99cb85u); return;
}
__attribute__((noinline)) void fn_0099cb85(X86 *RECOMP_CTX c) {
    wr32(0xad855cu, (uint32_t)(c->r[0]));  /* 0099cb85 MOV dword ptr [0xad855c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb8a RET */
}
__attribute__((noinline)) void fn_0099cb90(X86 *RECOMP_CTX c) {
    {   /* 0099cb90 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cb95u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99cb90u; recomp_jump(c, 0x99cb95u); return;
}
__attribute__((noinline)) void fn_0099cb95(X86 *RECOMP_CTX c) {
    wr32(0xad8538u, (uint32_t)(c->r[0]));  /* 0099cb95 MOV dword ptr [0xad8538],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cb9a RET */
}
__attribute__((noinline)) void fn_0099cba0(X86 *RECOMP_CTX c) {
    {   /* 0099cba0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cba5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99cba0u; recomp_jump(c, 0x99cba5u); return;
}
__attribute__((noinline)) void fn_0099cba5(X86 *RECOMP_CTX c) {
    wr32(0xad8524u, (uint32_t)(c->r[0]));  /* 0099cba5 MOV dword ptr [0xad8524],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cbaa RET */
}
__attribute__((noinline)) void fn_0099cbb0(X86 *RECOMP_CTX c) {
    {   /* 0099cbb0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cbb5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99cbb0u; recomp_jump(c, 0x99cbb5u); return;
}
__attribute__((noinline)) void fn_0099cbb5(X86 *RECOMP_CTX c) {
    wr32(0xad8564u, (uint32_t)(c->r[0]));  /* 0099cbb5 MOV dword ptr [0xad8564],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cbba RET */
}
__attribute__((noinline)) void fn_0099cbc0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad8574u;  /* 0099cbc0 MOV ECX,0xad8574 */
    c->eip = 0x99cbc5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099cbc5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099cbd0(X86 *RECOMP_CTX c) {
    {   /* 0099cbd0 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cbd2 PUSH 0x9f94fc */
        uint32_t v_ = 0x9f94fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8544u;  /* 0099cbd7 MOV ECX,0xad8544 */
    {   /* 0099cbdc CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cbe1u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99cbdcu; recomp_jump(c, 0x99cbe1u); return;
}
__attribute__((noinline)) void fn_0099cbe1(X86 *RECOMP_CTX c) {
    {   /* 0099cbe1 PUSH 0x9dec00 */
        uint32_t v_ = 0x9dec00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cbe6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cbebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cbe6u; recomp_jump(c, 0x99cbebu); return;
}
__attribute__((noinline)) void fn_0099cbeb(X86 *RECOMP_CTX c) {
    {   /* 0099cbeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cbec RET */
}
__attribute__((noinline)) void fn_0099cbf0(X86 *RECOMP_CTX c) {
    {   /* 0099cbf0 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cbf2 PUSH 0x9f9518 */
        uint32_t v_ = 0x9f9518u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8554u;  /* 0099cbf7 MOV ECX,0xad8554 */
    {   /* 0099cbfc CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc01u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99cbfcu; recomp_jump(c, 0x99cc01u); return;
}
__attribute__((noinline)) void fn_0099cc01(X86 *RECOMP_CTX c) {
    {   /* 0099cc01 PUSH 0x9dec10 */
        uint32_t v_ = 0x9dec10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cc06u; recomp_jump(c, 0x99cc0bu); return;
}
__attribute__((noinline)) void fn_0099cc0b(X86 *RECOMP_CTX c) {
    {   /* 0099cc0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cc0c RET */
}
__attribute__((noinline)) void fn_0099cc10(X86 *RECOMP_CTX c) {
    {   /* 0099cc10 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc12 PUSH 0x9f9538 */
        uint32_t v_ = 0x9f9538u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8568u;  /* 0099cc17 MOV ECX,0xad8568 */
    {   /* 0099cc1c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc21u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99cc1cu; recomp_jump(c, 0x99cc21u); return;
}
__attribute__((noinline)) void fn_0099cc21(X86 *RECOMP_CTX c) {
    {   /* 0099cc21 PUSH 0x9dec20 */
        uint32_t v_ = 0x9dec20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cc26u; recomp_jump(c, 0x99cc2bu); return;
}
__attribute__((noinline)) void fn_0099cc2b(X86 *RECOMP_CTX c) {
    {   /* 0099cc2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cc2c RET */
}
__attribute__((noinline)) void fn_0099cc30(X86 *RECOMP_CTX c) {
    {   /* 0099cc30 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc32 PUSH 0x9f9558 */
        uint32_t v_ = 0x9f9558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8510u;  /* 0099cc37 MOV ECX,0xad8510 */
    {   /* 0099cc3c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc41u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99cc3cu; recomp_jump(c, 0x99cc41u); return;
}
__attribute__((noinline)) void fn_0099cc41(X86 *RECOMP_CTX c) {
    {   /* 0099cc41 PUSH 0x9dec30 */
        uint32_t v_ = 0x9dec30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cc46u; recomp_jump(c, 0x99cc4bu); return;
}
__attribute__((noinline)) void fn_0099cc4b(X86 *RECOMP_CTX c) {
    {   /* 0099cc4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cc4c RET */
}
__attribute__((noinline)) void fn_0099cc50(X86 *RECOMP_CTX c) {
    {   /* 0099cc50 PUSH 0x46400000 */
        uint32_t v_ = 0x46400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc55 PUSH 0x9f957c */
        uint32_t v_ = 0x9f957cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8500u;  /* 0099cc5a MOV ECX,0xad8500 */
    {   /* 0099cc5f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc64u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99cc5fu; recomp_jump(c, 0x99cc64u); return;
}
__attribute__((noinline)) void fn_0099cc64(X86 *RECOMP_CTX c) {
    {   /* 0099cc64 PUSH 0x9dec40 */
        uint32_t v_ = 0x9dec40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cc69u; recomp_jump(c, 0x99cc6eu); return;
}
__attribute__((noinline)) void fn_0099cc6e(X86 *RECOMP_CTX c) {
    {   /* 0099cc6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cc6f RET */
}
__attribute__((noinline)) void fn_0099cc70(X86 *RECOMP_CTX c) {
    {   /* 0099cc70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc72 PUSH 0x9f9598 */
        uint32_t v_ = 0x9f9598u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad854cu;  /* 0099cc77 MOV ECX,0xad854c */
    {   /* 0099cc7c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc81u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99cc7cu; recomp_jump(c, 0x99cc81u); return;
}
__attribute__((noinline)) void fn_0099cc81(X86 *RECOMP_CTX c) {
    {   /* 0099cc81 PUSH 0x9dec50 */
        uint32_t v_ = 0x9dec50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cc86u; recomp_jump(c, 0x99cc8bu); return;
}
__attribute__((noinline)) void fn_0099cc8b(X86 *RECOMP_CTX c) {
    {   /* 0099cc8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cc8c RET */
}
__attribute__((noinline)) void fn_0099cc90(X86 *RECOMP_CTX c) {
    {   /* 0099cc90 PUSH 0x9debd0 */
        uint32_t v_ = 0x9debd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cc95 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cc9au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cc95u; recomp_jump(c, 0x99cc9au); return;
}
__attribute__((noinline)) void fn_0099cc9a(X86 *RECOMP_CTX c) {
    {   /* 0099cc9a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cc9b RET */
}
__attribute__((noinline)) void fn_0099cca0(X86 *RECOMP_CTX c) {
    {   /* 0099cca0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cca5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99cca0u; recomp_jump(c, 0x99cca5u); return;
}
__attribute__((noinline)) void fn_0099cca5(X86 *RECOMP_CTX c) {
    wr32(0xad85acu, (uint32_t)(c->r[0]));  /* 0099cca5 MOV dword ptr [0xad85ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ccaa RET */
}
__attribute__((noinline)) void fn_0099ccb0(X86 *RECOMP_CTX c) {
    {   /* 0099ccb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ccb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99ccb0u; recomp_jump(c, 0x99ccb5u); return;
}
__attribute__((noinline)) void fn_0099ccb5(X86 *RECOMP_CTX c) {
    wr32(0xad8590u, (uint32_t)(c->r[0]));  /* 0099ccb5 MOV dword ptr [0xad8590],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ccba RET */
}
__attribute__((noinline)) void fn_0099ccc0(X86 *RECOMP_CTX c) {
    {   /* 0099ccc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ccc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99ccc0u; recomp_jump(c, 0x99ccc5u); return;
}
__attribute__((noinline)) void fn_0099ccc5(X86 *RECOMP_CTX c) {
    wr32(0xad85a8u, (uint32_t)(c->r[0]));  /* 0099ccc5 MOV dword ptr [0xad85a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ccca RET */
}
__attribute__((noinline)) void fn_0099ccd0(X86 *RECOMP_CTX c) {
    {   /* 0099ccd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ccd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99ccd0u; recomp_jump(c, 0x99ccd5u); return;
}
__attribute__((noinline)) void fn_0099ccd5(X86 *RECOMP_CTX c) {
    wr32(0xad85d0u, (uint32_t)(c->r[0]));  /* 0099ccd5 MOV dword ptr [0xad85d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ccda RET */
}
__attribute__((noinline)) void fn_0099cce0(X86 *RECOMP_CTX c) {
    {   /* 0099cce0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cce5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99cce0u; recomp_jump(c, 0x99cce5u); return;
}
__attribute__((noinline)) void fn_0099cce5(X86 *RECOMP_CTX c) {
    wr32(0xad85b4u, (uint32_t)(c->r[0]));  /* 0099cce5 MOV dword ptr [0xad85b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ccea RET */
}
__attribute__((noinline)) void fn_0099ccf0(X86 *RECOMP_CTX c) {
    {   /* 0099ccf0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ccf5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99ccf0u; recomp_jump(c, 0x99ccf5u); return;
}
__attribute__((noinline)) void fn_0099ccf5(X86 *RECOMP_CTX c) {
    wr32(0xad858cu, (uint32_t)(c->r[0]));  /* 0099ccf5 MOV dword ptr [0xad858c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ccfa RET */
}
__attribute__((noinline)) void fn_0099cd00(X86 *RECOMP_CTX c) {
    {   /* 0099cd00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99cd00u; recomp_jump(c, 0x99cd05u); return;
}
__attribute__((noinline)) void fn_0099cd05(X86 *RECOMP_CTX c) {
    wr32(0xad85dcu, (uint32_t)(c->r[0]));  /* 0099cd05 MOV dword ptr [0xad85dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd0a RET */
}
__attribute__((noinline)) void fn_0099cd10(X86 *RECOMP_CTX c) {
    {   /* 0099cd10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99cd10u; recomp_jump(c, 0x99cd15u); return;
}
__attribute__((noinline)) void fn_0099cd15(X86 *RECOMP_CTX c) {
    wr32(0xad8598u, (uint32_t)(c->r[0]));  /* 0099cd15 MOV dword ptr [0xad8598],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd1a RET */
}
__attribute__((noinline)) void fn_0099cd20(X86 *RECOMP_CTX c) {
    {   /* 0099cd20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99cd20u; recomp_jump(c, 0x99cd25u); return;
}
__attribute__((noinline)) void fn_0099cd25(X86 *RECOMP_CTX c) {
    wr32(0xad85a0u, (uint32_t)(c->r[0]));  /* 0099cd25 MOV dword ptr [0xad85a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd2a RET */
}
__attribute__((noinline)) void fn_0099cd30(X86 *RECOMP_CTX c) {
    {   /* 0099cd30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99cd30u; recomp_jump(c, 0x99cd35u); return;
}
__attribute__((noinline)) void fn_0099cd35(X86 *RECOMP_CTX c) {
    wr32(0xad85e0u, (uint32_t)(c->r[0]));  /* 0099cd35 MOV dword ptr [0xad85e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd3a RET */
}
__attribute__((noinline)) void fn_0099cd40(X86 *RECOMP_CTX c) {
    {   /* 0099cd40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99cd40u; recomp_jump(c, 0x99cd45u); return;
}
__attribute__((noinline)) void fn_0099cd45(X86 *RECOMP_CTX c) {
    wr32(0xad85c8u, (uint32_t)(c->r[0]));  /* 0099cd45 MOV dword ptr [0xad85c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd4a RET */
}
__attribute__((noinline)) void fn_0099cd50(X86 *RECOMP_CTX c) {
    {   /* 0099cd50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99cd50u; recomp_jump(c, 0x99cd55u); return;
}
__attribute__((noinline)) void fn_0099cd55(X86 *RECOMP_CTX c) {
    wr32(0xad859cu, (uint32_t)(c->r[0]));  /* 0099cd55 MOV dword ptr [0xad859c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd5a RET */
}
__attribute__((noinline)) void fn_0099cd60(X86 *RECOMP_CTX c) {
    {   /* 0099cd60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99cd60u; recomp_jump(c, 0x99cd65u); return;
}
__attribute__((noinline)) void fn_0099cd65(X86 *RECOMP_CTX c) {
    wr32(0xad85d8u, (uint32_t)(c->r[0]));  /* 0099cd65 MOV dword ptr [0xad85d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd6a RET */
}
__attribute__((noinline)) void fn_0099cd70(X86 *RECOMP_CTX c) {
    {   /* 0099cd70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99cd70u; recomp_jump(c, 0x99cd75u); return;
}
__attribute__((noinline)) void fn_0099cd75(X86 *RECOMP_CTX c) {
    wr32(0xad8594u, (uint32_t)(c->r[0]));  /* 0099cd75 MOV dword ptr [0xad8594],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd7a RET */
}
__attribute__((noinline)) void fn_0099cd80(X86 *RECOMP_CTX c) {
    {   /* 0099cd80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99cd80u; recomp_jump(c, 0x99cd85u); return;
}
__attribute__((noinline)) void fn_0099cd85(X86 *RECOMP_CTX c) {
    wr32(0xad85b0u, (uint32_t)(c->r[0]));  /* 0099cd85 MOV dword ptr [0xad85b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd8a RET */
}
__attribute__((noinline)) void fn_0099cd90(X86 *RECOMP_CTX c) {
    {   /* 0099cd90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cd95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99cd90u; recomp_jump(c, 0x99cd95u); return;
}
__attribute__((noinline)) void fn_0099cd95(X86 *RECOMP_CTX c) {
    wr32(0xad85c0u, (uint32_t)(c->r[0]));  /* 0099cd95 MOV dword ptr [0xad85c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cd9a RET */
}
__attribute__((noinline)) void fn_0099cda0(X86 *RECOMP_CTX c) {
    {   /* 0099cda0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cda5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99cda0u; recomp_jump(c, 0x99cda5u); return;
}
__attribute__((noinline)) void fn_0099cda5(X86 *RECOMP_CTX c) {
    wr32(0xad85bcu, (uint32_t)(c->r[0]));  /* 0099cda5 MOV dword ptr [0xad85bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cdaa RET */
}
__attribute__((noinline)) void fn_0099cdb0(X86 *RECOMP_CTX c) {
    {   /* 0099cdb0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cdb5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99cdb0u; recomp_jump(c, 0x99cdb5u); return;
}
__attribute__((noinline)) void fn_0099cdb5(X86 *RECOMP_CTX c) {
    wr32(0xad85c4u, (uint32_t)(c->r[0]));  /* 0099cdb5 MOV dword ptr [0xad85c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cdba RET */
}
__attribute__((noinline)) void fn_0099cdc0(X86 *RECOMP_CTX c) {
    {   /* 0099cdc0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cdc5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99cdc0u; recomp_jump(c, 0x99cdc5u); return;
}
__attribute__((noinline)) void fn_0099cdc5(X86 *RECOMP_CTX c) {
    wr32(0xad85b8u, (uint32_t)(c->r[0]));  /* 0099cdc5 MOV dword ptr [0xad85b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cdca RET */
}
__attribute__((noinline)) void fn_0099cdd0(X86 *RECOMP_CTX c) {
    {   /* 0099cdd0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cdd5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99cdd0u; recomp_jump(c, 0x99cdd5u); return;
}
__attribute__((noinline)) void fn_0099cdd5(X86 *RECOMP_CTX c) {
    wr32(0xad85a4u, (uint32_t)(c->r[0]));  /* 0099cdd5 MOV dword ptr [0xad85a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cdda RET */
}
__attribute__((noinline)) void fn_0099cde0(X86 *RECOMP_CTX c) {
    {   /* 0099cde0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cde5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99cde0u; recomp_jump(c, 0x99cde5u); return;
}
__attribute__((noinline)) void fn_0099cde5(X86 *RECOMP_CTX c) {
    wr32(0xad85ccu, (uint32_t)(c->r[0]));  /* 0099cde5 MOV dword ptr [0xad85cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cdea RET */
}
__attribute__((noinline)) void fn_0099cdf0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad85d4u;  /* 0099cdf0 MOV ECX,0xad85d4 */
    c->eip = 0x99cdf5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099cdf5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099ce00(X86 *RECOMP_CTX c) {
    {   /* 0099ce00 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce05u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99ce00u; recomp_jump(c, 0x99ce05u); return;
}
__attribute__((noinline)) void fn_0099ce05(X86 *RECOMP_CTX c) {
    wr32(0xad8f48u, (uint32_t)(c->r[0]));  /* 0099ce05 MOV dword ptr [0xad8f48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce0a RET */
}
__attribute__((noinline)) void fn_0099ce10(X86 *RECOMP_CTX c) {
    {   /* 0099ce10 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce15u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99ce10u; recomp_jump(c, 0x99ce15u); return;
}
__attribute__((noinline)) void fn_0099ce15(X86 *RECOMP_CTX c) {
    wr32(0xad8f2cu, (uint32_t)(c->r[0]));  /* 0099ce15 MOV dword ptr [0xad8f2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce1a RET */
}
__attribute__((noinline)) void fn_0099ce20(X86 *RECOMP_CTX c) {
    {   /* 0099ce20 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce25u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99ce20u; recomp_jump(c, 0x99ce25u); return;
}
__attribute__((noinline)) void fn_0099ce25(X86 *RECOMP_CTX c) {
    wr32(0xad8f44u, (uint32_t)(c->r[0]));  /* 0099ce25 MOV dword ptr [0xad8f44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce2a RET */
}
__attribute__((noinline)) void fn_0099ce30(X86 *RECOMP_CTX c) {
    {   /* 0099ce30 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce35u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99ce30u; recomp_jump(c, 0x99ce35u); return;
}
__attribute__((noinline)) void fn_0099ce35(X86 *RECOMP_CTX c) {
    wr32(0xad8fc4u, (uint32_t)(c->r[0]));  /* 0099ce35 MOV dword ptr [0xad8fc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce3a RET */
}
__attribute__((noinline)) void fn_0099ce40(X86 *RECOMP_CTX c) {
    {   /* 0099ce40 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce45u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99ce40u; recomp_jump(c, 0x99ce45u); return;
}
__attribute__((noinline)) void fn_0099ce45(X86 *RECOMP_CTX c) {
    wr32(0xad8f78u, (uint32_t)(c->r[0]));  /* 0099ce45 MOV dword ptr [0xad8f78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce4a RET */
}
__attribute__((noinline)) void fn_0099ce50(X86 *RECOMP_CTX c) {
    {   /* 0099ce50 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce55u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99ce50u; recomp_jump(c, 0x99ce55u); return;
}
__attribute__((noinline)) void fn_0099ce55(X86 *RECOMP_CTX c) {
    wr32(0xad8f28u, (uint32_t)(c->r[0]));  /* 0099ce55 MOV dword ptr [0xad8f28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce5a RET */
}
__attribute__((noinline)) void fn_0099ce60(X86 *RECOMP_CTX c) {
    {   /* 0099ce60 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce65u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99ce60u; recomp_jump(c, 0x99ce65u); return;
}
__attribute__((noinline)) void fn_0099ce65(X86 *RECOMP_CTX c) {
    wr32(0xad8fd8u, (uint32_t)(c->r[0]));  /* 0099ce65 MOV dword ptr [0xad8fd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce6a RET */
}
__attribute__((noinline)) void fn_0099ce70(X86 *RECOMP_CTX c) {
    {   /* 0099ce70 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce75u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99ce70u; recomp_jump(c, 0x99ce75u); return;
}
__attribute__((noinline)) void fn_0099ce75(X86 *RECOMP_CTX c) {
    wr32(0xad8f34u, (uint32_t)(c->r[0]));  /* 0099ce75 MOV dword ptr [0xad8f34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce7a RET */
}
__attribute__((noinline)) void fn_0099ce80(X86 *RECOMP_CTX c) {
    {   /* 0099ce80 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce85u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99ce80u; recomp_jump(c, 0x99ce85u); return;
}
__attribute__((noinline)) void fn_0099ce85(X86 *RECOMP_CTX c) {
    wr32(0xad8f3cu, (uint32_t)(c->r[0]));  /* 0099ce85 MOV dword ptr [0xad8f3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce8a RET */
}
__attribute__((noinline)) void fn_0099ce90(X86 *RECOMP_CTX c) {
    {   /* 0099ce90 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ce95u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99ce90u; recomp_jump(c, 0x99ce95u); return;
}
__attribute__((noinline)) void fn_0099ce95(X86 *RECOMP_CTX c) {
    wr32(0xad8fdcu, (uint32_t)(c->r[0]));  /* 0099ce95 MOV dword ptr [0xad8fdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ce9a RET */
}
__attribute__((noinline)) void fn_0099cea0(X86 *RECOMP_CTX c) {
    {   /* 0099cea0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cea5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99cea0u; recomp_jump(c, 0x99cea5u); return;
}
__attribute__((noinline)) void fn_0099cea5(X86 *RECOMP_CTX c) {
    wr32(0xad8fbcu, (uint32_t)(c->r[0]));  /* 0099cea5 MOV dword ptr [0xad8fbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ceaa RET */
}
__attribute__((noinline)) void fn_0099ceb0(X86 *RECOMP_CTX c) {
    {   /* 0099ceb0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ceb5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99ceb0u; recomp_jump(c, 0x99ceb5u); return;
}
__attribute__((noinline)) void fn_0099ceb5(X86 *RECOMP_CTX c) {
    wr32(0xad8f38u, (uint32_t)(c->r[0]));  /* 0099ceb5 MOV dword ptr [0xad8f38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ceba RET */
}
__attribute__((noinline)) void fn_0099cec0(X86 *RECOMP_CTX c) {
    {   /* 0099cec0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cec5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99cec0u; recomp_jump(c, 0x99cec5u); return;
}
__attribute__((noinline)) void fn_0099cec5(X86 *RECOMP_CTX c) {
    wr32(0xad8fd4u, (uint32_t)(c->r[0]));  /* 0099cec5 MOV dword ptr [0xad8fd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ceca RET */
}
__attribute__((noinline)) void fn_0099ced0(X86 *RECOMP_CTX c) {
    {   /* 0099ced0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ced5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99ced0u; recomp_jump(c, 0x99ced5u); return;
}
__attribute__((noinline)) void fn_0099ced5(X86 *RECOMP_CTX c) {
    wr32(0xad8f30u, (uint32_t)(c->r[0]));  /* 0099ced5 MOV dword ptr [0xad8f30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ceda RET */
}
__attribute__((noinline)) void fn_0099cee0(X86 *RECOMP_CTX c) {
    {   /* 0099cee0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cee5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99cee0u; recomp_jump(c, 0x99cee5u); return;
}
__attribute__((noinline)) void fn_0099cee5(X86 *RECOMP_CTX c) {
    wr32(0xad8f5cu, (uint32_t)(c->r[0]));  /* 0099cee5 MOV dword ptr [0xad8f5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ceea RET */
}
__attribute__((noinline)) void fn_0099cef0(X86 *RECOMP_CTX c) {
    {   /* 0099cef0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cef5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99cef0u; recomp_jump(c, 0x99cef5u); return;
}
__attribute__((noinline)) void fn_0099cef5(X86 *RECOMP_CTX c) {
    wr32(0xad8f94u, (uint32_t)(c->r[0]));  /* 0099cef5 MOV dword ptr [0xad8f94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cefa RET */
}
__attribute__((noinline)) void fn_0099cf00(X86 *RECOMP_CTX c) {
    {   /* 0099cf00 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf05u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99cf00u; recomp_jump(c, 0x99cf05u); return;
}
__attribute__((noinline)) void fn_0099cf05(X86 *RECOMP_CTX c) {
    wr32(0xad8f90u, (uint32_t)(c->r[0]));  /* 0099cf05 MOV dword ptr [0xad8f90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cf0a RET */
}
__attribute__((noinline)) void fn_0099cf10(X86 *RECOMP_CTX c) {
    {   /* 0099cf10 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf15u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99cf10u; recomp_jump(c, 0x99cf15u); return;
}
__attribute__((noinline)) void fn_0099cf15(X86 *RECOMP_CTX c) {
    wr32(0xad8fb8u, (uint32_t)(c->r[0]));  /* 0099cf15 MOV dword ptr [0xad8fb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cf1a RET */
}
__attribute__((noinline)) void fn_0099cf20(X86 *RECOMP_CTX c) {
    {   /* 0099cf20 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf25u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99cf20u; recomp_jump(c, 0x99cf25u); return;
}
__attribute__((noinline)) void fn_0099cf25(X86 *RECOMP_CTX c) {
    wr32(0xad8f84u, (uint32_t)(c->r[0]));  /* 0099cf25 MOV dword ptr [0xad8f84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cf2a RET */
}
__attribute__((noinline)) void fn_0099cf30(X86 *RECOMP_CTX c) {
    {   /* 0099cf30 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf35u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99cf30u; recomp_jump(c, 0x99cf35u); return;
}
__attribute__((noinline)) void fn_0099cf35(X86 *RECOMP_CTX c) {
    wr32(0xad8f40u, (uint32_t)(c->r[0]));  /* 0099cf35 MOV dword ptr [0xad8f40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cf3a RET */
}
__attribute__((noinline)) void fn_0099cf40(X86 *RECOMP_CTX c) {
    {   /* 0099cf40 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf45u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99cf40u; recomp_jump(c, 0x99cf45u); return;
}
__attribute__((noinline)) void fn_0099cf45(X86 *RECOMP_CTX c) {
    wr32(0xad8fc0u, (uint32_t)(c->r[0]));  /* 0099cf45 MOV dword ptr [0xad8fc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cf4a RET */
}
__attribute__((noinline)) void fn_0099cf50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad8fc8u;  /* 0099cf50 MOV ECX,0xad8fc8 */
    c->eip = 0x99cf55u; recomp_jump(c, 0x6f0c20u); return;  /* 0099cf55 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099cf60(X86 *RECOMP_CTX c) {
    {   /* 0099cf60 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cf62 PUSH 0x9f97d0 */
        uint32_t v_ = 0x9f97d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8fa0u;  /* 0099cf67 MOV ECX,0xad8fa0 */
    {   /* 0099cf6c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf71u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99cf6cu; recomp_jump(c, 0x99cf71u); return;
}
__attribute__((noinline)) void fn_0099cf71(X86 *RECOMP_CTX c) {
    {   /* 0099cf71 PUSH 0x9decc0 */
        uint32_t v_ = 0x9decc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cf76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cf76u; recomp_jump(c, 0x99cf7bu); return;
}
__attribute__((noinline)) void fn_0099cf7b(X86 *RECOMP_CTX c) {
    {   /* 0099cf7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cf7c RET */
}
__attribute__((noinline)) void fn_0099cf80(X86 *RECOMP_CTX c) {
    {   /* 0099cf80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cf82 PUSH 0x9f97ec */
        uint32_t v_ = 0x9f97ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f70u;  /* 0099cf87 MOV ECX,0xad8f70 */
    {   /* 0099cf8c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf91u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99cf8cu; recomp_jump(c, 0x99cf91u); return;
}
__attribute__((noinline)) void fn_0099cf91(X86 *RECOMP_CTX c) {
    {   /* 0099cf91 PUSH 0x9decd0 */
        uint32_t v_ = 0x9decd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cf96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cf9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cf96u; recomp_jump(c, 0x99cf9bu); return;
}
__attribute__((noinline)) void fn_0099cf9b(X86 *RECOMP_CTX c) {
    {   /* 0099cf9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cf9c RET */
}
__attribute__((noinline)) void fn_0099cfa0(X86 *RECOMP_CTX c) {
    {   /* 0099cfa0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cfa2 PUSH 0x9f9804 */
        uint32_t v_ = 0x9f9804u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f68u;  /* 0099cfa7 MOV ECX,0xad8f68 */
    {   /* 0099cfac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cfb1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99cfacu; recomp_jump(c, 0x99cfb1u); return;
}
__attribute__((noinline)) void fn_0099cfb1(X86 *RECOMP_CTX c) {
    {   /* 0099cfb1 PUSH 0x9dece0 */
        uint32_t v_ = 0x9dece0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cfb6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cfbbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cfb6u; recomp_jump(c, 0x99cfbbu); return;
}
__attribute__((noinline)) void fn_0099cfbb(X86 *RECOMP_CTX c) {
    {   /* 0099cfbb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cfbc RET */
}
__attribute__((noinline)) void fn_0099cfc0(X86 *RECOMP_CTX c) {
    {   /* 0099cfc0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cfc2 PUSH 0x9f9820 */
        uint32_t v_ = 0x9f9820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f20u;  /* 0099cfc7 MOV ECX,0xad8f20 */
    {   /* 0099cfcc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cfd1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99cfccu; recomp_jump(c, 0x99cfd1u); return;
}
__attribute__((noinline)) void fn_0099cfd1(X86 *RECOMP_CTX c) {
    {   /* 0099cfd1 PUSH 0x9decf0 */
        uint32_t v_ = 0x9decf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cfd6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cfdbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cfd6u; recomp_jump(c, 0x99cfdbu); return;
}
__attribute__((noinline)) void fn_0099cfdb(X86 *RECOMP_CTX c) {
    {   /* 0099cfdb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cfdc RET */
}
__attribute__((noinline)) void fn_0099cfe0(X86 *RECOMP_CTX c) {
    {   /* 0099cfe0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cfe5 PUSH 0x9f9844 */
        uint32_t v_ = 0x9f9844u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f18u;  /* 0099cfea MOV ECX,0xad8f18 */
    {   /* 0099cfef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99cff4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99cfefu; recomp_jump(c, 0x99cff4u); return;
}
__attribute__((noinline)) void fn_0099cff4(X86 *RECOMP_CTX c) {
    {   /* 0099cff4 PUSH 0x9ded00 */
        uint32_t v_ = 0x9ded00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099cff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99cffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99cff9u; recomp_jump(c, 0x99cffeu); return;
}
__attribute__((noinline)) void fn_0099cffe(X86 *RECOMP_CTX c) {
    {   /* 0099cffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099cfff RET */
}
__attribute__((noinline)) void fn_0099d000(X86 *RECOMP_CTX c) {
    {   /* 0099d000 PUSH 0x9f9860 */
        uint32_t v_ = 0x9f9860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d005 PUSH 0x9f9854 */
        uint32_t v_ = 0x9f9854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8fb0u;  /* 0099d00a MOV ECX,0xad8fb0 */
    {   /* 0099d00f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d014u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99d00fu; recomp_jump(c, 0x99d014u); return;
}
__attribute__((noinline)) void fn_0099d014(X86 *RECOMP_CTX c) {
    {   /* 0099d014 PUSH 0x9ded10 */
        uint32_t v_ = 0x9ded10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d01eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d019u; recomp_jump(c, 0x99d01eu); return;
}
__attribute__((noinline)) void fn_0099d01e(X86 *RECOMP_CTX c) {
    {   /* 0099d01e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d01f RET */
}
__attribute__((noinline)) void fn_0099d020(X86 *RECOMP_CTX c) {
    {   /* 0099d020 PUSH 0x9f986c */
        uint32_t v_ = 0x9f986cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d025 PUSH 0x9f9864 */
        uint32_t v_ = 0x9f9864u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f7cu;  /* 0099d02a MOV ECX,0xad8f7c */
    {   /* 0099d02f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d034u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99d02fu; recomp_jump(c, 0x99d034u); return;
}
__attribute__((noinline)) void fn_0099d034(X86 *RECOMP_CTX c) {
    {   /* 0099d034 PUSH 0x9ded20 */
        uint32_t v_ = 0x9ded20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d03eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d039u; recomp_jump(c, 0x99d03eu); return;
}
__attribute__((noinline)) void fn_0099d03e(X86 *RECOMP_CTX c) {
    {   /* 0099d03e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d03f RET */
}
__attribute__((noinline)) void fn_0099d040(X86 *RECOMP_CTX c) {
    {   /* 0099d040 PUSH 0x9f9880 */
        uint32_t v_ = 0x9f9880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d045 PUSH 0x9f9870 */
        uint32_t v_ = 0x9f9870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f88u;  /* 0099d04a MOV ECX,0xad8f88 */
    {   /* 0099d04f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d054u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99d04fu; recomp_jump(c, 0x99d054u); return;
}
__attribute__((noinline)) void fn_0099d054(X86 *RECOMP_CTX c) {
    {   /* 0099d054 PUSH 0x9ded30 */
        uint32_t v_ = 0x9ded30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d05eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d059u; recomp_jump(c, 0x99d05eu); return;
}
__attribute__((noinline)) void fn_0099d05e(X86 *RECOMP_CTX c) {
    {   /* 0099d05e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d05f RET */
}
__attribute__((noinline)) void fn_0099d060(X86 *RECOMP_CTX c) {
    {   /* 0099d060 PUSH 0x9f9898 */
        uint32_t v_ = 0x9f9898u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d065 PUSH 0x9f988c */
        uint32_t v_ = 0x9f988cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8fccu;  /* 0099d06a MOV ECX,0xad8fcc */
    {   /* 0099d06f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d074u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99d06fu; recomp_jump(c, 0x99d074u); return;
}
__attribute__((noinline)) void fn_0099d074(X86 *RECOMP_CTX c) {
    {   /* 0099d074 PUSH 0x9ded40 */
        uint32_t v_ = 0x9ded40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d07eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d079u; recomp_jump(c, 0x99d07eu); return;
}
__attribute__((noinline)) void fn_0099d07e(X86 *RECOMP_CTX c) {
    {   /* 0099d07e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d07f RET */
}
__attribute__((noinline)) void fn_0099d080(X86 *RECOMP_CTX c) {
    {   /* 0099d080 PUSH 0x9f98ac */
        uint32_t v_ = 0x9f98acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d085 PUSH 0x9f98a0 */
        uint32_t v_ = 0x9f98a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f98u;  /* 0099d08a MOV ECX,0xad8f98 */
    {   /* 0099d08f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d094u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99d08fu; recomp_jump(c, 0x99d094u); return;
}
__attribute__((noinline)) void fn_0099d094(X86 *RECOMP_CTX c) {
    {   /* 0099d094 PUSH 0x9ded50 */
        uint32_t v_ = 0x9ded50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d09eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d099u; recomp_jump(c, 0x99d09eu); return;
}
__attribute__((noinline)) void fn_0099d09e(X86 *RECOMP_CTX c) {
    {   /* 0099d09e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d09f RET */
}
__attribute__((noinline)) void fn_0099d0a0(X86 *RECOMP_CTX c) {
    {   /* 0099d0a0 PUSH 0x9f98c0 */
        uint32_t v_ = 0x9f98c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d0a5 PUSH 0x9f98b4 */
        uint32_t v_ = 0x9f98b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f54u;  /* 0099d0aa MOV ECX,0xad8f54 */
    {   /* 0099d0af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d0b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99d0afu; recomp_jump(c, 0x99d0b4u); return;
}
__attribute__((noinline)) void fn_0099d0b4(X86 *RECOMP_CTX c) {
    {   /* 0099d0b4 PUSH 0x9ded60 */
        uint32_t v_ = 0x9ded60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d0b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d0beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d0b9u; recomp_jump(c, 0x99d0beu); return;
}
__attribute__((noinline)) void fn_0099d0be(X86 *RECOMP_CTX c) {
    {   /* 0099d0be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d0bf RET */
}
__attribute__((noinline)) void fn_0099d0c0(X86 *RECOMP_CTX c) {
    {   /* 0099d0c0 PUSH 0x9f98d0 */
        uint32_t v_ = 0x9f98d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d0c5 PUSH 0x9f98c8 */
        uint32_t v_ = 0x9f98c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8fa8u;  /* 0099d0ca MOV ECX,0xad8fa8 */
    {   /* 0099d0cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d0d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99d0cfu; recomp_jump(c, 0x99d0d4u); return;
}
__attribute__((noinline)) void fn_0099d0d4(X86 *RECOMP_CTX c) {
    {   /* 0099d0d4 PUSH 0x9ded70 */
        uint32_t v_ = 0x9ded70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d0d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d0deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d0d9u; recomp_jump(c, 0x99d0deu); return;
}
__attribute__((noinline)) void fn_0099d0de(X86 *RECOMP_CTX c) {
    {   /* 0099d0de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d0df RET */
}
__attribute__((noinline)) void fn_0099d0e0(X86 *RECOMP_CTX c) {
    {   /* 0099d0e0 PUSH 0x9f98e4 */
        uint32_t v_ = 0x9f98e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d0e5 PUSH 0x9f98d4 */
        uint32_t v_ = 0x9f98d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f4cu;  /* 0099d0ea MOV ECX,0xad8f4c */
    {   /* 0099d0ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d0f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99d0efu; recomp_jump(c, 0x99d0f4u); return;
}
__attribute__((noinline)) void fn_0099d0f4(X86 *RECOMP_CTX c) {
    {   /* 0099d0f4 PUSH 0x9ded80 */
        uint32_t v_ = 0x9ded80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d0f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d0feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d0f9u; recomp_jump(c, 0x99d0feu); return;
}
__attribute__((noinline)) void fn_0099d0fe(X86 *RECOMP_CTX c) {
    {   /* 0099d0fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d0ff RET */
}
__attribute__((noinline)) void fn_0099d100(X86 *RECOMP_CTX c) {
    {   /* 0099d100 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d102 PUSH 0x9f9904 */
        uint32_t v_ = 0x9f9904u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad8f60u;  /* 0099d107 MOV ECX,0xad8f60 */
    {   /* 0099d10c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d111u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d10cu; recomp_jump(c, 0x99d111u); return;
}
__attribute__((noinline)) void fn_0099d111(X86 *RECOMP_CTX c) {
    {   /* 0099d111 PUSH 0x9ded90 */
        uint32_t v_ = 0x9ded90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d116 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d11bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d116u; recomp_jump(c, 0x99d11bu); return;
}
__attribute__((noinline)) void fn_0099d11b(X86 *RECOMP_CTX c) {
    {   /* 0099d11b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d11c RET */
}
__attribute__((noinline)) void fn_0099d120(X86 *RECOMP_CTX c) {
    {   /* 0099d120 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d125u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99d120u; recomp_jump(c, 0x99d125u); return;
}
__attribute__((noinline)) void fn_0099d125(X86 *RECOMP_CTX c) {
    wr32(0xad9120u, (uint32_t)(c->r[0]));  /* 0099d125 MOV dword ptr [0xad9120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d12a RET */
}
__attribute__((noinline)) void fn_0099d130(X86 *RECOMP_CTX c) {
    {   /* 0099d130 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d135u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99d130u; recomp_jump(c, 0x99d135u); return;
}
__attribute__((noinline)) void fn_0099d135(X86 *RECOMP_CTX c) {
    wr32(0xad9104u, (uint32_t)(c->r[0]));  /* 0099d135 MOV dword ptr [0xad9104],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d13a RET */
}
__attribute__((noinline)) void fn_0099d140(X86 *RECOMP_CTX c) {
    {   /* 0099d140 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d145u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99d140u; recomp_jump(c, 0x99d145u); return;
}
__attribute__((noinline)) void fn_0099d145(X86 *RECOMP_CTX c) {
    wr32(0xad911cu, (uint32_t)(c->r[0]));  /* 0099d145 MOV dword ptr [0xad911c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d14a RET */
}
__attribute__((noinline)) void fn_0099d150(X86 *RECOMP_CTX c) {
    {   /* 0099d150 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d155u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99d150u; recomp_jump(c, 0x99d155u); return;
}
__attribute__((noinline)) void fn_0099d155(X86 *RECOMP_CTX c) {
    wr32(0xad9144u, (uint32_t)(c->r[0]));  /* 0099d155 MOV dword ptr [0xad9144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d15a RET */
}
__attribute__((noinline)) void fn_0099d160(X86 *RECOMP_CTX c) {
    {   /* 0099d160 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d165u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99d160u; recomp_jump(c, 0x99d165u); return;
}
__attribute__((noinline)) void fn_0099d165(X86 *RECOMP_CTX c) {
    wr32(0xad9128u, (uint32_t)(c->r[0]));  /* 0099d165 MOV dword ptr [0xad9128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d16a RET */
}
__attribute__((noinline)) void fn_0099d170(X86 *RECOMP_CTX c) {
    {   /* 0099d170 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d175u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99d170u; recomp_jump(c, 0x99d175u); return;
}
__attribute__((noinline)) void fn_0099d175(X86 *RECOMP_CTX c) {
    wr32(0xad9100u, (uint32_t)(c->r[0]));  /* 0099d175 MOV dword ptr [0xad9100],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d17a RET */
}
__attribute__((noinline)) void fn_0099d180(X86 *RECOMP_CTX c) {
    {   /* 0099d180 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d185u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99d180u; recomp_jump(c, 0x99d185u); return;
}
__attribute__((noinline)) void fn_0099d185(X86 *RECOMP_CTX c) {
    wr32(0xad9150u, (uint32_t)(c->r[0]));  /* 0099d185 MOV dword ptr [0xad9150],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d18a RET */
}
__attribute__((noinline)) void fn_0099d190(X86 *RECOMP_CTX c) {
    {   /* 0099d190 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d195u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99d190u; recomp_jump(c, 0x99d195u); return;
}
__attribute__((noinline)) void fn_0099d195(X86 *RECOMP_CTX c) {
    wr32(0xad910cu, (uint32_t)(c->r[0]));  /* 0099d195 MOV dword ptr [0xad910c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d19a RET */
}
__attribute__((noinline)) void fn_0099d1a0(X86 *RECOMP_CTX c) {
    {   /* 0099d1a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d1a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99d1a0u; recomp_jump(c, 0x99d1a5u); return;
}
__attribute__((noinline)) void fn_0099d1a5(X86 *RECOMP_CTX c) {
    wr32(0xad9114u, (uint32_t)(c->r[0]));  /* 0099d1a5 MOV dword ptr [0xad9114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d1aa RET */
}
__attribute__((noinline)) void fn_0099d1b0(X86 *RECOMP_CTX c) {
    {   /* 0099d1b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d1b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99d1b0u; recomp_jump(c, 0x99d1b5u); return;
}
__attribute__((noinline)) void fn_0099d1b5(X86 *RECOMP_CTX c) {
    wr32(0xad9154u, (uint32_t)(c->r[0]));  /* 0099d1b5 MOV dword ptr [0xad9154],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d1ba RET */
}
__attribute__((noinline)) void fn_0099d1c0(X86 *RECOMP_CTX c) {
    {   /* 0099d1c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d1c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99d1c0u; recomp_jump(c, 0x99d1c5u); return;
}
__attribute__((noinline)) void fn_0099d1c5(X86 *RECOMP_CTX c) {
    wr32(0xad913cu, (uint32_t)(c->r[0]));  /* 0099d1c5 MOV dword ptr [0xad913c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d1ca RET */
}
__attribute__((noinline)) void fn_0099d1d0(X86 *RECOMP_CTX c) {
    {   /* 0099d1d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d1d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99d1d0u; recomp_jump(c, 0x99d1d5u); return;
}
__attribute__((noinline)) void fn_0099d1d5(X86 *RECOMP_CTX c) {
    wr32(0xad9110u, (uint32_t)(c->r[0]));  /* 0099d1d5 MOV dword ptr [0xad9110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d1da RET */
}
__attribute__((noinline)) void fn_0099d1e0(X86 *RECOMP_CTX c) {
    {   /* 0099d1e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d1e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99d1e0u; recomp_jump(c, 0x99d1e5u); return;
}
__attribute__((noinline)) void fn_0099d1e5(X86 *RECOMP_CTX c) {
    wr32(0xad914cu, (uint32_t)(c->r[0]));  /* 0099d1e5 MOV dword ptr [0xad914c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d1ea RET */
}
__attribute__((noinline)) void fn_0099d1f0(X86 *RECOMP_CTX c) {
    {   /* 0099d1f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d1f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99d1f0u; recomp_jump(c, 0x99d1f5u); return;
}
__attribute__((noinline)) void fn_0099d1f5(X86 *RECOMP_CTX c) {
    wr32(0xad9108u, (uint32_t)(c->r[0]));  /* 0099d1f5 MOV dword ptr [0xad9108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d1fa RET */
}
__attribute__((noinline)) void fn_0099d200(X86 *RECOMP_CTX c) {
    {   /* 0099d200 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d205u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99d200u; recomp_jump(c, 0x99d205u); return;
}
__attribute__((noinline)) void fn_0099d205(X86 *RECOMP_CTX c) {
    wr32(0xad9124u, (uint32_t)(c->r[0]));  /* 0099d205 MOV dword ptr [0xad9124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d20a RET */
}
__attribute__((noinline)) void fn_0099d210(X86 *RECOMP_CTX c) {
    {   /* 0099d210 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d215u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99d210u; recomp_jump(c, 0x99d215u); return;
}
__attribute__((noinline)) void fn_0099d215(X86 *RECOMP_CTX c) {
    wr32(0xad9134u, (uint32_t)(c->r[0]));  /* 0099d215 MOV dword ptr [0xad9134],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d21a RET */
}
__attribute__((noinline)) void fn_0099d220(X86 *RECOMP_CTX c) {
    {   /* 0099d220 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d225u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99d220u; recomp_jump(c, 0x99d225u); return;
}
__attribute__((noinline)) void fn_0099d225(X86 *RECOMP_CTX c) {
    wr32(0xad9130u, (uint32_t)(c->r[0]));  /* 0099d225 MOV dword ptr [0xad9130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d22a RET */
}
__attribute__((noinline)) void fn_0099d230(X86 *RECOMP_CTX c) {
    {   /* 0099d230 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d235u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99d230u; recomp_jump(c, 0x99d235u); return;
}
__attribute__((noinline)) void fn_0099d235(X86 *RECOMP_CTX c) {
    wr32(0xad9138u, (uint32_t)(c->r[0]));  /* 0099d235 MOV dword ptr [0xad9138],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d23a RET */
}
__attribute__((noinline)) void fn_0099d240(X86 *RECOMP_CTX c) {
    {   /* 0099d240 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d245u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99d240u; recomp_jump(c, 0x99d245u); return;
}
__attribute__((noinline)) void fn_0099d245(X86 *RECOMP_CTX c) {
    wr32(0xad912cu, (uint32_t)(c->r[0]));  /* 0099d245 MOV dword ptr [0xad912c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d24a RET */
}
__attribute__((noinline)) void fn_0099d250(X86 *RECOMP_CTX c) {
    {   /* 0099d250 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d255u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99d250u; recomp_jump(c, 0x99d255u); return;
}
__attribute__((noinline)) void fn_0099d255(X86 *RECOMP_CTX c) {
    wr32(0xad9118u, (uint32_t)(c->r[0]));  /* 0099d255 MOV dword ptr [0xad9118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d25a RET */
}
__attribute__((noinline)) void fn_0099d260(X86 *RECOMP_CTX c) {
    {   /* 0099d260 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d265u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99d260u; recomp_jump(c, 0x99d265u); return;
}
__attribute__((noinline)) void fn_0099d265(X86 *RECOMP_CTX c) {
    wr32(0xad9140u, (uint32_t)(c->r[0]));  /* 0099d265 MOV dword ptr [0xad9140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d26a RET */
}
__attribute__((noinline)) void fn_0099d270(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad9148u;  /* 0099d270 MOV ECX,0xad9148 */
    c->eip = 0x99d275u; recomp_jump(c, 0x6f0c20u); return;  /* 0099d275 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099d280(X86 *RECOMP_CTX c) {
    {   /* 0099d280 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d285u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99d280u; recomp_jump(c, 0x99d285u); return;
}
__attribute__((noinline)) void fn_0099d285(X86 *RECOMP_CTX c) {
    wr32(0xad9384u, (uint32_t)(c->r[0]));  /* 0099d285 MOV dword ptr [0xad9384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d28a RET */
}
__attribute__((noinline)) void fn_0099d290(X86 *RECOMP_CTX c) {
    {   /* 0099d290 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d295u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99d290u; recomp_jump(c, 0x99d295u); return;
}
__attribute__((noinline)) void fn_0099d295(X86 *RECOMP_CTX c) {
    wr32(0xad92f4u, (uint32_t)(c->r[0]));  /* 0099d295 MOV dword ptr [0xad92f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d29a RET */
}
__attribute__((noinline)) void fn_0099d2a0(X86 *RECOMP_CTX c) {
    {   /* 0099d2a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d2a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99d2a0u; recomp_jump(c, 0x99d2a5u); return;
}
__attribute__((noinline)) void fn_0099d2a5(X86 *RECOMP_CTX c) {
    wr32(0xad9348u, (uint32_t)(c->r[0]));  /* 0099d2a5 MOV dword ptr [0xad9348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d2aa RET */
}
__attribute__((noinline)) void fn_0099d2b0(X86 *RECOMP_CTX c) {
    {   /* 0099d2b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d2b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99d2b0u; recomp_jump(c, 0x99d2b5u); return;
}
__attribute__((noinline)) void fn_0099d2b5(X86 *RECOMP_CTX c) {
    wr32(0xad95bcu, (uint32_t)(c->r[0]));  /* 0099d2b5 MOV dword ptr [0xad95bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d2ba RET */
}
__attribute__((noinline)) void fn_0099d2c0(X86 *RECOMP_CTX c) {
    {   /* 0099d2c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d2c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99d2c0u; recomp_jump(c, 0x99d2c5u); return;
}
__attribute__((noinline)) void fn_0099d2c5(X86 *RECOMP_CTX c) {
    wr32(0xad9454u, (uint32_t)(c->r[0]));  /* 0099d2c5 MOV dword ptr [0xad9454],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d2ca RET */
}
__attribute__((noinline)) void fn_0099d2d0(X86 *RECOMP_CTX c) {
    {   /* 0099d2d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d2d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99d2d0u; recomp_jump(c, 0x99d2d5u); return;
}
__attribute__((noinline)) void fn_0099d2d5(X86 *RECOMP_CTX c) {
    wr32(0xad92f0u, (uint32_t)(c->r[0]));  /* 0099d2d5 MOV dword ptr [0xad92f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d2da RET */
}
__attribute__((noinline)) void fn_0099d2e0(X86 *RECOMP_CTX c) {
    {   /* 0099d2e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d2e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99d2e0u; recomp_jump(c, 0x99d2e5u); return;
}
__attribute__((noinline)) void fn_0099d2e5(X86 *RECOMP_CTX c) {
    wr32(0xad9628u, (uint32_t)(c->r[0]));  /* 0099d2e5 MOV dword ptr [0xad9628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d2ea RET */
}
__attribute__((noinline)) void fn_0099d2f0(X86 *RECOMP_CTX c) {
    {   /* 0099d2f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d2f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99d2f0u; recomp_jump(c, 0x99d2f5u); return;
}
__attribute__((noinline)) void fn_0099d2f5(X86 *RECOMP_CTX c) {
    wr32(0xad9320u, (uint32_t)(c->r[0]));  /* 0099d2f5 MOV dword ptr [0xad9320],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d2fa RET */
}
__attribute__((noinline)) void fn_0099d300(X86 *RECOMP_CTX c) {
    {   /* 0099d300 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d305u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99d300u; recomp_jump(c, 0x99d305u); return;
}
__attribute__((noinline)) void fn_0099d305(X86 *RECOMP_CTX c) {
    wr32(0xad9338u, (uint32_t)(c->r[0]));  /* 0099d305 MOV dword ptr [0xad9338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d30a RET */
}
__attribute__((noinline)) void fn_0099d310(X86 *RECOMP_CTX c) {
    {   /* 0099d310 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d315u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99d310u; recomp_jump(c, 0x99d315u); return;
}
__attribute__((noinline)) void fn_0099d315(X86 *RECOMP_CTX c) {
    wr32(0xad9634u, (uint32_t)(c->r[0]));  /* 0099d315 MOV dword ptr [0xad9634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d31a RET */
}
__attribute__((noinline)) void fn_0099d320(X86 *RECOMP_CTX c) {
    {   /* 0099d320 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d325u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99d320u; recomp_jump(c, 0x99d325u); return;
}
__attribute__((noinline)) void fn_0099d325(X86 *RECOMP_CTX c) {
    wr32(0xad958cu, (uint32_t)(c->r[0]));  /* 0099d325 MOV dword ptr [0xad958c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d32a RET */
}
__attribute__((noinline)) void fn_0099d330(X86 *RECOMP_CTX c) {
    {   /* 0099d330 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d335u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99d330u; recomp_jump(c, 0x99d335u); return;
}
__attribute__((noinline)) void fn_0099d335(X86 *RECOMP_CTX c) {
    wr32(0xad9324u, (uint32_t)(c->r[0]));  /* 0099d335 MOV dword ptr [0xad9324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d33a RET */
}
__attribute__((noinline)) void fn_0099d340(X86 *RECOMP_CTX c) {
    {   /* 0099d340 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d345u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99d340u; recomp_jump(c, 0x99d345u); return;
}
__attribute__((noinline)) void fn_0099d345(X86 *RECOMP_CTX c) {
    wr32(0xad9624u, (uint32_t)(c->r[0]));  /* 0099d345 MOV dword ptr [0xad9624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d34a RET */
}
__attribute__((noinline)) void fn_0099d350(X86 *RECOMP_CTX c) {
    {   /* 0099d350 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d355u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99d350u; recomp_jump(c, 0x99d355u); return;
}
__attribute__((noinline)) void fn_0099d355(X86 *RECOMP_CTX c) {
    wr32(0xad92f8u, (uint32_t)(c->r[0]));  /* 0099d355 MOV dword ptr [0xad92f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d35a RET */
}
__attribute__((noinline)) void fn_0099d360(X86 *RECOMP_CTX c) {
    {   /* 0099d360 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d365u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99d360u; recomp_jump(c, 0x99d365u); return;
}
__attribute__((noinline)) void fn_0099d365(X86 *RECOMP_CTX c) {
    wr32(0xad93f0u, (uint32_t)(c->r[0]));  /* 0099d365 MOV dword ptr [0xad93f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d36a RET */
}
__attribute__((noinline)) void fn_0099d370(X86 *RECOMP_CTX c) {
    {   /* 0099d370 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d375u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99d370u; recomp_jump(c, 0x99d375u); return;
}
__attribute__((noinline)) void fn_0099d375(X86 *RECOMP_CTX c) {
    wr32(0xad9488u, (uint32_t)(c->r[0]));  /* 0099d375 MOV dword ptr [0xad9488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d37a RET */
}
__attribute__((noinline)) void fn_0099d380(X86 *RECOMP_CTX c) {
    {   /* 0099d380 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d385u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99d380u; recomp_jump(c, 0x99d385u); return;
}
__attribute__((noinline)) void fn_0099d385(X86 *RECOMP_CTX c) {
    wr32(0xad9484u, (uint32_t)(c->r[0]));  /* 0099d385 MOV dword ptr [0xad9484],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d38a RET */
}
__attribute__((noinline)) void fn_0099d390(X86 *RECOMP_CTX c) {
    {   /* 0099d390 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d395u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99d390u; recomp_jump(c, 0x99d395u); return;
}
__attribute__((noinline)) void fn_0099d395(X86 *RECOMP_CTX c) {
    wr32(0xad9588u, (uint32_t)(c->r[0]));  /* 0099d395 MOV dword ptr [0xad9588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d39a RET */
}
__attribute__((noinline)) void fn_0099d3a0(X86 *RECOMP_CTX c) {
    {   /* 0099d3a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d3a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99d3a0u; recomp_jump(c, 0x99d3a5u); return;
}
__attribute__((noinline)) void fn_0099d3a5(X86 *RECOMP_CTX c) {
    wr32(0xad9470u, (uint32_t)(c->r[0]));  /* 0099d3a5 MOV dword ptr [0xad9470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d3aa RET */
}
__attribute__((noinline)) void fn_0099d3b0(X86 *RECOMP_CTX c) {
    {   /* 0099d3b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d3b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99d3b0u; recomp_jump(c, 0x99d3b5u); return;
}
__attribute__((noinline)) void fn_0099d3b5(X86 *RECOMP_CTX c) {
    wr32(0xad933cu, (uint32_t)(c->r[0]));  /* 0099d3b5 MOV dword ptr [0xad933c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d3ba RET */
}
__attribute__((noinline)) void fn_0099d3c0(X86 *RECOMP_CTX c) {
    {   /* 0099d3c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d3c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99d3c0u; recomp_jump(c, 0x99d3c5u); return;
}
__attribute__((noinline)) void fn_0099d3c5(X86 *RECOMP_CTX c) {
    wr32(0xad95a0u, (uint32_t)(c->r[0]));  /* 0099d3c5 MOV dword ptr [0xad95a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d3ca RET */
}
__attribute__((noinline)) void fn_0099d3d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad95d0u;  /* 0099d3d0 MOV ECX,0xad95d0 */
    c->eip = 0x99d3d5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099d3d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099d3e0(X86 *RECOMP_CTX c) {
    {   /* 0099d3e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d3e2 PUSH 0x9fa080 */
        uint32_t v_ = 0x9fa080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94a4u;  /* 0099d3e7 MOV ECX,0xad94a4 */
    {   /* 0099d3ec CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d3f1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d3ecu; recomp_jump(c, 0x99d3f1u); return;
}
__attribute__((noinline)) void fn_0099d3f1(X86 *RECOMP_CTX c) {
    {   /* 0099d3f1 PUSH 0x9dedd0 */
        uint32_t v_ = 0x9dedd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d3f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d3fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d3f6u; recomp_jump(c, 0x99d3fbu); return;
}
__attribute__((noinline)) void fn_0099d3fb(X86 *RECOMP_CTX c) {
    {   /* 0099d3fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d3fc RET */
}
__attribute__((noinline)) void fn_0099d400(X86 *RECOMP_CTX c) {
    {   /* 0099d400 PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d405 PUSH 0x9fa094 */
        uint32_t v_ = 0x9fa094u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad940cu;  /* 0099d40a MOV ECX,0xad940c */
    {   /* 0099d40f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d414u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d40fu; recomp_jump(c, 0x99d414u); return;
}
__attribute__((noinline)) void fn_0099d414(X86 *RECOMP_CTX c) {
    {   /* 0099d414 PUSH 0x9dede0 */
        uint32_t v_ = 0x9dede0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d41eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d419u; recomp_jump(c, 0x99d41eu); return;
}
__attribute__((noinline)) void fn_0099d41e(X86 *RECOMP_CTX c) {
    {   /* 0099d41e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d41f RET */
}
__attribute__((noinline)) void fn_0099d420(X86 *RECOMP_CTX c) {
    {   /* 0099d420 PUSH 0x1e0 */
        uint32_t v_ = 0x1e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d425 PUSH 0x9fa0a4 */
        uint32_t v_ = 0x9fa0a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9404u;  /* 0099d42a MOV ECX,0xad9404 */
    {   /* 0099d42f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d434u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d42fu; recomp_jump(c, 0x99d434u); return;
}
__attribute__((noinline)) void fn_0099d434(X86 *RECOMP_CTX c) {
    {   /* 0099d434 PUSH 0x9dedf0 */
        uint32_t v_ = 0x9dedf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d439u; recomp_jump(c, 0x99d43eu); return;
}
__attribute__((noinline)) void fn_0099d43e(X86 *RECOMP_CTX c) {
    {   /* 0099d43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d43f RET */
}
__attribute__((noinline)) void fn_0099d440(X86 *RECOMP_CTX c) {
    {   /* 0099d440 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d442 PUSH 0x9fa0b4 */
        uint32_t v_ = 0x9fa0b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9398u;  /* 0099d447 MOV ECX,0xad9398 */
    {   /* 0099d44c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d451u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d44cu; recomp_jump(c, 0x99d451u); return;
}
__attribute__((noinline)) void fn_0099d451(X86 *RECOMP_CTX c) {
    {   /* 0099d451 PUSH 0x9dee00 */
        uint32_t v_ = 0x9dee00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d456 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d45bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d456u; recomp_jump(c, 0x99d45bu); return;
}
__attribute__((noinline)) void fn_0099d45b(X86 *RECOMP_CTX c) {
    {   /* 0099d45b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d45c RET */
}
__attribute__((noinline)) void fn_0099d460(X86 *RECOMP_CTX c) {
    {   /* 0099d460 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d462 PUSH 0x9fa0d4 */
        uint32_t v_ = 0x9fa0d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9424u;  /* 0099d467 MOV ECX,0xad9424 */
    {   /* 0099d46c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d471u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d46cu; recomp_jump(c, 0x99d471u); return;
}
__attribute__((noinline)) void fn_0099d471(X86 *RECOMP_CTX c) {
    {   /* 0099d471 PUSH 0x9dee10 */
        uint32_t v_ = 0x9dee10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d476 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d47bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d476u; recomp_jump(c, 0x99d47bu); return;
}
__attribute__((noinline)) void fn_0099d47b(X86 *RECOMP_CTX c) {
    {   /* 0099d47b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d47c RET */
}
__attribute__((noinline)) void fn_0099d480(X86 *RECOMP_CTX c) {
    {   /* 0099d480 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d482 PUSH 0x9fa0ec */
        uint32_t v_ = 0x9fa0ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9414u;  /* 0099d487 MOV ECX,0xad9414 */
    {   /* 0099d48c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d491u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d48cu; recomp_jump(c, 0x99d491u); return;
}
__attribute__((noinline)) void fn_0099d491(X86 *RECOMP_CTX c) {
    {   /* 0099d491 PUSH 0x9dee20 */
        uint32_t v_ = 0x9dee20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d496 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d49bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d496u; recomp_jump(c, 0x99d49bu); return;
}
__attribute__((noinline)) void fn_0099d49b(X86 *RECOMP_CTX c) {
    {   /* 0099d49b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d49c RET */
}
__attribute__((noinline)) void fn_0099d4a0(X86 *RECOMP_CTX c) {
    {   /* 0099d4a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d4a2 PUSH 0x9fa100 */
        uint32_t v_ = 0x9fa100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9590u;  /* 0099d4a7 MOV ECX,0xad9590 */
    {   /* 0099d4ac CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d4b1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d4acu; recomp_jump(c, 0x99d4b1u); return;
}
__attribute__((noinline)) void fn_0099d4b1(X86 *RECOMP_CTX c) {
    {   /* 0099d4b1 PUSH 0x9dee30 */
        uint32_t v_ = 0x9dee30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d4b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d4bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d4b6u; recomp_jump(c, 0x99d4bbu); return;
}
__attribute__((noinline)) void fn_0099d4bb(X86 *RECOMP_CTX c) {
    {   /* 0099d4bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d4bc RET */
}
__attribute__((noinline)) void fn_0099d4c0(X86 *RECOMP_CTX c) {
    {   /* 0099d4c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d4c2 PUSH 0x9fa114 */
        uint32_t v_ = 0x9fa114u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9474u;  /* 0099d4c7 MOV ECX,0xad9474 */
    {   /* 0099d4cc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d4d1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d4ccu; recomp_jump(c, 0x99d4d1u); return;
}
__attribute__((noinline)) void fn_0099d4d1(X86 *RECOMP_CTX c) {
    {   /* 0099d4d1 PUSH 0x9dee40 */
        uint32_t v_ = 0x9dee40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d4d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d4dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d4d6u; recomp_jump(c, 0x99d4dbu); return;
}
__attribute__((noinline)) void fn_0099d4db(X86 *RECOMP_CTX c) {
    {   /* 0099d4db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d4dc RET */
}
__attribute__((noinline)) void fn_0099d4e0(X86 *RECOMP_CTX c) {
    {   /* 0099d4e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d4e2 PUSH 0x9fa128 */
        uint32_t v_ = 0x9fa128u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9460u;  /* 0099d4e7 MOV ECX,0xad9460 */
    {   /* 0099d4ec CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d4f1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d4ecu; recomp_jump(c, 0x99d4f1u); return;
}
__attribute__((noinline)) void fn_0099d4f1(X86 *RECOMP_CTX c) {
    {   /* 0099d4f1 PUSH 0x9dee50 */
        uint32_t v_ = 0x9dee50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d4f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d4fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d4f6u; recomp_jump(c, 0x99d4fbu); return;
}
__attribute__((noinline)) void fn_0099d4fb(X86 *RECOMP_CTX c) {
    {   /* 0099d4fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d4fc RET */
}
__attribute__((noinline)) void fn_0099d500(X86 *RECOMP_CTX c) {
    {   /* 0099d500 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d502 PUSH 0x9fa140 */
        uint32_t v_ = 0x9fa140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93a8u;  /* 0099d507 MOV ECX,0xad93a8 */
    {   /* 0099d50c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d511u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d50cu; recomp_jump(c, 0x99d511u); return;
}
__attribute__((noinline)) void fn_0099d511(X86 *RECOMP_CTX c) {
    {   /* 0099d511 PUSH 0x9dee60 */
        uint32_t v_ = 0x9dee60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d516 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d51bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d516u; recomp_jump(c, 0x99d51bu); return;
}
__attribute__((noinline)) void fn_0099d51b(X86 *RECOMP_CTX c) {
    {   /* 0099d51b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d51c RET */
}
__attribute__((noinline)) void fn_0099d520(X86 *RECOMP_CTX c) {
    {   /* 0099d520 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d522 PUSH 0x9fa158 */
        uint32_t v_ = 0x9fa158u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9354u;  /* 0099d527 MOV ECX,0xad9354 */
    {   /* 0099d52c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d531u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d52cu; recomp_jump(c, 0x99d531u); return;
}
__attribute__((noinline)) void fn_0099d531(X86 *RECOMP_CTX c) {
    {   /* 0099d531 PUSH 0x9dee70 */
        uint32_t v_ = 0x9dee70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d536 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d53bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d536u; recomp_jump(c, 0x99d53bu); return;
}
__attribute__((noinline)) void fn_0099d53b(X86 *RECOMP_CTX c) {
    {   /* 0099d53b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d53c RET */
}
__attribute__((noinline)) void fn_0099d540(X86 *RECOMP_CTX c) {
    {   /* 0099d540 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d542 PUSH 0x9fa170 */
        uint32_t v_ = 0x9fa170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad950cu;  /* 0099d547 MOV ECX,0xad950c */
    {   /* 0099d54c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d551u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d54cu; recomp_jump(c, 0x99d551u); return;
}
__attribute__((noinline)) void fn_0099d551(X86 *RECOMP_CTX c) {
    {   /* 0099d551 PUSH 0x9dee80 */
        uint32_t v_ = 0x9dee80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d556 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d55bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d556u; recomp_jump(c, 0x99d55bu); return;
}
__attribute__((noinline)) void fn_0099d55b(X86 *RECOMP_CTX c) {
    {   /* 0099d55b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d55c RET */
}
__attribute__((noinline)) void fn_0099d560(X86 *RECOMP_CTX c) {
    {   /* 0099d560 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d562 PUSH 0x9fa190 */
        uint32_t v_ = 0x9fa190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95dcu;  /* 0099d567 MOV ECX,0xad95dc */
    {   /* 0099d56c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d571u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d56cu; recomp_jump(c, 0x99d571u); return;
}
__attribute__((noinline)) void fn_0099d571(X86 *RECOMP_CTX c) {
    {   /* 0099d571 PUSH 0x9dee90 */
        uint32_t v_ = 0x9dee90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d576 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d57bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d576u; recomp_jump(c, 0x99d57bu); return;
}
__attribute__((noinline)) void fn_0099d57b(X86 *RECOMP_CTX c) {
    {   /* 0099d57b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d57c RET */
}
__attribute__((noinline)) void fn_0099d580(X86 *RECOMP_CTX c) {
    {   /* 0099d580 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d582 PUSH 0x9fa1a8 */
        uint32_t v_ = 0x9fa1a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93fcu;  /* 0099d587 MOV ECX,0xad93fc */
    {   /* 0099d58c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d591u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d58cu; recomp_jump(c, 0x99d591u); return;
}
__attribute__((noinline)) void fn_0099d591(X86 *RECOMP_CTX c) {
    {   /* 0099d591 PUSH 0x9deea0 */
        uint32_t v_ = 0x9deea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d596 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d59bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d596u; recomp_jump(c, 0x99d59bu); return;
}
__attribute__((noinline)) void fn_0099d59b(X86 *RECOMP_CTX c) {
    {   /* 0099d59b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d59c RET */
}
__attribute__((noinline)) void fn_0099d5a0(X86 *RECOMP_CTX c) {
    {   /* 0099d5a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d5a2 PUSH 0x9fa1c4 */
        uint32_t v_ = 0x9fa1c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92c0u;  /* 0099d5a7 MOV ECX,0xad92c0 */
    {   /* 0099d5ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d5b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d5acu; recomp_jump(c, 0x99d5b1u); return;
}
__attribute__((noinline)) void fn_0099d5b1(X86 *RECOMP_CTX c) {
    {   /* 0099d5b1 PUSH 0x9deeb0 */
        uint32_t v_ = 0x9deeb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d5b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d5bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d5b6u; recomp_jump(c, 0x99d5bbu); return;
}
__attribute__((noinline)) void fn_0099d5bb(X86 *RECOMP_CTX c) {
    {   /* 0099d5bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d5bc RET */
}
__attribute__((noinline)) void fn_0099d5c0(X86 *RECOMP_CTX c) {
    {   /* 0099d5c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d5c2 PUSH 0x9fa1e4 */
        uint32_t v_ = 0x9fa1e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9580u;  /* 0099d5c7 MOV ECX,0xad9580 */
    {   /* 0099d5cc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d5d1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d5ccu; recomp_jump(c, 0x99d5d1u); return;
}
__attribute__((noinline)) void fn_0099d5d1(X86 *RECOMP_CTX c) {
    {   /* 0099d5d1 PUSH 0x9deec0 */
        uint32_t v_ = 0x9deec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d5d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d5dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d5d6u; recomp_jump(c, 0x99d5dbu); return;
}
__attribute__((noinline)) void fn_0099d5db(X86 *RECOMP_CTX c) {
    {   /* 0099d5db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d5dc RET */
}
__attribute__((noinline)) void fn_0099d5e0(X86 *RECOMP_CTX c) {
    {   /* 0099d5e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d5e2 PUSH 0x9fa1fc */
        uint32_t v_ = 0x9fa1fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92e0u;  /* 0099d5e7 MOV ECX,0xad92e0 */
    {   /* 0099d5ec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d5f1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d5ecu; recomp_jump(c, 0x99d5f1u); return;
}
__attribute__((noinline)) void fn_0099d5f1(X86 *RECOMP_CTX c) {
    {   /* 0099d5f1 PUSH 0x9deed0 */
        uint32_t v_ = 0x9deed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d5f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d5fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d5f6u; recomp_jump(c, 0x99d5fbu); return;
}
__attribute__((noinline)) void fn_0099d5fb(X86 *RECOMP_CTX c) {
    {   /* 0099d5fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d5fc RET */
}
__attribute__((noinline)) void fn_0099d600(X86 *RECOMP_CTX c) {
    {   /* 0099d600 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d602 PUSH 0x9fa214 */
        uint32_t v_ = 0x9fa214u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9468u;  /* 0099d607 MOV ECX,0xad9468 */
    {   /* 0099d60c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d611u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d60cu; recomp_jump(c, 0x99d611u); return;
}
__attribute__((noinline)) void fn_0099d611(X86 *RECOMP_CTX c) {
    {   /* 0099d611 PUSH 0x9deee0 */
        uint32_t v_ = 0x9deee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d616 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d61bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d616u; recomp_jump(c, 0x99d61bu); return;
}
__attribute__((noinline)) void fn_0099d61b(X86 *RECOMP_CTX c) {
    {   /* 0099d61b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d61c RET */
}
__attribute__((noinline)) void fn_0099d620(X86 *RECOMP_CTX c) {
    {   /* 0099d620 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d622 PUSH 0x9fa22c */
        uint32_t v_ = 0x9fa22cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95c0u;  /* 0099d627 MOV ECX,0xad95c0 */
    {   /* 0099d62c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d631u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d62cu; recomp_jump(c, 0x99d631u); return;
}
__attribute__((noinline)) void fn_0099d631(X86 *RECOMP_CTX c) {
    {   /* 0099d631 PUSH 0x9deef0 */
        uint32_t v_ = 0x9deef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d636 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d63bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d636u; recomp_jump(c, 0x99d63bu); return;
}
__attribute__((noinline)) void fn_0099d63b(X86 *RECOMP_CTX c) {
    {   /* 0099d63b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d63c RET */
}
__attribute__((noinline)) void fn_0099d640(X86 *RECOMP_CTX c) {
    {   /* 0099d640 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d642 PUSH 0x9fa244 */
        uint32_t v_ = 0x9fa244u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9444u;  /* 0099d647 MOV ECX,0xad9444 */
    {   /* 0099d64c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d651u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d64cu; recomp_jump(c, 0x99d651u); return;
}
__attribute__((noinline)) void fn_0099d651(X86 *RECOMP_CTX c) {
    {   /* 0099d651 PUSH 0x9def00 */
        uint32_t v_ = 0x9def00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d656 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d65bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d656u; recomp_jump(c, 0x99d65bu); return;
}
__attribute__((noinline)) void fn_0099d65b(X86 *RECOMP_CTX c) {
    {   /* 0099d65b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d65c RET */
}
__attribute__((noinline)) void fn_0099d660(X86 *RECOMP_CTX c) {
    {   /* 0099d660 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d662 PUSH 0x9fa25c */
        uint32_t v_ = 0x9fa25cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93a0u;  /* 0099d667 MOV ECX,0xad93a0 */
    {   /* 0099d66c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d671u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d66cu; recomp_jump(c, 0x99d671u); return;
}
__attribute__((noinline)) void fn_0099d671(X86 *RECOMP_CTX c) {
    {   /* 0099d671 PUSH 0x9def10 */
        uint32_t v_ = 0x9def10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d676 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d67bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d676u; recomp_jump(c, 0x99d67bu); return;
}
__attribute__((noinline)) void fn_0099d67b(X86 *RECOMP_CTX c) {
    {   /* 0099d67b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d67c RET */
}
__attribute__((noinline)) void fn_0099d680(X86 *RECOMP_CTX c) {
    {   /* 0099d680 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d682 PUSH 0x9fa27c */
        uint32_t v_ = 0x9fa27cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad944cu;  /* 0099d687 MOV ECX,0xad944c */
    {   /* 0099d68c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d691u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d68cu; recomp_jump(c, 0x99d691u); return;
}
__attribute__((noinline)) void fn_0099d691(X86 *RECOMP_CTX c) {
    {   /* 0099d691 PUSH 0x9def20 */
        uint32_t v_ = 0x9def20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d696 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d69bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d696u; recomp_jump(c, 0x99d69bu); return;
}
__attribute__((noinline)) void fn_0099d69b(X86 *RECOMP_CTX c) {
    {   /* 0099d69b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d69c RET */
}
__attribute__((noinline)) void fn_0099d6a0(X86 *RECOMP_CTX c) {
    {   /* 0099d6a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d6a2 PUSH 0x9fa294 */
        uint32_t v_ = 0x9fa294u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9318u;  /* 0099d6a7 MOV ECX,0xad9318 */
    {   /* 0099d6ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d6b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d6acu; recomp_jump(c, 0x99d6b1u); return;
}
__attribute__((noinline)) void fn_0099d6b1(X86 *RECOMP_CTX c) {
    {   /* 0099d6b1 PUSH 0x9def30 */
        uint32_t v_ = 0x9def30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d6b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d6bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d6b6u; recomp_jump(c, 0x99d6bbu); return;
}
__attribute__((noinline)) void fn_0099d6bb(X86 *RECOMP_CTX c) {
    {   /* 0099d6bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d6bc RET */
}
__attribute__((noinline)) void fn_0099d6c0(X86 *RECOMP_CTX c) {
    {   /* 0099d6c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d6c2 PUSH 0x9fa2b0 */
        uint32_t v_ = 0x9fa2b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94c4u;  /* 0099d6c7 MOV ECX,0xad94c4 */
    {   /* 0099d6cc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d6d1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d6ccu; recomp_jump(c, 0x99d6d1u); return;
}
__attribute__((noinline)) void fn_0099d6d1(X86 *RECOMP_CTX c) {
    {   /* 0099d6d1 PUSH 0x9def40 */
        uint32_t v_ = 0x9def40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d6d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d6dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d6d6u; recomp_jump(c, 0x99d6dbu); return;
}
__attribute__((noinline)) void fn_0099d6db(X86 *RECOMP_CTX c) {
    {   /* 0099d6db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d6dc RET */
}
__attribute__((noinline)) void fn_0099d6e0(X86 *RECOMP_CTX c) {
    {   /* 0099d6e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d6e2 PUSH 0x9fa2c8 */
        uint32_t v_ = 0x9fa2c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9434u;  /* 0099d6e7 MOV ECX,0xad9434 */
    {   /* 0099d6ec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d6f1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d6ecu; recomp_jump(c, 0x99d6f1u); return;
}
__attribute__((noinline)) void fn_0099d6f1(X86 *RECOMP_CTX c) {
    {   /* 0099d6f1 PUSH 0x9def50 */
        uint32_t v_ = 0x9def50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d6f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d6fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d6f6u; recomp_jump(c, 0x99d6fbu); return;
}
__attribute__((noinline)) void fn_0099d6fb(X86 *RECOMP_CTX c) {
    {   /* 0099d6fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d6fc RET */
}
__attribute__((noinline)) void fn_0099d700(X86 *RECOMP_CTX c) {
    {   /* 0099d700 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d702 PUSH 0x9fa2e4 */
        uint32_t v_ = 0x9fa2e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9364u;  /* 0099d707 MOV ECX,0xad9364 */
    {   /* 0099d70c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d711u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d70cu; recomp_jump(c, 0x99d711u); return;
}
__attribute__((noinline)) void fn_0099d711(X86 *RECOMP_CTX c) {
    {   /* 0099d711 PUSH 0x9def60 */
        uint32_t v_ = 0x9def60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d716 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d71bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d716u; recomp_jump(c, 0x99d71bu); return;
}
__attribute__((noinline)) void fn_0099d71b(X86 *RECOMP_CTX c) {
    {   /* 0099d71b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d71c RET */
}
__attribute__((noinline)) void fn_0099d720(X86 *RECOMP_CTX c) {
    {   /* 0099d720 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d722 PUSH 0x9fa2fc */
        uint32_t v_ = 0x9fa2fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9548u;  /* 0099d727 MOV ECX,0xad9548 */
    {   /* 0099d72c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d731u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d72cu; recomp_jump(c, 0x99d731u); return;
}
__attribute__((noinline)) void fn_0099d731(X86 *RECOMP_CTX c) {
    {   /* 0099d731 PUSH 0x9def70 */
        uint32_t v_ = 0x9def70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d736 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d73bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d736u; recomp_jump(c, 0x99d73bu); return;
}
__attribute__((noinline)) void fn_0099d73b(X86 *RECOMP_CTX c) {
    {   /* 0099d73b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d73c RET */
}
__attribute__((noinline)) void fn_0099d740(X86 *RECOMP_CTX c) {
    {   /* 0099d740 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d742 PUSH 0x9fa314 */
        uint32_t v_ = 0x9fa314u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9514u;  /* 0099d747 MOV ECX,0xad9514 */
    {   /* 0099d74c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d751u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d74cu; recomp_jump(c, 0x99d751u); return;
}
__attribute__((noinline)) void fn_0099d751(X86 *RECOMP_CTX c) {
    {   /* 0099d751 PUSH 0x9def80 */
        uint32_t v_ = 0x9def80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d756 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d75bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d756u; recomp_jump(c, 0x99d75bu); return;
}
__attribute__((noinline)) void fn_0099d75b(X86 *RECOMP_CTX c) {
    {   /* 0099d75b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d75c RET */
}
__attribute__((noinline)) void fn_0099d760(X86 *RECOMP_CTX c) {
    {   /* 0099d760 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d762 PUSH 0x9fa330 */
        uint32_t v_ = 0x9fa330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95d4u;  /* 0099d767 MOV ECX,0xad95d4 */
    {   /* 0099d76c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d771u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d76cu; recomp_jump(c, 0x99d771u); return;
}
__attribute__((noinline)) void fn_0099d771(X86 *RECOMP_CTX c) {
    {   /* 0099d771 PUSH 0x9def90 */
        uint32_t v_ = 0x9def90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d776 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d77bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d776u; recomp_jump(c, 0x99d77bu); return;
}
__attribute__((noinline)) void fn_0099d77b(X86 *RECOMP_CTX c) {
    {   /* 0099d77b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d77c RET */
}
__attribute__((noinline)) void fn_0099d780(X86 *RECOMP_CTX c) {
    {   /* 0099d780 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d782 PUSH 0x9fa34c */
        uint32_t v_ = 0x9fa34cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93c8u;  /* 0099d787 MOV ECX,0xad93c8 */
    {   /* 0099d78c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d791u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d78cu; recomp_jump(c, 0x99d791u); return;
}
__attribute__((noinline)) void fn_0099d791(X86 *RECOMP_CTX c) {
    {   /* 0099d791 PUSH 0x9defa0 */
        uint32_t v_ = 0x9defa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d796 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d79bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d796u; recomp_jump(c, 0x99d79bu); return;
}
__attribute__((noinline)) void fn_0099d79b(X86 *RECOMP_CTX c) {
    {   /* 0099d79b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d79c RET */
}
__attribute__((noinline)) void fn_0099d7a0(X86 *RECOMP_CTX c) {
    {   /* 0099d7a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d7a2 PUSH 0x9fa364 */
        uint32_t v_ = 0x9fa364u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93f4u;  /* 0099d7a7 MOV ECX,0xad93f4 */
    {   /* 0099d7ac CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d7b1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d7acu; recomp_jump(c, 0x99d7b1u); return;
}
__attribute__((noinline)) void fn_0099d7b1(X86 *RECOMP_CTX c) {
    {   /* 0099d7b1 PUSH 0x9defb0 */
        uint32_t v_ = 0x9defb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d7b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d7bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d7b6u; recomp_jump(c, 0x99d7bbu); return;
}
__attribute__((noinline)) void fn_0099d7bb(X86 *RECOMP_CTX c) {
    {   /* 0099d7bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d7bc RET */
}
__attribute__((noinline)) void fn_0099d7c0(X86 *RECOMP_CTX c) {
    {   /* 0099d7c0 PUSH 0x3cf5c28f */
        uint32_t v_ = 0x3cf5c28fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d7c5 PUSH 0x9fa380 */
        uint32_t v_ = 0x9fa380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9560u;  /* 0099d7ca MOV ECX,0xad9560 */
    {   /* 0099d7cf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d7d4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d7cfu; recomp_jump(c, 0x99d7d4u); return;
}
__attribute__((noinline)) void fn_0099d7d4(X86 *RECOMP_CTX c) {
    {   /* 0099d7d4 PUSH 0x9defc0 */
        uint32_t v_ = 0x9defc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d7d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d7deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d7d9u; recomp_jump(c, 0x99d7deu); return;
}
__attribute__((noinline)) void fn_0099d7de(X86 *RECOMP_CTX c) {
    {   /* 0099d7de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d7df RET */
}
__attribute__((noinline)) void fn_0099d7e0(X86 *RECOMP_CTX c) {
    {   /* 0099d7e0 PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d7e5 PUSH 0x9fa398 */
        uint32_t v_ = 0x9fa398u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad942cu;  /* 0099d7ea MOV ECX,0xad942c */
    {   /* 0099d7ef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d7f4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d7efu; recomp_jump(c, 0x99d7f4u); return;
}
__attribute__((noinline)) void fn_0099d7f4(X86 *RECOMP_CTX c) {
    {   /* 0099d7f4 PUSH 0x9defd0 */
        uint32_t v_ = 0x9defd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d7f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d7feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d7f9u; recomp_jump(c, 0x99d7feu); return;
}
__attribute__((noinline)) void fn_0099d7fe(X86 *RECOMP_CTX c) {
    {   /* 0099d7fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d7ff RET */
}
__attribute__((noinline)) void fn_0099d800(X86 *RECOMP_CTX c) {
    {   /* 0099d800 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d805 PUSH 0x9fa3b0 */
        uint32_t v_ = 0x9fa3b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9520u;  /* 0099d80a MOV ECX,0xad9520 */
    {   /* 0099d80f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d814u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d80fu; recomp_jump(c, 0x99d814u); return;
}
__attribute__((noinline)) void fn_0099d814(X86 *RECOMP_CTX c) {
    {   /* 0099d814 PUSH 0x9defe0 */
        uint32_t v_ = 0x9defe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d819 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d81eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d819u; recomp_jump(c, 0x99d81eu); return;
}
__attribute__((noinline)) void fn_0099d81e(X86 *RECOMP_CTX c) {
    {   /* 0099d81e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d81f RET */
}
__attribute__((noinline)) void fn_0099d820(X86 *RECOMP_CTX c) {
    {   /* 0099d820 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d825 PUSH 0x9fa3d0 */
        uint32_t v_ = 0x9fa3d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9330u;  /* 0099d82a MOV ECX,0xad9330 */
    {   /* 0099d82f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d834u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d82fu; recomp_jump(c, 0x99d834u); return;
}
__attribute__((noinline)) void fn_0099d834(X86 *RECOMP_CTX c) {
    {   /* 0099d834 PUSH 0x9deff0 */
        uint32_t v_ = 0x9deff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d839 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d83eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d839u; recomp_jump(c, 0x99d83eu); return;
}
__attribute__((noinline)) void fn_0099d83e(X86 *RECOMP_CTX c) {
    {   /* 0099d83e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d83f RET */
}
__attribute__((noinline)) void fn_0099d840(X86 *RECOMP_CTX c) {
    {   /* 0099d840 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d842 PUSH 0x9fa3f0 */
        uint32_t v_ = 0x9fa3f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93e8u;  /* 0099d847 MOV ECX,0xad93e8 */
    {   /* 0099d84c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d851u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d84cu; recomp_jump(c, 0x99d851u); return;
}
__attribute__((noinline)) void fn_0099d851(X86 *RECOMP_CTX c) {
    {   /* 0099d851 PUSH 0x9df000 */
        uint32_t v_ = 0x9df000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d856 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d85bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d856u; recomp_jump(c, 0x99d85bu); return;
}
__attribute__((noinline)) void fn_0099d85b(X86 *RECOMP_CTX c) {
    {   /* 0099d85b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d85c RET */
}
__attribute__((noinline)) void fn_0099d860(X86 *RECOMP_CTX c) {
    {   /* 0099d860 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d865 PUSH 0x9fa40c */
        uint32_t v_ = 0x9fa40cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94fcu;  /* 0099d86a MOV ECX,0xad94fc */
    {   /* 0099d86f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d874u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d86fu; recomp_jump(c, 0x99d874u); return;
}
__attribute__((noinline)) void fn_0099d874(X86 *RECOMP_CTX c) {
    {   /* 0099d874 PUSH 0x9df010 */
        uint32_t v_ = 0x9df010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d879 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d87eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d879u; recomp_jump(c, 0x99d87eu); return;
}
__attribute__((noinline)) void fn_0099d87e(X86 *RECOMP_CTX c) {
    {   /* 0099d87e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d87f RET */
}
__attribute__((noinline)) void fn_0099d880(X86 *RECOMP_CTX c) {
    {   /* 0099d880 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d885 PUSH 0x9fa428 */
        uint32_t v_ = 0x9fa428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad935cu;  /* 0099d88a MOV ECX,0xad935c */
    {   /* 0099d88f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d894u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d88fu; recomp_jump(c, 0x99d894u); return;
}
__attribute__((noinline)) void fn_0099d894(X86 *RECOMP_CTX c) {
    {   /* 0099d894 PUSH 0x9df020 */
        uint32_t v_ = 0x9df020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d899 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d89eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d899u; recomp_jump(c, 0x99d89eu); return;
}
__attribute__((noinline)) void fn_0099d89e(X86 *RECOMP_CTX c) {
    {   /* 0099d89e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d89f RET */
}
__attribute__((noinline)) void fn_0099d8a0(X86 *RECOMP_CTX c) {
    {   /* 0099d8a0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d8a5 PUSH 0x9fa444 */
        uint32_t v_ = 0x9fa444u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95e4u;  /* 0099d8aa MOV ECX,0xad95e4 */
    {   /* 0099d8af CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d8b4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d8afu; recomp_jump(c, 0x99d8b4u); return;
}
__attribute__((noinline)) void fn_0099d8b4(X86 *RECOMP_CTX c) {
    {   /* 0099d8b4 PUSH 0x9df030 */
        uint32_t v_ = 0x9df030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d8b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d8beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d8b9u; recomp_jump(c, 0x99d8beu); return;
}
__attribute__((noinline)) void fn_0099d8be(X86 *RECOMP_CTX c) {
    {   /* 0099d8be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d8bf RET */
}
__attribute__((noinline)) void fn_0099d8c0(X86 *RECOMP_CTX c) {
    {   /* 0099d8c0 PUSH 0x3ba3d70a */
        uint32_t v_ = 0x3ba3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d8c5 PUSH 0x9fa460 */
        uint32_t v_ = 0x9fa460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9604u;  /* 0099d8ca MOV ECX,0xad9604 */
    {   /* 0099d8cf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d8d4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d8cfu; recomp_jump(c, 0x99d8d4u); return;
}
__attribute__((noinline)) void fn_0099d8d4(X86 *RECOMP_CTX c) {
    {   /* 0099d8d4 PUSH 0x9df040 */
        uint32_t v_ = 0x9df040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d8d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d8deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d8d9u; recomp_jump(c, 0x99d8deu); return;
}
__attribute__((noinline)) void fn_0099d8de(X86 *RECOMP_CTX c) {
    {   /* 0099d8de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d8df RET */
}
__attribute__((noinline)) void fn_0099d8e0(X86 *RECOMP_CTX c) {
    {   /* 0099d8e0 PUSH 0x3a83126f */
        uint32_t v_ = 0x3a83126fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d8e5 PUSH 0x9fa47c */
        uint32_t v_ = 0x9fa47cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad934cu;  /* 0099d8ea MOV ECX,0xad934c */
    {   /* 0099d8ef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d8f4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d8efu; recomp_jump(c, 0x99d8f4u); return;
}
__attribute__((noinline)) void fn_0099d8f4(X86 *RECOMP_CTX c) {
    {   /* 0099d8f4 PUSH 0x9df050 */
        uint32_t v_ = 0x9df050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d8f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d8feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d8f9u; recomp_jump(c, 0x99d8feu); return;
}
__attribute__((noinline)) void fn_0099d8fe(X86 *RECOMP_CTX c) {
    {   /* 0099d8fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d8ff RET */
}
__attribute__((noinline)) void fn_0099d900(X86 *RECOMP_CTX c) {
    {   /* 0099d900 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d905 PUSH 0x9fa49c */
        uint32_t v_ = 0x9fa49cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad941cu;  /* 0099d90a MOV ECX,0xad941c */
    {   /* 0099d90f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d914u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99d90fu; recomp_jump(c, 0x99d914u); return;
}
__attribute__((noinline)) void fn_0099d914(X86 *RECOMP_CTX c) {
    {   /* 0099d914 PUSH 0x9df060 */
        uint32_t v_ = 0x9df060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d91eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d919u; recomp_jump(c, 0x99d91eu); return;
}
__attribute__((noinline)) void fn_0099d91e(X86 *RECOMP_CTX c) {
    {   /* 0099d91e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d91f RET */
}
__attribute__((noinline)) void fn_0099d920(X86 *RECOMP_CTX c) {
    {   /* 0099d920 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d922 PUSH 0x9fa4b8 */
        uint32_t v_ = 0x9fa4b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad960cu;  /* 0099d927 MOV ECX,0xad960c */
    {   /* 0099d92c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d931u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d92cu; recomp_jump(c, 0x99d931u); return;
}
__attribute__((noinline)) void fn_0099d931(X86 *RECOMP_CTX c) {
    {   /* 0099d931 PUSH 0x9df070 */
        uint32_t v_ = 0x9df070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d936 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d93bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d936u; recomp_jump(c, 0x99d93bu); return;
}
__attribute__((noinline)) void fn_0099d93b(X86 *RECOMP_CTX c) {
    {   /* 0099d93b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d93c RET */
}
__attribute__((noinline)) void fn_0099d940(X86 *RECOMP_CTX c) {
    {   /* 0099d940 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d942 PUSH 0x9fa4d4 */
        uint32_t v_ = 0x9fa4d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad947cu;  /* 0099d947 MOV ECX,0xad947c */
    {   /* 0099d94c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d951u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d94cu; recomp_jump(c, 0x99d951u); return;
}
__attribute__((noinline)) void fn_0099d951(X86 *RECOMP_CTX c) {
    {   /* 0099d951 PUSH 0x9df080 */
        uint32_t v_ = 0x9df080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d956 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d95bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d956u; recomp_jump(c, 0x99d95bu); return;
}
__attribute__((noinline)) void fn_0099d95b(X86 *RECOMP_CTX c) {
    {   /* 0099d95b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d95c RET */
}
__attribute__((noinline)) void fn_0099d960(X86 *RECOMP_CTX c) {
    {   /* 0099d960 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d962 PUSH 0x9fa4ec */
        uint32_t v_ = 0x9fa4ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad936cu;  /* 0099d967 MOV ECX,0xad936c */
    {   /* 0099d96c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d971u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d96cu; recomp_jump(c, 0x99d971u); return;
}
__attribute__((noinline)) void fn_0099d971(X86 *RECOMP_CTX c) {
    {   /* 0099d971 PUSH 0x9df090 */
        uint32_t v_ = 0x9df090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d976 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d97bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d976u; recomp_jump(c, 0x99d97bu); return;
}
__attribute__((noinline)) void fn_0099d97b(X86 *RECOMP_CTX c) {
    {   /* 0099d97b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d97c RET */
}
__attribute__((noinline)) void fn_0099d980(X86 *RECOMP_CTX c) {
    {   /* 0099d980 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d982 PUSH 0x9fa504 */
        uint32_t v_ = 0x9fa504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9528u;  /* 0099d987 MOV ECX,0xad9528 */
    {   /* 0099d98c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d991u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d98cu; recomp_jump(c, 0x99d991u); return;
}
__attribute__((noinline)) void fn_0099d991(X86 *RECOMP_CTX c) {
    {   /* 0099d991 PUSH 0x9df0a0 */
        uint32_t v_ = 0x9df0a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d996 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d99bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d996u; recomp_jump(c, 0x99d99bu); return;
}
__attribute__((noinline)) void fn_0099d99b(X86 *RECOMP_CTX c) {
    {   /* 0099d99b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d99c RET */
}
__attribute__((noinline)) void fn_0099d9a0(X86 *RECOMP_CTX c) {
    {   /* 0099d9a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d9a2 PUSH 0x9fa520 */
        uint32_t v_ = 0x9fa520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9494u;  /* 0099d9a7 MOV ECX,0xad9494 */
    {   /* 0099d9ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d9b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d9acu; recomp_jump(c, 0x99d9b1u); return;
}
__attribute__((noinline)) void fn_0099d9b1(X86 *RECOMP_CTX c) {
    {   /* 0099d9b1 PUSH 0x9df0b0 */
        uint32_t v_ = 0x9df0b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d9b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d9bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d9b6u; recomp_jump(c, 0x99d9bbu); return;
}
__attribute__((noinline)) void fn_0099d9bb(X86 *RECOMP_CTX c) {
    {   /* 0099d9bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d9bc RET */
}
__attribute__((noinline)) void fn_0099d9c0(X86 *RECOMP_CTX c) {
    {   /* 0099d9c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d9c2 PUSH 0x9fa540 */
        uint32_t v_ = 0x9fa540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95acu;  /* 0099d9c7 MOV ECX,0xad95ac */
    {   /* 0099d9cc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d9d1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d9ccu; recomp_jump(c, 0x99d9d1u); return;
}
__attribute__((noinline)) void fn_0099d9d1(X86 *RECOMP_CTX c) {
    {   /* 0099d9d1 PUSH 0x9df0c0 */
        uint32_t v_ = 0x9df0c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d9d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d9dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d9d6u; recomp_jump(c, 0x99d9dbu); return;
}
__attribute__((noinline)) void fn_0099d9db(X86 *RECOMP_CTX c) {
    {   /* 0099d9db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d9dc RET */
}
__attribute__((noinline)) void fn_0099d9e0(X86 *RECOMP_CTX c) {
    {   /* 0099d9e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d9e2 PUSH 0x9fa560 */
        uint32_t v_ = 0x9fa560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9570u;  /* 0099d9e7 MOV ECX,0xad9570 */
    {   /* 0099d9ec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99d9f1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99d9ecu; recomp_jump(c, 0x99d9f1u); return;
}
__attribute__((noinline)) void fn_0099d9f1(X86 *RECOMP_CTX c) {
    {   /* 0099d9f1 PUSH 0x9df0d0 */
        uint32_t v_ = 0x9df0d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099d9f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99d9fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99d9f6u; recomp_jump(c, 0x99d9fbu); return;
}
__attribute__((noinline)) void fn_0099d9fb(X86 *RECOMP_CTX c) {
    {   /* 0099d9fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099d9fc RET */
}
__attribute__((noinline)) void fn_0099da00(X86 *RECOMP_CTX c) {
    {   /* 0099da00 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da05 PUSH 0x9fa584 */
        uint32_t v_ = 0x9fa584u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92b0u;  /* 0099da0a MOV ECX,0xad92b0 */
    {   /* 0099da0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99da14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99da0fu; recomp_jump(c, 0x99da14u); return;
}
__attribute__((noinline)) void fn_0099da14(X86 *RECOMP_CTX c) {
    {   /* 0099da14 PUSH 0x9df0e0 */
        uint32_t v_ = 0x9df0e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99da1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99da19u; recomp_jump(c, 0x99da1eu); return;
}
__attribute__((noinline)) void fn_0099da1e(X86 *RECOMP_CTX c) {
    {   /* 0099da1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099da1f RET */
}
__attribute__((noinline)) void fn_0099da20(X86 *RECOMP_CTX c) {
    {   /* 0099da20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da22 PUSH 0x9fa5a0 */
        uint32_t v_ = 0x9fa5a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94e4u;  /* 0099da27 MOV ECX,0xad94e4 */
    {   /* 0099da2c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99da31u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99da2cu; recomp_jump(c, 0x99da31u); return;
}
__attribute__((noinline)) void fn_0099da31(X86 *RECOMP_CTX c) {
    {   /* 0099da31 PUSH 0x9df0f0 */
        uint32_t v_ = 0x9df0f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99da3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99da36u; recomp_jump(c, 0x99da3bu); return;
}
__attribute__((noinline)) void fn_0099da3b(X86 *RECOMP_CTX c) {
    {   /* 0099da3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099da3c RET */
}
__attribute__((noinline)) void fn_0099da40(X86 *RECOMP_CTX c) {
    {   /* 0099da40 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da42 PUSH 0x9fa5c4 */
        uint32_t v_ = 0x9fa5c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9458u;  /* 0099da47 MOV ECX,0xad9458 */
    {   /* 0099da4c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99da51u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99da4cu; recomp_jump(c, 0x99da51u); return;
}
__attribute__((noinline)) void fn_0099da51(X86 *RECOMP_CTX c) {
    {   /* 0099da51 PUSH 0x9df100 */
        uint32_t v_ = 0x9df100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99da5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99da56u; recomp_jump(c, 0x99da5bu); return;
}
__attribute__((noinline)) void fn_0099da5b(X86 *RECOMP_CTX c) {
    {   /* 0099da5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099da5c RET */
}
__attribute__((noinline)) void fn_0099da60(X86 *RECOMP_CTX c) {
    {   /* 0099da60 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da62 PUSH 0x9fa5e0 */
        uint32_t v_ = 0x9fa5e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad949cu;  /* 0099da67 MOV ECX,0xad949c */
    {   /* 0099da6c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99da71u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99da6cu; recomp_jump(c, 0x99da71u); return;
}
__attribute__((noinline)) void fn_0099da71(X86 *RECOMP_CTX c) {
    {   /* 0099da71 PUSH 0x9df110 */
        uint32_t v_ = 0x9df110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99da7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99da76u; recomp_jump(c, 0x99da7bu); return;
}
__attribute__((noinline)) void fn_0099da7b(X86 *RECOMP_CTX c) {
    {   /* 0099da7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099da7c RET */
}
__attribute__((noinline)) void fn_0099da80(X86 *RECOMP_CTX c) {
    {   /* 0099da80 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da85 PUSH 0x9fa600 */
        uint32_t v_ = 0x9fa600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95f4u;  /* 0099da8a MOV ECX,0xad95f4 */
    {   /* 0099da8f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99da94u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99da8fu; recomp_jump(c, 0x99da94u); return;
}
__attribute__((noinline)) void fn_0099da94(X86 *RECOMP_CTX c) {
    {   /* 0099da94 PUSH 0x9df120 */
        uint32_t v_ = 0x9df120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099da99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99da9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99da99u; recomp_jump(c, 0x99da9eu); return;
}
__attribute__((noinline)) void fn_0099da9e(X86 *RECOMP_CTX c) {
    {   /* 0099da9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099da9f RET */
}
__attribute__((noinline)) void fn_0099daa0(X86 *RECOMP_CTX c) {
    {   /* 0099daa0 PUSH 0x3eb33333 */
        uint32_t v_ = 0x3eb33333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099daa5 PUSH 0x9fa61c */
        uint32_t v_ = 0x9fa61cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93b0u;  /* 0099daaa MOV ECX,0xad93b0 */
    {   /* 0099daaf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dab4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99daafu; recomp_jump(c, 0x99dab4u); return;
}
__attribute__((noinline)) void fn_0099dab4(X86 *RECOMP_CTX c) {
    {   /* 0099dab4 PUSH 0x9df130 */
        uint32_t v_ = 0x9df130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dab9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dabeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dab9u; recomp_jump(c, 0x99dabeu); return;
}
__attribute__((noinline)) void fn_0099dabe(X86 *RECOMP_CTX c) {
    {   /* 0099dabe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dabf RET */
}
__attribute__((noinline)) void fn_0099dac0(X86 *RECOMP_CTX c) {
    {   /* 0099dac0 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dac5 PUSH 0x9fa638 */
        uint32_t v_ = 0x9fa638u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9598u;  /* 0099daca MOV ECX,0xad9598 */
    {   /* 0099dacf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dad4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dacfu; recomp_jump(c, 0x99dad4u); return;
}
__attribute__((noinline)) void fn_0099dad4(X86 *RECOMP_CTX c) {
    {   /* 0099dad4 PUSH 0x9df140 */
        uint32_t v_ = 0x9df140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dad9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dadeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dad9u; recomp_jump(c, 0x99dadeu); return;
}
__attribute__((noinline)) void fn_0099dade(X86 *RECOMP_CTX c) {
    {   /* 0099dade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dadf RET */
}
__attribute__((noinline)) void fn_0099dae0(X86 *RECOMP_CTX c) {
    {   /* 0099dae0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dae2 PUSH 0x9fa654 */
        uint32_t v_ = 0x9fa654u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9614u;  /* 0099dae7 MOV ECX,0xad9614 */
    {   /* 0099daec CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99daf1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99daecu; recomp_jump(c, 0x99daf1u); return;
}
__attribute__((noinline)) void fn_0099daf1(X86 *RECOMP_CTX c) {
    {   /* 0099daf1 PUSH 0x9df150 */
        uint32_t v_ = 0x9df150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099daf6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dafbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99daf6u; recomp_jump(c, 0x99dafbu); return;
}
__attribute__((noinline)) void fn_0099dafb(X86 *RECOMP_CTX c) {
    {   /* 0099dafb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dafc RET */
}
__attribute__((noinline)) void fn_0099db00(X86 *RECOMP_CTX c) {
    {   /* 0099db00 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db05 PUSH 0x9fa674 */
        uint32_t v_ = 0x9fa674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9538u;  /* 0099db0a MOV ECX,0xad9538 */
    {   /* 0099db0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99db14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99db0fu; recomp_jump(c, 0x99db14u); return;
}
__attribute__((noinline)) void fn_0099db14(X86 *RECOMP_CTX c) {
    {   /* 0099db14 PUSH 0x9df160 */
        uint32_t v_ = 0x9df160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99db1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99db19u; recomp_jump(c, 0x99db1eu); return;
}
__attribute__((noinline)) void fn_0099db1e(X86 *RECOMP_CTX c) {
    {   /* 0099db1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099db1f RET */
}
__attribute__((noinline)) void fn_0099db20(X86 *RECOMP_CTX c) {
    {   /* 0099db20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db25 PUSH 0x9fa694 */
        uint32_t v_ = 0x9fa694u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9340u;  /* 0099db2a MOV ECX,0xad9340 */
    {   /* 0099db2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99db34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99db2fu; recomp_jump(c, 0x99db34u); return;
}
__attribute__((noinline)) void fn_0099db34(X86 *RECOMP_CTX c) {
    {   /* 0099db34 PUSH 0x9df170 */
        uint32_t v_ = 0x9df170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99db3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99db39u; recomp_jump(c, 0x99db3eu); return;
}
__attribute__((noinline)) void fn_0099db3e(X86 *RECOMP_CTX c) {
    {   /* 0099db3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099db3f RET */
}
__attribute__((noinline)) void fn_0099db40(X86 *RECOMP_CTX c) {
    {   /* 0099db40 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db45 PUSH 0x9fa6b4 */
        uint32_t v_ = 0x9fa6b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95c8u;  /* 0099db4a MOV ECX,0xad95c8 */
    {   /* 0099db4f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99db54u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99db4fu; recomp_jump(c, 0x99db54u); return;
}
__attribute__((noinline)) void fn_0099db54(X86 *RECOMP_CTX c) {
    {   /* 0099db54 PUSH 0x9df180 */
        uint32_t v_ = 0x9df180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99db5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99db59u; recomp_jump(c, 0x99db5eu); return;
}
__attribute__((noinline)) void fn_0099db5e(X86 *RECOMP_CTX c) {
    {   /* 0099db5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099db5f RET */
}
__attribute__((noinline)) void fn_0099db60(X86 *RECOMP_CTX c) {
    {   /* 0099db60 PUSH 0x3fa66666 */
        uint32_t v_ = 0x3fa66666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db65 PUSH 0x9fa6d4 */
        uint32_t v_ = 0x9fa6d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad948cu;  /* 0099db6a MOV ECX,0xad948c */
    {   /* 0099db6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99db74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99db6fu; recomp_jump(c, 0x99db74u); return;
}
__attribute__((noinline)) void fn_0099db74(X86 *RECOMP_CTX c) {
    {   /* 0099db74 PUSH 0x9df190 */
        uint32_t v_ = 0x9df190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99db7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99db79u; recomp_jump(c, 0x99db7eu); return;
}
__attribute__((noinline)) void fn_0099db7e(X86 *RECOMP_CTX c) {
    {   /* 0099db7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099db7f RET */
}
__attribute__((noinline)) void fn_0099db80(X86 *RECOMP_CTX c) {
    {   /* 0099db80 PUSH 0x3f333333 */
        uint32_t v_ = 0x3f333333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db85 PUSH 0x9fa6f4 */
        uint32_t v_ = 0x9fa6f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94b4u;  /* 0099db8a MOV ECX,0xad94b4 */
    {   /* 0099db8f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99db94u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99db8fu; recomp_jump(c, 0x99db94u); return;
}
__attribute__((noinline)) void fn_0099db94(X86 *RECOMP_CTX c) {
    {   /* 0099db94 PUSH 0x9df1a0 */
        uint32_t v_ = 0x9df1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099db99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99db9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99db99u; recomp_jump(c, 0x99db9eu); return;
}
__attribute__((noinline)) void fn_0099db9e(X86 *RECOMP_CTX c) {
    {   /* 0099db9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099db9f RET */
}
__attribute__((noinline)) void fn_0099dba0(X86 *RECOMP_CTX c) {
    {   /* 0099dba0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dba5 PUSH 0x9fa714 */
        uint32_t v_ = 0x9fa714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95fcu;  /* 0099dbaa MOV ECX,0xad95fc */
    {   /* 0099dbaf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dbb4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dbafu; recomp_jump(c, 0x99dbb4u); return;
}
__attribute__((noinline)) void fn_0099dbb4(X86 *RECOMP_CTX c) {
    {   /* 0099dbb4 PUSH 0x9df1b0 */
        uint32_t v_ = 0x9df1b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dbb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dbbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dbb9u; recomp_jump(c, 0x99dbbeu); return;
}
__attribute__((noinline)) void fn_0099dbbe(X86 *RECOMP_CTX c) {
    {   /* 0099dbbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dbbf RET */
}
__attribute__((noinline)) void fn_0099dbc0(X86 *RECOMP_CTX c) {
    {   /* 0099dbc0 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dbc5 PUSH 0x9fa734 */
        uint32_t v_ = 0x9fa734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9504u;  /* 0099dbca MOV ECX,0xad9504 */
    {   /* 0099dbcf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dbd4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dbcfu; recomp_jump(c, 0x99dbd4u); return;
}
__attribute__((noinline)) void fn_0099dbd4(X86 *RECOMP_CTX c) {
    {   /* 0099dbd4 PUSH 0x9df1c0 */
        uint32_t v_ = 0x9df1c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dbd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dbdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dbd9u; recomp_jump(c, 0x99dbdeu); return;
}
__attribute__((noinline)) void fn_0099dbde(X86 *RECOMP_CTX c) {
    {   /* 0099dbde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dbdf RET */
}
__attribute__((noinline)) void fn_0099dbe0(X86 *RECOMP_CTX c) {
    {   /* 0099dbe0 PUSH 0x3fa66666 */
        uint32_t v_ = 0x3fa66666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dbe5 PUSH 0x9fa750 */
        uint32_t v_ = 0x9fa750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94ccu;  /* 0099dbea MOV ECX,0xad94cc */
    {   /* 0099dbef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dbf4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dbefu; recomp_jump(c, 0x99dbf4u); return;
}
__attribute__((noinline)) void fn_0099dbf4(X86 *RECOMP_CTX c) {
    {   /* 0099dbf4 PUSH 0x9df1d0 */
        uint32_t v_ = 0x9df1d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dbf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dbfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dbf9u; recomp_jump(c, 0x99dbfeu); return;
}
__attribute__((noinline)) void fn_0099dbfe(X86 *RECOMP_CTX c) {
    {   /* 0099dbfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dbff RET */
}
__attribute__((noinline)) void fn_0099dc00(X86 *RECOMP_CTX c) {
    {   /* 0099dc00 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc05 PUSH 0x9fa76c */
        uint32_t v_ = 0x9fa76cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9568u;  /* 0099dc0a MOV ECX,0xad9568 */
    {   /* 0099dc0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dc0fu; recomp_jump(c, 0x99dc14u); return;
}
__attribute__((noinline)) void fn_0099dc14(X86 *RECOMP_CTX c) {
    {   /* 0099dc14 PUSH 0x9df1e0 */
        uint32_t v_ = 0x9df1e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dc19u; recomp_jump(c, 0x99dc1eu); return;
}
__attribute__((noinline)) void fn_0099dc1e(X86 *RECOMP_CTX c) {
    {   /* 0099dc1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dc1f RET */
}
__attribute__((noinline)) void fn_0099dc20(X86 *RECOMP_CTX c) {
    {   /* 0099dc20 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc25 PUSH 0x9fa78c */
        uint32_t v_ = 0x9fa78cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9328u;  /* 0099dc2a MOV ECX,0xad9328 */
    {   /* 0099dc2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dc2fu; recomp_jump(c, 0x99dc34u); return;
}
__attribute__((noinline)) void fn_0099dc34(X86 *RECOMP_CTX c) {
    {   /* 0099dc34 PUSH 0x9df1f0 */
        uint32_t v_ = 0x9df1f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dc39u; recomp_jump(c, 0x99dc3eu); return;
}
__attribute__((noinline)) void fn_0099dc3e(X86 *RECOMP_CTX c) {
    {   /* 0099dc3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dc3f RET */
}
__attribute__((noinline)) void fn_0099dc40(X86 *RECOMP_CTX c) {
    {   /* 0099dc40 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc42 PUSH 0x9fa7a8 */
        uint32_t v_ = 0x9fa7a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad943cu;  /* 0099dc47 MOV ECX,0xad943c */
    {   /* 0099dc4c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc51u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dc4cu; recomp_jump(c, 0x99dc51u); return;
}
__attribute__((noinline)) void fn_0099dc51(X86 *RECOMP_CTX c) {
    {   /* 0099dc51 PUSH 0x9df200 */
        uint32_t v_ = 0x9df200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dc56u; recomp_jump(c, 0x99dc5bu); return;
}
__attribute__((noinline)) void fn_0099dc5b(X86 *RECOMP_CTX c) {
    {   /* 0099dc5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dc5c RET */
}
__attribute__((noinline)) void fn_0099dc60(X86 *RECOMP_CTX c) {
    {   /* 0099dc60 PUSH 0x40e00000 */
        uint32_t v_ = 0x40e00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc65 PUSH 0x9fa7d0 */
        uint32_t v_ = 0x9fa7d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94f4u;  /* 0099dc6a MOV ECX,0xad94f4 */
    {   /* 0099dc6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dc6fu; recomp_jump(c, 0x99dc74u); return;
}
__attribute__((noinline)) void fn_0099dc74(X86 *RECOMP_CTX c) {
    {   /* 0099dc74 PUSH 0x9df210 */
        uint32_t v_ = 0x9df210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dc79u; recomp_jump(c, 0x99dc7eu); return;
}
__attribute__((noinline)) void fn_0099dc7e(X86 *RECOMP_CTX c) {
    {   /* 0099dc7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dc7f RET */
}
__attribute__((noinline)) void fn_0099dc80(X86 *RECOMP_CTX c) {
    {   /* 0099dc80 PUSH 0x3e666666 */
        uint32_t v_ = 0x3e666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc85 PUSH 0x9fa7f4 */
        uint32_t v_ = 0x9fa7f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95b4u;  /* 0099dc8a MOV ECX,0xad95b4 */
    {   /* 0099dc8f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc94u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dc8fu; recomp_jump(c, 0x99dc94u); return;
}
__attribute__((noinline)) void fn_0099dc94(X86 *RECOMP_CTX c) {
    {   /* 0099dc94 PUSH 0x9df220 */
        uint32_t v_ = 0x9df220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dc99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dc9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dc99u; recomp_jump(c, 0x99dc9eu); return;
}
__attribute__((noinline)) void fn_0099dc9e(X86 *RECOMP_CTX c) {
    {   /* 0099dc9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dc9f RET */
}
__attribute__((noinline)) void fn_0099dca0(X86 *RECOMP_CTX c) {
    {   /* 0099dca0 PUSH 0x40100000 */
        uint32_t v_ = 0x40100000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dca5 PUSH 0x9fa818 */
        uint32_t v_ = 0x9fa818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94bcu;  /* 0099dcaa MOV ECX,0xad94bc */
    {   /* 0099dcaf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dcb4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dcafu; recomp_jump(c, 0x99dcb4u); return;
}
__attribute__((noinline)) void fn_0099dcb4(X86 *RECOMP_CTX c) {
    {   /* 0099dcb4 PUSH 0x9df230 */
        uint32_t v_ = 0x9df230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dcb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dcbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dcb9u; recomp_jump(c, 0x99dcbeu); return;
}
__attribute__((noinline)) void fn_0099dcbe(X86 *RECOMP_CTX c) {
    {   /* 0099dcbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dcbf RET */
}
__attribute__((noinline)) void fn_0099dcc0(X86 *RECOMP_CTX c) {
    {   /* 0099dcc0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dcc5 PUSH 0x9fa83c */
        uint32_t v_ = 0x9fa83cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93d0u;  /* 0099dcca MOV ECX,0xad93d0 */
    {   /* 0099dccf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dcd4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dccfu; recomp_jump(c, 0x99dcd4u); return;
}
__attribute__((noinline)) void fn_0099dcd4(X86 *RECOMP_CTX c) {
    {   /* 0099dcd4 PUSH 0x9df240 */
        uint32_t v_ = 0x9df240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dcd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dcdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dcd9u; recomp_jump(c, 0x99dcdeu); return;
}
__attribute__((noinline)) void fn_0099dcde(X86 *RECOMP_CTX c) {
    {   /* 0099dcde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dcdf RET */
}
__attribute__((noinline)) void fn_0099dce0(X86 *RECOMP_CTX c) {
    {   /* 0099dce0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dce5 PUSH 0x9fa864 */
        uint32_t v_ = 0x9fa864u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95a4u;  /* 0099dcea MOV ECX,0xad95a4 */
    {   /* 0099dcef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dcf4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dcefu; recomp_jump(c, 0x99dcf4u); return;
}
__attribute__((noinline)) void fn_0099dcf4(X86 *RECOMP_CTX c) {
    {   /* 0099dcf4 PUSH 0x9df250 */
        uint32_t v_ = 0x9df250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dcf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dcfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dcf9u; recomp_jump(c, 0x99dcfeu); return;
}
__attribute__((noinline)) void fn_0099dcfe(X86 *RECOMP_CTX c) {
    {   /* 0099dcfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dcff RET */
}
__attribute__((noinline)) void fn_0099dd00(X86 *RECOMP_CTX c) {
    {   /* 0099dd00 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd05 PUSH 0x9fa88c */
        uint32_t v_ = 0x9fa88cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92c8u;  /* 0099dd0a MOV ECX,0xad92c8 */
    {   /* 0099dd0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dd0fu; recomp_jump(c, 0x99dd14u); return;
}
__attribute__((noinline)) void fn_0099dd14(X86 *RECOMP_CTX c) {
    {   /* 0099dd14 PUSH 0x9df260 */
        uint32_t v_ = 0x9df260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dd19u; recomp_jump(c, 0x99dd1eu); return;
}
__attribute__((noinline)) void fn_0099dd1e(X86 *RECOMP_CTX c) {
    {   /* 0099dd1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dd1f RET */
}
__attribute__((noinline)) void fn_0099dd20(X86 *RECOMP_CTX c) {
    {   /* 0099dd20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd25 PUSH 0x9fa8b4 */
        uint32_t v_ = 0x9fa8b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad937cu;  /* 0099dd2a MOV ECX,0xad937c */
    {   /* 0099dd2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dd2fu; recomp_jump(c, 0x99dd34u); return;
}
__attribute__((noinline)) void fn_0099dd34(X86 *RECOMP_CTX c) {
    {   /* 0099dd34 PUSH 0x9df270 */
        uint32_t v_ = 0x9df270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dd39u; recomp_jump(c, 0x99dd3eu); return;
}
__attribute__((noinline)) void fn_0099dd3e(X86 *RECOMP_CTX c) {
    {   /* 0099dd3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dd3f RET */
}
__attribute__((noinline)) void fn_0099dd40(X86 *RECOMP_CTX c) {
    {   /* 0099dd40 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd45 PUSH 0x9fa8d8 */
        uint32_t v_ = 0x9fa8d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94acu;  /* 0099dd4a MOV ECX,0xad94ac */
    {   /* 0099dd4f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd54u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dd4fu; recomp_jump(c, 0x99dd54u); return;
}
__attribute__((noinline)) void fn_0099dd54(X86 *RECOMP_CTX c) {
    {   /* 0099dd54 PUSH 0x9df280 */
        uint32_t v_ = 0x9df280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dd59u; recomp_jump(c, 0x99dd5eu); return;
}
__attribute__((noinline)) void fn_0099dd5e(X86 *RECOMP_CTX c) {
    {   /* 0099dd5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dd5f RET */
}
__attribute__((noinline)) void fn_0099dd60(X86 *RECOMP_CTX c) {
    {   /* 0099dd60 PUSH 0x44bb8000 */
        uint32_t v_ = 0x44bb8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd65 PUSH 0x9fa8ec */
        uint32_t v_ = 0x9fa8ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93e0u;  /* 0099dd6a MOV ECX,0xad93e0 */
    {   /* 0099dd6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dd6fu; recomp_jump(c, 0x99dd74u); return;
}
__attribute__((noinline)) void fn_0099dd74(X86 *RECOMP_CTX c) {
    {   /* 0099dd74 PUSH 0x9df290 */
        uint32_t v_ = 0x9df290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dd79u; recomp_jump(c, 0x99dd7eu); return;
}
__attribute__((noinline)) void fn_0099dd7e(X86 *RECOMP_CTX c) {
    {   /* 0099dd7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dd7f RET */
}
__attribute__((noinline)) void fn_0099dd80(X86 *RECOMP_CTX c) {
    {   /* 0099dd80 PUSH 0x43480000 */
        uint32_t v_ = 0x43480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd85 PUSH 0x9fa900 */
        uint32_t v_ = 0x9fa900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93d8u;  /* 0099dd8a MOV ECX,0xad93d8 */
    {   /* 0099dd8f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd94u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dd8fu; recomp_jump(c, 0x99dd94u); return;
}
__attribute__((noinline)) void fn_0099dd94(X86 *RECOMP_CTX c) {
    {   /* 0099dd94 PUSH 0x9df2a0 */
        uint32_t v_ = 0x9df2a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dd99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dd9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dd99u; recomp_jump(c, 0x99dd9eu); return;
}
__attribute__((noinline)) void fn_0099dd9e(X86 *RECOMP_CTX c) {
    {   /* 0099dd9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dd9f RET */
}
__attribute__((noinline)) void fn_0099dda0(X86 *RECOMP_CTX c) {
    {   /* 0099dda0 PUSH 0x43c80000 */
        uint32_t v_ = 0x43c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dda5 PUSH 0x9fa914 */
        uint32_t v_ = 0x9fa914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92e8u;  /* 0099ddaa MOV ECX,0xad92e8 */
    {   /* 0099ddaf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ddb4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99ddafu; recomp_jump(c, 0x99ddb4u); return;
}
__attribute__((noinline)) void fn_0099ddb4(X86 *RECOMP_CTX c) {
    {   /* 0099ddb4 PUSH 0x9df2b0 */
        uint32_t v_ = 0x9df2b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ddb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ddbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ddb9u; recomp_jump(c, 0x99ddbeu); return;
}
__attribute__((noinline)) void fn_0099ddbe(X86 *RECOMP_CTX c) {
    {   /* 0099ddbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ddbf RET */
}
__attribute__((noinline)) void fn_0099ddc0(X86 *RECOMP_CTX c) {
    {   /* 0099ddc0 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ddc5 PUSH 0x9fa928 */
        uint32_t v_ = 0x9fa928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92d8u;  /* 0099ddca MOV ECX,0xad92d8 */
    {   /* 0099ddcf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ddd4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99ddcfu; recomp_jump(c, 0x99ddd4u); return;
}
__attribute__((noinline)) void fn_0099ddd4(X86 *RECOMP_CTX c) {
    {   /* 0099ddd4 PUSH 0x9df2c0 */
        uint32_t v_ = 0x9df2c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ddd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ddd9u; recomp_jump(c, 0x99dddeu); return;
}
__attribute__((noinline)) void fn_0099ddde(X86 *RECOMP_CTX c) {
    {   /* 0099ddde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dddf RET */
}
__attribute__((noinline)) void fn_0099dde0(X86 *RECOMP_CTX c) {
    {   /* 0099dde0 PUSH 0x44480000 */
        uint32_t v_ = 0x44480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dde5 PUSH 0x9fa940 */
        uint32_t v_ = 0x9fa940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad961cu;  /* 0099ddea MOV ECX,0xad961c */
    {   /* 0099ddef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ddf4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99ddefu; recomp_jump(c, 0x99ddf4u); return;
}
__attribute__((noinline)) void fn_0099ddf4(X86 *RECOMP_CTX c) {
    {   /* 0099ddf4 PUSH 0x9df2d0 */
        uint32_t v_ = 0x9df2d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ddf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ddfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ddf9u; recomp_jump(c, 0x99ddfeu); return;
}
__attribute__((noinline)) void fn_0099ddfe(X86 *RECOMP_CTX c) {
    {   /* 0099ddfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ddff RET */
}
__attribute__((noinline)) void fn_0099de00(X86 *RECOMP_CTX c) {
    {   /* 0099de00 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de05 PUSH 0x9fa958 */
        uint32_t v_ = 0x9fa958u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93c0u;  /* 0099de0a MOV ECX,0xad93c0 */
    {   /* 0099de0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99de14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99de0fu; recomp_jump(c, 0x99de14u); return;
}
__attribute__((noinline)) void fn_0099de14(X86 *RECOMP_CTX c) {
    {   /* 0099de14 PUSH 0x9df2e0 */
        uint32_t v_ = 0x9df2e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99de1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99de19u; recomp_jump(c, 0x99de1eu); return;
}
__attribute__((noinline)) void fn_0099de1e(X86 *RECOMP_CTX c) {
    {   /* 0099de1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099de1f RET */
}
__attribute__((noinline)) void fn_0099de20(X86 *RECOMP_CTX c) {
    {   /* 0099de20 PUSH 0x44480000 */
        uint32_t v_ = 0x44480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de25 PUSH 0x9fa96c */
        uint32_t v_ = 0x9fa96cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94ecu;  /* 0099de2a MOV ECX,0xad94ec */
    {   /* 0099de2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99de34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99de2fu; recomp_jump(c, 0x99de34u); return;
}
__attribute__((noinline)) void fn_0099de34(X86 *RECOMP_CTX c) {
    {   /* 0099de34 PUSH 0x9df2f0 */
        uint32_t v_ = 0x9df2f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99de3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99de39u; recomp_jump(c, 0x99de3eu); return;
}
__attribute__((noinline)) void fn_0099de3e(X86 *RECOMP_CTX c) {
    {   /* 0099de3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099de3f RET */
}
__attribute__((noinline)) void fn_0099de40(X86 *RECOMP_CTX c) {
    {   /* 0099de40 PUSH 0x43020000 */
        uint32_t v_ = 0x43020000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de45 PUSH 0x9fa980 */
        uint32_t v_ = 0x9fa980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9298u;  /* 0099de4a MOV ECX,0xad9298 */
    {   /* 0099de4f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99de54u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99de4fu; recomp_jump(c, 0x99de54u); return;
}
__attribute__((noinline)) void fn_0099de54(X86 *RECOMP_CTX c) {
    {   /* 0099de54 PUSH 0x9df300 */
        uint32_t v_ = 0x9df300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99de5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99de59u; recomp_jump(c, 0x99de5eu); return;
}
__attribute__((noinline)) void fn_0099de5e(X86 *RECOMP_CTX c) {
    {   /* 0099de5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099de5f RET */
}
__attribute__((noinline)) void fn_0099de60(X86 *RECOMP_CTX c) {
    {   /* 0099de60 PUSH 0x433e0000 */
        uint32_t v_ = 0x433e0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de65 PUSH 0x9fa998 */
        uint32_t v_ = 0x9fa998u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92fcu;  /* 0099de6a MOV ECX,0xad92fc */
    {   /* 0099de6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99de74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99de6fu; recomp_jump(c, 0x99de74u); return;
}
__attribute__((noinline)) void fn_0099de74(X86 *RECOMP_CTX c) {
    {   /* 0099de74 PUSH 0x9df310 */
        uint32_t v_ = 0x9df310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99de7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99de79u; recomp_jump(c, 0x99de7eu); return;
}
__attribute__((noinline)) void fn_0099de7e(X86 *RECOMP_CTX c) {
    {   /* 0099de7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099de7f RET */
}
__attribute__((noinline)) void fn_0099de80(X86 *RECOMP_CTX c) {
    {   /* 0099de80 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de82 PUSH 0x9fa9b0 */
        uint32_t v_ = 0x9fa9b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9530u;  /* 0099de87 MOV ECX,0xad9530 */
    {   /* 0099de8c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99de91u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99de8cu; recomp_jump(c, 0x99de91u); return;
}
__attribute__((noinline)) void fn_0099de91(X86 *RECOMP_CTX c) {
    {   /* 0099de91 PUSH 0x9df320 */
        uint32_t v_ = 0x9df320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099de96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99de9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99de96u; recomp_jump(c, 0x99de9bu); return;
}
__attribute__((noinline)) void fn_0099de9b(X86 *RECOMP_CTX c) {
    {   /* 0099de9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099de9c RET */
}
__attribute__((noinline)) void fn_0099dea0(X86 *RECOMP_CTX c) {
    {   /* 0099dea0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dea2 PUSH 0x9fa9d0 */
        uint32_t v_ = 0x9fa9d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92a0u;  /* 0099dea7 MOV ECX,0xad92a0 */
    {   /* 0099deac CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99deb1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99deacu; recomp_jump(c, 0x99deb1u); return;
}
__attribute__((noinline)) void fn_0099deb1(X86 *RECOMP_CTX c) {
    {   /* 0099deb1 PUSH 0x9df330 */
        uint32_t v_ = 0x9df330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099deb6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99debbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99deb6u; recomp_jump(c, 0x99debbu); return;
}
__attribute__((noinline)) void fn_0099debb(X86 *RECOMP_CTX c) {
    {   /* 0099debb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099debc RET */
}
__attribute__((noinline)) void fn_0099dec0(X86 *RECOMP_CTX c) {
    {   /* 0099dec0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dec2 PUSH 0x9fa9f0 */
        uint32_t v_ = 0x9fa9f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94d4u;  /* 0099dec7 MOV ECX,0xad94d4 */
    {   /* 0099decc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ded1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99deccu; recomp_jump(c, 0x99ded1u); return;
}
__attribute__((noinline)) void fn_0099ded1(X86 *RECOMP_CTX c) {
    {   /* 0099ded1 PUSH 0x9df340 */
        uint32_t v_ = 0x9df340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ded6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dedbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ded6u; recomp_jump(c, 0x99dedbu); return;
}
__attribute__((noinline)) void fn_0099dedb(X86 *RECOMP_CTX c) {
    {   /* 0099dedb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dedc RET */
}
__attribute__((noinline)) void fn_0099dee0(X86 *RECOMP_CTX c) {
    {   /* 0099dee0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dee2 PUSH 0x9faa0c */
        uint32_t v_ = 0x9faa0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92b8u;  /* 0099dee7 MOV ECX,0xad92b8 */
    {   /* 0099deec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99def1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99deecu; recomp_jump(c, 0x99def1u); return;
}
__attribute__((noinline)) void fn_0099def1(X86 *RECOMP_CTX c) {
    {   /* 0099def1 PUSH 0x9df350 */
        uint32_t v_ = 0x9df350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099def6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99defbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99def6u; recomp_jump(c, 0x99defbu); return;
}
__attribute__((noinline)) void fn_0099defb(X86 *RECOMP_CTX c) {
    {   /* 0099defb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099defc RET */
}
__attribute__((noinline)) void fn_0099df00(X86 *RECOMP_CTX c) {
    {   /* 0099df00 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df05 PUSH 0x9faa24 */
        uint32_t v_ = 0x9faa24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad95ecu;  /* 0099df0a MOV ECX,0xad95ec */
    {   /* 0099df0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99df14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99df0fu; recomp_jump(c, 0x99df14u); return;
}
__attribute__((noinline)) void fn_0099df14(X86 *RECOMP_CTX c) {
    {   /* 0099df14 PUSH 0x9df360 */
        uint32_t v_ = 0x9df360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99df1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99df19u; recomp_jump(c, 0x99df1eu); return;
}
__attribute__((noinline)) void fn_0099df1e(X86 *RECOMP_CTX c) {
    {   /* 0099df1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099df1f RET */
}
__attribute__((noinline)) void fn_0099df20(X86 *RECOMP_CTX c) {
    {   /* 0099df20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df22 PUSH 0x9faa44 */
        uint32_t v_ = 0x9faa44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92d0u;  /* 0099df27 MOV ECX,0xad92d0 */
    {   /* 0099df2c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99df31u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99df2cu; recomp_jump(c, 0x99df31u); return;
}
__attribute__((noinline)) void fn_0099df31(X86 *RECOMP_CTX c) {
    {   /* 0099df31 PUSH 0x9df370 */
        uint32_t v_ = 0x9df370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99df3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99df36u; recomp_jump(c, 0x99df3bu); return;
}
__attribute__((noinline)) void fn_0099df3b(X86 *RECOMP_CTX c) {
    {   /* 0099df3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099df3c RET */
}
__attribute__((noinline)) void fn_0099df40(X86 *RECOMP_CTX c) {
    {   /* 0099df40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df42 PUSH 0x9faa64 */
        uint32_t v_ = 0x9faa64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9558u;  /* 0099df47 MOV ECX,0xad9558 */
    {   /* 0099df4c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99df51u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99df4cu; recomp_jump(c, 0x99df51u); return;
}
__attribute__((noinline)) void fn_0099df51(X86 *RECOMP_CTX c) {
    {   /* 0099df51 PUSH 0x9df380 */
        uint32_t v_ = 0x9df380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99df5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99df56u; recomp_jump(c, 0x99df5bu); return;
}
__attribute__((noinline)) void fn_0099df5b(X86 *RECOMP_CTX c) {
    {   /* 0099df5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099df5c RET */
}
__attribute__((noinline)) void fn_0099df60(X86 *RECOMP_CTX c) {
    {   /* 0099df60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df62 PUSH 0x9faa7c */
        uint32_t v_ = 0x9faa7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9374u;  /* 0099df67 MOV ECX,0xad9374 */
    {   /* 0099df6c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99df71u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99df6cu; recomp_jump(c, 0x99df71u); return;
}
__attribute__((noinline)) void fn_0099df71(X86 *RECOMP_CTX c) {
    {   /* 0099df71 PUSH 0x9df390 */
        uint32_t v_ = 0x9df390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99df7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99df76u; recomp_jump(c, 0x99df7bu); return;
}
__attribute__((noinline)) void fn_0099df7b(X86 *RECOMP_CTX c) {
    {   /* 0099df7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099df7c RET */
}
__attribute__((noinline)) void fn_0099df80(X86 *RECOMP_CTX c) {
    {   /* 0099df80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df82 PUSH 0x9faaa0 */
        uint32_t v_ = 0x9faaa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9578u;  /* 0099df87 MOV ECX,0xad9578 */
    {   /* 0099df8c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99df91u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99df8cu; recomp_jump(c, 0x99df91u); return;
}
__attribute__((noinline)) void fn_0099df91(X86 *RECOMP_CTX c) {
    {   /* 0099df91 PUSH 0x9df3a0 */
        uint32_t v_ = 0x9df3a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099df96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99df9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99df96u; recomp_jump(c, 0x99df9bu); return;
}
__attribute__((noinline)) void fn_0099df9b(X86 *RECOMP_CTX c) {
    {   /* 0099df9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099df9c RET */
}
__attribute__((noinline)) void fn_0099dfa0(X86 *RECOMP_CTX c) {
    {   /* 0099dfa0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dfa2 PUSH 0x9faac4 */
        uint32_t v_ = 0x9faac4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9390u;  /* 0099dfa7 MOV ECX,0xad9390 */
    {   /* 0099dfac CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dfb1u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99dfacu; recomp_jump(c, 0x99dfb1u); return;
}
__attribute__((noinline)) void fn_0099dfb1(X86 *RECOMP_CTX c) {
    {   /* 0099dfb1 PUSH 0x9df3b0 */
        uint32_t v_ = 0x9df3b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dfb6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dfbbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dfb6u; recomp_jump(c, 0x99dfbbu); return;
}
__attribute__((noinline)) void fn_0099dfbb(X86 *RECOMP_CTX c) {
    {   /* 0099dfbb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dfbc RET */
}
__attribute__((noinline)) void fn_0099dfc0(X86 *RECOMP_CTX c) {
    {   /* 0099dfc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dfc2 PUSH 0x9faae8 */
        uint32_t v_ = 0x9faae8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9540u;  /* 0099dfc7 MOV ECX,0xad9540 */
    {   /* 0099dfcc CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dfd1u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99dfccu; recomp_jump(c, 0x99dfd1u); return;
}
__attribute__((noinline)) void fn_0099dfd1(X86 *RECOMP_CTX c) {
    {   /* 0099dfd1 PUSH 0x9df3c0 */
        uint32_t v_ = 0x9df3c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dfd6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dfdbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dfd6u; recomp_jump(c, 0x99dfdbu); return;
}
__attribute__((noinline)) void fn_0099dfdb(X86 *RECOMP_CTX c) {
    {   /* 0099dfdb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dfdc RET */
}
__attribute__((noinline)) void fn_0099dfe0(X86 *RECOMP_CTX c) {
    {   /* 0099dfe0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dfe2 PUSH 0x9fab0c */
        uint32_t v_ = 0x9fab0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad962cu;  /* 0099dfe7 MOV ECX,0xad962c */
    {   /* 0099dfec CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99dff1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99dfecu; recomp_jump(c, 0x99dff1u); return;
}
__attribute__((noinline)) void fn_0099dff1(X86 *RECOMP_CTX c) {
    {   /* 0099dff1 PUSH 0x9df3d0 */
        uint32_t v_ = 0x9df3d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099dff6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99dffbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99dff6u; recomp_jump(c, 0x99dffbu); return;
}
__attribute__((noinline)) void fn_0099dffb(X86 *RECOMP_CTX c) {
    {   /* 0099dffb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099dffc RET */
}
__attribute__((noinline)) void fn_0099e000(X86 *RECOMP_CTX c) {
    {   /* 0099e000 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e002 PUSH 0x9fab1c */
        uint32_t v_ = 0x9fab1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9550u;  /* 0099e007 MOV ECX,0xad9550 */
    {   /* 0099e00c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e011u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e00cu; recomp_jump(c, 0x99e011u); return;
}
__attribute__((noinline)) void fn_0099e011(X86 *RECOMP_CTX c) {
    {   /* 0099e011 PUSH 0x9df3e0 */
        uint32_t v_ = 0x9df3e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e016 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e01bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e016u; recomp_jump(c, 0x99e01bu); return;
}
__attribute__((noinline)) void fn_0099e01b(X86 *RECOMP_CTX c) {
    {   /* 0099e01b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e01c RET */
}
__attribute__((noinline)) void fn_0099e020(X86 *RECOMP_CTX c) {
    {   /* 0099e020 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e025 PUSH 0x9fab40 */
        uint32_t v_ = 0x9fab40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9304u;  /* 0099e02a MOV ECX,0xad9304 */
    {   /* 0099e02f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e034u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e02fu; recomp_jump(c, 0x99e034u); return;
}
__attribute__((noinline)) void fn_0099e034(X86 *RECOMP_CTX c) {
    {   /* 0099e034 PUSH 0x9df3f0 */
        uint32_t v_ = 0x9df3f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e03eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e039u; recomp_jump(c, 0x99e03eu); return;
}
__attribute__((noinline)) void fn_0099e03e(X86 *RECOMP_CTX c) {
    {   /* 0099e03e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e03f RET */
}
__attribute__((noinline)) void fn_0099e040(X86 *RECOMP_CTX c) {
    {   /* 0099e040 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e042 PUSH 0x9fab50 */
        uint32_t v_ = 0x9fab50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad92a8u;  /* 0099e047 MOV ECX,0xad92a8 */
    {   /* 0099e04c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e051u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e04cu; recomp_jump(c, 0x99e051u); return;
}
__attribute__((noinline)) void fn_0099e051(X86 *RECOMP_CTX c) {
    {   /* 0099e051 PUSH 0x9df400 */
        uint32_t v_ = 0x9df400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e056 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e05bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e056u; recomp_jump(c, 0x99e05bu); return;
}
__attribute__((noinline)) void fn_0099e05b(X86 *RECOMP_CTX c) {
    {   /* 0099e05b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e05c RET */
}
__attribute__((noinline)) void fn_0099e060(X86 *RECOMP_CTX c) {
    {   /* 0099e060 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e062 PUSH 0x9fab6c */
        uint32_t v_ = 0x9fab6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad94dcu;  /* 0099e067 MOV ECX,0xad94dc */
    {   /* 0099e06c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e071u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e06cu; recomp_jump(c, 0x99e071u); return;
}
__attribute__((noinline)) void fn_0099e071(X86 *RECOMP_CTX c) {
    {   /* 0099e071 PUSH 0x9df410 */
        uint32_t v_ = 0x9df410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e076 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e07bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e076u; recomp_jump(c, 0x99e07bu); return;
}
__attribute__((noinline)) void fn_0099e07b(X86 *RECOMP_CTX c) {
    {   /* 0099e07b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e07c RET */
}
__attribute__((noinline)) void fn_0099e080(X86 *RECOMP_CTX c) {
    {   /* 0099e080 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e085 PUSH 0x9fab8c */
        uint32_t v_ = 0x9fab8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad93b8u;  /* 0099e08a MOV ECX,0xad93b8 */
    {   /* 0099e08f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e094u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e08fu; recomp_jump(c, 0x99e094u); return;
}
__attribute__((noinline)) void fn_0099e094(X86 *RECOMP_CTX c) {
    {   /* 0099e094 PUSH 0x9df420 */
        uint32_t v_ = 0x9df420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e09eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e099u; recomp_jump(c, 0x99e09eu); return;
}
__attribute__((noinline)) void fn_0099e09e(X86 *RECOMP_CTX c) {
    {   /* 0099e09e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e09f RET */
}
__attribute__((noinline)) void fn_0099e0a0(X86 *RECOMP_CTX c) {
    {   /* 0099e0a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e0a2 PUSH 0x9faba4 */
        uint32_t v_ = 0x9faba4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9388u;  /* 0099e0a7 MOV ECX,0xad9388 */
    {   /* 0099e0ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e0b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e0acu; recomp_jump(c, 0x99e0b1u); return;
}
__attribute__((noinline)) void fn_0099e0b1(X86 *RECOMP_CTX c) {
    {   /* 0099e0b1 PUSH 0x9df430 */
        uint32_t v_ = 0x9df430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e0b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e0bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e0b6u; recomp_jump(c, 0x99e0bbu); return;
}
__attribute__((noinline)) void fn_0099e0bb(X86 *RECOMP_CTX c) {
    {   /* 0099e0bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e0bc RET */
}
__attribute__((noinline)) void fn_0099e0c0(X86 *RECOMP_CTX c) {
    {   /* 0099e0c0 PUSH 0x9deda0 */
        uint32_t v_ = 0x9deda0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e0c5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e0cau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e0c5u; recomp_jump(c, 0x99e0cau); return;
}
__attribute__((noinline)) void fn_0099e0ca(X86 *RECOMP_CTX c) {
    {   /* 0099e0ca POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e0cb RET */
}
__attribute__((noinline)) void fn_0099e0d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb483f0u);  /* 0099e0d0 MOV EAX,dword ptr [0xb483f0] */
    c->r[1] = rd32(0xb483f4u);  /* 0099e0d5 MOV ECX,dword ptr [0xb483f4] */
    c->r[2] = rd32(0xb483f8u);  /* 0099e0db MOV EDX,dword ptr [0xb483f8] */
    wr32(0xad930cu, (uint32_t)(c->r[0]));  /* 0099e0e1 MOV dword ptr [0xad930c],EAX */
    wr32(0xad9310u, (uint32_t)(c->r[1]));  /* 0099e0e6 MOV dword ptr [0xad9310],ECX */
    wr32(0xad9314u, (uint32_t)(c->r[2]));  /* 0099e0ec MOV dword ptr [0xad9314],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e0f2 RET */
}
__attribute__((noinline)) void fn_0099e100(X86 *RECOMP_CTX c) {
    {   /* 0099e100 PUSH 0x9fabdc */
        uint32_t v_ = 0x9fabdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e105 PUSH 0x9fabc8 */
        uint32_t v_ = 0x9fabc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96bcu;  /* 0099e10a MOV ECX,0xad96bc */
    {   /* 0099e10f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e114u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e10fu; recomp_jump(c, 0x99e114u); return;
}
__attribute__((noinline)) void fn_0099e114(X86 *RECOMP_CTX c) {
    {   /* 0099e114 PUSH 0x9df440 */
        uint32_t v_ = 0x9df440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e11eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e119u; recomp_jump(c, 0x99e11eu); return;
}
__attribute__((noinline)) void fn_0099e11e(X86 *RECOMP_CTX c) {
    {   /* 0099e11e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e11f RET */
}
__attribute__((noinline)) void fn_0099e120(X86 *RECOMP_CTX c) {
    {   /* 0099e120 PUSH 0x9fabfc */
        uint32_t v_ = 0x9fabfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e125 PUSH 0x9fabec */
        uint32_t v_ = 0x9fabecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96d4u;  /* 0099e12a MOV ECX,0xad96d4 */
    {   /* 0099e12f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e134u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e12fu; recomp_jump(c, 0x99e134u); return;
}
__attribute__((noinline)) void fn_0099e134(X86 *RECOMP_CTX c) {
    {   /* 0099e134 PUSH 0x9df450 */
        uint32_t v_ = 0x9df450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e13eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e139u; recomp_jump(c, 0x99e13eu); return;
}
__attribute__((noinline)) void fn_0099e13e(X86 *RECOMP_CTX c) {
    {   /* 0099e13e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e13f RET */
}
__attribute__((noinline)) void fn_0099e140(X86 *RECOMP_CTX c) {
    {   /* 0099e140 PUSH 0x9fac18 */
        uint32_t v_ = 0x9fac18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e145 PUSH 0x9fac08 */
        uint32_t v_ = 0x9fac08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96e4u;  /* 0099e14a MOV ECX,0xad96e4 */
    {   /* 0099e14f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e154u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e14fu; recomp_jump(c, 0x99e154u); return;
}
__attribute__((noinline)) void fn_0099e154(X86 *RECOMP_CTX c) {
    {   /* 0099e154 PUSH 0x9df460 */
        uint32_t v_ = 0x9df460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e15eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e159u; recomp_jump(c, 0x99e15eu); return;
}
__attribute__((noinline)) void fn_0099e15e(X86 *RECOMP_CTX c) {
    {   /* 0099e15e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e15f RET */
}
__attribute__((noinline)) void fn_0099e160(X86 *RECOMP_CTX c) {
    {   /* 0099e160 PUSH 0x9fac34 */
        uint32_t v_ = 0x9fac34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e165 PUSH 0x9fac24 */
        uint32_t v_ = 0x9fac24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9674u;  /* 0099e16a MOV ECX,0xad9674 */
    {   /* 0099e16f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e174u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e16fu; recomp_jump(c, 0x99e174u); return;
}
__attribute__((noinline)) void fn_0099e174(X86 *RECOMP_CTX c) {
    {   /* 0099e174 PUSH 0x9df470 */
        uint32_t v_ = 0x9df470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e17eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e179u; recomp_jump(c, 0x99e17eu); return;
}
__attribute__((noinline)) void fn_0099e17e(X86 *RECOMP_CTX c) {
    {   /* 0099e17e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e17f RET */
}
__attribute__((noinline)) void fn_0099e180(X86 *RECOMP_CTX c) {
    {   /* 0099e180 PUSH 0x9fac54 */
        uint32_t v_ = 0x9fac54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e185 PUSH 0x9fac40 */
        uint32_t v_ = 0x9fac40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96ccu;  /* 0099e18a MOV ECX,0xad96cc */
    {   /* 0099e18f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e194u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e18fu; recomp_jump(c, 0x99e194u); return;
}
__attribute__((noinline)) void fn_0099e194(X86 *RECOMP_CTX c) {
    {   /* 0099e194 PUSH 0x9df480 */
        uint32_t v_ = 0x9df480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e19eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e199u; recomp_jump(c, 0x99e19eu); return;
}
__attribute__((noinline)) void fn_0099e19e(X86 *RECOMP_CTX c) {
    {   /* 0099e19e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e19f RET */
}
__attribute__((noinline)) void fn_0099e1a0(X86 *RECOMP_CTX c) {
    {   /* 0099e1a0 PUSH 0x9fac70 */
        uint32_t v_ = 0x9fac70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e1a5 PUSH 0x9fac60 */
        uint32_t v_ = 0x9fac60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad975cu;  /* 0099e1aa MOV ECX,0xad975c */
    {   /* 0099e1af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e1b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e1afu; recomp_jump(c, 0x99e1b4u); return;
}
__attribute__((noinline)) void fn_0099e1b4(X86 *RECOMP_CTX c) {
    {   /* 0099e1b4 PUSH 0x9df490 */
        uint32_t v_ = 0x9df490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e1b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e1beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e1b9u; recomp_jump(c, 0x99e1beu); return;
}
__attribute__((noinline)) void fn_0099e1be(X86 *RECOMP_CTX c) {
    {   /* 0099e1be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e1bf RET */
}
__attribute__((noinline)) void fn_0099e1c0(X86 *RECOMP_CTX c) {
    {   /* 0099e1c0 PUSH 0x9fac90 */
        uint32_t v_ = 0x9fac90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e1c5 PUSH 0x9fac7c */
        uint32_t v_ = 0x9fac7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96fcu;  /* 0099e1ca MOV ECX,0xad96fc */
    {   /* 0099e1cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e1d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e1cfu; recomp_jump(c, 0x99e1d4u); return;
}
__attribute__((noinline)) void fn_0099e1d4(X86 *RECOMP_CTX c) {
    {   /* 0099e1d4 PUSH 0x9df4a0 */
        uint32_t v_ = 0x9df4a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e1d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e1deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e1d9u; recomp_jump(c, 0x99e1deu); return;
}
__attribute__((noinline)) void fn_0099e1de(X86 *RECOMP_CTX c) {
    {   /* 0099e1de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e1df RET */
}
__attribute__((noinline)) void fn_0099e1e0(X86 *RECOMP_CTX c) {
    {   /* 0099e1e0 PUSH 0x9facb0 */
        uint32_t v_ = 0x9facb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e1e5 PUSH 0x9faca0 */
        uint32_t v_ = 0x9faca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad974cu;  /* 0099e1ea MOV ECX,0xad974c */
    {   /* 0099e1ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e1f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e1efu; recomp_jump(c, 0x99e1f4u); return;
}
__attribute__((noinline)) void fn_0099e1f4(X86 *RECOMP_CTX c) {
    {   /* 0099e1f4 PUSH 0x9df4b0 */
        uint32_t v_ = 0x9df4b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e1f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e1feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e1f9u; recomp_jump(c, 0x99e1feu); return;
}
__attribute__((noinline)) void fn_0099e1fe(X86 *RECOMP_CTX c) {
    {   /* 0099e1fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e1ff RET */
}
__attribute__((noinline)) void fn_0099e200(X86 *RECOMP_CTX c) {
    {   /* 0099e200 PUSH 0x9faccc */
        uint32_t v_ = 0x9facccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e205 PUSH 0x9facbc */
        uint32_t v_ = 0x9facbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9724u;  /* 0099e20a MOV ECX,0xad9724 */
    {   /* 0099e20f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e214u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e20fu; recomp_jump(c, 0x99e214u); return;
}
__attribute__((noinline)) void fn_0099e214(X86 *RECOMP_CTX c) {
    {   /* 0099e214 PUSH 0x9df4c0 */
        uint32_t v_ = 0x9df4c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e21eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e219u; recomp_jump(c, 0x99e21eu); return;
}
__attribute__((noinline)) void fn_0099e21e(X86 *RECOMP_CTX c) {
    {   /* 0099e21e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e21f RET */
}
__attribute__((noinline)) void fn_0099e220(X86 *RECOMP_CTX c) {
    {   /* 0099e220 PUSH 0x9face8 */
        uint32_t v_ = 0x9face8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e225 PUSH 0x9facd8 */
        uint32_t v_ = 0x9facd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9744u;  /* 0099e22a MOV ECX,0xad9744 */
    {   /* 0099e22f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e234u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e22fu; recomp_jump(c, 0x99e234u); return;
}
__attribute__((noinline)) void fn_0099e234(X86 *RECOMP_CTX c) {
    {   /* 0099e234 PUSH 0x9df4d0 */
        uint32_t v_ = 0x9df4d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e239 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e23eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e239u; recomp_jump(c, 0x99e23eu); return;
}
__attribute__((noinline)) void fn_0099e23e(X86 *RECOMP_CTX c) {
    {   /* 0099e23e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e23f RET */
}
__attribute__((noinline)) void fn_0099e240(X86 *RECOMP_CTX c) {
    {   /* 0099e240 PUSH 0x9fad04 */
        uint32_t v_ = 0x9fad04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e245 PUSH 0x9facf4 */
        uint32_t v_ = 0x9facf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad963cu;  /* 0099e24a MOV ECX,0xad963c */
    {   /* 0099e24f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e254u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e24fu; recomp_jump(c, 0x99e254u); return;
}
__attribute__((noinline)) void fn_0099e254(X86 *RECOMP_CTX c) {
    {   /* 0099e254 PUSH 0x9df4e0 */
        uint32_t v_ = 0x9df4e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e25eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e259u; recomp_jump(c, 0x99e25eu); return;
}
__attribute__((noinline)) void fn_0099e25e(X86 *RECOMP_CTX c) {
    {   /* 0099e25e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e25f RET */
}
__attribute__((noinline)) void fn_0099e260(X86 *RECOMP_CTX c) {
    {   /* 0099e260 PUSH 0x9fad24 */
        uint32_t v_ = 0x9fad24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e265 PUSH 0x9fad10 */
        uint32_t v_ = 0x9fad10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad972cu;  /* 0099e26a MOV ECX,0xad972c */
    {   /* 0099e26f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e274u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e26fu; recomp_jump(c, 0x99e274u); return;
}
__attribute__((noinline)) void fn_0099e274(X86 *RECOMP_CTX c) {
    {   /* 0099e274 PUSH 0x9df4f0 */
        uint32_t v_ = 0x9df4f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e279 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e27eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e279u; recomp_jump(c, 0x99e27eu); return;
}
__attribute__((noinline)) void fn_0099e27e(X86 *RECOMP_CTX c) {
    {   /* 0099e27e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e27f RET */
}
__attribute__((noinline)) void fn_0099e280(X86 *RECOMP_CTX c) {
    {   /* 0099e280 PUSH 0x9fad40 */
        uint32_t v_ = 0x9fad40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e285 PUSH 0x9fad34 */
        uint32_t v_ = 0x9fad34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad971cu;  /* 0099e28a MOV ECX,0xad971c */
    {   /* 0099e28f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e294u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e28fu; recomp_jump(c, 0x99e294u); return;
}
__attribute__((noinline)) void fn_0099e294(X86 *RECOMP_CTX c) {
    {   /* 0099e294 PUSH 0x9df500 */
        uint32_t v_ = 0x9df500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e299 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e29eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e299u; recomp_jump(c, 0x99e29eu); return;
}
__attribute__((noinline)) void fn_0099e29e(X86 *RECOMP_CTX c) {
    {   /* 0099e29e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e29f RET */
}
__attribute__((noinline)) void fn_0099e2a0(X86 *RECOMP_CTX c) {
    {   /* 0099e2a0 PUSH 0x9fad54 */
        uint32_t v_ = 0x9fad54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e2a5 PUSH 0x9fad48 */
        uint32_t v_ = 0x9fad48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad970cu;  /* 0099e2aa MOV ECX,0xad970c */
    {   /* 0099e2af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e2b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e2afu; recomp_jump(c, 0x99e2b4u); return;
}
__attribute__((noinline)) void fn_0099e2b4(X86 *RECOMP_CTX c) {
    {   /* 0099e2b4 PUSH 0x9df510 */
        uint32_t v_ = 0x9df510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e2b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e2beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e2b9u; recomp_jump(c, 0x99e2beu); return;
}
__attribute__((noinline)) void fn_0099e2be(X86 *RECOMP_CTX c) {
    {   /* 0099e2be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e2bf RET */
}
__attribute__((noinline)) void fn_0099e2c0(X86 *RECOMP_CTX c) {
    {   /* 0099e2c0 PUSH 0x9fad68 */
        uint32_t v_ = 0x9fad68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e2c5 PUSH 0x9fad5c */
        uint32_t v_ = 0x9fad5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9704u;  /* 0099e2ca MOV ECX,0xad9704 */
    {   /* 0099e2cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e2d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e2cfu; recomp_jump(c, 0x99e2d4u); return;
}
__attribute__((noinline)) void fn_0099e2d4(X86 *RECOMP_CTX c) {
    {   /* 0099e2d4 PUSH 0x9df520 */
        uint32_t v_ = 0x9df520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e2d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e2deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e2d9u; recomp_jump(c, 0x99e2deu); return;
}
__attribute__((noinline)) void fn_0099e2de(X86 *RECOMP_CTX c) {
    {   /* 0099e2de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e2df RET */
}
__attribute__((noinline)) void fn_0099e2e0(X86 *RECOMP_CTX c) {
    {   /* 0099e2e0 PUSH 0x9fad7c */
        uint32_t v_ = 0x9fad7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e2e5 PUSH 0x9fad70 */
        uint32_t v_ = 0x9fad70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad973cu;  /* 0099e2ea MOV ECX,0xad973c */
    {   /* 0099e2ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e2f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e2efu; recomp_jump(c, 0x99e2f4u); return;
}
__attribute__((noinline)) void fn_0099e2f4(X86 *RECOMP_CTX c) {
    {   /* 0099e2f4 PUSH 0x9df530 */
        uint32_t v_ = 0x9df530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e2f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e2feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e2f9u; recomp_jump(c, 0x99e2feu); return;
}
__attribute__((noinline)) void fn_0099e2fe(X86 *RECOMP_CTX c) {
    {   /* 0099e2fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e2ff RET */
}
__attribute__((noinline)) void fn_0099e300(X86 *RECOMP_CTX c) {
    {   /* 0099e300 PUSH 0x9fad90 */
        uint32_t v_ = 0x9fad90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e305 PUSH 0x9fad84 */
        uint32_t v_ = 0x9fad84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad964cu;  /* 0099e30a MOV ECX,0xad964c */
    {   /* 0099e30f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e314u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e30fu; recomp_jump(c, 0x99e314u); return;
}
__attribute__((noinline)) void fn_0099e314(X86 *RECOMP_CTX c) {
    {   /* 0099e314 PUSH 0x9df540 */
        uint32_t v_ = 0x9df540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e319 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e31eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e319u; recomp_jump(c, 0x99e31eu); return;
}
__attribute__((noinline)) void fn_0099e31e(X86 *RECOMP_CTX c) {
    {   /* 0099e31e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e31f RET */
}
__attribute__((noinline)) void fn_0099e320(X86 *RECOMP_CTX c) {
    {   /* 0099e320 PUSH 0x9fada4 */
        uint32_t v_ = 0x9fada4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e325 PUSH 0x9fad98 */
        uint32_t v_ = 0x9fad98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96dcu;  /* 0099e32a MOV ECX,0xad96dc */
    {   /* 0099e32f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e334u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e32fu; recomp_jump(c, 0x99e334u); return;
}
__attribute__((noinline)) void fn_0099e334(X86 *RECOMP_CTX c) {
    {   /* 0099e334 PUSH 0x9df550 */
        uint32_t v_ = 0x9df550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e33eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e339u; recomp_jump(c, 0x99e33eu); return;
}
__attribute__((noinline)) void fn_0099e33e(X86 *RECOMP_CTX c) {
    {   /* 0099e33e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e33f RET */
}
__attribute__((noinline)) void fn_0099e340(X86 *RECOMP_CTX c) {
    {   /* 0099e340 PUSH 0x9fadb8 */
        uint32_t v_ = 0x9fadb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e345 PUSH 0x9fadac */
        uint32_t v_ = 0x9fadacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9664u;  /* 0099e34a MOV ECX,0xad9664 */
    {   /* 0099e34f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e354u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e34fu; recomp_jump(c, 0x99e354u); return;
}
__attribute__((noinline)) void fn_0099e354(X86 *RECOMP_CTX c) {
    {   /* 0099e354 PUSH 0x9df560 */
        uint32_t v_ = 0x9df560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e35eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e359u; recomp_jump(c, 0x99e35eu); return;
}
__attribute__((noinline)) void fn_0099e35e(X86 *RECOMP_CTX c) {
    {   /* 0099e35e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e35f RET */
}
__attribute__((noinline)) void fn_0099e360(X86 *RECOMP_CTX c) {
    {   /* 0099e360 PUSH 0x9fadd8 */
        uint32_t v_ = 0x9fadd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e365 PUSH 0x9fadc0 */
        uint32_t v_ = 0x9fadc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9714u;  /* 0099e36a MOV ECX,0xad9714 */
    {   /* 0099e36f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e374u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e36fu; recomp_jump(c, 0x99e374u); return;
}
__attribute__((noinline)) void fn_0099e374(X86 *RECOMP_CTX c) {
    {   /* 0099e374 PUSH 0x9df570 */
        uint32_t v_ = 0x9df570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e37eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e379u; recomp_jump(c, 0x99e37eu); return;
}
__attribute__((noinline)) void fn_0099e37e(X86 *RECOMP_CTX c) {
    {   /* 0099e37e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e37f RET */
}
__attribute__((noinline)) void fn_0099e380(X86 *RECOMP_CTX c) {
    {   /* 0099e380 PUSH 0x9fae08 */
        uint32_t v_ = 0x9fae08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e385 PUSH 0x9fadec */
        uint32_t v_ = 0x9fadecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad966cu;  /* 0099e38a MOV ECX,0xad966c */
    {   /* 0099e38f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e394u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e38fu; recomp_jump(c, 0x99e394u); return;
}
__attribute__((noinline)) void fn_0099e394(X86 *RECOMP_CTX c) {
    {   /* 0099e394 PUSH 0x9df580 */
        uint32_t v_ = 0x9df580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e39eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e399u; recomp_jump(c, 0x99e39eu); return;
}
__attribute__((noinline)) void fn_0099e39e(X86 *RECOMP_CTX c) {
    {   /* 0099e39e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e39f RET */
}
__attribute__((noinline)) void fn_0099e3a0(X86 *RECOMP_CTX c) {
    {   /* 0099e3a0 PUSH 0x9fae34 */
        uint32_t v_ = 0x9fae34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e3a5 PUSH 0x9fae1c */
        uint32_t v_ = 0x9fae1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9654u;  /* 0099e3aa MOV ECX,0xad9654 */
    {   /* 0099e3af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e3b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e3afu; recomp_jump(c, 0x99e3b4u); return;
}
__attribute__((noinline)) void fn_0099e3b4(X86 *RECOMP_CTX c) {
    {   /* 0099e3b4 PUSH 0x9df590 */
        uint32_t v_ = 0x9df590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e3b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e3beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e3b9u; recomp_jump(c, 0x99e3beu); return;
}
__attribute__((noinline)) void fn_0099e3be(X86 *RECOMP_CTX c) {
    {   /* 0099e3be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e3bf RET */
}
__attribute__((noinline)) void fn_0099e3c0(X86 *RECOMP_CTX c) {
    {   /* 0099e3c0 PUSH 0x9fae58 */
        uint32_t v_ = 0x9fae58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e3c5 PUSH 0x9fae44 */
        uint32_t v_ = 0x9fae44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9694u;  /* 0099e3ca MOV ECX,0xad9694 */
    {   /* 0099e3cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e3d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e3cfu; recomp_jump(c, 0x99e3d4u); return;
}
__attribute__((noinline)) void fn_0099e3d4(X86 *RECOMP_CTX c) {
    {   /* 0099e3d4 PUSH 0x9df5a0 */
        uint32_t v_ = 0x9df5a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e3d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e3deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e3d9u; recomp_jump(c, 0x99e3deu); return;
}
__attribute__((noinline)) void fn_0099e3de(X86 *RECOMP_CTX c) {
    {   /* 0099e3de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e3df RET */
}
__attribute__((noinline)) void fn_0099e3e0(X86 *RECOMP_CTX c) {
    {   /* 0099e3e0 PUSH 0x9fae80 */
        uint32_t v_ = 0x9fae80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e3e5 PUSH 0x9fae68 */
        uint32_t v_ = 0x9fae68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9684u;  /* 0099e3ea MOV ECX,0xad9684 */
    {   /* 0099e3ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e3f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e3efu; recomp_jump(c, 0x99e3f4u); return;
}
__attribute__((noinline)) void fn_0099e3f4(X86 *RECOMP_CTX c) {
    {   /* 0099e3f4 PUSH 0x9df5b0 */
        uint32_t v_ = 0x9df5b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e3f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e3feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e3f9u; recomp_jump(c, 0x99e3feu); return;
}
__attribute__((noinline)) void fn_0099e3fe(X86 *RECOMP_CTX c) {
    {   /* 0099e3fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e3ff RET */
}
__attribute__((noinline)) void fn_0099e400(X86 *RECOMP_CTX c) {
    {   /* 0099e400 PUSH 0x9faeac */
        uint32_t v_ = 0x9faeacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e405 PUSH 0x9fae90 */
        uint32_t v_ = 0x9fae90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad968cu;  /* 0099e40a MOV ECX,0xad968c */
    {   /* 0099e40f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e414u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e40fu; recomp_jump(c, 0x99e414u); return;
}
__attribute__((noinline)) void fn_0099e414(X86 *RECOMP_CTX c) {
    {   /* 0099e414 PUSH 0x9df5c0 */
        uint32_t v_ = 0x9df5c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e41eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e419u; recomp_jump(c, 0x99e41eu); return;
}
__attribute__((noinline)) void fn_0099e41e(X86 *RECOMP_CTX c) {
    {   /* 0099e41e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e41f RET */
}
__attribute__((noinline)) void fn_0099e420(X86 *RECOMP_CTX c) {
    {   /* 0099e420 PUSH 0x9faee0 */
        uint32_t v_ = 0x9faee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e425 PUSH 0x9faec4 */
        uint32_t v_ = 0x9faec4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96c4u;  /* 0099e42a MOV ECX,0xad96c4 */
    {   /* 0099e42f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e434u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e42fu; recomp_jump(c, 0x99e434u); return;
}
__attribute__((noinline)) void fn_0099e434(X86 *RECOMP_CTX c) {
    {   /* 0099e434 PUSH 0x9df5d0 */
        uint32_t v_ = 0x9df5d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e439u; recomp_jump(c, 0x99e43eu); return;
}
__attribute__((noinline)) void fn_0099e43e(X86 *RECOMP_CTX c) {
    {   /* 0099e43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e43f RET */
}
__attribute__((noinline)) void fn_0099e440(X86 *RECOMP_CTX c) {
    {   /* 0099e440 PUSH 0x9faf08 */
        uint32_t v_ = 0x9faf08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e445 PUSH 0x9faef4 */
        uint32_t v_ = 0x9faef4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad967cu;  /* 0099e44a MOV ECX,0xad967c */
    {   /* 0099e44f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e454u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e44fu; recomp_jump(c, 0x99e454u); return;
}
__attribute__((noinline)) void fn_0099e454(X86 *RECOMP_CTX c) {
    {   /* 0099e454 PUSH 0x9df5e0 */
        uint32_t v_ = 0x9df5e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e45eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e459u; recomp_jump(c, 0x99e45eu); return;
}
__attribute__((noinline)) void fn_0099e45e(X86 *RECOMP_CTX c) {
    {   /* 0099e45e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e45f RET */
}
__attribute__((noinline)) void fn_0099e460(X86 *RECOMP_CTX c) {
    {   /* 0099e460 PUSH 0x9faf28 */
        uint32_t v_ = 0x9faf28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e465 PUSH 0x9faf14 */
        uint32_t v_ = 0x9faf14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9644u;  /* 0099e46a MOV ECX,0xad9644 */
    {   /* 0099e46f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e474u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e46fu; recomp_jump(c, 0x99e474u); return;
}
__attribute__((noinline)) void fn_0099e474(X86 *RECOMP_CTX c) {
    {   /* 0099e474 PUSH 0x9df5f0 */
        uint32_t v_ = 0x9df5f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e47eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e479u; recomp_jump(c, 0x99e47eu); return;
}
__attribute__((noinline)) void fn_0099e47e(X86 *RECOMP_CTX c) {
    {   /* 0099e47e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e47f RET */
}
__attribute__((noinline)) void fn_0099e480(X86 *RECOMP_CTX c) {
    {   /* 0099e480 PUSH 0x9faf50 */
        uint32_t v_ = 0x9faf50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e485 PUSH 0x9faf38 */
        uint32_t v_ = 0x9faf38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9764u;  /* 0099e48a MOV ECX,0xad9764 */
    {   /* 0099e48f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e494u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e48fu; recomp_jump(c, 0x99e494u); return;
}
__attribute__((noinline)) void fn_0099e494(X86 *RECOMP_CTX c) {
    {   /* 0099e494 PUSH 0x9df600 */
        uint32_t v_ = 0x9df600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e499 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e49eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e499u; recomp_jump(c, 0x99e49eu); return;
}
__attribute__((noinline)) void fn_0099e49e(X86 *RECOMP_CTX c) {
    {   /* 0099e49e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e49f RET */
}
__attribute__((noinline)) void fn_0099e4a0(X86 *RECOMP_CTX c) {
    {   /* 0099e4a0 PUSH 0x9faf7c */
        uint32_t v_ = 0x9faf7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e4a5 PUSH 0x9faf64 */
        uint32_t v_ = 0x9faf64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad965cu;  /* 0099e4aa MOV ECX,0xad965c */
    {   /* 0099e4af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e4b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e4afu; recomp_jump(c, 0x99e4b4u); return;
}
__attribute__((noinline)) void fn_0099e4b4(X86 *RECOMP_CTX c) {
    {   /* 0099e4b4 PUSH 0x9df610 */
        uint32_t v_ = 0x9df610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e4b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e4beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e4b9u; recomp_jump(c, 0x99e4beu); return;
}
__attribute__((noinline)) void fn_0099e4be(X86 *RECOMP_CTX c) {
    {   /* 0099e4be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e4bf RET */
}
__attribute__((noinline)) void fn_0099e4c0(X86 *RECOMP_CTX c) {
    {   /* 0099e4c0 PUSH 0x9fafac */
        uint32_t v_ = 0x9fafacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e4c5 PUSH 0x9faf90 */
        uint32_t v_ = 0x9faf90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad969cu;  /* 0099e4ca MOV ECX,0xad969c */
    {   /* 0099e4cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e4d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e4cfu; recomp_jump(c, 0x99e4d4u); return;
}
__attribute__((noinline)) void fn_0099e4d4(X86 *RECOMP_CTX c) {
    {   /* 0099e4d4 PUSH 0x9df620 */
        uint32_t v_ = 0x9df620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e4d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e4deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e4d9u; recomp_jump(c, 0x99e4deu); return;
}
__attribute__((noinline)) void fn_0099e4de(X86 *RECOMP_CTX c) {
    {   /* 0099e4de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e4df RET */
}
__attribute__((noinline)) void fn_0099e4e0(X86 *RECOMP_CTX c) {
    {   /* 0099e4e0 PUSH 0x9fafdc */
        uint32_t v_ = 0x9fafdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e4e5 PUSH 0x9fafc0 */
        uint32_t v_ = 0x9fafc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9754u;  /* 0099e4ea MOV ECX,0xad9754 */
    {   /* 0099e4ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e4f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e4efu; recomp_jump(c, 0x99e4f4u); return;
}
__attribute__((noinline)) void fn_0099e4f4(X86 *RECOMP_CTX c) {
    {   /* 0099e4f4 PUSH 0x9df630 */
        uint32_t v_ = 0x9df630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e4f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e4feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e4f9u; recomp_jump(c, 0x99e4feu); return;
}
__attribute__((noinline)) void fn_0099e4fe(X86 *RECOMP_CTX c) {
    {   /* 0099e4fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e4ff RET */
}
__attribute__((noinline)) void fn_0099e500(X86 *RECOMP_CTX c) {
    {   /* 0099e500 PUSH 0x9fb00c */
        uint32_t v_ = 0x9fb00cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e505 PUSH 0x9faff0 */
        uint32_t v_ = 0x9faff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9734u;  /* 0099e50a MOV ECX,0xad9734 */
    {   /* 0099e50f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e514u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e50fu; recomp_jump(c, 0x99e514u); return;
}
__attribute__((noinline)) void fn_0099e514(X86 *RECOMP_CTX c) {
    {   /* 0099e514 PUSH 0x9df640 */
        uint32_t v_ = 0x9df640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e51eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e519u; recomp_jump(c, 0x99e51eu); return;
}
__attribute__((noinline)) void fn_0099e51e(X86 *RECOMP_CTX c) {
    {   /* 0099e51e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e51f RET */
}
__attribute__((noinline)) void fn_0099e520(X86 *RECOMP_CTX c) {
    {   /* 0099e520 PUSH 0x9fb038 */
        uint32_t v_ = 0x9fb038u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e525 PUSH 0x9fb020 */
        uint32_t v_ = 0x9fb020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96acu;  /* 0099e52a MOV ECX,0xad96ac */
    {   /* 0099e52f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e534u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e52fu; recomp_jump(c, 0x99e534u); return;
}
__attribute__((noinline)) void fn_0099e534(X86 *RECOMP_CTX c) {
    {   /* 0099e534 PUSH 0x9df650 */
        uint32_t v_ = 0x9df650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e53eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e539u; recomp_jump(c, 0x99e53eu); return;
}
__attribute__((noinline)) void fn_0099e53e(X86 *RECOMP_CTX c) {
    {   /* 0099e53e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e53f RET */
}
__attribute__((noinline)) void fn_0099e540(X86 *RECOMP_CTX c) {
    {   /* 0099e540 PUSH 0x9fb05c */
        uint32_t v_ = 0x9fb05cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e545 PUSH 0x9fb04c */
        uint32_t v_ = 0x9fb04cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96ecu;  /* 0099e54a MOV ECX,0xad96ec */
    {   /* 0099e54f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e554u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e54fu; recomp_jump(c, 0x99e554u); return;
}
__attribute__((noinline)) void fn_0099e554(X86 *RECOMP_CTX c) {
    {   /* 0099e554 PUSH 0x9df660 */
        uint32_t v_ = 0x9df660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e55eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e559u; recomp_jump(c, 0x99e55eu); return;
}
__attribute__((noinline)) void fn_0099e55e(X86 *RECOMP_CTX c) {
    {   /* 0099e55e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e55f RET */
}
__attribute__((noinline)) void fn_0099e560(X86 *RECOMP_CTX c) {
    {   /* 0099e560 PUSH 0x9fb074 */
        uint32_t v_ = 0x9fb074u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e565 PUSH 0x9fb064 */
        uint32_t v_ = 0x9fb064u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96b4u;  /* 0099e56a MOV ECX,0xad96b4 */
    {   /* 0099e56f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e574u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e56fu; recomp_jump(c, 0x99e574u); return;
}
__attribute__((noinline)) void fn_0099e574(X86 *RECOMP_CTX c) {
    {   /* 0099e574 PUSH 0x9df670 */
        uint32_t v_ = 0x9df670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e57eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e579u; recomp_jump(c, 0x99e57eu); return;
}
__attribute__((noinline)) void fn_0099e57e(X86 *RECOMP_CTX c) {
    {   /* 0099e57e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e57f RET */
}
__attribute__((noinline)) void fn_0099e580(X86 *RECOMP_CTX c) {
    {   /* 0099e580 PUSH 0x9fb088 */
        uint32_t v_ = 0x9fb088u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e585 PUSH 0x9fb07c */
        uint32_t v_ = 0x9fb07cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96f4u;  /* 0099e58a MOV ECX,0xad96f4 */
    {   /* 0099e58f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e594u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e58fu; recomp_jump(c, 0x99e594u); return;
}
__attribute__((noinline)) void fn_0099e594(X86 *RECOMP_CTX c) {
    {   /* 0099e594 PUSH 0x9df680 */
        uint32_t v_ = 0x9df680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e599 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e59eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e599u; recomp_jump(c, 0x99e59eu); return;
}
__attribute__((noinline)) void fn_0099e59e(X86 *RECOMP_CTX c) {
    {   /* 0099e59e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e59f RET */
}
__attribute__((noinline)) void fn_0099e5a0(X86 *RECOMP_CTX c) {
    {   /* 0099e5a0 PUSH 0x9fb0a0 */
        uint32_t v_ = 0x9fb0a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e5a5 PUSH 0x9fb090 */
        uint32_t v_ = 0x9fb090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad96a4u;  /* 0099e5aa MOV ECX,0xad96a4 */
    {   /* 0099e5af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e5b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99e5afu; recomp_jump(c, 0x99e5b4u); return;
}
__attribute__((noinline)) void fn_0099e5b4(X86 *RECOMP_CTX c) {
    {   /* 0099e5b4 PUSH 0x9df690 */
        uint32_t v_ = 0x9df690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e5b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e5beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e5b9u; recomp_jump(c, 0x99e5beu); return;
}
__attribute__((noinline)) void fn_0099e5be(X86 *RECOMP_CTX c) {
    {   /* 0099e5be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e5bf RET */
}
__attribute__((noinline)) void fn_0099e5c0(X86 *RECOMP_CTX c) {
    {   /* 0099e5c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e5c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99e5c0u; recomp_jump(c, 0x99e5c5u); return;
}
__attribute__((noinline)) void fn_0099e5c5(X86 *RECOMP_CTX c) {
    wr32(0xad97d4u, (uint32_t)(c->r[0]));  /* 0099e5c5 MOV dword ptr [0xad97d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e5ca RET */
}
__attribute__((noinline)) void fn_0099e5d0(X86 *RECOMP_CTX c) {
    {   /* 0099e5d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e5d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99e5d0u; recomp_jump(c, 0x99e5d5u); return;
}
__attribute__((noinline)) void fn_0099e5d5(X86 *RECOMP_CTX c) {
    wr32(0xad97a0u, (uint32_t)(c->r[0]));  /* 0099e5d5 MOV dword ptr [0xad97a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e5da RET */
}
__attribute__((noinline)) void fn_0099e5e0(X86 *RECOMP_CTX c) {
    {   /* 0099e5e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e5e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99e5e0u; recomp_jump(c, 0x99e5e5u); return;
}
__attribute__((noinline)) void fn_0099e5e5(X86 *RECOMP_CTX c) {
    wr32(0xad97c8u, (uint32_t)(c->r[0]));  /* 0099e5e5 MOV dword ptr [0xad97c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e5ea RET */
}
__attribute__((noinline)) void fn_0099e5f0(X86 *RECOMP_CTX c) {
    {   /* 0099e5f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e5f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99e5f0u; recomp_jump(c, 0x99e5f5u); return;
}
__attribute__((noinline)) void fn_0099e5f5(X86 *RECOMP_CTX c) {
    wr32(0xad9878u, (uint32_t)(c->r[0]));  /* 0099e5f5 MOV dword ptr [0xad9878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e5fa RET */
}
__attribute__((noinline)) void fn_0099e600(X86 *RECOMP_CTX c) {
    {   /* 0099e600 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e605u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99e600u; recomp_jump(c, 0x99e605u); return;
}
__attribute__((noinline)) void fn_0099e605(X86 *RECOMP_CTX c) {
    wr32(0xad9810u, (uint32_t)(c->r[0]));  /* 0099e605 MOV dword ptr [0xad9810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e60a RET */
}
__attribute__((noinline)) void fn_0099e610(X86 *RECOMP_CTX c) {
    {   /* 0099e610 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e615u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99e610u; recomp_jump(c, 0x99e615u); return;
}
__attribute__((noinline)) void fn_0099e615(X86 *RECOMP_CTX c) {
    wr32(0xad9794u, (uint32_t)(c->r[0]));  /* 0099e615 MOV dword ptr [0xad9794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e61a RET */
}
__attribute__((noinline)) void fn_0099e620(X86 *RECOMP_CTX c) {
    {   /* 0099e620 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e625u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99e620u; recomp_jump(c, 0x99e625u); return;
}
__attribute__((noinline)) void fn_0099e625(X86 *RECOMP_CTX c) {
    wr32(0xad989cu, (uint32_t)(c->r[0]));  /* 0099e625 MOV dword ptr [0xad989c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e62a RET */
}
__attribute__((noinline)) void fn_0099e630(X86 *RECOMP_CTX c) {
    {   /* 0099e630 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e635u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99e630u; recomp_jump(c, 0x99e635u); return;
}
__attribute__((noinline)) void fn_0099e635(X86 *RECOMP_CTX c) {
    wr32(0xad97a8u, (uint32_t)(c->r[0]));  /* 0099e635 MOV dword ptr [0xad97a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e63a RET */
}
__attribute__((noinline)) void fn_0099e640(X86 *RECOMP_CTX c) {
    {   /* 0099e640 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e645u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99e640u; recomp_jump(c, 0x99e645u); return;
}
__attribute__((noinline)) void fn_0099e645(X86 *RECOMP_CTX c) {
    wr32(0xad97b8u, (uint32_t)(c->r[0]));  /* 0099e645 MOV dword ptr [0xad97b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e64a RET */
}
__attribute__((noinline)) void fn_0099e650(X86 *RECOMP_CTX c) {
    {   /* 0099e650 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e655u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99e650u; recomp_jump(c, 0x99e655u); return;
}
__attribute__((noinline)) void fn_0099e655(X86 *RECOMP_CTX c) {
    wr32(0xad98a0u, (uint32_t)(c->r[0]));  /* 0099e655 MOV dword ptr [0xad98a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e65a RET */
}
__attribute__((noinline)) void fn_0099e660(X86 *RECOMP_CTX c) {
    {   /* 0099e660 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e665u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99e660u; recomp_jump(c, 0x99e665u); return;
}
__attribute__((noinline)) void fn_0099e665(X86 *RECOMP_CTX c) {
    wr32(0xad9868u, (uint32_t)(c->r[0]));  /* 0099e665 MOV dword ptr [0xad9868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e66a RET */
}
__attribute__((noinline)) void fn_0099e670(X86 *RECOMP_CTX c) {
    {   /* 0099e670 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e675u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99e670u; recomp_jump(c, 0x99e675u); return;
}
__attribute__((noinline)) void fn_0099e675(X86 *RECOMP_CTX c) {
    wr32(0xad97b4u, (uint32_t)(c->r[0]));  /* 0099e675 MOV dword ptr [0xad97b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e67a RET */
}
__attribute__((noinline)) void fn_0099e680(X86 *RECOMP_CTX c) {
    {   /* 0099e680 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e685u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99e680u; recomp_jump(c, 0x99e685u); return;
}
__attribute__((noinline)) void fn_0099e685(X86 *RECOMP_CTX c) {
    wr32(0xad9898u, (uint32_t)(c->r[0]));  /* 0099e685 MOV dword ptr [0xad9898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e68a RET */
}
__attribute__((noinline)) void fn_0099e690(X86 *RECOMP_CTX c) {
    {   /* 0099e690 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e695u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99e690u; recomp_jump(c, 0x99e695u); return;
}
__attribute__((noinline)) void fn_0099e695(X86 *RECOMP_CTX c) {
    wr32(0xad97a4u, (uint32_t)(c->r[0]));  /* 0099e695 MOV dword ptr [0xad97a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e69a RET */
}
__attribute__((noinline)) void fn_0099e6a0(X86 *RECOMP_CTX c) {
    {   /* 0099e6a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e6a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99e6a0u; recomp_jump(c, 0x99e6a5u); return;
}
__attribute__((noinline)) void fn_0099e6a5(X86 *RECOMP_CTX c) {
    wr32(0xad97e4u, (uint32_t)(c->r[0]));  /* 0099e6a5 MOV dword ptr [0xad97e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e6aa RET */
}
__attribute__((noinline)) void fn_0099e6b0(X86 *RECOMP_CTX c) {
    {   /* 0099e6b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e6b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99e6b0u; recomp_jump(c, 0x99e6b5u); return;
}
__attribute__((noinline)) void fn_0099e6b5(X86 *RECOMP_CTX c) {
    wr32(0xad9834u, (uint32_t)(c->r[0]));  /* 0099e6b5 MOV dword ptr [0xad9834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e6ba RET */
}
__attribute__((noinline)) void fn_0099e6c0(X86 *RECOMP_CTX c) {
    {   /* 0099e6c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e6c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99e6c0u; recomp_jump(c, 0x99e6c5u); return;
}
__attribute__((noinline)) void fn_0099e6c5(X86 *RECOMP_CTX c) {
    wr32(0xad9830u, (uint32_t)(c->r[0]));  /* 0099e6c5 MOV dword ptr [0xad9830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e6ca RET */
}
__attribute__((noinline)) void fn_0099e6d0(X86 *RECOMP_CTX c) {
    {   /* 0099e6d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e6d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99e6d0u; recomp_jump(c, 0x99e6d5u); return;
}
__attribute__((noinline)) void fn_0099e6d5(X86 *RECOMP_CTX c) {
    wr32(0xad9864u, (uint32_t)(c->r[0]));  /* 0099e6d5 MOV dword ptr [0xad9864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e6da RET */
}
__attribute__((noinline)) void fn_0099e6e0(X86 *RECOMP_CTX c) {
    {   /* 0099e6e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e6e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99e6e0u; recomp_jump(c, 0x99e6e5u); return;
}
__attribute__((noinline)) void fn_0099e6e5(X86 *RECOMP_CTX c) {
    wr32(0xad9824u, (uint32_t)(c->r[0]));  /* 0099e6e5 MOV dword ptr [0xad9824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e6ea RET */
}
__attribute__((noinline)) void fn_0099e6f0(X86 *RECOMP_CTX c) {
    {   /* 0099e6f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e6f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99e6f0u; recomp_jump(c, 0x99e6f5u); return;
}
__attribute__((noinline)) void fn_0099e6f5(X86 *RECOMP_CTX c) {
    wr32(0xad97bcu, (uint32_t)(c->r[0]));  /* 0099e6f5 MOV dword ptr [0xad97bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e6fa RET */
}
__attribute__((noinline)) void fn_0099e700(X86 *RECOMP_CTX c) {
    {   /* 0099e700 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e705u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99e700u; recomp_jump(c, 0x99e705u); return;
}
__attribute__((noinline)) void fn_0099e705(X86 *RECOMP_CTX c) {
    wr32(0xad9874u, (uint32_t)(c->r[0]));  /* 0099e705 MOV dword ptr [0xad9874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e70a RET */
}
__attribute__((noinline)) void fn_0099e710(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad988cu;  /* 0099e710 MOV ECX,0xad988c */
    c->eip = 0x99e715u; recomp_jump(c, 0x6f0c20u); return;  /* 0099e715 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099e720(X86 *RECOMP_CTX c) {
    {   /* 0099e720 PUSH 0x45000000 */
        uint32_t v_ = 0x45000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e725 PUSH 0x9fb258 */
        uint32_t v_ = 0x9fb258u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9884u;  /* 0099e72a MOV ECX,0xad9884 */
    {   /* 0099e72f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e734u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e72fu; recomp_jump(c, 0x99e734u); return;
}
__attribute__((noinline)) void fn_0099e734(X86 *RECOMP_CTX c) {
    {   /* 0099e734 PUSH 0x9df700 */
        uint32_t v_ = 0x9df700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e739 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e73eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e739u; recomp_jump(c, 0x99e73eu); return;
}
__attribute__((noinline)) void fn_0099e73e(X86 *RECOMP_CTX c) {
    {   /* 0099e73e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e73f RET */
}
__attribute__((noinline)) void fn_0099e740(X86 *RECOMP_CTX c) {
    {   /* 0099e740 PUSH 0x40980000 */
        uint32_t v_ = 0x40980000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e745 PUSH 0x9fb270 */
        uint32_t v_ = 0x9fb270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad97f8u;  /* 0099e74a MOV ECX,0xad97f8 */
    {   /* 0099e74f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e754u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e74fu; recomp_jump(c, 0x99e754u); return;
}
__attribute__((noinline)) void fn_0099e754(X86 *RECOMP_CTX c) {
    {   /* 0099e754 PUSH 0x9df710 */
        uint32_t v_ = 0x9df710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e75eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e759u; recomp_jump(c, 0x99e75eu); return;
}
__attribute__((noinline)) void fn_0099e75e(X86 *RECOMP_CTX c) {
    {   /* 0099e75e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e75f RET */
}
__attribute__((noinline)) void fn_0099e760(X86 *RECOMP_CTX c) {
    {   /* 0099e760 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e762 PUSH 0x9fb28c */
        uint32_t v_ = 0x9fb28cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad97f0u;  /* 0099e767 MOV ECX,0xad97f0 */
    {   /* 0099e76c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e771u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e76cu; recomp_jump(c, 0x99e771u); return;
}
__attribute__((noinline)) void fn_0099e771(X86 *RECOMP_CTX c) {
    {   /* 0099e771 PUSH 0x9df720 */
        uint32_t v_ = 0x9df720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e776 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e77bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e776u; recomp_jump(c, 0x99e77bu); return;
}
__attribute__((noinline)) void fn_0099e77b(X86 *RECOMP_CTX c) {
    {   /* 0099e77b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e77c RET */
}
__attribute__((noinline)) void fn_0099e780(X86 *RECOMP_CTX c) {
    {   /* 0099e780 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e782 PUSH 0x9fb2a4 */
        uint32_t v_ = 0x9fb2a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad97acu;  /* 0099e787 MOV ECX,0xad97ac */
    {   /* 0099e78c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e791u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e78cu; recomp_jump(c, 0x99e791u); return;
}
__attribute__((noinline)) void fn_0099e791(X86 *RECOMP_CTX c) {
    {   /* 0099e791 PUSH 0x9df730 */
        uint32_t v_ = 0x9df730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e796 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e79bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e796u; recomp_jump(c, 0x99e79bu); return;
}
__attribute__((noinline)) void fn_0099e79b(X86 *RECOMP_CTX c) {
    {   /* 0099e79b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e79c RET */
}
__attribute__((noinline)) void fn_0099e7a0(X86 *RECOMP_CTX c) {
    {   /* 0099e7a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e7a2 PUSH 0x9fb2bc */
        uint32_t v_ = 0x9fb2bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad984cu;  /* 0099e7a7 MOV ECX,0xad984c */
    {   /* 0099e7ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e7b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e7acu; recomp_jump(c, 0x99e7b1u); return;
}
__attribute__((noinline)) void fn_0099e7b1(X86 *RECOMP_CTX c) {
    {   /* 0099e7b1 PUSH 0x9df740 */
        uint32_t v_ = 0x9df740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e7b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e7bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e7b6u; recomp_jump(c, 0x99e7bbu); return;
}
__attribute__((noinline)) void fn_0099e7bb(X86 *RECOMP_CTX c) {
    {   /* 0099e7bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e7bc RET */
}
__attribute__((noinline)) void fn_0099e7c0(X86 *RECOMP_CTX c) {
    {   /* 0099e7c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e7c2 PUSH 0x9fb2d8 */
        uint32_t v_ = 0x9fb2d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9840u;  /* 0099e7c7 MOV ECX,0xad9840 */
    {   /* 0099e7cc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e7d1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e7ccu; recomp_jump(c, 0x99e7d1u); return;
}
__attribute__((noinline)) void fn_0099e7d1(X86 *RECOMP_CTX c) {
    {   /* 0099e7d1 PUSH 0x9df750 */
        uint32_t v_ = 0x9df750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e7d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e7dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e7d6u; recomp_jump(c, 0x99e7dbu); return;
}
__attribute__((noinline)) void fn_0099e7db(X86 *RECOMP_CTX c) {
    {   /* 0099e7db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e7dc RET */
}
__attribute__((noinline)) void fn_0099e7e0(X86 *RECOMP_CTX c) {
    {   /* 0099e7e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e7e2 PUSH 0x9fb2fc */
        uint32_t v_ = 0x9fb2fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9798u;  /* 0099e7e7 MOV ECX,0xad9798 */
    {   /* 0099e7ec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e7f1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e7ecu; recomp_jump(c, 0x99e7f1u); return;
}
__attribute__((noinline)) void fn_0099e7f1(X86 *RECOMP_CTX c) {
    {   /* 0099e7f1 PUSH 0x9df760 */
        uint32_t v_ = 0x9df760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e7f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e7fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e7f6u; recomp_jump(c, 0x99e7fbu); return;
}
__attribute__((noinline)) void fn_0099e7fb(X86 *RECOMP_CTX c) {
    {   /* 0099e7fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e7fc RET */
}
__attribute__((noinline)) void fn_0099e800(X86 *RECOMP_CTX c) {
    {   /* 0099e800 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e802 PUSH 0x9fb31c */
        uint32_t v_ = 0x9fb31cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9828u;  /* 0099e807 MOV ECX,0xad9828 */
    {   /* 0099e80c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e811u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e80cu; recomp_jump(c, 0x99e811u); return;
}
__attribute__((noinline)) void fn_0099e811(X86 *RECOMP_CTX c) {
    {   /* 0099e811 PUSH 0x9df770 */
        uint32_t v_ = 0x9df770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e816 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e81bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e816u; recomp_jump(c, 0x99e81bu); return;
}
__attribute__((noinline)) void fn_0099e81b(X86 *RECOMP_CTX c) {
    {   /* 0099e81b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e81c RET */
}
__attribute__((noinline)) void fn_0099e820(X86 *RECOMP_CTX c) {
    {   /* 0099e820 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e822 PUSH 0x9fb340 */
        uint32_t v_ = 0x9fb340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9814u;  /* 0099e827 MOV ECX,0xad9814 */
    {   /* 0099e82c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e831u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e82cu; recomp_jump(c, 0x99e831u); return;
}
__attribute__((noinline)) void fn_0099e831(X86 *RECOMP_CTX c) {
    {   /* 0099e831 PUSH 0x9df780 */
        uint32_t v_ = 0x9df780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e836 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e83bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e836u; recomp_jump(c, 0x99e83bu); return;
}
__attribute__((noinline)) void fn_0099e83b(X86 *RECOMP_CTX c) {
    {   /* 0099e83b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e83c RET */
}
__attribute__((noinline)) void fn_0099e840(X86 *RECOMP_CTX c) {
    {   /* 0099e840 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e842 PUSH 0x9fb360 */
        uint32_t v_ = 0x9fb360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9838u;  /* 0099e847 MOV ECX,0xad9838 */
    {   /* 0099e84c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e851u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e84cu; recomp_jump(c, 0x99e851u); return;
}
__attribute__((noinline)) void fn_0099e851(X86 *RECOMP_CTX c) {
    {   /* 0099e851 PUSH 0x9df790 */
        uint32_t v_ = 0x9df790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e856 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e85bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e856u; recomp_jump(c, 0x99e85bu); return;
}
__attribute__((noinline)) void fn_0099e85b(X86 *RECOMP_CTX c) {
    {   /* 0099e85b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e85c RET */
}
__attribute__((noinline)) void fn_0099e860(X86 *RECOMP_CTX c) {
    {   /* 0099e860 PUSH 0x9df6a0 */
        uint32_t v_ = 0x9df6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e865 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e86au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e865u; recomp_jump(c, 0x99e86au); return;
}
__attribute__((noinline)) void fn_0099e86a(X86 *RECOMP_CTX c) {
    {   /* 0099e86a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e86b RET */
}
__attribute__((noinline)) void fn_0099e870(X86 *RECOMP_CTX c) {
    {   /* 0099e870 PUSH 0x9df6d0 */
        uint32_t v_ = 0x9df6d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e875 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e87au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e875u; recomp_jump(c, 0x99e87au); return;
}
__attribute__((noinline)) void fn_0099e87a(X86 *RECOMP_CTX c) {
    {   /* 0099e87a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e87b RET */
}
__attribute__((noinline)) void fn_0099e880(X86 *RECOMP_CTX c) {
    {   /* 0099e880 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e882 PUSH 0x9fb380 */
        uint32_t v_ = 0x9fb380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad97ccu;  /* 0099e887 MOV ECX,0xad97cc */
    {   /* 0099e88c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e891u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99e88cu; recomp_jump(c, 0x99e891u); return;
}
__attribute__((noinline)) void fn_0099e891(X86 *RECOMP_CTX c) {
    {   /* 0099e891 PUSH 0x9df7a0 */
        uint32_t v_ = 0x9df7a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e896 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e89bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e896u; recomp_jump(c, 0x99e89bu); return;
}
__attribute__((noinline)) void fn_0099e89b(X86 *RECOMP_CTX c) {
    {   /* 0099e89b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e89c RET */
}
__attribute__((noinline)) void fn_0099e8a0(X86 *RECOMP_CTX c) {
    {   /* 0099e8a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e8a2 PUSH 0x9fb39c */
        uint32_t v_ = 0x9fb39cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad97e8u;  /* 0099e8a7 MOV ECX,0xad97e8 */
    {   /* 0099e8ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e8b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e8acu; recomp_jump(c, 0x99e8b1u); return;
}
__attribute__((noinline)) void fn_0099e8b1(X86 *RECOMP_CTX c) {
    {   /* 0099e8b1 PUSH 0x9df7b0 */
        uint32_t v_ = 0x9df7b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e8b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e8bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e8b6u; recomp_jump(c, 0x99e8bbu); return;
}
__attribute__((noinline)) void fn_0099e8bb(X86 *RECOMP_CTX c) {
    {   /* 0099e8bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e8bc RET */
}
__attribute__((noinline)) void fn_0099e8c0(X86 *RECOMP_CTX c) {
    {   /* 0099e8c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e8c2 PUSH 0x9fb3bc */
        uint32_t v_ = 0x9fb3bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad97c0u;  /* 0099e8c7 MOV ECX,0xad97c0 */
    {   /* 0099e8cc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e8d1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e8ccu; recomp_jump(c, 0x99e8d1u); return;
}
__attribute__((noinline)) void fn_0099e8d1(X86 *RECOMP_CTX c) {
    {   /* 0099e8d1 PUSH 0x9df7c0 */
        uint32_t v_ = 0x9df7c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e8d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e8dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e8d6u; recomp_jump(c, 0x99e8dbu); return;
}
__attribute__((noinline)) void fn_0099e8db(X86 *RECOMP_CTX c) {
    {   /* 0099e8db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e8dc RET */
}
__attribute__((noinline)) void fn_0099e8e0(X86 *RECOMP_CTX c) {
    {   /* 0099e8e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e8e2 PUSH 0x9fb3d0 */
        uint32_t v_ = 0x9fb3d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad985cu;  /* 0099e8e7 MOV ECX,0xad985c */
    {   /* 0099e8ec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e8f1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99e8ecu; recomp_jump(c, 0x99e8f1u); return;
}
__attribute__((noinline)) void fn_0099e8f1(X86 *RECOMP_CTX c) {
    {   /* 0099e8f1 PUSH 0x9df7d0 */
        uint32_t v_ = 0x9df7d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e8f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e8fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e8f6u; recomp_jump(c, 0x99e8fbu); return;
}
__attribute__((noinline)) void fn_0099e8fb(X86 *RECOMP_CTX c) {
    {   /* 0099e8fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e8fc RET */
}
__attribute__((noinline)) void fn_0099e900(X86 *RECOMP_CTX c) {
    {   /* 0099e900 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e902 PUSH 0x9fb3e8 */
        uint32_t v_ = 0x9fb3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad978cu;  /* 0099e907 MOV ECX,0xad978c */
    {   /* 0099e90c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e911u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99e90cu; recomp_jump(c, 0x99e911u); return;
}
__attribute__((noinline)) void fn_0099e911(X86 *RECOMP_CTX c) {
    {   /* 0099e911 PUSH 0x9df7e0 */
        uint32_t v_ = 0x9df7e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e916 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e91bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e916u; recomp_jump(c, 0x99e91bu); return;
}
__attribute__((noinline)) void fn_0099e91b(X86 *RECOMP_CTX c) {
    {   /* 0099e91b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e91c RET */
}
__attribute__((noinline)) void fn_0099e920(X86 *RECOMP_CTX c) {
    {   /* 0099e920 PUSH 0x3e8 */
        uint32_t v_ = 0x3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e925 PUSH 0x9fb3fc */
        uint32_t v_ = 0x9fb3fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad981cu;  /* 0099e92a MOV ECX,0xad981c */
    {   /* 0099e92f CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e934u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99e92fu; recomp_jump(c, 0x99e934u); return;
}
__attribute__((noinline)) void fn_0099e934(X86 *RECOMP_CTX c) {
    {   /* 0099e934 PUSH 0x9df7f0 */
        uint32_t v_ = 0x9df7f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e93eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e939u; recomp_jump(c, 0x99e93eu); return;
}
__attribute__((noinline)) void fn_0099e93e(X86 *RECOMP_CTX c) {
    {   /* 0099e93e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e93f RET */
}
__attribute__((noinline)) void fn_0099e940(X86 *RECOMP_CTX c) {
    {   /* 0099e940 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e942 PUSH 0x9fb414 */
        uint32_t v_ = 0x9fb414u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad987cu;  /* 0099e947 MOV ECX,0xad987c */
    {   /* 0099e94c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e951u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99e94cu; recomp_jump(c, 0x99e951u); return;
}
__attribute__((noinline)) void fn_0099e951(X86 *RECOMP_CTX c) {
    {   /* 0099e951 PUSH 0x9df800 */
        uint32_t v_ = 0x9df800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e956 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e95bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e956u; recomp_jump(c, 0x99e95bu); return;
}
__attribute__((noinline)) void fn_0099e95b(X86 *RECOMP_CTX c) {
    {   /* 0099e95b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e95c RET */
}
__attribute__((noinline)) void fn_0099e960(X86 *RECOMP_CTX c) {
    {   /* 0099e960 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e965 PUSH 0x9fb42c */
        uint32_t v_ = 0x9fb42cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9854u;  /* 0099e96a MOV ECX,0xad9854 */
    {   /* 0099e96f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e974u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e96fu; recomp_jump(c, 0x99e974u); return;
}
__attribute__((noinline)) void fn_0099e974(X86 *RECOMP_CTX c) {
    {   /* 0099e974 PUSH 0x9df810 */
        uint32_t v_ = 0x9df810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e97eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e979u; recomp_jump(c, 0x99e97eu); return;
}
__attribute__((noinline)) void fn_0099e97e(X86 *RECOMP_CTX c) {
    {   /* 0099e97e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e97f RET */
}
__attribute__((noinline)) void fn_0099e980(X86 *RECOMP_CTX c) {
    {   /* 0099e980 PUSH 0x3f666666 */
        uint32_t v_ = 0x3f666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e985 PUSH 0x9fb44c */
        uint32_t v_ = 0x9fb44cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9890u;  /* 0099e98a MOV ECX,0xad9890 */
    {   /* 0099e98f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e994u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e98fu; recomp_jump(c, 0x99e994u); return;
}
__attribute__((noinline)) void fn_0099e994(X86 *RECOMP_CTX c) {
    {   /* 0099e994 PUSH 0x9df820 */
        uint32_t v_ = 0x9df820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e99eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e999u; recomp_jump(c, 0x99e99eu); return;
}
__attribute__((noinline)) void fn_0099e99e(X86 *RECOMP_CTX c) {
    {   /* 0099e99e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e99f RET */
}
__attribute__((noinline)) void fn_0099e9a0(X86 *RECOMP_CTX c) {
    {   /* 0099e9a0 PUSH 0x44000000 */
        uint32_t v_ = 0x44000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e9a5 PUSH 0x9fb470 */
        uint32_t v_ = 0x9fb470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9808u;  /* 0099e9aa MOV ECX,0xad9808 */
    {   /* 0099e9af CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e9b4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e9afu; recomp_jump(c, 0x99e9b4u); return;
}
__attribute__((noinline)) void fn_0099e9b4(X86 *RECOMP_CTX c) {
    {   /* 0099e9b4 PUSH 0x9df830 */
        uint32_t v_ = 0x9df830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e9b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e9beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e9b9u; recomp_jump(c, 0x99e9beu); return;
}
__attribute__((noinline)) void fn_0099e9be(X86 *RECOMP_CTX c) {
    {   /* 0099e9be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e9bf RET */
}
__attribute__((noinline)) void fn_0099e9c0(X86 *RECOMP_CTX c) {
    {   /* 0099e9c0 PUSH 0x44800000 */
        uint32_t v_ = 0x44800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e9c5 PUSH 0x9fb490 */
        uint32_t v_ = 0x9fb490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9800u;  /* 0099e9ca MOV ECX,0xad9800 */
    {   /* 0099e9cf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e9d4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99e9cfu; recomp_jump(c, 0x99e9d4u); return;
}
__attribute__((noinline)) void fn_0099e9d4(X86 *RECOMP_CTX c) {
    {   /* 0099e9d4 PUSH 0x9df840 */
        uint32_t v_ = 0x9df840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e9d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e9deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e9d9u; recomp_jump(c, 0x99e9deu); return;
}
__attribute__((noinline)) void fn_0099e9de(X86 *RECOMP_CTX c) {
    {   /* 0099e9de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e9df RET */
}
__attribute__((noinline)) void fn_0099e9e0(X86 *RECOMP_CTX c) {
    {   /* 0099e9e0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e9e2 PUSH 0x9fb4b4 */
        uint32_t v_ = 0x9fb4b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9784u;  /* 0099e9e7 MOV ECX,0xad9784 */
    {   /* 0099e9ec CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99e9f1u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99e9ecu; recomp_jump(c, 0x99e9f1u); return;
}
__attribute__((noinline)) void fn_0099e9f1(X86 *RECOMP_CTX c) {
    {   /* 0099e9f1 PUSH 0x9df850 */
        uint32_t v_ = 0x9df850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099e9f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99e9fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99e9f6u; recomp_jump(c, 0x99e9fbu); return;
}
__attribute__((noinline)) void fn_0099e9fb(X86 *RECOMP_CTX c) {
    {   /* 0099e9fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099e9fc RET */
}
__attribute__((noinline)) void fn_0099ea00(X86 *RECOMP_CTX c) {
    {   /* 0099ea00 PUSH 0x7d */
        uint32_t v_ = 0x7du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ea02 PUSH 0x9fb4cc */
        uint32_t v_ = 0x9fb4ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad97d8u;  /* 0099ea07 MOV ECX,0xad97d8 */
    {   /* 0099ea0c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea11u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x99ea0cu; recomp_jump(c, 0x99ea11u); return;
}
__attribute__((noinline)) void fn_0099ea11(X86 *RECOMP_CTX c) {
    {   /* 0099ea11 PUSH 0x9df860 */
        uint32_t v_ = 0x9df860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ea16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ea16u; recomp_jump(c, 0x99ea1bu); return;
}
__attribute__((noinline)) void fn_0099ea1b(X86 *RECOMP_CTX c) {
    {   /* 0099ea1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ea1c RET */
}
__attribute__((noinline)) void fn_0099ea20(X86 *RECOMP_CTX c) {
    {   /* 0099ea20 PUSH 0x9fb4f8 */
        uint32_t v_ = 0x9fb4f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ea25 PUSH 0x9fb4e0 */
        uint32_t v_ = 0x9fb4e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad986cu;  /* 0099ea2a MOV ECX,0xad986c */
    {   /* 0099ea2f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea34u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x99ea2fu; recomp_jump(c, 0x99ea34u); return;
}
__attribute__((noinline)) void fn_0099ea34(X86 *RECOMP_CTX c) {
    {   /* 0099ea34 PUSH 0x9df870 */
        uint32_t v_ = 0x9df870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ea39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ea39u; recomp_jump(c, 0x99ea3eu); return;
}
__attribute__((noinline)) void fn_0099ea3e(X86 *RECOMP_CTX c) {
    {   /* 0099ea3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ea3f RET */
}
__attribute__((noinline)) void fn_0099ea40(X86 *RECOMP_CTX c) {
    {   /* 0099ea40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99ea40u; recomp_jump(c, 0x99ea45u); return;
}
__attribute__((noinline)) void fn_0099ea45(X86 *RECOMP_CTX c) {
    wr32(0xad9904u, (uint32_t)(c->r[0]));  /* 0099ea45 MOV dword ptr [0xad9904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ea4a RET */
}
__attribute__((noinline)) void fn_0099ea50(X86 *RECOMP_CTX c) {
    {   /* 0099ea50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99ea50u; recomp_jump(c, 0x99ea55u); return;
}
__attribute__((noinline)) void fn_0099ea55(X86 *RECOMP_CTX c) {
    wr32(0xad98e8u, (uint32_t)(c->r[0]));  /* 0099ea55 MOV dword ptr [0xad98e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ea5a RET */
}
__attribute__((noinline)) void fn_0099ea60(X86 *RECOMP_CTX c) {
    {   /* 0099ea60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99ea60u; recomp_jump(c, 0x99ea65u); return;
}
__attribute__((noinline)) void fn_0099ea65(X86 *RECOMP_CTX c) {
    wr32(0xad9900u, (uint32_t)(c->r[0]));  /* 0099ea65 MOV dword ptr [0xad9900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ea6a RET */
}
__attribute__((noinline)) void fn_0099ea70(X86 *RECOMP_CTX c) {
    {   /* 0099ea70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99ea70u; recomp_jump(c, 0x99ea75u); return;
}
__attribute__((noinline)) void fn_0099ea75(X86 *RECOMP_CTX c) {
    wr32(0xad9928u, (uint32_t)(c->r[0]));  /* 0099ea75 MOV dword ptr [0xad9928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ea7a RET */
}
__attribute__((noinline)) void fn_0099ea80(X86 *RECOMP_CTX c) {
    {   /* 0099ea80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99ea80u; recomp_jump(c, 0x99ea85u); return;
}
__attribute__((noinline)) void fn_0099ea85(X86 *RECOMP_CTX c) {
    wr32(0xad990cu, (uint32_t)(c->r[0]));  /* 0099ea85 MOV dword ptr [0xad990c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ea8a RET */
}
__attribute__((noinline)) void fn_0099ea90(X86 *RECOMP_CTX c) {
    {   /* 0099ea90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ea95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99ea90u; recomp_jump(c, 0x99ea95u); return;
}
__attribute__((noinline)) void fn_0099ea95(X86 *RECOMP_CTX c) {
    wr32(0xad98e4u, (uint32_t)(c->r[0]));  /* 0099ea95 MOV dword ptr [0xad98e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ea9a RET */
}
__attribute__((noinline)) void fn_0099eaa0(X86 *RECOMP_CTX c) {
    {   /* 0099eaa0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eaa5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99eaa0u; recomp_jump(c, 0x99eaa5u); return;
}
__attribute__((noinline)) void fn_0099eaa5(X86 *RECOMP_CTX c) {
    wr32(0xad9934u, (uint32_t)(c->r[0]));  /* 0099eaa5 MOV dword ptr [0xad9934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eaaa RET */
}
__attribute__((noinline)) void fn_0099eab0(X86 *RECOMP_CTX c) {
    {   /* 0099eab0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eab5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99eab0u; recomp_jump(c, 0x99eab5u); return;
}
__attribute__((noinline)) void fn_0099eab5(X86 *RECOMP_CTX c) {
    wr32(0xad98f0u, (uint32_t)(c->r[0]));  /* 0099eab5 MOV dword ptr [0xad98f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eaba RET */
}
__attribute__((noinline)) void fn_0099eac0(X86 *RECOMP_CTX c) {
    {   /* 0099eac0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eac5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99eac0u; recomp_jump(c, 0x99eac5u); return;
}
__attribute__((noinline)) void fn_0099eac5(X86 *RECOMP_CTX c) {
    wr32(0xad98f8u, (uint32_t)(c->r[0]));  /* 0099eac5 MOV dword ptr [0xad98f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eaca RET */
}
__attribute__((noinline)) void fn_0099ead0(X86 *RECOMP_CTX c) {
    {   /* 0099ead0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ead5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99ead0u; recomp_jump(c, 0x99ead5u); return;
}
__attribute__((noinline)) void fn_0099ead5(X86 *RECOMP_CTX c) {
    wr32(0xad9938u, (uint32_t)(c->r[0]));  /* 0099ead5 MOV dword ptr [0xad9938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eada RET */
}
__attribute__((noinline)) void fn_0099eae0(X86 *RECOMP_CTX c) {
    {   /* 0099eae0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eae5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99eae0u; recomp_jump(c, 0x99eae5u); return;
}
__attribute__((noinline)) void fn_0099eae5(X86 *RECOMP_CTX c) {
    wr32(0xad9920u, (uint32_t)(c->r[0]));  /* 0099eae5 MOV dword ptr [0xad9920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eaea RET */
}
__attribute__((noinline)) void fn_0099eaf0(X86 *RECOMP_CTX c) {
    {   /* 0099eaf0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eaf5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99eaf0u; recomp_jump(c, 0x99eaf5u); return;
}
__attribute__((noinline)) void fn_0099eaf5(X86 *RECOMP_CTX c) {
    wr32(0xad98f4u, (uint32_t)(c->r[0]));  /* 0099eaf5 MOV dword ptr [0xad98f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eafa RET */
}
__attribute__((noinline)) void fn_0099eb00(X86 *RECOMP_CTX c) {
    {   /* 0099eb00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99eb00u; recomp_jump(c, 0x99eb05u); return;
}
__attribute__((noinline)) void fn_0099eb05(X86 *RECOMP_CTX c) {
    wr32(0xad9930u, (uint32_t)(c->r[0]));  /* 0099eb05 MOV dword ptr [0xad9930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb0a RET */
}
__attribute__((noinline)) void fn_0099eb10(X86 *RECOMP_CTX c) {
    {   /* 0099eb10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99eb10u; recomp_jump(c, 0x99eb15u); return;
}
__attribute__((noinline)) void fn_0099eb15(X86 *RECOMP_CTX c) {
    wr32(0xad98ecu, (uint32_t)(c->r[0]));  /* 0099eb15 MOV dword ptr [0xad98ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb1a RET */
}
__attribute__((noinline)) void fn_0099eb20(X86 *RECOMP_CTX c) {
    {   /* 0099eb20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99eb20u; recomp_jump(c, 0x99eb25u); return;
}
__attribute__((noinline)) void fn_0099eb25(X86 *RECOMP_CTX c) {
    wr32(0xad9908u, (uint32_t)(c->r[0]));  /* 0099eb25 MOV dword ptr [0xad9908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb2a RET */
}
__attribute__((noinline)) void fn_0099eb30(X86 *RECOMP_CTX c) {
    {   /* 0099eb30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99eb30u; recomp_jump(c, 0x99eb35u); return;
}
__attribute__((noinline)) void fn_0099eb35(X86 *RECOMP_CTX c) {
    wr32(0xad9918u, (uint32_t)(c->r[0]));  /* 0099eb35 MOV dword ptr [0xad9918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb3a RET */
}
__attribute__((noinline)) void fn_0099eb40(X86 *RECOMP_CTX c) {
    {   /* 0099eb40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99eb40u; recomp_jump(c, 0x99eb45u); return;
}
__attribute__((noinline)) void fn_0099eb45(X86 *RECOMP_CTX c) {
    wr32(0xad9914u, (uint32_t)(c->r[0]));  /* 0099eb45 MOV dword ptr [0xad9914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb4a RET */
}
__attribute__((noinline)) void fn_0099eb50(X86 *RECOMP_CTX c) {
    {   /* 0099eb50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99eb50u; recomp_jump(c, 0x99eb55u); return;
}
__attribute__((noinline)) void fn_0099eb55(X86 *RECOMP_CTX c) {
    wr32(0xad991cu, (uint32_t)(c->r[0]));  /* 0099eb55 MOV dword ptr [0xad991c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb5a RET */
}
__attribute__((noinline)) void fn_0099eb60(X86 *RECOMP_CTX c) {
    {   /* 0099eb60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99eb60u; recomp_jump(c, 0x99eb65u); return;
}
__attribute__((noinline)) void fn_0099eb65(X86 *RECOMP_CTX c) {
    wr32(0xad9910u, (uint32_t)(c->r[0]));  /* 0099eb65 MOV dword ptr [0xad9910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb6a RET */
}
__attribute__((noinline)) void fn_0099eb70(X86 *RECOMP_CTX c) {
    {   /* 0099eb70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99eb70u; recomp_jump(c, 0x99eb75u); return;
}
__attribute__((noinline)) void fn_0099eb75(X86 *RECOMP_CTX c) {
    wr32(0xad98fcu, (uint32_t)(c->r[0]));  /* 0099eb75 MOV dword ptr [0xad98fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb7a RET */
}
__attribute__((noinline)) void fn_0099eb80(X86 *RECOMP_CTX c) {
    {   /* 0099eb80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eb85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99eb80u; recomp_jump(c, 0x99eb85u); return;
}
__attribute__((noinline)) void fn_0099eb85(X86 *RECOMP_CTX c) {
    wr32(0xad9924u, (uint32_t)(c->r[0]));  /* 0099eb85 MOV dword ptr [0xad9924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eb8a RET */
}
__attribute__((noinline)) void fn_0099eb90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad992cu;  /* 0099eb90 MOV ECX,0xad992c */
    c->eip = 0x99eb95u; recomp_jump(c, 0x6f0c20u); return;  /* 0099eb95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099eba0(X86 *RECOMP_CTX c) {
    {   /* 0099eba0 PUSH 0xb486c4 */
        uint32_t v_ = 0xb486c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099eba5 PUSH 0x9fb5a8 */
        uint32_t v_ = 0x9fb5a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad98dcu;  /* 0099ebaa MOV ECX,0xad98dc */
    {   /* 0099ebaf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ebb4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99ebafu; recomp_jump(c, 0x99ebb4u); return;
}
__attribute__((noinline)) void fn_0099ebb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ebb4 RET */
}
__attribute__((noinline)) void fn_0099ebc0(X86 *RECOMP_CTX c) {
    {   /* 0099ebc0 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ebc5 PUSH 0x9fb5c8 */
        uint32_t v_ = 0x9fb5c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad993cu;  /* 0099ebca MOV ECX,0xad993c */
    {   /* 0099ebcf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ebd4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99ebcfu; recomp_jump(c, 0x99ebd4u); return;
}
__attribute__((noinline)) void fn_0099ebd4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ebd4 RET */
}
__attribute__((noinline)) void fn_0099ebe0(X86 *RECOMP_CTX c) {
    {   /* 0099ebe0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ebe5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99ebe0u; recomp_jump(c, 0x99ebe5u); return;
}
__attribute__((noinline)) void fn_0099ebe5(X86 *RECOMP_CTX c) {
    wr32(0xad996cu, (uint32_t)(c->r[0]));  /* 0099ebe5 MOV dword ptr [0xad996c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ebea RET */
}
__attribute__((noinline)) void fn_0099ebf0(X86 *RECOMP_CTX c) {
    {   /* 0099ebf0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ebf5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99ebf0u; recomp_jump(c, 0x99ebf5u); return;
}
__attribute__((noinline)) void fn_0099ebf5(X86 *RECOMP_CTX c) {
    wr32(0xad9948u, (uint32_t)(c->r[0]));  /* 0099ebf5 MOV dword ptr [0xad9948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ebfa RET */
}
__attribute__((noinline)) void fn_0099ec00(X86 *RECOMP_CTX c) {
    {   /* 0099ec00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99ec00u; recomp_jump(c, 0x99ec05u); return;
}
__attribute__((noinline)) void fn_0099ec05(X86 *RECOMP_CTX c) {
    wr32(0xad9968u, (uint32_t)(c->r[0]));  /* 0099ec05 MOV dword ptr [0xad9968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec0a RET */
}
__attribute__((noinline)) void fn_0099ec10(X86 *RECOMP_CTX c) {
    {   /* 0099ec10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99ec10u; recomp_jump(c, 0x99ec15u); return;
}
__attribute__((noinline)) void fn_0099ec15(X86 *RECOMP_CTX c) {
    wr32(0xad9990u, (uint32_t)(c->r[0]));  /* 0099ec15 MOV dword ptr [0xad9990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec1a RET */
}
__attribute__((noinline)) void fn_0099ec20(X86 *RECOMP_CTX c) {
    {   /* 0099ec20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99ec20u; recomp_jump(c, 0x99ec25u); return;
}
__attribute__((noinline)) void fn_0099ec25(X86 *RECOMP_CTX c) {
    wr32(0xad9974u, (uint32_t)(c->r[0]));  /* 0099ec25 MOV dword ptr [0xad9974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec2a RET */
}
__attribute__((noinline)) void fn_0099ec30(X86 *RECOMP_CTX c) {
    {   /* 0099ec30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99ec30u; recomp_jump(c, 0x99ec35u); return;
}
__attribute__((noinline)) void fn_0099ec35(X86 *RECOMP_CTX c) {
    wr32(0xad9944u, (uint32_t)(c->r[0]));  /* 0099ec35 MOV dword ptr [0xad9944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec3a RET */
}
__attribute__((noinline)) void fn_0099ec40(X86 *RECOMP_CTX c) {
    {   /* 0099ec40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99ec40u; recomp_jump(c, 0x99ec45u); return;
}
__attribute__((noinline)) void fn_0099ec45(X86 *RECOMP_CTX c) {
    wr32(0xad999cu, (uint32_t)(c->r[0]));  /* 0099ec45 MOV dword ptr [0xad999c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec4a RET */
}
__attribute__((noinline)) void fn_0099ec50(X86 *RECOMP_CTX c) {
    {   /* 0099ec50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99ec50u; recomp_jump(c, 0x99ec55u); return;
}
__attribute__((noinline)) void fn_0099ec55(X86 *RECOMP_CTX c) {
    wr32(0xad9950u, (uint32_t)(c->r[0]));  /* 0099ec55 MOV dword ptr [0xad9950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec5a RET */
}
__attribute__((noinline)) void fn_0099ec60(X86 *RECOMP_CTX c) {
    {   /* 0099ec60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99ec60u; recomp_jump(c, 0x99ec65u); return;
}
__attribute__((noinline)) void fn_0099ec65(X86 *RECOMP_CTX c) {
    wr32(0xad9958u, (uint32_t)(c->r[0]));  /* 0099ec65 MOV dword ptr [0xad9958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec6a RET */
}
__attribute__((noinline)) void fn_0099ec70(X86 *RECOMP_CTX c) {
    {   /* 0099ec70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99ec70u; recomp_jump(c, 0x99ec75u); return;
}
__attribute__((noinline)) void fn_0099ec75(X86 *RECOMP_CTX c) {
    wr32(0xad99a0u, (uint32_t)(c->r[0]));  /* 0099ec75 MOV dword ptr [0xad99a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec7a RET */
}
__attribute__((noinline)) void fn_0099ec80(X86 *RECOMP_CTX c) {
    {   /* 0099ec80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99ec80u; recomp_jump(c, 0x99ec85u); return;
}
__attribute__((noinline)) void fn_0099ec85(X86 *RECOMP_CTX c) {
    wr32(0xad9988u, (uint32_t)(c->r[0]));  /* 0099ec85 MOV dword ptr [0xad9988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec8a RET */
}
__attribute__((noinline)) void fn_0099ec90(X86 *RECOMP_CTX c) {
    {   /* 0099ec90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ec95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99ec90u; recomp_jump(c, 0x99ec95u); return;
}
__attribute__((noinline)) void fn_0099ec95(X86 *RECOMP_CTX c) {
    wr32(0xad9954u, (uint32_t)(c->r[0]));  /* 0099ec95 MOV dword ptr [0xad9954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ec9a RET */
}
__attribute__((noinline)) void fn_0099eca0(X86 *RECOMP_CTX c) {
    {   /* 0099eca0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eca5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99eca0u; recomp_jump(c, 0x99eca5u); return;
}
__attribute__((noinline)) void fn_0099eca5(X86 *RECOMP_CTX c) {
    wr32(0xad9998u, (uint32_t)(c->r[0]));  /* 0099eca5 MOV dword ptr [0xad9998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ecaa RET */
}
__attribute__((noinline)) void fn_0099ecb0(X86 *RECOMP_CTX c) {
    {   /* 0099ecb0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ecb5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99ecb0u; recomp_jump(c, 0x99ecb5u); return;
}
__attribute__((noinline)) void fn_0099ecb5(X86 *RECOMP_CTX c) {
    wr32(0xad994cu, (uint32_t)(c->r[0]));  /* 0099ecb5 MOV dword ptr [0xad994c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ecba RET */
}
__attribute__((noinline)) void fn_0099ecc0(X86 *RECOMP_CTX c) {
    {   /* 0099ecc0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ecc5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99ecc0u; recomp_jump(c, 0x99ecc5u); return;
}
__attribute__((noinline)) void fn_0099ecc5(X86 *RECOMP_CTX c) {
    wr32(0xad9970u, (uint32_t)(c->r[0]));  /* 0099ecc5 MOV dword ptr [0xad9970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ecca RET */
}
__attribute__((noinline)) void fn_0099ecd0(X86 *RECOMP_CTX c) {
    {   /* 0099ecd0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ecd5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99ecd0u; recomp_jump(c, 0x99ecd5u); return;
}
__attribute__((noinline)) void fn_0099ecd5(X86 *RECOMP_CTX c) {
    wr32(0xad9980u, (uint32_t)(c->r[0]));  /* 0099ecd5 MOV dword ptr [0xad9980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ecda RET */
}
__attribute__((noinline)) void fn_0099ece0(X86 *RECOMP_CTX c) {
    {   /* 0099ece0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ece5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99ece0u; recomp_jump(c, 0x99ece5u); return;
}
__attribute__((noinline)) void fn_0099ece5(X86 *RECOMP_CTX c) {
    wr32(0xad997cu, (uint32_t)(c->r[0]));  /* 0099ece5 MOV dword ptr [0xad997c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ecea RET */
}
__attribute__((noinline)) void fn_0099ecf0(X86 *RECOMP_CTX c) {
    {   /* 0099ecf0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ecf5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99ecf0u; recomp_jump(c, 0x99ecf5u); return;
}
__attribute__((noinline)) void fn_0099ecf5(X86 *RECOMP_CTX c) {
    wr32(0xad9984u, (uint32_t)(c->r[0]));  /* 0099ecf5 MOV dword ptr [0xad9984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ecfa RET */
}
__attribute__((noinline)) void fn_0099ed00(X86 *RECOMP_CTX c) {
    {   /* 0099ed00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ed05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99ed00u; recomp_jump(c, 0x99ed05u); return;
}
__attribute__((noinline)) void fn_0099ed05(X86 *RECOMP_CTX c) {
    wr32(0xad9978u, (uint32_t)(c->r[0]));  /* 0099ed05 MOV dword ptr [0xad9978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ed0a RET */
}
__attribute__((noinline)) void fn_0099ed10(X86 *RECOMP_CTX c) {
    {   /* 0099ed10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ed15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99ed10u; recomp_jump(c, 0x99ed15u); return;
}
__attribute__((noinline)) void fn_0099ed15(X86 *RECOMP_CTX c) {
    wr32(0xad995cu, (uint32_t)(c->r[0]));  /* 0099ed15 MOV dword ptr [0xad995c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ed1a RET */
}
__attribute__((noinline)) void fn_0099ed20(X86 *RECOMP_CTX c) {
    {   /* 0099ed20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ed25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99ed20u; recomp_jump(c, 0x99ed25u); return;
}
__attribute__((noinline)) void fn_0099ed25(X86 *RECOMP_CTX c) {
    wr32(0xad998cu, (uint32_t)(c->r[0]));  /* 0099ed25 MOV dword ptr [0xad998c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ed2a RET */
}
__attribute__((noinline)) void fn_0099ed30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad9994u;  /* 0099ed30 MOV ECX,0xad9994 */
    c->eip = 0x99ed35u; recomp_jump(c, 0x6f0c20u); return;  /* 0099ed35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099ed40(X86 *RECOMP_CTX c) {
    {   /* 0099ed40 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ed45 PUSH 0x9fb680 */
        uint32_t v_ = 0x9fb680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9960u;  /* 0099ed4a MOV ECX,0xad9960 */
    {   /* 0099ed4f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ed54u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99ed4fu; recomp_jump(c, 0x99ed54u); return;
}
__attribute__((noinline)) void fn_0099ed54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ed54 RET */
}
__attribute__((noinline)) void fn_0099ed60(X86 *RECOMP_CTX c) {
    {   /* 0099ed60 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ed65u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99ed60u; recomp_jump(c, 0x99ed65u); return;
}
__attribute__((noinline)) void fn_0099ed65(X86 *RECOMP_CTX c) {
    wr32(0xad99d0u, (uint32_t)(c->r[0]));  /* 0099ed65 MOV dword ptr [0xad99d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ed6a RET */
}
__attribute__((noinline)) void fn_0099ed70(X86 *RECOMP_CTX c) {
    {   /* 0099ed70 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ed75u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99ed70u; recomp_jump(c, 0x99ed75u); return;
}
__attribute__((noinline)) void fn_0099ed75(X86 *RECOMP_CTX c) {
    wr32(0xad99b0u, (uint32_t)(c->r[0]));  /* 0099ed75 MOV dword ptr [0xad99b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ed7a RET */
}
__attribute__((noinline)) void fn_0099ed80(X86 *RECOMP_CTX c) {
    {   /* 0099ed80 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ed85u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99ed80u; recomp_jump(c, 0x99ed85u); return;
}
__attribute__((noinline)) void fn_0099ed85(X86 *RECOMP_CTX c) {
    wr32(0xad99ccu, (uint32_t)(c->r[0]));  /* 0099ed85 MOV dword ptr [0xad99cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ed8a RET */
}
__attribute__((noinline)) void fn_0099ed90(X86 *RECOMP_CTX c) {
    {   /* 0099ed90 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ed95u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99ed90u; recomp_jump(c, 0x99ed95u); return;
}
__attribute__((noinline)) void fn_0099ed95(X86 *RECOMP_CTX c) {
    wr32(0xad99fcu, (uint32_t)(c->r[0]));  /* 0099ed95 MOV dword ptr [0xad99fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ed9a RET */
}
__attribute__((noinline)) void fn_0099eda0(X86 *RECOMP_CTX c) {
    {   /* 0099eda0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eda5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99eda0u; recomp_jump(c, 0x99eda5u); return;
}
__attribute__((noinline)) void fn_0099eda5(X86 *RECOMP_CTX c) {
    wr32(0xad99d8u, (uint32_t)(c->r[0]));  /* 0099eda5 MOV dword ptr [0xad99d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099edaa RET */
}
__attribute__((noinline)) void fn_0099edb0(X86 *RECOMP_CTX c) {
    {   /* 0099edb0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99edb5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99edb0u; recomp_jump(c, 0x99edb5u); return;
}
__attribute__((noinline)) void fn_0099edb5(X86 *RECOMP_CTX c) {
    wr32(0xad99acu, (uint32_t)(c->r[0]));  /* 0099edb5 MOV dword ptr [0xad99ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099edba RET */
}
__attribute__((noinline)) void fn_0099edc0(X86 *RECOMP_CTX c) {
    {   /* 0099edc0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99edc5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99edc0u; recomp_jump(c, 0x99edc5u); return;
}
__attribute__((noinline)) void fn_0099edc5(X86 *RECOMP_CTX c) {
    wr32(0xad9a10u, (uint32_t)(c->r[0]));  /* 0099edc5 MOV dword ptr [0xad9a10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099edca RET */
}
__attribute__((noinline)) void fn_0099edd0(X86 *RECOMP_CTX c) {
    {   /* 0099edd0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99edd5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99edd0u; recomp_jump(c, 0x99edd5u); return;
}
__attribute__((noinline)) void fn_0099edd5(X86 *RECOMP_CTX c) {
    wr32(0xad99bcu, (uint32_t)(c->r[0]));  /* 0099edd5 MOV dword ptr [0xad99bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099edda RET */
}
__attribute__((noinline)) void fn_0099ede0(X86 *RECOMP_CTX c) {
    {   /* 0099ede0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ede5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99ede0u; recomp_jump(c, 0x99ede5u); return;
}
__attribute__((noinline)) void fn_0099ede5(X86 *RECOMP_CTX c) {
    wr32(0xad99c4u, (uint32_t)(c->r[0]));  /* 0099ede5 MOV dword ptr [0xad99c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099edea RET */
}
__attribute__((noinline)) void fn_0099edf0(X86 *RECOMP_CTX c) {
    {   /* 0099edf0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99edf5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99edf0u; recomp_jump(c, 0x99edf5u); return;
}
__attribute__((noinline)) void fn_0099edf5(X86 *RECOMP_CTX c) {
    wr32(0xad9a14u, (uint32_t)(c->r[0]));  /* 0099edf5 MOV dword ptr [0xad9a14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099edfa RET */
}
__attribute__((noinline)) void fn_0099ee00(X86 *RECOMP_CTX c) {
    {   /* 0099ee00 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee05u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99ee00u; recomp_jump(c, 0x99ee05u); return;
}
__attribute__((noinline)) void fn_0099ee05(X86 *RECOMP_CTX c) {
    wr32(0xad99f4u, (uint32_t)(c->r[0]));  /* 0099ee05 MOV dword ptr [0xad99f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee0a RET */
}
__attribute__((noinline)) void fn_0099ee10(X86 *RECOMP_CTX c) {
    {   /* 0099ee10 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee15u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99ee10u; recomp_jump(c, 0x99ee15u); return;
}
__attribute__((noinline)) void fn_0099ee15(X86 *RECOMP_CTX c) {
    wr32(0xad99c0u, (uint32_t)(c->r[0]));  /* 0099ee15 MOV dword ptr [0xad99c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee1a RET */
}
__attribute__((noinline)) void fn_0099ee20(X86 *RECOMP_CTX c) {
    {   /* 0099ee20 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee25u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99ee20u; recomp_jump(c, 0x99ee25u); return;
}
__attribute__((noinline)) void fn_0099ee25(X86 *RECOMP_CTX c) {
    wr32(0xad9a0cu, (uint32_t)(c->r[0]));  /* 0099ee25 MOV dword ptr [0xad9a0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee2a RET */
}
__attribute__((noinline)) void fn_0099ee30(X86 *RECOMP_CTX c) {
    {   /* 0099ee30 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee35u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99ee30u; recomp_jump(c, 0x99ee35u); return;
}
__attribute__((noinline)) void fn_0099ee35(X86 *RECOMP_CTX c) {
    wr32(0xad99b4u, (uint32_t)(c->r[0]));  /* 0099ee35 MOV dword ptr [0xad99b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee3a RET */
}
__attribute__((noinline)) void fn_0099ee40(X86 *RECOMP_CTX c) {
    {   /* 0099ee40 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee45u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99ee40u; recomp_jump(c, 0x99ee45u); return;
}
__attribute__((noinline)) void fn_0099ee45(X86 *RECOMP_CTX c) {
    wr32(0xad99d4u, (uint32_t)(c->r[0]));  /* 0099ee45 MOV dword ptr [0xad99d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee4a RET */
}
__attribute__((noinline)) void fn_0099ee50(X86 *RECOMP_CTX c) {
    {   /* 0099ee50 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee55u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99ee50u; recomp_jump(c, 0x99ee55u); return;
}
__attribute__((noinline)) void fn_0099ee55(X86 *RECOMP_CTX c) {
    wr32(0xad99e4u, (uint32_t)(c->r[0]));  /* 0099ee55 MOV dword ptr [0xad99e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee5a RET */
}
__attribute__((noinline)) void fn_0099ee60(X86 *RECOMP_CTX c) {
    {   /* 0099ee60 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee65u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99ee60u; recomp_jump(c, 0x99ee65u); return;
}
__attribute__((noinline)) void fn_0099ee65(X86 *RECOMP_CTX c) {
    wr32(0xad99e0u, (uint32_t)(c->r[0]));  /* 0099ee65 MOV dword ptr [0xad99e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee6a RET */
}
__attribute__((noinline)) void fn_0099ee70(X86 *RECOMP_CTX c) {
    {   /* 0099ee70 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee75u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99ee70u; recomp_jump(c, 0x99ee75u); return;
}
__attribute__((noinline)) void fn_0099ee75(X86 *RECOMP_CTX c) {
    wr32(0xad99f0u, (uint32_t)(c->r[0]));  /* 0099ee75 MOV dword ptr [0xad99f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee7a RET */
}
__attribute__((noinline)) void fn_0099ee80(X86 *RECOMP_CTX c) {
    {   /* 0099ee80 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee85u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99ee80u; recomp_jump(c, 0x99ee85u); return;
}
__attribute__((noinline)) void fn_0099ee85(X86 *RECOMP_CTX c) {
    wr32(0xad99dcu, (uint32_t)(c->r[0]));  /* 0099ee85 MOV dword ptr [0xad99dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee8a RET */
}
__attribute__((noinline)) void fn_0099ee90(X86 *RECOMP_CTX c) {
    {   /* 0099ee90 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ee95u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99ee90u; recomp_jump(c, 0x99ee95u); return;
}
__attribute__((noinline)) void fn_0099ee95(X86 *RECOMP_CTX c) {
    wr32(0xad99c8u, (uint32_t)(c->r[0]));  /* 0099ee95 MOV dword ptr [0xad99c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ee9a RET */
}
__attribute__((noinline)) void fn_0099eea0(X86 *RECOMP_CTX c) {
    {   /* 0099eea0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eea5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99eea0u; recomp_jump(c, 0x99eea5u); return;
}
__attribute__((noinline)) void fn_0099eea5(X86 *RECOMP_CTX c) {
    wr32(0xad99f8u, (uint32_t)(c->r[0]));  /* 0099eea5 MOV dword ptr [0xad99f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eeaa RET */
}
__attribute__((noinline)) void fn_0099eeb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad9a08u;  /* 0099eeb0 MOV ECX,0xad9a08 */
    c->eip = 0x99eeb5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099eeb5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099eec0(X86 *RECOMP_CTX c) {
    {   /* 0099eec0 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099eec5 PUSH 0x9fb860 */
        uint32_t v_ = 0x9fb860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad99a4u;  /* 0099eeca MOV ECX,0xad99a4 */
    {   /* 0099eecf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eed4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99eecfu; recomp_jump(c, 0x99eed4u); return;
}
__attribute__((noinline)) void fn_0099eed4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eed4 RET */
}
__attribute__((noinline)) void fn_0099eee0(X86 *RECOMP_CTX c) {
    {   /* 0099eee0 PUSH 0x190 */
        uint32_t v_ = 0x190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099eee5 PUSH 0x9fb86c */
        uint32_t v_ = 0x9fb86cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9a00u;  /* 0099eeea MOV ECX,0xad9a00 */
    {   /* 0099eeef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99eef4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99eeefu; recomp_jump(c, 0x99eef4u); return;
}
__attribute__((noinline)) void fn_0099eef4(X86 *RECOMP_CTX c) {
    {   /* 0099eef4 PUSH 0x9df8d0 */
        uint32_t v_ = 0x9df8d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099eef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99eefeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99eef9u; recomp_jump(c, 0x99eefeu); return;
}
__attribute__((noinline)) void fn_0099eefe(X86 *RECOMP_CTX c) {
    {   /* 0099eefe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099eeff RET */
}
__attribute__((noinline)) void fn_0099ef00(X86 *RECOMP_CTX c) {
    {   /* 0099ef00 PUSH 0x9df8a0 */
        uint32_t v_ = 0x9df8a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ef05 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ef0au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ef05u; recomp_jump(c, 0x99ef0au); return;
}
__attribute__((noinline)) void fn_0099ef0a(X86 *RECOMP_CTX c) {
    {   /* 0099ef0a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ef0b RET */
}
__attribute__((noinline)) void fn_0099ef10(X86 *RECOMP_CTX c) {
    {   /* 0099ef10 PUSH 0xb4939c */
        uint32_t v_ = 0xb4939cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ef15 PUSH 0x9fb88c */
        uint32_t v_ = 0x9fb88cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad99e8u;  /* 0099ef1a MOV ECX,0xad99e8 */
    {   /* 0099ef1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ef24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99ef1fu; recomp_jump(c, 0x99ef24u); return;
}
__attribute__((noinline)) void fn_0099ef24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ef24 RET */
}
__attribute__((noinline)) void fn_0099ef30(X86 *RECOMP_CTX c) {
    {   /* 0099ef30 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ef35 PUSH 0x9fb948 */
        uint32_t v_ = 0x9fb948u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9a18u;  /* 0099ef3a MOV ECX,0xad9a18 */
    {   /* 0099ef3f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ef44u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99ef3fu; recomp_jump(c, 0x99ef44u); return;
}
__attribute__((noinline)) void fn_0099ef44(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ef44 RET */
}
__attribute__((noinline)) void fn_0099ef50(X86 *RECOMP_CTX c) {
    {   /* 0099ef50 PUSH 0xb48dac */
        uint32_t v_ = 0xb48dacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ef55 PUSH 0x9fb9f8 */
        uint32_t v_ = 0x9fb9f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9a20u;  /* 0099ef5a MOV ECX,0xad9a20 */
    {   /* 0099ef5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ef64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99ef5fu; recomp_jump(c, 0x99ef64u); return;
}
__attribute__((noinline)) void fn_0099ef64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ef64 RET */
}
__attribute__((noinline)) void fn_0099ef70(X86 *RECOMP_CTX c) {
    {   /* 0099ef70 PUSH 0x9df8f0 */
        uint32_t v_ = 0x9df8f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ef75 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ef7au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ef75u; recomp_jump(c, 0x99ef7au); return;
}
__attribute__((noinline)) void fn_0099ef7a(X86 *RECOMP_CTX c) {
    {   /* 0099ef7a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ef7b RET */
}
__attribute__((noinline)) void fn_0099ef80(X86 *RECOMP_CTX c) {
    {   /* 0099ef80 PUSH 0xad9b00 */
        uint32_t v_ = 0xad9b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ef85 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x99ef8bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x99ef85u; recomp_jump(c, 0x99ef8bu); return;
}
__attribute__((noinline)) void fn_0099ef8b(X86 *RECOMP_CTX c) {
    {   /* 0099ef8b PUSH 0x9df8e0 */
        uint32_t v_ = 0x9df8e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ef90 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ef95u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ef90u; recomp_jump(c, 0x99ef95u); return;
}
__attribute__((noinline)) void fn_0099ef95(X86 *RECOMP_CTX c) {
    {   /* 0099ef95 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ef96 RET */
}
__attribute__((noinline)) void fn_0099efa0(X86 *RECOMP_CTX c) {
    {   /* 0099efa0 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099efa5 PUSH 0x9fbb08 */
        uint32_t v_ = 0x9fbb08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9b80u;  /* 0099efaa MOV ECX,0xad9b80 */
    {   /* 0099efaf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99efb4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99efafu; recomp_jump(c, 0x99efb4u); return;
}
__attribute__((noinline)) void fn_0099efb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099efb4 RET */
}
__attribute__((noinline)) void fn_0099efc0(X86 *RECOMP_CTX c) {
    {   /* 0099efc0 PUSH 0xb493cc */
        uint32_t v_ = 0xb493ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099efc5 PUSH 0x9fbc0c */
        uint32_t v_ = 0x9fbc0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9ba0u;  /* 0099efca MOV ECX,0xad9ba0 */
    {   /* 0099efcf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x99efd4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x99efcfu; recomp_jump(c, 0x99efd4u); return;
}
__attribute__((noinline)) void fn_0099efd4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099efd4 RET */
}
__attribute__((noinline)) void fn_0099efe0(X86 *RECOMP_CTX c) {
    {   /* 0099efe0 PUSH 0x9df920 */
        uint32_t v_ = 0x9df920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099efe5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99efeau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99efe5u; recomp_jump(c, 0x99efeau); return;
}
__attribute__((noinline)) void fn_0099efea(X86 *RECOMP_CTX c) {
    {   /* 0099efea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099efeb RET */
}
__attribute__((noinline)) void fn_0099eff0(X86 *RECOMP_CTX c) {
    {   /* 0099eff0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099eff5 PUSH 0x9fbc18 */
        uint32_t v_ = 0x9fbc18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9be4u;  /* 0099effa MOV ECX,0xad9be4 */
    {   /* 0099efff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f004u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99efffu; recomp_jump(c, 0x99f004u); return;
}
__attribute__((noinline)) void fn_0099f004(X86 *RECOMP_CTX c) {
    {   /* 0099f004 PUSH 0x9df950 */
        uint32_t v_ = 0x9df950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f009 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f00eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f009u; recomp_jump(c, 0x99f00eu); return;
}
__attribute__((noinline)) void fn_0099f00e(X86 *RECOMP_CTX c) {
    {   /* 0099f00e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f00f RET */
}
__attribute__((noinline)) void fn_0099f010(X86 *RECOMP_CTX c) {
    {   /* 0099f010 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f015 PUSH 0x9fbc2c */
        uint32_t v_ = 0x9fbc2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9b98u;  /* 0099f01a MOV ECX,0xad9b98 */
    {   /* 0099f01f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f024u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99f01fu; recomp_jump(c, 0x99f024u); return;
}
__attribute__((noinline)) void fn_0099f024(X86 *RECOMP_CTX c) {
    {   /* 0099f024 PUSH 0x9df960 */
        uint32_t v_ = 0x9df960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f029 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f02eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f029u; recomp_jump(c, 0x99f02eu); return;
}
__attribute__((noinline)) void fn_0099f02e(X86 *RECOMP_CTX c) {
    {   /* 0099f02e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f02f RET */
}
__attribute__((noinline)) void fn_0099f030(X86 *RECOMP_CTX c) {
    {   /* 0099f030 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f035 PUSH 0x9fbc40 */
        uint32_t v_ = 0x9fbc40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9becu;  /* 0099f03a MOV ECX,0xad9bec */
    {   /* 0099f03f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f044u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99f03fu; recomp_jump(c, 0x99f044u); return;
}
__attribute__((noinline)) void fn_0099f044(X86 *RECOMP_CTX c) {
    {   /* 0099f044 PUSH 0x9df970 */
        uint32_t v_ = 0x9df970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f049 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f04eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f049u; recomp_jump(c, 0x99f04eu); return;
}
__attribute__((noinline)) void fn_0099f04e(X86 *RECOMP_CTX c) {
    {   /* 0099f04e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f04f RET */
}
__attribute__((noinline)) void fn_0099f050(X86 *RECOMP_CTX c) {
    {   /* 0099f050 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f055 PUSH 0x9fbc54 */
        uint32_t v_ = 0x9fbc54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9b90u;  /* 0099f05a MOV ECX,0xad9b90 */
    {   /* 0099f05f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f064u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99f05fu; recomp_jump(c, 0x99f064u); return;
}
__attribute__((noinline)) void fn_0099f064(X86 *RECOMP_CTX c) {
    {   /* 0099f064 PUSH 0x9df980 */
        uint32_t v_ = 0x9df980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f069 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f06eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f069u; recomp_jump(c, 0x99f06eu); return;
}
__attribute__((noinline)) void fn_0099f06e(X86 *RECOMP_CTX c) {
    {   /* 0099f06e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f06f RET */
}
__attribute__((noinline)) void fn_0099f070(X86 *RECOMP_CTX c) {
    {   /* 0099f070 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f075 PUSH 0x9fbc68 */
        uint32_t v_ = 0x9fbc68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9bdcu;  /* 0099f07a MOV ECX,0xad9bdc */
    {   /* 0099f07f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f084u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99f07fu; recomp_jump(c, 0x99f084u); return;
}
__attribute__((noinline)) void fn_0099f084(X86 *RECOMP_CTX c) {
    {   /* 0099f084 PUSH 0x9df990 */
        uint32_t v_ = 0x9df990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f089 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f08eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f089u; recomp_jump(c, 0x99f08eu); return;
}
__attribute__((noinline)) void fn_0099f08e(X86 *RECOMP_CTX c) {
    {   /* 0099f08e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f08f RET */
}
__attribute__((noinline)) void fn_0099f090(X86 *RECOMP_CTX c) {
    {   /* 0099f090 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f095 PUSH 0x9fbc80 */
        uint32_t v_ = 0x9fbc80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9bccu;  /* 0099f09a MOV ECX,0xad9bcc */
    {   /* 0099f09f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f0a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99f09fu; recomp_jump(c, 0x99f0a4u); return;
}
__attribute__((noinline)) void fn_0099f0a4(X86 *RECOMP_CTX c) {
    {   /* 0099f0a4 PUSH 0x9df9a0 */
        uint32_t v_ = 0x9df9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f0a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f0aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f0a9u; recomp_jump(c, 0x99f0aeu); return;
}
__attribute__((noinline)) void fn_0099f0ae(X86 *RECOMP_CTX c) {
    {   /* 0099f0ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f0af RET */
}
__attribute__((noinline)) void fn_0099f0b0(X86 *RECOMP_CTX c) {
    {   /* 0099f0b0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f0b5 PUSH 0x9fbc9c */
        uint32_t v_ = 0x9fbc9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9b88u;  /* 0099f0ba MOV ECX,0xad9b88 */
    {   /* 0099f0bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f0c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99f0bfu; recomp_jump(c, 0x99f0c4u); return;
}
__attribute__((noinline)) void fn_0099f0c4(X86 *RECOMP_CTX c) {
    {   /* 0099f0c4 PUSH 0x9df9b0 */
        uint32_t v_ = 0x9df9b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f0c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f0ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f0c9u; recomp_jump(c, 0x99f0ceu); return;
}
__attribute__((noinline)) void fn_0099f0ce(X86 *RECOMP_CTX c) {
    {   /* 0099f0ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f0cf RET */
}
__attribute__((noinline)) void fn_0099f0d0(X86 *RECOMP_CTX c) {
    {   /* 0099f0d0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f0d5 PUSH 0x9fbcb8 */
        uint32_t v_ = 0x9fbcb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9bbcu;  /* 0099f0da MOV ECX,0xad9bbc */
    {   /* 0099f0df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f0e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x99f0dfu; recomp_jump(c, 0x99f0e4u); return;
}
__attribute__((noinline)) void fn_0099f0e4(X86 *RECOMP_CTX c) {
    {   /* 0099f0e4 PUSH 0x9df9c0 */
        uint32_t v_ = 0x9df9c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f0e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f0eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f0e9u; recomp_jump(c, 0x99f0eeu); return;
}
__attribute__((noinline)) void fn_0099f0ee(X86 *RECOMP_CTX c) {
    {   /* 0099f0ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f0ef RET */
}
__attribute__((noinline)) void fn_0099f0f0(X86 *RECOMP_CTX c) {
    {   /* 0099f0f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f0f2 PUSH 0x9fbcd4 */
        uint32_t v_ = 0x9fbcd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9bacu;  /* 0099f0f7 MOV ECX,0xad9bac */
    {   /* 0099f0fc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f101u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99f0fcu; recomp_jump(c, 0x99f101u); return;
}
__attribute__((noinline)) void fn_0099f101(X86 *RECOMP_CTX c) {
    {   /* 0099f101 PUSH 0x9df9d0 */
        uint32_t v_ = 0x9df9d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f106 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f10bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f106u; recomp_jump(c, 0x99f10bu); return;
}
__attribute__((noinline)) void fn_0099f10b(X86 *RECOMP_CTX c) {
    {   /* 0099f10b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f10c RET */
}
__attribute__((noinline)) void fn_0099f110(X86 *RECOMP_CTX c) {
    {   /* 0099f110 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f112 PUSH 0x9fbce8 */
        uint32_t v_ = 0x9fbce8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9bc4u;  /* 0099f117 MOV ECX,0xad9bc4 */
    {   /* 0099f11c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f121u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99f11cu; recomp_jump(c, 0x99f121u); return;
}
__attribute__((noinline)) void fn_0099f121(X86 *RECOMP_CTX c) {
    {   /* 0099f121 PUSH 0x9df9e0 */
        uint32_t v_ = 0x9df9e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f126 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f12bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f126u; recomp_jump(c, 0x99f12bu); return;
}
__attribute__((noinline)) void fn_0099f12b(X86 *RECOMP_CTX c) {
    {   /* 0099f12b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f12c RET */
}
__attribute__((noinline)) void fn_0099f130(X86 *RECOMP_CTX c) {
    {   /* 0099f130 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f132 PUSH 0x9fbcfc */
        uint32_t v_ = 0x9fbcfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9bb4u;  /* 0099f137 MOV ECX,0xad9bb4 */
    {   /* 0099f13c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f141u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99f13cu; recomp_jump(c, 0x99f141u); return;
}
__attribute__((noinline)) void fn_0099f141(X86 *RECOMP_CTX c) {
    {   /* 0099f141 PUSH 0x9df9f0 */
        uint32_t v_ = 0x9df9f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f146 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f14bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f146u; recomp_jump(c, 0x99f14bu); return;
}
__attribute__((noinline)) void fn_0099f14b(X86 *RECOMP_CTX c) {
    {   /* 0099f14b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f14c RET */
}
__attribute__((noinline)) void fn_0099f150(X86 *RECOMP_CTX c) {
    {   /* 0099f150 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f152 PUSH 0x9fbd10 */
        uint32_t v_ = 0x9fbd10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9bd4u;  /* 0099f157 MOV ECX,0xad9bd4 */
    {   /* 0099f15c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f161u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x99f15cu; recomp_jump(c, 0x99f161u); return;
}
__attribute__((noinline)) void fn_0099f161(X86 *RECOMP_CTX c) {
    {   /* 0099f161 PUSH 0x9dfa00 */
        uint32_t v_ = 0x9dfa00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f166 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f16bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f166u; recomp_jump(c, 0x99f16bu); return;
}
__attribute__((noinline)) void fn_0099f16b(X86 *RECOMP_CTX c) {
    {   /* 0099f16b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f16c RET */
}
__attribute__((noinline)) void fn_0099f170(X86 *RECOMP_CTX c) {
    {   /* 0099f170 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f175u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99f170u; recomp_jump(c, 0x99f175u); return;
}
__attribute__((noinline)) void fn_0099f175(X86 *RECOMP_CTX c) {
    wr32(0xad9c14u, (uint32_t)(c->r[0]));  /* 0099f175 MOV dword ptr [0xad9c14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f17a RET */
}
__attribute__((noinline)) void fn_0099f180(X86 *RECOMP_CTX c) {
    {   /* 0099f180 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f185u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99f180u; recomp_jump(c, 0x99f185u); return;
}
__attribute__((noinline)) void fn_0099f185(X86 *RECOMP_CTX c) {
    wr32(0xad9bf8u, (uint32_t)(c->r[0]));  /* 0099f185 MOV dword ptr [0xad9bf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f18a RET */
}
__attribute__((noinline)) void fn_0099f190(X86 *RECOMP_CTX c) {
    {   /* 0099f190 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f195u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99f190u; recomp_jump(c, 0x99f195u); return;
}
__attribute__((noinline)) void fn_0099f195(X86 *RECOMP_CTX c) {
    wr32(0xad9c10u, (uint32_t)(c->r[0]));  /* 0099f195 MOV dword ptr [0xad9c10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f19a RET */
}
__attribute__((noinline)) void fn_0099f1a0(X86 *RECOMP_CTX c) {
    {   /* 0099f1a0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f1a5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99f1a0u; recomp_jump(c, 0x99f1a5u); return;
}
__attribute__((noinline)) void fn_0099f1a5(X86 *RECOMP_CTX c) {
    wr32(0xad9c38u, (uint32_t)(c->r[0]));  /* 0099f1a5 MOV dword ptr [0xad9c38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f1aa RET */
}
__attribute__((noinline)) void fn_0099f1b0(X86 *RECOMP_CTX c) {
    {   /* 0099f1b0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f1b5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99f1b0u; recomp_jump(c, 0x99f1b5u); return;
}
__attribute__((noinline)) void fn_0099f1b5(X86 *RECOMP_CTX c) {
    wr32(0xad9c1cu, (uint32_t)(c->r[0]));  /* 0099f1b5 MOV dword ptr [0xad9c1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f1ba RET */
}
__attribute__((noinline)) void fn_0099f1c0(X86 *RECOMP_CTX c) {
    {   /* 0099f1c0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f1c5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99f1c0u; recomp_jump(c, 0x99f1c5u); return;
}
__attribute__((noinline)) void fn_0099f1c5(X86 *RECOMP_CTX c) {
    wr32(0xad9bf4u, (uint32_t)(c->r[0]));  /* 0099f1c5 MOV dword ptr [0xad9bf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f1ca RET */
}
__attribute__((noinline)) void fn_0099f1d0(X86 *RECOMP_CTX c) {
    {   /* 0099f1d0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f1d5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99f1d0u; recomp_jump(c, 0x99f1d5u); return;
}
__attribute__((noinline)) void fn_0099f1d5(X86 *RECOMP_CTX c) {
    wr32(0xad9c44u, (uint32_t)(c->r[0]));  /* 0099f1d5 MOV dword ptr [0xad9c44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f1da RET */
}
__attribute__((noinline)) void fn_0099f1e0(X86 *RECOMP_CTX c) {
    {   /* 0099f1e0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f1e5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99f1e0u; recomp_jump(c, 0x99f1e5u); return;
}
__attribute__((noinline)) void fn_0099f1e5(X86 *RECOMP_CTX c) {
    wr32(0xad9c00u, (uint32_t)(c->r[0]));  /* 0099f1e5 MOV dword ptr [0xad9c00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f1ea RET */
}
__attribute__((noinline)) void fn_0099f1f0(X86 *RECOMP_CTX c) {
    {   /* 0099f1f0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f1f5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99f1f0u; recomp_jump(c, 0x99f1f5u); return;
}
__attribute__((noinline)) void fn_0099f1f5(X86 *RECOMP_CTX c) {
    wr32(0xad9c08u, (uint32_t)(c->r[0]));  /* 0099f1f5 MOV dword ptr [0xad9c08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f1fa RET */
}
__attribute__((noinline)) void fn_0099f200(X86 *RECOMP_CTX c) {
    {   /* 0099f200 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f205u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99f200u; recomp_jump(c, 0x99f205u); return;
}
__attribute__((noinline)) void fn_0099f205(X86 *RECOMP_CTX c) {
    wr32(0xad9c48u, (uint32_t)(c->r[0]));  /* 0099f205 MOV dword ptr [0xad9c48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f20a RET */
}
__attribute__((noinline)) void fn_0099f210(X86 *RECOMP_CTX c) {
    {   /* 0099f210 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f215u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99f210u; recomp_jump(c, 0x99f215u); return;
}
__attribute__((noinline)) void fn_0099f215(X86 *RECOMP_CTX c) {
    wr32(0xad9c30u, (uint32_t)(c->r[0]));  /* 0099f215 MOV dword ptr [0xad9c30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f21a RET */
}
__attribute__((noinline)) void fn_0099f220(X86 *RECOMP_CTX c) {
    {   /* 0099f220 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f225u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99f220u; recomp_jump(c, 0x99f225u); return;
}
__attribute__((noinline)) void fn_0099f225(X86 *RECOMP_CTX c) {
    wr32(0xad9c04u, (uint32_t)(c->r[0]));  /* 0099f225 MOV dword ptr [0xad9c04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f22a RET */
}
__attribute__((noinline)) void fn_0099f230(X86 *RECOMP_CTX c) {
    {   /* 0099f230 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f235u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99f230u; recomp_jump(c, 0x99f235u); return;
}
__attribute__((noinline)) void fn_0099f235(X86 *RECOMP_CTX c) {
    wr32(0xad9c40u, (uint32_t)(c->r[0]));  /* 0099f235 MOV dword ptr [0xad9c40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f23a RET */
}
__attribute__((noinline)) void fn_0099f240(X86 *RECOMP_CTX c) {
    {   /* 0099f240 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f245u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99f240u; recomp_jump(c, 0x99f245u); return;
}
__attribute__((noinline)) void fn_0099f245(X86 *RECOMP_CTX c) {
    wr32(0xad9bfcu, (uint32_t)(c->r[0]));  /* 0099f245 MOV dword ptr [0xad9bfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f24a RET */
}
__attribute__((noinline)) void fn_0099f250(X86 *RECOMP_CTX c) {
    {   /* 0099f250 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f255u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99f250u; recomp_jump(c, 0x99f255u); return;
}
__attribute__((noinline)) void fn_0099f255(X86 *RECOMP_CTX c) {
    wr32(0xad9c18u, (uint32_t)(c->r[0]));  /* 0099f255 MOV dword ptr [0xad9c18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f25a RET */
}
__attribute__((noinline)) void fn_0099f260(X86 *RECOMP_CTX c) {
    {   /* 0099f260 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f265u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99f260u; recomp_jump(c, 0x99f265u); return;
}
__attribute__((noinline)) void fn_0099f265(X86 *RECOMP_CTX c) {
    wr32(0xad9c28u, (uint32_t)(c->r[0]));  /* 0099f265 MOV dword ptr [0xad9c28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f26a RET */
}
__attribute__((noinline)) void fn_0099f270(X86 *RECOMP_CTX c) {
    {   /* 0099f270 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f275u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99f270u; recomp_jump(c, 0x99f275u); return;
}
__attribute__((noinline)) void fn_0099f275(X86 *RECOMP_CTX c) {
    wr32(0xad9c24u, (uint32_t)(c->r[0]));  /* 0099f275 MOV dword ptr [0xad9c24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f27a RET */
}
__attribute__((noinline)) void fn_0099f280(X86 *RECOMP_CTX c) {
    {   /* 0099f280 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f285u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99f280u; recomp_jump(c, 0x99f285u); return;
}
__attribute__((noinline)) void fn_0099f285(X86 *RECOMP_CTX c) {
    wr32(0xad9c2cu, (uint32_t)(c->r[0]));  /* 0099f285 MOV dword ptr [0xad9c2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f28a RET */
}
__attribute__((noinline)) void fn_0099f290(X86 *RECOMP_CTX c) {
    {   /* 0099f290 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f295u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99f290u; recomp_jump(c, 0x99f295u); return;
}
__attribute__((noinline)) void fn_0099f295(X86 *RECOMP_CTX c) {
    wr32(0xad9c20u, (uint32_t)(c->r[0]));  /* 0099f295 MOV dword ptr [0xad9c20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f29a RET */
}
__attribute__((noinline)) void fn_0099f2a0(X86 *RECOMP_CTX c) {
    {   /* 0099f2a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f2a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99f2a0u; recomp_jump(c, 0x99f2a5u); return;
}
__attribute__((noinline)) void fn_0099f2a5(X86 *RECOMP_CTX c) {
    wr32(0xad9c0cu, (uint32_t)(c->r[0]));  /* 0099f2a5 MOV dword ptr [0xad9c0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f2aa RET */
}
__attribute__((noinline)) void fn_0099f2b0(X86 *RECOMP_CTX c) {
    {   /* 0099f2b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f2b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99f2b0u; recomp_jump(c, 0x99f2b5u); return;
}
__attribute__((noinline)) void fn_0099f2b5(X86 *RECOMP_CTX c) {
    wr32(0xad9c34u, (uint32_t)(c->r[0]));  /* 0099f2b5 MOV dword ptr [0xad9c34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f2ba RET */
}
__attribute__((noinline)) void fn_0099f2c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad9c3cu;  /* 0099f2c0 MOV ECX,0xad9c3c */
    c->eip = 0x99f2c5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099f2c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099f2d0(X86 *RECOMP_CTX c) {
    {   /* 0099f2d0 PUSH 0x9dfa10 */
        uint32_t v_ = 0x9dfa10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f2d5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f2dau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f2d5u; recomp_jump(c, 0x99f2dau); return;
}
__attribute__((noinline)) void fn_0099f2da(X86 *RECOMP_CTX c) {
    {   /* 0099f2da POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f2db RET */
}
__attribute__((noinline)) void fn_0099f2e0(X86 *RECOMP_CTX c) {
    {   /* 0099f2e0 PUSH 0x9dfa40 */
        uint32_t v_ = 0x9dfa40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f2e5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f2eau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f2e5u; recomp_jump(c, 0x99f2eau); return;
}
__attribute__((noinline)) void fn_0099f2ea(X86 *RECOMP_CTX c) {
    {   /* 0099f2ea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f2eb RET */
}
__attribute__((noinline)) void fn_0099f2f0(X86 *RECOMP_CTX c) {
    {   /* 0099f2f0 PUSH 0x191 */
        uint32_t v_ = 0x191u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9ca0u;  /* 0099f2f5 MOV ECX,0xad9ca0 */
    {   /* 0099f2fa CALL 0x4a0d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f2ffu);
        recomp_call(c, 0x4a0d60u);
    }
    c->eip = 0x99f2fau; recomp_jump(c, 0x99f2ffu); return;
}
__attribute__((noinline)) void fn_0099f2ff(X86 *RECOMP_CTX c) {
    {   /* 0099f2ff PUSH 0x9dfa70 */
        uint32_t v_ = 0x9dfa70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f304 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f309u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f304u; recomp_jump(c, 0x99f309u); return;
}
__attribute__((noinline)) void fn_0099f309(X86 *RECOMP_CTX c) {
    {   /* 0099f309 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f30a RET */
}
__attribute__((noinline)) void fn_0099f310(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad9dc0u;  /* 0099f310 MOV ECX,0xad9dc0 */
    {   /* 0099f315 CALL 0x4a13a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f31au);
        recomp_call(c, 0x4a13a0u);
    }
    c->eip = 0x99f315u; recomp_jump(c, 0x99f31au); return;
}
__attribute__((noinline)) void fn_0099f31a(X86 *RECOMP_CTX c) {
    {   /* 0099f31a PUSH 0x9dfa80 */
        uint32_t v_ = 0x9dfa80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f31f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f324u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f31fu; recomp_jump(c, 0x99f324u); return;
}
__attribute__((noinline)) void fn_0099f324(X86 *RECOMP_CTX c) {
    {   /* 0099f324 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f325 RET */
}
__attribute__((noinline)) void fn_0099f330(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad9ed8u;  /* 0099f330 MOV ECX,0xad9ed8 */
    {   /* 0099f335 CALL 0x4a17c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f33au);
        recomp_call(c, 0x4a17c0u);
    }
    c->eip = 0x99f335u; recomp_jump(c, 0x99f33au); return;
}
__attribute__((noinline)) void fn_0099f33a(X86 *RECOMP_CTX c) {
    {   /* 0099f33a PUSH 0x9dfa90 */
        uint32_t v_ = 0x9dfa90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f33f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f344u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f33fu; recomp_jump(c, 0x99f344u); return;
}
__attribute__((noinline)) void fn_0099f344(X86 *RECOMP_CTX c) {
    {   /* 0099f344 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f345 RET */
}
__attribute__((noinline)) void fn_0099f350(X86 *RECOMP_CTX c) {
    {   /* 0099f350 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f352 PUSH 0x9fc690 */
        uint32_t v_ = 0x9fc690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9fecu;  /* 0099f357 MOV ECX,0xad9fec */
    {   /* 0099f35c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f361u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f35cu; recomp_jump(c, 0x99f361u); return;
}
__attribute__((noinline)) void fn_0099f361(X86 *RECOMP_CTX c) {
    {   /* 0099f361 PUSH 0x9dfaa0 */
        uint32_t v_ = 0x9dfaa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f366 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f36bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f366u; recomp_jump(c, 0x99f36bu); return;
}
__attribute__((noinline)) void fn_0099f36b(X86 *RECOMP_CTX c) {
    {   /* 0099f36b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f36c RET */
}
__attribute__((noinline)) void fn_0099f370(X86 *RECOMP_CTX c) {
    {   /* 0099f370 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f375u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99f370u; recomp_jump(c, 0x99f375u); return;
}
__attribute__((noinline)) void fn_0099f375(X86 *RECOMP_CTX c) {
    wr32(0xada130u, (uint32_t)(c->r[0]));  /* 0099f375 MOV dword ptr [0xada130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f37a RET */
}
__attribute__((noinline)) void fn_0099f380(X86 *RECOMP_CTX c) {
    {   /* 0099f380 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f385u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99f380u; recomp_jump(c, 0x99f385u); return;
}
__attribute__((noinline)) void fn_0099f385(X86 *RECOMP_CTX c) {
    wr32(0xada0bcu, (uint32_t)(c->r[0]));  /* 0099f385 MOV dword ptr [0xada0bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f38a RET */
}
__attribute__((noinline)) void fn_0099f390(X86 *RECOMP_CTX c) {
    {   /* 0099f390 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f395u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99f390u; recomp_jump(c, 0x99f395u); return;
}
__attribute__((noinline)) void fn_0099f395(X86 *RECOMP_CTX c) {
    wr32(0xada10cu, (uint32_t)(c->r[0]));  /* 0099f395 MOV dword ptr [0xada10c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f39a RET */
}
__attribute__((noinline)) void fn_0099f3a0(X86 *RECOMP_CTX c) {
    {   /* 0099f3a0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f3a5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99f3a0u; recomp_jump(c, 0x99f3a5u); return;
}
__attribute__((noinline)) void fn_0099f3a5(X86 *RECOMP_CTX c) {
    wr32(0xada274u, (uint32_t)(c->r[0]));  /* 0099f3a5 MOV dword ptr [0xada274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f3aa RET */
}
__attribute__((noinline)) void fn_0099f3b0(X86 *RECOMP_CTX c) {
    {   /* 0099f3b0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f3b5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99f3b0u; recomp_jump(c, 0x99f3b5u); return;
}
__attribute__((noinline)) void fn_0099f3b5(X86 *RECOMP_CTX c) {
    wr32(0xada190u, (uint32_t)(c->r[0]));  /* 0099f3b5 MOV dword ptr [0xada190],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f3ba RET */
}
__attribute__((noinline)) void fn_0099f3c0(X86 *RECOMP_CTX c) {
    {   /* 0099f3c0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f3c5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99f3c0u; recomp_jump(c, 0x99f3c5u); return;
}
__attribute__((noinline)) void fn_0099f3c5(X86 *RECOMP_CTX c) {
    wr32(0xada0b0u, (uint32_t)(c->r[0]));  /* 0099f3c5 MOV dword ptr [0xada0b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f3ca RET */
}
__attribute__((noinline)) void fn_0099f3d0(X86 *RECOMP_CTX c) {
    {   /* 0099f3d0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f3d5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99f3d0u; recomp_jump(c, 0x99f3d5u); return;
}
__attribute__((noinline)) void fn_0099f3d5(X86 *RECOMP_CTX c) {
    wr32(0xada2d0u, (uint32_t)(c->r[0]));  /* 0099f3d5 MOV dword ptr [0xada2d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f3da RET */
}
__attribute__((noinline)) void fn_0099f3e0(X86 *RECOMP_CTX c) {
    {   /* 0099f3e0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f3e5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99f3e0u; recomp_jump(c, 0x99f3e5u); return;
}
__attribute__((noinline)) void fn_0099f3e5(X86 *RECOMP_CTX c) {
    wr32(0xada0ecu, (uint32_t)(c->r[0]));  /* 0099f3e5 MOV dword ptr [0xada0ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f3ea RET */
}
__attribute__((noinline)) void fn_0099f3f0(X86 *RECOMP_CTX c) {
    {   /* 0099f3f0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f3f5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99f3f0u; recomp_jump(c, 0x99f3f5u); return;
}
__attribute__((noinline)) void fn_0099f3f5(X86 *RECOMP_CTX c) {
    wr32(0xada0f4u, (uint32_t)(c->r[0]));  /* 0099f3f5 MOV dword ptr [0xada0f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f3fa RET */
}
__attribute__((noinline)) void fn_0099f400(X86 *RECOMP_CTX c) {
    {   /* 0099f400 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f405u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99f400u; recomp_jump(c, 0x99f405u); return;
}
__attribute__((noinline)) void fn_0099f405(X86 *RECOMP_CTX c) {
    wr32(0xada2d4u, (uint32_t)(c->r[0]));  /* 0099f405 MOV dword ptr [0xada2d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f40a RET */
}
__attribute__((noinline)) void fn_0099f410(X86 *RECOMP_CTX c) {
    {   /* 0099f410 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f415u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99f410u; recomp_jump(c, 0x99f415u); return;
}
__attribute__((noinline)) void fn_0099f415(X86 *RECOMP_CTX c) {
    wr32(0xada254u, (uint32_t)(c->r[0]));  /* 0099f415 MOV dword ptr [0xada254],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f41a RET */
}
__attribute__((noinline)) void fn_0099f420(X86 *RECOMP_CTX c) {
    {   /* 0099f420 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f425u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99f420u; recomp_jump(c, 0x99f425u); return;
}
__attribute__((noinline)) void fn_0099f425(X86 *RECOMP_CTX c) {
    wr32(0xada0f0u, (uint32_t)(c->r[0]));  /* 0099f425 MOV dword ptr [0xada0f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f42a RET */
}
__attribute__((noinline)) void fn_0099f430(X86 *RECOMP_CTX c) {
    {   /* 0099f430 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f435u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99f430u; recomp_jump(c, 0x99f435u); return;
}
__attribute__((noinline)) void fn_0099f435(X86 *RECOMP_CTX c) {
    wr32(0xada2c4u, (uint32_t)(c->r[0]));  /* 0099f435 MOV dword ptr [0xada2c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f43a RET */
}
__attribute__((noinline)) void fn_0099f440(X86 *RECOMP_CTX c) {
    {   /* 0099f440 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f445u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99f440u; recomp_jump(c, 0x99f445u); return;
}
__attribute__((noinline)) void fn_0099f445(X86 *RECOMP_CTX c) {
    wr32(0xada0c8u, (uint32_t)(c->r[0]));  /* 0099f445 MOV dword ptr [0xada0c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f44a RET */
}
__attribute__((noinline)) void fn_0099f450(X86 *RECOMP_CTX c) {
    {   /* 0099f450 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f455u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99f450u; recomp_jump(c, 0x99f455u); return;
}
__attribute__((noinline)) void fn_0099f455(X86 *RECOMP_CTX c) {
    wr32(0xada15cu, (uint32_t)(c->r[0]));  /* 0099f455 MOV dword ptr [0xada15c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f45a RET */
}
__attribute__((noinline)) void fn_0099f460(X86 *RECOMP_CTX c) {
    {   /* 0099f460 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f465u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99f460u; recomp_jump(c, 0x99f465u); return;
}
__attribute__((noinline)) void fn_0099f465(X86 *RECOMP_CTX c) {
    wr32(0xada1acu, (uint32_t)(c->r[0]));  /* 0099f465 MOV dword ptr [0xada1ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f46a RET */
}
__attribute__((noinline)) void fn_0099f470(X86 *RECOMP_CTX c) {
    {   /* 0099f470 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f475u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99f470u; recomp_jump(c, 0x99f475u); return;
}
__attribute__((noinline)) void fn_0099f475(X86 *RECOMP_CTX c) {
    wr32(0xada1a8u, (uint32_t)(c->r[0]));  /* 0099f475 MOV dword ptr [0xada1a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f47a RET */
}
__attribute__((noinline)) void fn_0099f480(X86 *RECOMP_CTX c) {
    {   /* 0099f480 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f485u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99f480u; recomp_jump(c, 0x99f485u); return;
}
__attribute__((noinline)) void fn_0099f485(X86 *RECOMP_CTX c) {
    wr32(0xada250u, (uint32_t)(c->r[0]));  /* 0099f485 MOV dword ptr [0xada250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f48a RET */
}
__attribute__((noinline)) void fn_0099f490(X86 *RECOMP_CTX c) {
    {   /* 0099f490 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f495u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99f490u; recomp_jump(c, 0x99f495u); return;
}
__attribute__((noinline)) void fn_0099f495(X86 *RECOMP_CTX c) {
    wr32(0xada19cu, (uint32_t)(c->r[0]));  /* 0099f495 MOV dword ptr [0xada19c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f49a RET */
}
__attribute__((noinline)) void fn_0099f4a0(X86 *RECOMP_CTX c) {
    {   /* 0099f4a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f4a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99f4a0u; recomp_jump(c, 0x99f4a5u); return;
}
__attribute__((noinline)) void fn_0099f4a5(X86 *RECOMP_CTX c) {
    wr32(0xada0f8u, (uint32_t)(c->r[0]));  /* 0099f4a5 MOV dword ptr [0xada0f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f4aa RET */
}
__attribute__((noinline)) void fn_0099f4b0(X86 *RECOMP_CTX c) {
    {   /* 0099f4b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f4b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99f4b0u; recomp_jump(c, 0x99f4b5u); return;
}
__attribute__((noinline)) void fn_0099f4b5(X86 *RECOMP_CTX c) {
    wr32(0xada260u, (uint32_t)(c->r[0]));  /* 0099f4b5 MOV dword ptr [0xada260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f4ba RET */
}
__attribute__((noinline)) void fn_0099f4c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xada288u;  /* 0099f4c0 MOV ECX,0xada288 */
    c->eip = 0x99f4c5u; recomp_jump(c, 0x6f0c20u); return;  /* 0099f4c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099f4d0(X86 *RECOMP_CTX c) {
    {   /* 0099f4d0 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f4d2 PUSH 0x9fd0ec */
        uint32_t v_ = 0x9fd0ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1c8u;  /* 0099f4d7 MOV ECX,0xada1c8 */
    {   /* 0099f4dc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f4e1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f4dcu; recomp_jump(c, 0x99f4e1u); return;
}
__attribute__((noinline)) void fn_0099f4e1(X86 *RECOMP_CTX c) {
    {   /* 0099f4e1 PUSH 0x9dfab0 */
        uint32_t v_ = 0x9dfab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f4e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f4ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f4e6u; recomp_jump(c, 0x99f4ebu); return;
}
__attribute__((noinline)) void fn_0099f4eb(X86 *RECOMP_CTX c) {
    {   /* 0099f4eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f4ec RET */
}
__attribute__((noinline)) void fn_0099f4f0(X86 *RECOMP_CTX c) {
    {   /* 0099f4f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f4f2 PUSH 0x9fd104 */
        uint32_t v_ = 0x9fd104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada168u;  /* 0099f4f7 MOV ECX,0xada168 */
    {   /* 0099f4fc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f501u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f4fcu; recomp_jump(c, 0x99f501u); return;
}
__attribute__((noinline)) void fn_0099f501(X86 *RECOMP_CTX c) {
    {   /* 0099f501 PUSH 0x9dfac0 */
        uint32_t v_ = 0x9dfac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f506 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f50bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f506u; recomp_jump(c, 0x99f50bu); return;
}
__attribute__((noinline)) void fn_0099f50b(X86 *RECOMP_CTX c) {
    {   /* 0099f50b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f50c RET */
}
__attribute__((noinline)) void fn_0099f510(X86 *RECOMP_CTX c) {
    {   /* 0099f510 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f512 PUSH 0x9fd124 */
        uint32_t v_ = 0x9fd124u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada160u;  /* 0099f517 MOV ECX,0xada160 */
    {   /* 0099f51c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f521u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f51cu; recomp_jump(c, 0x99f521u); return;
}
__attribute__((noinline)) void fn_0099f521(X86 *RECOMP_CTX c) {
    {   /* 0099f521 PUSH 0x9dfad0 */
        uint32_t v_ = 0x9dfad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f526 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f52bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f526u; recomp_jump(c, 0x99f52bu); return;
}
__attribute__((noinline)) void fn_0099f52b(X86 *RECOMP_CTX c) {
    {   /* 0099f52b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f52c RET */
}
__attribute__((noinline)) void fn_0099f530(X86 *RECOMP_CTX c) {
    {   /* 0099f530 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f535 PUSH 0x9fd144 */
        uint32_t v_ = 0x9fd144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0a0u;  /* 0099f53a MOV ECX,0xada0a0 */
    {   /* 0099f53f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f544u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f53fu; recomp_jump(c, 0x99f544u); return;
}
__attribute__((noinline)) void fn_0099f544(X86 *RECOMP_CTX c) {
    {   /* 0099f544 PUSH 0x9dfae0 */
        uint32_t v_ = 0x9dfae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f549 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f54eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f549u; recomp_jump(c, 0x99f54eu); return;
}
__attribute__((noinline)) void fn_0099f54e(X86 *RECOMP_CTX c) {
    {   /* 0099f54e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f54f RET */
}
__attribute__((noinline)) void fn_0099f550(X86 *RECOMP_CTX c) {
    {   /* 0099f550 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f555 PUSH 0x9fd164 */
        uint32_t v_ = 0x9fd164u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada110u;  /* 0099f55a MOV ECX,0xada110 */
    {   /* 0099f55f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f564u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f55fu; recomp_jump(c, 0x99f564u); return;
}
__attribute__((noinline)) void fn_0099f564(X86 *RECOMP_CTX c) {
    {   /* 0099f564 PUSH 0x9dfaf0 */
        uint32_t v_ = 0x9dfaf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f569 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f56eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f569u; recomp_jump(c, 0x99f56eu); return;
}
__attribute__((noinline)) void fn_0099f56e(X86 *RECOMP_CTX c) {
    {   /* 0099f56e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f56f RET */
}
__attribute__((noinline)) void fn_0099f570(X86 *RECOMP_CTX c) {
    {   /* 0099f570 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f575 PUSH 0x9fd184 */
        uint32_t v_ = 0x9fd184u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada170u;  /* 0099f57a MOV ECX,0xada170 */
    {   /* 0099f57f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f584u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f57fu; recomp_jump(c, 0x99f584u); return;
}
__attribute__((noinline)) void fn_0099f584(X86 *RECOMP_CTX c) {
    {   /* 0099f584 PUSH 0x9dfb00 */
        uint32_t v_ = 0x9dfb00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f589 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f58eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f589u; recomp_jump(c, 0x99f58eu); return;
}
__attribute__((noinline)) void fn_0099f58e(X86 *RECOMP_CTX c) {
    {   /* 0099f58e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f58f RET */
}
__attribute__((noinline)) void fn_0099f590(X86 *RECOMP_CTX c) {
    {   /* 0099f590 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f595 PUSH 0x9fd1a4 */
        uint32_t v_ = 0x9fd1a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada180u;  /* 0099f59a MOV ECX,0xada180 */
    {   /* 0099f59f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f5a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f59fu; recomp_jump(c, 0x99f5a4u); return;
}
__attribute__((noinline)) void fn_0099f5a4(X86 *RECOMP_CTX c) {
    {   /* 0099f5a4 PUSH 0x9dfb10 */
        uint32_t v_ = 0x9dfb10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f5a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f5aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f5a9u; recomp_jump(c, 0x99f5aeu); return;
}
__attribute__((noinline)) void fn_0099f5ae(X86 *RECOMP_CTX c) {
    {   /* 0099f5ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f5af RET */
}
__attribute__((noinline)) void fn_0099f5b0(X86 *RECOMP_CTX c) {
    {   /* 0099f5b0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f5b5 PUSH 0x9fd1c4 */
        uint32_t v_ = 0x9fd1c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1a0u;  /* 0099f5ba MOV ECX,0xada1a0 */
    {   /* 0099f5bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f5c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f5bfu; recomp_jump(c, 0x99f5c4u); return;
}
__attribute__((noinline)) void fn_0099f5c4(X86 *RECOMP_CTX c) {
    {   /* 0099f5c4 PUSH 0x9dfb20 */
        uint32_t v_ = 0x9dfb20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f5c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f5ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f5c9u; recomp_jump(c, 0x99f5ceu); return;
}
__attribute__((noinline)) void fn_0099f5ce(X86 *RECOMP_CTX c) {
    {   /* 0099f5ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f5cf RET */
}
__attribute__((noinline)) void fn_0099f5d0(X86 *RECOMP_CTX c) {
    {   /* 0099f5d0 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f5d5 PUSH 0x9fd1e4 */
        uint32_t v_ = 0x9fd1e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0dcu;  /* 0099f5da MOV ECX,0xada0dc */
    {   /* 0099f5df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f5e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f5dfu; recomp_jump(c, 0x99f5e4u); return;
}
__attribute__((noinline)) void fn_0099f5e4(X86 *RECOMP_CTX c) {
    {   /* 0099f5e4 PUSH 0x9dfb30 */
        uint32_t v_ = 0x9dfb30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f5e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f5eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f5e9u; recomp_jump(c, 0x99f5eeu); return;
}
__attribute__((noinline)) void fn_0099f5ee(X86 *RECOMP_CTX c) {
    {   /* 0099f5ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f5ef RET */
}
__attribute__((noinline)) void fn_0099f5f0(X86 *RECOMP_CTX c) {
    {   /* 0099f5f0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f5f5 PUSH 0x9fd204 */
        uint32_t v_ = 0x9fd204u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada144u;  /* 0099f5fa MOV ECX,0xada144 */
    {   /* 0099f5ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f604u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f5ffu; recomp_jump(c, 0x99f604u); return;
}
__attribute__((noinline)) void fn_0099f604(X86 *RECOMP_CTX c) {
    {   /* 0099f604 PUSH 0x9dfb40 */
        uint32_t v_ = 0x9dfb40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f609 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f60eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f609u; recomp_jump(c, 0x99f60eu); return;
}
__attribute__((noinline)) void fn_0099f60e(X86 *RECOMP_CTX c) {
    {   /* 0099f60e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f60f RET */
}
__attribute__((noinline)) void fn_0099f610(X86 *RECOMP_CTX c) {
    {   /* 0099f610 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f615 PUSH 0x9fd21c */
        uint32_t v_ = 0x9fd21cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada120u;  /* 0099f61a MOV ECX,0xada120 */
    {   /* 0099f61f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f624u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f61fu; recomp_jump(c, 0x99f624u); return;
}
__attribute__((noinline)) void fn_0099f624(X86 *RECOMP_CTX c) {
    {   /* 0099f624 PUSH 0x9dfb50 */
        uint32_t v_ = 0x9dfb50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f629 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f62eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f629u; recomp_jump(c, 0x99f62eu); return;
}
__attribute__((noinline)) void fn_0099f62e(X86 *RECOMP_CTX c) {
    {   /* 0099f62e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f62f RET */
}
__attribute__((noinline)) void fn_0099f630(X86 *RECOMP_CTX c) {
    {   /* 0099f630 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f632 PUSH 0x9fd234 */
        uint32_t v_ = 0x9fd234u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada218u;  /* 0099f637 MOV ECX,0xada218 */
    {   /* 0099f63c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f641u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f63cu; recomp_jump(c, 0x99f641u); return;
}
__attribute__((noinline)) void fn_0099f641(X86 *RECOMP_CTX c) {
    {   /* 0099f641 PUSH 0x9dfb60 */
        uint32_t v_ = 0x9dfb60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f646 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f64bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f646u; recomp_jump(c, 0x99f64bu); return;
}
__attribute__((noinline)) void fn_0099f64b(X86 *RECOMP_CTX c) {
    {   /* 0099f64b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f64c RET */
}
__attribute__((noinline)) void fn_0099f650(X86 *RECOMP_CTX c) {
    {   /* 0099f650 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f652 PUSH 0x9fd24c */
        uint32_t v_ = 0x9fd24cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada208u;  /* 0099f657 MOV ECX,0xada208 */
    {   /* 0099f65c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f661u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f65cu; recomp_jump(c, 0x99f661u); return;
}
__attribute__((noinline)) void fn_0099f661(X86 *RECOMP_CTX c) {
    {   /* 0099f661 PUSH 0x9dfb70 */
        uint32_t v_ = 0x9dfb70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f666 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f66bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f666u; recomp_jump(c, 0x99f66bu); return;
}
__attribute__((noinline)) void fn_0099f66b(X86 *RECOMP_CTX c) {
    {   /* 0099f66b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f66c RET */
}
__attribute__((noinline)) void fn_0099f670(X86 *RECOMP_CTX c) {
    {   /* 0099f670 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f675 PUSH 0x9fd264 */
        uint32_t v_ = 0x9fd264u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1f8u;  /* 0099f67a MOV ECX,0xada1f8 */
    {   /* 0099f67f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f684u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f67fu; recomp_jump(c, 0x99f684u); return;
}
__attribute__((noinline)) void fn_0099f684(X86 *RECOMP_CTX c) {
    {   /* 0099f684 PUSH 0x9dfb80 */
        uint32_t v_ = 0x9dfb80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f689 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f68eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f689u; recomp_jump(c, 0x99f68eu); return;
}
__attribute__((noinline)) void fn_0099f68e(X86 *RECOMP_CTX c) {
    {   /* 0099f68e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f68f RET */
}
__attribute__((noinline)) void fn_0099f690(X86 *RECOMP_CTX c) {
    {   /* 0099f690 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f695 PUSH 0x9fd290 */
        uint32_t v_ = 0x9fd290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0c0u;  /* 0099f69a MOV ECX,0xada0c0 */
    {   /* 0099f69f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f6a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f69fu; recomp_jump(c, 0x99f6a4u); return;
}
__attribute__((noinline)) void fn_0099f6a4(X86 *RECOMP_CTX c) {
    {   /* 0099f6a4 PUSH 0x9dfb90 */
        uint32_t v_ = 0x9dfb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f6a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f6aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f6a9u; recomp_jump(c, 0x99f6aeu); return;
}
__attribute__((noinline)) void fn_0099f6ae(X86 *RECOMP_CTX c) {
    {   /* 0099f6ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f6af RET */
}
__attribute__((noinline)) void fn_0099f6b0(X86 *RECOMP_CTX c) {
    {   /* 0099f6b0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f6b5 PUSH 0x9fd2b8 */
        uint32_t v_ = 0x9fd2b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada248u;  /* 0099f6ba MOV ECX,0xada248 */
    {   /* 0099f6bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f6c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f6bfu; recomp_jump(c, 0x99f6c4u); return;
}
__attribute__((noinline)) void fn_0099f6c4(X86 *RECOMP_CTX c) {
    {   /* 0099f6c4 PUSH 0x9dfba0 */
        uint32_t v_ = 0x9dfba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f6c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f6ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f6c9u; recomp_jump(c, 0x99f6ceu); return;
}
__attribute__((noinline)) void fn_0099f6ce(X86 *RECOMP_CTX c) {
    {   /* 0099f6ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f6cf RET */
}
__attribute__((noinline)) void fn_0099f6d0(X86 *RECOMP_CTX c) {
    {   /* 0099f6d0 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f6d2 PUSH 0x9fd2d4 */
        uint32_t v_ = 0x9fd2d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada104u;  /* 0099f6d7 MOV ECX,0xada104 */
    {   /* 0099f6dc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f6e1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f6dcu; recomp_jump(c, 0x99f6e1u); return;
}
__attribute__((noinline)) void fn_0099f6e1(X86 *RECOMP_CTX c) {
    {   /* 0099f6e1 PUSH 0x9dfbb0 */
        uint32_t v_ = 0x9dfbb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f6e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f6ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f6e6u; recomp_jump(c, 0x99f6ebu); return;
}
__attribute__((noinline)) void fn_0099f6eb(X86 *RECOMP_CTX c) {
    {   /* 0099f6eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f6ec RET */
}
__attribute__((noinline)) void fn_0099f6f0(X86 *RECOMP_CTX c) {
    {   /* 0099f6f0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f6f5 PUSH 0x9fd2f0 */
        uint32_t v_ = 0x9fd2f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1d8u;  /* 0099f6fa MOV ECX,0xada1d8 */
    {   /* 0099f6ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f704u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f6ffu; recomp_jump(c, 0x99f704u); return;
}
__attribute__((noinline)) void fn_0099f704(X86 *RECOMP_CTX c) {
    {   /* 0099f704 PUSH 0x9dfbc0 */
        uint32_t v_ = 0x9dfbc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f709 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f70eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f709u; recomp_jump(c, 0x99f70eu); return;
}
__attribute__((noinline)) void fn_0099f70e(X86 *RECOMP_CTX c) {
    {   /* 0099f70e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f70f RET */
}
__attribute__((noinline)) void fn_0099f710(X86 *RECOMP_CTX c) {
    {   /* 0099f710 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f715 PUSH 0x9fd318 */
        uint32_t v_ = 0x9fd318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada278u;  /* 0099f71a MOV ECX,0xada278 */
    {   /* 0099f71f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f724u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f71fu; recomp_jump(c, 0x99f724u); return;
}
__attribute__((noinline)) void fn_0099f724(X86 *RECOMP_CTX c) {
    {   /* 0099f724 PUSH 0x9dfbd0 */
        uint32_t v_ = 0x9dfbd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f729 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f72eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f729u; recomp_jump(c, 0x99f72eu); return;
}
__attribute__((noinline)) void fn_0099f72e(X86 *RECOMP_CTX c) {
    {   /* 0099f72e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f72f RET */
}
__attribute__((noinline)) void fn_0099f730(X86 *RECOMP_CTX c) {
    {   /* 0099f730 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f732 PUSH 0x9fd340 */
        uint32_t v_ = 0x9fd340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1e8u;  /* 0099f737 MOV ECX,0xada1e8 */
    {   /* 0099f73c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f741u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f73cu; recomp_jump(c, 0x99f741u); return;
}
__attribute__((noinline)) void fn_0099f741(X86 *RECOMP_CTX c) {
    {   /* 0099f741 PUSH 0x9dfbe0 */
        uint32_t v_ = 0x9dfbe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f746 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f74bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f746u; recomp_jump(c, 0x99f74bu); return;
}
__attribute__((noinline)) void fn_0099f74b(X86 *RECOMP_CTX c) {
    {   /* 0099f74b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f74c RET */
}
__attribute__((noinline)) void fn_0099f750(X86 *RECOMP_CTX c) {
    {   /* 0099f750 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f752 PUSH 0x9fd364 */
        uint32_t v_ = 0x9fd364u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0ccu;  /* 0099f757 MOV ECX,0xada0cc */
    {   /* 0099f75c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f761u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f75cu; recomp_jump(c, 0x99f761u); return;
}
__attribute__((noinline)) void fn_0099f761(X86 *RECOMP_CTX c) {
    {   /* 0099f761 PUSH 0x9dfbf0 */
        uint32_t v_ = 0x9dfbf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f766 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f76bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f766u; recomp_jump(c, 0x99f76bu); return;
}
__attribute__((noinline)) void fn_0099f76b(X86 *RECOMP_CTX c) {
    {   /* 0099f76b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f76c RET */
}
__attribute__((noinline)) void fn_0099f770(X86 *RECOMP_CTX c) {
    {   /* 0099f770 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f772 PUSH 0x9fd388 */
        uint32_t v_ = 0x9fd388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada188u;  /* 0099f777 MOV ECX,0xada188 */
    {   /* 0099f77c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f781u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f77cu; recomp_jump(c, 0x99f781u); return;
}
__attribute__((noinline)) void fn_0099f781(X86 *RECOMP_CTX c) {
    {   /* 0099f781 PUSH 0x9dfc00 */
        uint32_t v_ = 0x9dfc00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f786 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f78bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f786u; recomp_jump(c, 0x99f78bu); return;
}
__attribute__((noinline)) void fn_0099f78b(X86 *RECOMP_CTX c) {
    {   /* 0099f78b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f78c RET */
}
__attribute__((noinline)) void fn_0099f790(X86 *RECOMP_CTX c) {
    {   /* 0099f790 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f792 PUSH 0x9fd3ac */
        uint32_t v_ = 0x9fd3acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0b4u;  /* 0099f797 MOV ECX,0xada0b4 */
    {   /* 0099f79c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f7a1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f79cu; recomp_jump(c, 0x99f7a1u); return;
}
__attribute__((noinline)) void fn_0099f7a1(X86 *RECOMP_CTX c) {
    {   /* 0099f7a1 PUSH 0x9dfc10 */
        uint32_t v_ = 0x9dfc10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f7a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f7abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f7a6u; recomp_jump(c, 0x99f7abu); return;
}
__attribute__((noinline)) void fn_0099f7ab(X86 *RECOMP_CTX c) {
    {   /* 0099f7ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f7ac RET */
}
__attribute__((noinline)) void fn_0099f7b0(X86 *RECOMP_CTX c) {
    {   /* 0099f7b0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f7b2 PUSH 0x9fd3cc */
        uint32_t v_ = 0x9fd3ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0fcu;  /* 0099f7b7 MOV ECX,0xada0fc */
    {   /* 0099f7bc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f7c1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99f7bcu; recomp_jump(c, 0x99f7c1u); return;
}
__attribute__((noinline)) void fn_0099f7c1(X86 *RECOMP_CTX c) {
    {   /* 0099f7c1 PUSH 0x9dfc20 */
        uint32_t v_ = 0x9dfc20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f7c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f7cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f7c6u; recomp_jump(c, 0x99f7cbu); return;
}
__attribute__((noinline)) void fn_0099f7cb(X86 *RECOMP_CTX c) {
    {   /* 0099f7cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f7cc RET */
}
__attribute__((noinline)) void fn_0099f7d0(X86 *RECOMP_CTX c) {
    {   /* 0099f7d0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f7d5 PUSH 0x9fd3f0 */
        uint32_t v_ = 0x9fd3f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada134u;  /* 0099f7da MOV ECX,0xada134 */
    {   /* 0099f7df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f7e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f7dfu; recomp_jump(c, 0x99f7e4u); return;
}
__attribute__((noinline)) void fn_0099f7e4(X86 *RECOMP_CTX c) {
    {   /* 0099f7e4 PUSH 0x9dfc30 */
        uint32_t v_ = 0x9dfc30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f7e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f7eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f7e9u; recomp_jump(c, 0x99f7eeu); return;
}
__attribute__((noinline)) void fn_0099f7ee(X86 *RECOMP_CTX c) {
    {   /* 0099f7ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f7ef RET */
}
__attribute__((noinline)) void fn_0099f7f0(X86 *RECOMP_CTX c) {
    {   /* 0099f7f0 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f7f5 PUSH 0x9fd408 */
        uint32_t v_ = 0x9fd408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada128u;  /* 0099f7fa MOV ECX,0xada128 */
    {   /* 0099f7ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f804u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f7ffu; recomp_jump(c, 0x99f804u); return;
}
__attribute__((noinline)) void fn_0099f804(X86 *RECOMP_CTX c) {
    {   /* 0099f804 PUSH 0x9dfc40 */
        uint32_t v_ = 0x9dfc40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f809 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f80eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f809u; recomp_jump(c, 0x99f80eu); return;
}
__attribute__((noinline)) void fn_0099f80e(X86 *RECOMP_CTX c) {
    {   /* 0099f80e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f80f RET */
}
__attribute__((noinline)) void fn_0099f810(X86 *RECOMP_CTX c) {
    {   /* 0099f810 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f815 PUSH 0x9fd420 */
        uint32_t v_ = 0x9fd420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1e0u;  /* 0099f81a MOV ECX,0xada1e0 */
    {   /* 0099f81f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f824u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f81fu; recomp_jump(c, 0x99f824u); return;
}
__attribute__((noinline)) void fn_0099f824(X86 *RECOMP_CTX c) {
    {   /* 0099f824 PUSH 0x9dfc50 */
        uint32_t v_ = 0x9dfc50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f829 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f82eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f829u; recomp_jump(c, 0x99f82eu); return;
}
__attribute__((noinline)) void fn_0099f82e(X86 *RECOMP_CTX c) {
    {   /* 0099f82e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f82f RET */
}
__attribute__((noinline)) void fn_0099f830(X86 *RECOMP_CTX c) {
    {   /* 0099f830 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f835 PUSH 0x9fd43c */
        uint32_t v_ = 0x9fd43cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1b0u;  /* 0099f83a MOV ECX,0xada1b0 */
    {   /* 0099f83f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f844u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f83fu; recomp_jump(c, 0x99f844u); return;
}
__attribute__((noinline)) void fn_0099f844(X86 *RECOMP_CTX c) {
    {   /* 0099f844 PUSH 0x9dfc60 */
        uint32_t v_ = 0x9dfc60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f849 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f84eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f849u; recomp_jump(c, 0x99f84eu); return;
}
__attribute__((noinline)) void fn_0099f84e(X86 *RECOMP_CTX c) {
    {   /* 0099f84e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f84f RET */
}
__attribute__((noinline)) void fn_0099f850(X86 *RECOMP_CTX c) {
    {   /* 0099f850 PUSH 0x437a0000 */
        uint32_t v_ = 0x437a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f855 PUSH 0x9fd458 */
        uint32_t v_ = 0x9fd458u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada28cu;  /* 0099f85a MOV ECX,0xada28c */
    {   /* 0099f85f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f864u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f85fu; recomp_jump(c, 0x99f864u); return;
}
__attribute__((noinline)) void fn_0099f864(X86 *RECOMP_CTX c) {
    {   /* 0099f864 PUSH 0x9dfc70 */
        uint32_t v_ = 0x9dfc70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f869 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f86eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f869u; recomp_jump(c, 0x99f86eu); return;
}
__attribute__((noinline)) void fn_0099f86e(X86 *RECOMP_CTX c) {
    {   /* 0099f86e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f86f RET */
}
__attribute__((noinline)) void fn_0099f870(X86 *RECOMP_CTX c) {
    {   /* 0099f870 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f875 PUSH 0x9fd478 */
        uint32_t v_ = 0x9fd478u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada210u;  /* 0099f87a MOV ECX,0xada210 */
    {   /* 0099f87f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f884u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f87fu; recomp_jump(c, 0x99f884u); return;
}
__attribute__((noinline)) void fn_0099f884(X86 *RECOMP_CTX c) {
    {   /* 0099f884 PUSH 0x9dfc80 */
        uint32_t v_ = 0x9dfc80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f889 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f88eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f889u; recomp_jump(c, 0x99f88eu); return;
}
__attribute__((noinline)) void fn_0099f88e(X86 *RECOMP_CTX c) {
    {   /* 0099f88e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f88f RET */
}
__attribute__((noinline)) void fn_0099f890(X86 *RECOMP_CTX c) {
    {   /* 0099f890 PUSH 0x43a28000 */
        uint32_t v_ = 0x43a28000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f895 PUSH 0x9fd49c */
        uint32_t v_ = 0x9fd49cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0e4u;  /* 0099f89a MOV ECX,0xada0e4 */
    {   /* 0099f89f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f8a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f89fu; recomp_jump(c, 0x99f8a4u); return;
}
__attribute__((noinline)) void fn_0099f8a4(X86 *RECOMP_CTX c) {
    {   /* 0099f8a4 PUSH 0x9dfc90 */
        uint32_t v_ = 0x9dfc90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f8a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f8aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f8a9u; recomp_jump(c, 0x99f8aeu); return;
}
__attribute__((noinline)) void fn_0099f8ae(X86 *RECOMP_CTX c) {
    {   /* 0099f8ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f8af RET */
}
__attribute__((noinline)) void fn_0099f8b0(X86 *RECOMP_CTX c) {
    {   /* 0099f8b0 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f8b5 PUSH 0x9fd4bc */
        uint32_t v_ = 0x9fd4bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada118u;  /* 0099f8ba MOV ECX,0xada118 */
    {   /* 0099f8bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f8c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f8bfu; recomp_jump(c, 0x99f8c4u); return;
}
__attribute__((noinline)) void fn_0099f8c4(X86 *RECOMP_CTX c) {
    {   /* 0099f8c4 PUSH 0x9dfca0 */
        uint32_t v_ = 0x9dfca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f8c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f8ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f8c9u; recomp_jump(c, 0x99f8ceu); return;
}
__attribute__((noinline)) void fn_0099f8ce(X86 *RECOMP_CTX c) {
    {   /* 0099f8ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f8cf RET */
}
__attribute__((noinline)) void fn_0099f8d0(X86 *RECOMP_CTX c) {
    {   /* 0099f8d0 PUSH 0x43a28000 */
        uint32_t v_ = 0x43a28000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f8d5 PUSH 0x9fd4e0 */
        uint32_t v_ = 0x9fd4e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada2acu;  /* 0099f8da MOV ECX,0xada2ac */
    {   /* 0099f8df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f8e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f8dfu; recomp_jump(c, 0x99f8e4u); return;
}
__attribute__((noinline)) void fn_0099f8e4(X86 *RECOMP_CTX c) {
    {   /* 0099f8e4 PUSH 0x9dfcb0 */
        uint32_t v_ = 0x9dfcb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f8e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f8eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f8e9u; recomp_jump(c, 0x99f8eeu); return;
}
__attribute__((noinline)) void fn_0099f8ee(X86 *RECOMP_CTX c) {
    {   /* 0099f8ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f8ef RET */
}
__attribute__((noinline)) void fn_0099f8f0(X86 *RECOMP_CTX c) {
    {   /* 0099f8f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f8f2 PUSH 0x9fd500 */
        uint32_t v_ = 0x9fd500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada220u;  /* 0099f8f7 MOV ECX,0xada220 */
    {   /* 0099f8fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f901u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f8fcu; recomp_jump(c, 0x99f901u); return;
}
__attribute__((noinline)) void fn_0099f901(X86 *RECOMP_CTX c) {
    {   /* 0099f901 PUSH 0x9dfcc0 */
        uint32_t v_ = 0x9dfcc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f906 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f90bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f906u; recomp_jump(c, 0x99f90bu); return;
}
__attribute__((noinline)) void fn_0099f90b(X86 *RECOMP_CTX c) {
    {   /* 0099f90b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f90c RET */
}
__attribute__((noinline)) void fn_0099f910(X86 *RECOMP_CTX c) {
    {   /* 0099f910 PUSH 0xc1a00000 */
        uint32_t v_ = 0xc1a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f915 PUSH 0x9fd51c */
        uint32_t v_ = 0x9fd51cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad9ff8u;  /* 0099f91a MOV ECX,0xad9ff8 */
    {   /* 0099f91f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f924u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f91fu; recomp_jump(c, 0x99f924u); return;
}
__attribute__((noinline)) void fn_0099f924(X86 *RECOMP_CTX c) {
    {   /* 0099f924 PUSH 0x9dfcd0 */
        uint32_t v_ = 0x9dfcd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f929 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f92eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f929u; recomp_jump(c, 0x99f92eu); return;
}
__attribute__((noinline)) void fn_0099f92e(X86 *RECOMP_CTX c) {
    {   /* 0099f92e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f92f RET */
}
__attribute__((noinline)) void fn_0099f930(X86 *RECOMP_CTX c) {
    {   /* 0099f930 PUSH 0xc2dc0000 */
        uint32_t v_ = 0xc2dc0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f935 PUSH 0x9fd538 */
        uint32_t v_ = 0x9fd538u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada154u;  /* 0099f93a MOV ECX,0xada154 */
    {   /* 0099f93f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f944u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f93fu; recomp_jump(c, 0x99f944u); return;
}
__attribute__((noinline)) void fn_0099f944(X86 *RECOMP_CTX c) {
    {   /* 0099f944 PUSH 0x9dfce0 */
        uint32_t v_ = 0x9dfce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f949 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f94eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f949u; recomp_jump(c, 0x99f94eu); return;
}
__attribute__((noinline)) void fn_0099f94e(X86 *RECOMP_CTX c) {
    {   /* 0099f94e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f94f RET */
}
__attribute__((noinline)) void fn_0099f950(X86 *RECOMP_CTX c) {
    {   /* 0099f950 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f955 PUSH 0x9fd554 */
        uint32_t v_ = 0x9fd554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada200u;  /* 0099f95a MOV ECX,0xada200 */
    {   /* 0099f95f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f964u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f95fu; recomp_jump(c, 0x99f964u); return;
}
__attribute__((noinline)) void fn_0099f964(X86 *RECOMP_CTX c) {
    {   /* 0099f964 PUSH 0x9dfcf0 */
        uint32_t v_ = 0x9dfcf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f969 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f96eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f969u; recomp_jump(c, 0x99f96eu); return;
}
__attribute__((noinline)) void fn_0099f96e(X86 *RECOMP_CTX c) {
    {   /* 0099f96e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f96f RET */
}
__attribute__((noinline)) void fn_0099f970(X86 *RECOMP_CTX c) {
    {   /* 0099f970 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f975 PUSH 0x9fd570 */
        uint32_t v_ = 0x9fd570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0d4u;  /* 0099f97a MOV ECX,0xada0d4 */
    {   /* 0099f97f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f984u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f97fu; recomp_jump(c, 0x99f984u); return;
}
__attribute__((noinline)) void fn_0099f984(X86 *RECOMP_CTX c) {
    {   /* 0099f984 PUSH 0x9dfd00 */
        uint32_t v_ = 0x9dfd00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f989 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f98eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f989u; recomp_jump(c, 0x99f98eu); return;
}
__attribute__((noinline)) void fn_0099f98e(X86 *RECOMP_CTX c) {
    {   /* 0099f98e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f98f RET */
}
__attribute__((noinline)) void fn_0099f990(X86 *RECOMP_CTX c) {
    {   /* 0099f990 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f995 PUSH 0x9fd590 */
        uint32_t v_ = 0x9fd590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada294u;  /* 0099f99a MOV ECX,0xada294 */
    {   /* 0099f99f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f9a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f99fu; recomp_jump(c, 0x99f9a4u); return;
}
__attribute__((noinline)) void fn_0099f9a4(X86 *RECOMP_CTX c) {
    {   /* 0099f9a4 PUSH 0x9dfd10 */
        uint32_t v_ = 0x9dfd10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f9a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f9aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f9a9u; recomp_jump(c, 0x99f9aeu); return;
}
__attribute__((noinline)) void fn_0099f9ae(X86 *RECOMP_CTX c) {
    {   /* 0099f9ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f9af RET */
}
__attribute__((noinline)) void fn_0099f9b0(X86 *RECOMP_CTX c) {
    {   /* 0099f9b0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f9b5 PUSH 0x9fd5ac */
        uint32_t v_ = 0x9fd5acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada264u;  /* 0099f9ba MOV ECX,0xada264 */
    {   /* 0099f9bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f9c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f9bfu; recomp_jump(c, 0x99f9c4u); return;
}
__attribute__((noinline)) void fn_0099f9c4(X86 *RECOMP_CTX c) {
    {   /* 0099f9c4 PUSH 0x9dfd20 */
        uint32_t v_ = 0x9dfd20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f9c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f9ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f9c9u; recomp_jump(c, 0x99f9ceu); return;
}
__attribute__((noinline)) void fn_0099f9ce(X86 *RECOMP_CTX c) {
    {   /* 0099f9ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f9cf RET */
}
__attribute__((noinline)) void fn_0099f9d0(X86 *RECOMP_CTX c) {
    {   /* 0099f9d0 PUSH 0x3f333333 */
        uint32_t v_ = 0x3f333333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f9d5 PUSH 0x9fd5d0 */
        uint32_t v_ = 0x9fd5d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada238u;  /* 0099f9da MOV ECX,0xada238 */
    {   /* 0099f9df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99f9e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f9dfu; recomp_jump(c, 0x99f9e4u); return;
}
__attribute__((noinline)) void fn_0099f9e4(X86 *RECOMP_CTX c) {
    {   /* 0099f9e4 PUSH 0x9dfd30 */
        uint32_t v_ = 0x9dfd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f9e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99f9eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99f9e9u; recomp_jump(c, 0x99f9eeu); return;
}
__attribute__((noinline)) void fn_0099f9ee(X86 *RECOMP_CTX c) {
    {   /* 0099f9ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099f9ef RET */
}
__attribute__((noinline)) void fn_0099f9f0(X86 *RECOMP_CTX c) {
    {   /* 0099f9f0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099f9f5 PUSH 0x9fd5f0 */
        uint32_t v_ = 0x9fd5f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada178u;  /* 0099f9fa MOV ECX,0xada178 */
    {   /* 0099f9ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa04u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99f9ffu; recomp_jump(c, 0x99fa04u); return;
}
__attribute__((noinline)) void fn_0099fa04(X86 *RECOMP_CTX c) {
    {   /* 0099fa04 PUSH 0x9dfd40 */
        uint32_t v_ = 0x9dfd40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fa09u; recomp_jump(c, 0x99fa0eu); return;
}
__attribute__((noinline)) void fn_0099fa0e(X86 *RECOMP_CTX c) {
    {   /* 0099fa0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fa0f RET */
}
__attribute__((noinline)) void fn_0099fa10(X86 *RECOMP_CTX c) {
    {   /* 0099fa10 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa15 PUSH 0x9fd61c */
        uint32_t v_ = 0x9fd61cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada2bcu;  /* 0099fa1a MOV ECX,0xada2bc */
    {   /* 0099fa1f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa24u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fa1fu; recomp_jump(c, 0x99fa24u); return;
}
__attribute__((noinline)) void fn_0099fa24(X86 *RECOMP_CTX c) {
    {   /* 0099fa24 PUSH 0x9dfd50 */
        uint32_t v_ = 0x9dfd50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fa29u; recomp_jump(c, 0x99fa2eu); return;
}
__attribute__((noinline)) void fn_0099fa2e(X86 *RECOMP_CTX c) {
    {   /* 0099fa2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fa2f RET */
}
__attribute__((noinline)) void fn_0099fa30(X86 *RECOMP_CTX c) {
    {   /* 0099fa30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa32 PUSH 0x9fd644 */
        uint32_t v_ = 0x9fd644u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada2c8u;  /* 0099fa37 MOV ECX,0xada2c8 */
    {   /* 0099fa3c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa41u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fa3cu; recomp_jump(c, 0x99fa41u); return;
}
__attribute__((noinline)) void fn_0099fa41(X86 *RECOMP_CTX c) {
    {   /* 0099fa41 PUSH 0x9dfd60 */
        uint32_t v_ = 0x9dfd60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fa46u; recomp_jump(c, 0x99fa4bu); return;
}
__attribute__((noinline)) void fn_0099fa4b(X86 *RECOMP_CTX c) {
    {   /* 0099fa4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fa4c RET */
}
__attribute__((noinline)) void fn_0099fa50(X86 *RECOMP_CTX c) {
    {   /* 0099fa50 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa55 PUSH 0x9fd660 */
        uint32_t v_ = 0x9fd660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada26cu;  /* 0099fa5a MOV ECX,0xada26c */
    {   /* 0099fa5f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa64u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fa5fu; recomp_jump(c, 0x99fa64u); return;
}
__attribute__((noinline)) void fn_0099fa64(X86 *RECOMP_CTX c) {
    {   /* 0099fa64 PUSH 0x9dfd70 */
        uint32_t v_ = 0x9dfd70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fa69u; recomp_jump(c, 0x99fa6eu); return;
}
__attribute__((noinline)) void fn_0099fa6e(X86 *RECOMP_CTX c) {
    {   /* 0099fa6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fa6f RET */
}
__attribute__((noinline)) void fn_0099fa70(X86 *RECOMP_CTX c) {
    {   /* 0099fa70 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa75 PUSH 0x9fd67c */
        uint32_t v_ = 0x9fd67cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada228u;  /* 0099fa7a MOV ECX,0xada228 */
    {   /* 0099fa7f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa84u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fa7fu; recomp_jump(c, 0x99fa84u); return;
}
__attribute__((noinline)) void fn_0099fa84(X86 *RECOMP_CTX c) {
    {   /* 0099fa84 PUSH 0x9dfd80 */
        uint32_t v_ = 0x9dfd80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fa8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fa89u; recomp_jump(c, 0x99fa8eu); return;
}
__attribute__((noinline)) void fn_0099fa8e(X86 *RECOMP_CTX c) {
    {   /* 0099fa8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fa8f RET */
}
__attribute__((noinline)) void fn_0099fa90(X86 *RECOMP_CTX c) {
    {   /* 0099fa90 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fa95 PUSH 0x9fd69c */
        uint32_t v_ = 0x9fd69cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada13cu;  /* 0099fa9a MOV ECX,0xada13c */
    {   /* 0099fa9f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99faa4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fa9fu; recomp_jump(c, 0x99faa4u); return;
}
__attribute__((noinline)) void fn_0099faa4(X86 *RECOMP_CTX c) {
    {   /* 0099faa4 PUSH 0x9dfd90 */
        uint32_t v_ = 0x9dfd90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099faa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99faaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99faa9u; recomp_jump(c, 0x99faaeu); return;
}
__attribute__((noinline)) void fn_0099faae(X86 *RECOMP_CTX c) {
    {   /* 0099faae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099faaf RET */
}
__attribute__((noinline)) void fn_0099fab0(X86 *RECOMP_CTX c) {
    {   /* 0099fab0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fab2 PUSH 0x9fd6b8 */
        uint32_t v_ = 0x9fd6b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada2b4u;  /* 0099fab7 MOV ECX,0xada2b4 */
    {   /* 0099fabc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fac1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fabcu; recomp_jump(c, 0x99fac1u); return;
}
__attribute__((noinline)) void fn_0099fac1(X86 *RECOMP_CTX c) {
    {   /* 0099fac1 PUSH 0x9dfda0 */
        uint32_t v_ = 0x9dfda0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fac6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99facbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fac6u; recomp_jump(c, 0x99facbu); return;
}
__attribute__((noinline)) void fn_0099facb(X86 *RECOMP_CTX c) {
    {   /* 0099facb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099facc RET */
}
__attribute__((noinline)) void fn_0099fad0(X86 *RECOMP_CTX c) {
    {   /* 0099fad0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fad5 PUSH 0x9fd6d4 */
        uint32_t v_ = 0x9fd6d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada240u;  /* 0099fada MOV ECX,0xada240 */
    {   /* 0099fadf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fae4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fadfu; recomp_jump(c, 0x99fae4u); return;
}
__attribute__((noinline)) void fn_0099fae4(X86 *RECOMP_CTX c) {
    {   /* 0099fae4 PUSH 0x9dfdb0 */
        uint32_t v_ = 0x9dfdb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fae9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99faeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fae9u; recomp_jump(c, 0x99faeeu); return;
}
__attribute__((noinline)) void fn_0099faee(X86 *RECOMP_CTX c) {
    {   /* 0099faee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099faef RET */
}
__attribute__((noinline)) void fn_0099faf0(X86 *RECOMP_CTX c) {
    {   /* 0099faf0 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099faf5 PUSH 0x9fd6f0 */
        uint32_t v_ = 0x9fd6f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada2d8u;  /* 0099fafa MOV ECX,0xada2d8 */
    {   /* 0099faff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb04u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99faffu; recomp_jump(c, 0x99fb04u); return;
}
__attribute__((noinline)) void fn_0099fb04(X86 *RECOMP_CTX c) {
    {   /* 0099fb04 PUSH 0x9dfdc0 */
        uint32_t v_ = 0x9dfdc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fb09u; recomp_jump(c, 0x99fb0eu); return;
}
__attribute__((noinline)) void fn_0099fb0e(X86 *RECOMP_CTX c) {
    {   /* 0099fb0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fb0f RET */
}
__attribute__((noinline)) void fn_0099fb10(X86 *RECOMP_CTX c) {
    {   /* 0099fb10 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb15 PUSH 0x9fd714 */
        uint32_t v_ = 0x9fd714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1f0u;  /* 0099fb1a MOV ECX,0xada1f0 */
    {   /* 0099fb1f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb24u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fb1fu; recomp_jump(c, 0x99fb24u); return;
}
__attribute__((noinline)) void fn_0099fb24(X86 *RECOMP_CTX c) {
    {   /* 0099fb24 PUSH 0x9dfdd0 */
        uint32_t v_ = 0x9dfdd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fb29u; recomp_jump(c, 0x99fb2eu); return;
}
__attribute__((noinline)) void fn_0099fb2e(X86 *RECOMP_CTX c) {
    {   /* 0099fb2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fb2f RET */
}
__attribute__((noinline)) void fn_0099fb30(X86 *RECOMP_CTX c) {
    {   /* 0099fb30 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb35 PUSH 0x9fd734 */
        uint32_t v_ = 0x9fd734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada194u;  /* 0099fb3a MOV ECX,0xada194 */
    {   /* 0099fb3f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb44u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fb3fu; recomp_jump(c, 0x99fb44u); return;
}
__attribute__((noinline)) void fn_0099fb44(X86 *RECOMP_CTX c) {
    {   /* 0099fb44 PUSH 0x9dfde0 */
        uint32_t v_ = 0x9dfde0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fb49u; recomp_jump(c, 0x99fb4eu); return;
}
__attribute__((noinline)) void fn_0099fb4e(X86 *RECOMP_CTX c) {
    {   /* 0099fb4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fb4f RET */
}
__attribute__((noinline)) void fn_0099fb50(X86 *RECOMP_CTX c) {
    {   /* 0099fb50 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb55 PUSH 0x9fd754 */
        uint32_t v_ = 0x9fd754u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1c0u;  /* 0099fb5a MOV ECX,0xada1c0 */
    {   /* 0099fb5f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb64u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fb5fu; recomp_jump(c, 0x99fb64u); return;
}
__attribute__((noinline)) void fn_0099fb64(X86 *RECOMP_CTX c) {
    {   /* 0099fb64 PUSH 0x9dfdf0 */
        uint32_t v_ = 0x9dfdf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fb69u; recomp_jump(c, 0x99fb6eu); return;
}
__attribute__((noinline)) void fn_0099fb6e(X86 *RECOMP_CTX c) {
    {   /* 0099fb6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fb6f RET */
}
__attribute__((noinline)) void fn_0099fb70(X86 *RECOMP_CTX c) {
    {   /* 0099fb70 PUSH 0xc1200000 */
        uint32_t v_ = 0xc1200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb75 PUSH 0x9fd778 */
        uint32_t v_ = 0x9fd778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada29cu;  /* 0099fb7a MOV ECX,0xada29c */
    {   /* 0099fb7f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb84u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fb7fu; recomp_jump(c, 0x99fb84u); return;
}
__attribute__((noinline)) void fn_0099fb84(X86 *RECOMP_CTX c) {
    {   /* 0099fb84 PUSH 0x9dfe00 */
        uint32_t v_ = 0x9dfe00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fb8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fb89u; recomp_jump(c, 0x99fb8eu); return;
}
__attribute__((noinline)) void fn_0099fb8e(X86 *RECOMP_CTX c) {
    {   /* 0099fb8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fb8f RET */
}
__attribute__((noinline)) void fn_0099fb90(X86 *RECOMP_CTX c) {
    {   /* 0099fb90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fb92 PUSH 0x9fd79c */
        uint32_t v_ = 0x9fd79cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1b8u;  /* 0099fb97 MOV ECX,0xada1b8 */
    {   /* 0099fb9c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fba1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99fb9cu; recomp_jump(c, 0x99fba1u); return;
}
__attribute__((noinline)) void fn_0099fba1(X86 *RECOMP_CTX c) {
    {   /* 0099fba1 PUSH 0x9dfe10 */
        uint32_t v_ = 0x9dfe10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fba6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fbabu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fba6u; recomp_jump(c, 0x99fbabu); return;
}
__attribute__((noinline)) void fn_0099fbab(X86 *RECOMP_CTX c) {
    {   /* 0099fbab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fbac RET */
}
__attribute__((noinline)) void fn_0099fbb0(X86 *RECOMP_CTX c) {
    {   /* 0099fbb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fbb2 PUSH 0x9fd7b4 */
        uint32_t v_ = 0x9fd7b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada258u;  /* 0099fbb7 MOV ECX,0xada258 */
    {   /* 0099fbbc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fbc1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99fbbcu; recomp_jump(c, 0x99fbc1u); return;
}
__attribute__((noinline)) void fn_0099fbc1(X86 *RECOMP_CTX c) {
    {   /* 0099fbc1 PUSH 0x9dfe20 */
        uint32_t v_ = 0x9dfe20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fbc6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fbcbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fbc6u; recomp_jump(c, 0x99fbcbu); return;
}
__attribute__((noinline)) void fn_0099fbcb(X86 *RECOMP_CTX c) {
    {   /* 0099fbcb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fbcc RET */
}
__attribute__((noinline)) void fn_0099fbd0(X86 *RECOMP_CTX c) {
    {   /* 0099fbd0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fbd2 PUSH 0x9fd7cc */
        uint32_t v_ = 0x9fd7ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada0a8u;  /* 0099fbd7 MOV ECX,0xada0a8 */
    {   /* 0099fbdc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fbe1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99fbdcu; recomp_jump(c, 0x99fbe1u); return;
}
__attribute__((noinline)) void fn_0099fbe1(X86 *RECOMP_CTX c) {
    {   /* 0099fbe1 PUSH 0x9dfe30 */
        uint32_t v_ = 0x9dfe30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fbe6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fbebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fbe6u; recomp_jump(c, 0x99fbebu); return;
}
__attribute__((noinline)) void fn_0099fbeb(X86 *RECOMP_CTX c) {
    {   /* 0099fbeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fbec RET */
}
__attribute__((noinline)) void fn_0099fbf0(X86 *RECOMP_CTX c) {
    {   /* 0099fbf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fbf2 PUSH 0x9fd7e4 */
        uint32_t v_ = 0x9fd7e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada000u;  /* 0099fbf7 MOV ECX,0xada000 */
    {   /* 0099fbfc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc01u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99fbfcu; recomp_jump(c, 0x99fc01u); return;
}
__attribute__((noinline)) void fn_0099fc01(X86 *RECOMP_CTX c) {
    {   /* 0099fc01 PUSH 0x9dfe40 */
        uint32_t v_ = 0x9dfe40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fc06u; recomp_jump(c, 0x99fc0bu); return;
}
__attribute__((noinline)) void fn_0099fc0b(X86 *RECOMP_CTX c) {
    {   /* 0099fc0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fc0c RET */
}
__attribute__((noinline)) void fn_0099fc10(X86 *RECOMP_CTX c) {
    {   /* 0099fc10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc12 PUSH 0x9fd804 */
        uint32_t v_ = 0x9fd804u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada230u;  /* 0099fc17 MOV ECX,0xada230 */
    {   /* 0099fc1c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc21u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99fc1cu; recomp_jump(c, 0x99fc21u); return;
}
__attribute__((noinline)) void fn_0099fc21(X86 *RECOMP_CTX c) {
    {   /* 0099fc21 PUSH 0x9dfe50 */
        uint32_t v_ = 0x9dfe50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fc26u; recomp_jump(c, 0x99fc2bu); return;
}
__attribute__((noinline)) void fn_0099fc2b(X86 *RECOMP_CTX c) {
    {   /* 0099fc2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fc2c RET */
}
__attribute__((noinline)) void fn_0099fc30(X86 *RECOMP_CTX c) {
    {   /* 0099fc30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc32 PUSH 0x9fd820 */
        uint32_t v_ = 0x9fd820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada280u;  /* 0099fc37 MOV ECX,0xada280 */
    {   /* 0099fc3c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc41u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99fc3cu; recomp_jump(c, 0x99fc41u); return;
}
__attribute__((noinline)) void fn_0099fc41(X86 *RECOMP_CTX c) {
    {   /* 0099fc41 PUSH 0x9dfe60 */
        uint32_t v_ = 0x9dfe60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fc46u; recomp_jump(c, 0x99fc4bu); return;
}
__attribute__((noinline)) void fn_0099fc4b(X86 *RECOMP_CTX c) {
    {   /* 0099fc4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fc4c RET */
}
__attribute__((noinline)) void fn_0099fc50(X86 *RECOMP_CTX c) {
    {   /* 0099fc50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc52 PUSH 0x9fd840 */
        uint32_t v_ = 0x9fd840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada14cu;  /* 0099fc57 MOV ECX,0xada14c */
    {   /* 0099fc5c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc61u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99fc5cu; recomp_jump(c, 0x99fc61u); return;
}
__attribute__((noinline)) void fn_0099fc61(X86 *RECOMP_CTX c) {
    {   /* 0099fc61 PUSH 0x9dfe70 */
        uint32_t v_ = 0x9dfe70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fc66u; recomp_jump(c, 0x99fc6bu); return;
}
__attribute__((noinline)) void fn_0099fc6b(X86 *RECOMP_CTX c) {
    {   /* 0099fc6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fc6c RET */
}
__attribute__((noinline)) void fn_0099fc70(X86 *RECOMP_CTX c) {
    {   /* 0099fc70 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc72 PUSH 0x9fd858 */
        uint32_t v_ = 0x9fd858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada1d0u;  /* 0099fc77 MOV ECX,0xada1d0 */
    {   /* 0099fc7c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc81u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x99fc7cu; recomp_jump(c, 0x99fc81u); return;
}
__attribute__((noinline)) void fn_0099fc81(X86 *RECOMP_CTX c) {
    {   /* 0099fc81 PUSH 0x9dfe80 */
        uint32_t v_ = 0x9dfe80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fc8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fc86u; recomp_jump(c, 0x99fc8bu); return;
}
__attribute__((noinline)) void fn_0099fc8b(X86 *RECOMP_CTX c) {
    {   /* 0099fc8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fc8c RET */
}
__attribute__((noinline)) void fn_0099fc90(X86 *RECOMP_CTX c) {
    {   /* 0099fc90 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fc95 PUSH 0x9fd880 */
        uint32_t v_ = 0x9fd880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada2a4u;  /* 0099fc9a MOV ECX,0xada2a4 */
    {   /* 0099fc9f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fca4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x99fc9fu; recomp_jump(c, 0x99fca4u); return;
}
__attribute__((noinline)) void fn_0099fca4(X86 *RECOMP_CTX c) {
    {   /* 0099fca4 PUSH 0x9dfe90 */
        uint32_t v_ = 0x9dfe90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fca9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fcaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fca9u; recomp_jump(c, 0x99fcaeu); return;
}
__attribute__((noinline)) void fn_0099fcae(X86 *RECOMP_CTX c) {
    {   /* 0099fcae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fcaf RET */
}
__attribute__((noinline)) void fn_0099fcb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xada008u;  /* 0099fcb0 MOV ECX,0xada008 */
    {   /* 0099fcb5 CALL 0x4a4c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fcbau);
        recomp_call(c, 0x4a4c90u);
    }
    c->eip = 0x99fcb5u; recomp_jump(c, 0x99fcbau); return;
}
__attribute__((noinline)) void fn_0099fcba(X86 *RECOMP_CTX c) {
    {   /* 0099fcba PUSH 0x9dfea0 */
        uint32_t v_ = 0x9dfea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099fcbf CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99fcc4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99fcbfu; recomp_jump(c, 0x99fcc4u); return;
}
__attribute__((noinline)) void fn_0099fcc4(X86 *RECOMP_CTX c) {
    {   /* 0099fcc4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fcc5 RET */
}
__attribute__((noinline)) void fn_0099fcd0(X86 *RECOMP_CTX c) {
    {   /* 0099fcd0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fcd5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99fcd0u; recomp_jump(c, 0x99fcd5u); return;
}
__attribute__((noinline)) void fn_0099fcd5(X86 *RECOMP_CTX c) {
    wr32(0xada300u, (uint32_t)(c->r[0]));  /* 0099fcd5 MOV dword ptr [0xada300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fcda RET */
}
__attribute__((noinline)) void fn_0099fce0(X86 *RECOMP_CTX c) {
    {   /* 0099fce0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fce5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99fce0u; recomp_jump(c, 0x99fce5u); return;
}
__attribute__((noinline)) void fn_0099fce5(X86 *RECOMP_CTX c) {
    wr32(0xada2e4u, (uint32_t)(c->r[0]));  /* 0099fce5 MOV dword ptr [0xada2e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fcea RET */
}
__attribute__((noinline)) void fn_0099fcf0(X86 *RECOMP_CTX c) {
    {   /* 0099fcf0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fcf5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99fcf0u; recomp_jump(c, 0x99fcf5u); return;
}
__attribute__((noinline)) void fn_0099fcf5(X86 *RECOMP_CTX c) {
    wr32(0xada2fcu, (uint32_t)(c->r[0]));  /* 0099fcf5 MOV dword ptr [0xada2fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fcfa RET */
}
__attribute__((noinline)) void fn_0099fd00(X86 *RECOMP_CTX c) {
    {   /* 0099fd00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99fd00u; recomp_jump(c, 0x99fd05u); return;
}
__attribute__((noinline)) void fn_0099fd05(X86 *RECOMP_CTX c) {
    wr32(0xada324u, (uint32_t)(c->r[0]));  /* 0099fd05 MOV dword ptr [0xada324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd0a RET */
}
__attribute__((noinline)) void fn_0099fd10(X86 *RECOMP_CTX c) {
    {   /* 0099fd10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99fd10u; recomp_jump(c, 0x99fd15u); return;
}
__attribute__((noinline)) void fn_0099fd15(X86 *RECOMP_CTX c) {
    wr32(0xada308u, (uint32_t)(c->r[0]));  /* 0099fd15 MOV dword ptr [0xada308],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd1a RET */
}
__attribute__((noinline)) void fn_0099fd20(X86 *RECOMP_CTX c) {
    {   /* 0099fd20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99fd20u; recomp_jump(c, 0x99fd25u); return;
}
__attribute__((noinline)) void fn_0099fd25(X86 *RECOMP_CTX c) {
    wr32(0xada2e0u, (uint32_t)(c->r[0]));  /* 0099fd25 MOV dword ptr [0xada2e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd2a RET */
}
__attribute__((noinline)) void fn_0099fd30(X86 *RECOMP_CTX c) {
    {   /* 0099fd30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99fd30u; recomp_jump(c, 0x99fd35u); return;
}
__attribute__((noinline)) void fn_0099fd35(X86 *RECOMP_CTX c) {
    wr32(0xada330u, (uint32_t)(c->r[0]));  /* 0099fd35 MOV dword ptr [0xada330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd3a RET */
}
__attribute__((noinline)) void fn_0099fd40(X86 *RECOMP_CTX c) {
    {   /* 0099fd40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99fd40u; recomp_jump(c, 0x99fd45u); return;
}
__attribute__((noinline)) void fn_0099fd45(X86 *RECOMP_CTX c) {
    wr32(0xada2ecu, (uint32_t)(c->r[0]));  /* 0099fd45 MOV dword ptr [0xada2ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd4a RET */
}
__attribute__((noinline)) void fn_0099fd50(X86 *RECOMP_CTX c) {
    {   /* 0099fd50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99fd50u; recomp_jump(c, 0x99fd55u); return;
}
__attribute__((noinline)) void fn_0099fd55(X86 *RECOMP_CTX c) {
    wr32(0xada2f4u, (uint32_t)(c->r[0]));  /* 0099fd55 MOV dword ptr [0xada2f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd5a RET */
}
__attribute__((noinline)) void fn_0099fd60(X86 *RECOMP_CTX c) {
    {   /* 0099fd60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99fd60u; recomp_jump(c, 0x99fd65u); return;
}
__attribute__((noinline)) void fn_0099fd65(X86 *RECOMP_CTX c) {
    wr32(0xada334u, (uint32_t)(c->r[0]));  /* 0099fd65 MOV dword ptr [0xada334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd6a RET */
}
__attribute__((noinline)) void fn_0099fd70(X86 *RECOMP_CTX c) {
    {   /* 0099fd70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99fd70u; recomp_jump(c, 0x99fd75u); return;
}
__attribute__((noinline)) void fn_0099fd75(X86 *RECOMP_CTX c) {
    wr32(0xada31cu, (uint32_t)(c->r[0]));  /* 0099fd75 MOV dword ptr [0xada31c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd7a RET */
}
__attribute__((noinline)) void fn_0099fd80(X86 *RECOMP_CTX c) {
    {   /* 0099fd80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99fd80u; recomp_jump(c, 0x99fd85u); return;
}
__attribute__((noinline)) void fn_0099fd85(X86 *RECOMP_CTX c) {
    wr32(0xada2f0u, (uint32_t)(c->r[0]));  /* 0099fd85 MOV dword ptr [0xada2f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd8a RET */
}
__attribute__((noinline)) void fn_0099fd90(X86 *RECOMP_CTX c) {
    {   /* 0099fd90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fd95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99fd90u; recomp_jump(c, 0x99fd95u); return;
}
__attribute__((noinline)) void fn_0099fd95(X86 *RECOMP_CTX c) {
    wr32(0xada32cu, (uint32_t)(c->r[0]));  /* 0099fd95 MOV dword ptr [0xada32c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fd9a RET */
}
__attribute__((noinline)) void fn_0099fda0(X86 *RECOMP_CTX c) {
    {   /* 0099fda0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fda5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99fda0u; recomp_jump(c, 0x99fda5u); return;
}
__attribute__((noinline)) void fn_0099fda5(X86 *RECOMP_CTX c) {
    wr32(0xada2e8u, (uint32_t)(c->r[0]));  /* 0099fda5 MOV dword ptr [0xada2e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fdaa RET */
}
__attribute__((noinline)) void fn_0099fdb0(X86 *RECOMP_CTX c) {
    {   /* 0099fdb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fdb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99fdb0u; recomp_jump(c, 0x99fdb5u); return;
}
__attribute__((noinline)) void fn_0099fdb5(X86 *RECOMP_CTX c) {
    wr32(0xada304u, (uint32_t)(c->r[0]));  /* 0099fdb5 MOV dword ptr [0xada304],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fdba RET */
}
__attribute__((noinline)) void fn_0099fdc0(X86 *RECOMP_CTX c) {
    {   /* 0099fdc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fdc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99fdc0u; recomp_jump(c, 0x99fdc5u); return;
}
__attribute__((noinline)) void fn_0099fdc5(X86 *RECOMP_CTX c) {
    wr32(0xada314u, (uint32_t)(c->r[0]));  /* 0099fdc5 MOV dword ptr [0xada314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fdca RET */
}
__attribute__((noinline)) void fn_0099fdd0(X86 *RECOMP_CTX c) {
    {   /* 0099fdd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fdd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99fdd0u; recomp_jump(c, 0x99fdd5u); return;
}
__attribute__((noinline)) void fn_0099fdd5(X86 *RECOMP_CTX c) {
    wr32(0xada310u, (uint32_t)(c->r[0]));  /* 0099fdd5 MOV dword ptr [0xada310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fdda RET */
}
__attribute__((noinline)) void fn_0099fde0(X86 *RECOMP_CTX c) {
    {   /* 0099fde0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fde5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99fde0u; recomp_jump(c, 0x99fde5u); return;
}
__attribute__((noinline)) void fn_0099fde5(X86 *RECOMP_CTX c) {
    wr32(0xada318u, (uint32_t)(c->r[0]));  /* 0099fde5 MOV dword ptr [0xada318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fdea RET */
}
__attribute__((noinline)) void fn_0099fdf0(X86 *RECOMP_CTX c) {
    {   /* 0099fdf0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fdf5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99fdf0u; recomp_jump(c, 0x99fdf5u); return;
}
__attribute__((noinline)) void fn_0099fdf5(X86 *RECOMP_CTX c) {
    wr32(0xada30cu, (uint32_t)(c->r[0]));  /* 0099fdf5 MOV dword ptr [0xada30c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fdfa RET */
}
__attribute__((noinline)) void fn_0099fe00(X86 *RECOMP_CTX c) {
    {   /* 0099fe00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99fe00u; recomp_jump(c, 0x99fe05u); return;
}
__attribute__((noinline)) void fn_0099fe05(X86 *RECOMP_CTX c) {
    wr32(0xada2f8u, (uint32_t)(c->r[0]));  /* 0099fe05 MOV dword ptr [0xada2f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe0a RET */
}
__attribute__((noinline)) void fn_0099fe10(X86 *RECOMP_CTX c) {
    {   /* 0099fe10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99fe10u; recomp_jump(c, 0x99fe15u); return;
}
__attribute__((noinline)) void fn_0099fe15(X86 *RECOMP_CTX c) {
    wr32(0xada320u, (uint32_t)(c->r[0]));  /* 0099fe15 MOV dword ptr [0xada320],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe1a RET */
}
__attribute__((noinline)) void fn_0099fe20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xada328u;  /* 0099fe20 MOV ECX,0xada328 */
    c->eip = 0x99fe25u; recomp_jump(c, 0x6f0c20u); return;  /* 0099fe25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099fe30(X86 *RECOMP_CTX c) {
    {   /* 0099fe30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99fe30u; recomp_jump(c, 0x99fe35u); return;
}
__attribute__((noinline)) void fn_0099fe35(X86 *RECOMP_CTX c) {
    wr32(0xada358u, (uint32_t)(c->r[0]));  /* 0099fe35 MOV dword ptr [0xada358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe3a RET */
}
__attribute__((noinline)) void fn_0099fe40(X86 *RECOMP_CTX c) {
    {   /* 0099fe40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99fe40u; recomp_jump(c, 0x99fe45u); return;
}
__attribute__((noinline)) void fn_0099fe45(X86 *RECOMP_CTX c) {
    wr32(0xada33cu, (uint32_t)(c->r[0]));  /* 0099fe45 MOV dword ptr [0xada33c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe4a RET */
}
__attribute__((noinline)) void fn_0099fe50(X86 *RECOMP_CTX c) {
    {   /* 0099fe50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99fe50u; recomp_jump(c, 0x99fe55u); return;
}
__attribute__((noinline)) void fn_0099fe55(X86 *RECOMP_CTX c) {
    wr32(0xada354u, (uint32_t)(c->r[0]));  /* 0099fe55 MOV dword ptr [0xada354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe5a RET */
}
__attribute__((noinline)) void fn_0099fe60(X86 *RECOMP_CTX c) {
    {   /* 0099fe60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x99fe60u; recomp_jump(c, 0x99fe65u); return;
}
__attribute__((noinline)) void fn_0099fe65(X86 *RECOMP_CTX c) {
    wr32(0xada38cu, (uint32_t)(c->r[0]));  /* 0099fe65 MOV dword ptr [0xada38c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe6a RET */
}
__attribute__((noinline)) void fn_0099fe70(X86 *RECOMP_CTX c) {
    {   /* 0099fe70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x99fe70u; recomp_jump(c, 0x99fe75u); return;
}
__attribute__((noinline)) void fn_0099fe75(X86 *RECOMP_CTX c) {
    wr32(0xada368u, (uint32_t)(c->r[0]));  /* 0099fe75 MOV dword ptr [0xada368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe7a RET */
}
__attribute__((noinline)) void fn_0099fe80(X86 *RECOMP_CTX c) {
    {   /* 0099fe80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x99fe80u; recomp_jump(c, 0x99fe85u); return;
}
__attribute__((noinline)) void fn_0099fe85(X86 *RECOMP_CTX c) {
    wr32(0xada338u, (uint32_t)(c->r[0]));  /* 0099fe85 MOV dword ptr [0xada338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe8a RET */
}
__attribute__((noinline)) void fn_0099fe90(X86 *RECOMP_CTX c) {
    {   /* 0099fe90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fe95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x99fe90u; recomp_jump(c, 0x99fe95u); return;
}
__attribute__((noinline)) void fn_0099fe95(X86 *RECOMP_CTX c) {
    wr32(0xada398u, (uint32_t)(c->r[0]));  /* 0099fe95 MOV dword ptr [0xada398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fe9a RET */
}
__attribute__((noinline)) void fn_0099fea0(X86 *RECOMP_CTX c) {
    {   /* 0099fea0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fea5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x99fea0u; recomp_jump(c, 0x99fea5u); return;
}
__attribute__((noinline)) void fn_0099fea5(X86 *RECOMP_CTX c) {
    wr32(0xada344u, (uint32_t)(c->r[0]));  /* 0099fea5 MOV dword ptr [0xada344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099feaa RET */
}
__attribute__((noinline)) void fn_0099feb0(X86 *RECOMP_CTX c) {
    {   /* 0099feb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x99feb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x99feb0u; recomp_jump(c, 0x99feb5u); return;
}
__attribute__((noinline)) void fn_0099feb5(X86 *RECOMP_CTX c) {
    wr32(0xada34cu, (uint32_t)(c->r[0]));  /* 0099feb5 MOV dword ptr [0xada34c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099feba RET */
}
__attribute__((noinline)) void fn_0099fec0(X86 *RECOMP_CTX c) {
    {   /* 0099fec0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fec5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x99fec0u; recomp_jump(c, 0x99fec5u); return;
}
__attribute__((noinline)) void fn_0099fec5(X86 *RECOMP_CTX c) {
    wr32(0xada39cu, (uint32_t)(c->r[0]));  /* 0099fec5 MOV dword ptr [0xada39c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099feca RET */
}
__attribute__((noinline)) void fn_0099fed0(X86 *RECOMP_CTX c) {
    {   /* 0099fed0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fed5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x99fed0u; recomp_jump(c, 0x99fed5u); return;
}
__attribute__((noinline)) void fn_0099fed5(X86 *RECOMP_CTX c) {
    wr32(0xada384u, (uint32_t)(c->r[0]));  /* 0099fed5 MOV dword ptr [0xada384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099feda RET */
}
__attribute__((noinline)) void fn_0099fee0(X86 *RECOMP_CTX c) {
    {   /* 0099fee0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fee5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x99fee0u; recomp_jump(c, 0x99fee5u); return;
}
__attribute__((noinline)) void fn_0099fee5(X86 *RECOMP_CTX c) {
    wr32(0xada348u, (uint32_t)(c->r[0]));  /* 0099fee5 MOV dword ptr [0xada348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099feea RET */
}
__attribute__((noinline)) void fn_0099fef0(X86 *RECOMP_CTX c) {
    {   /* 0099fef0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fef5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x99fef0u; recomp_jump(c, 0x99fef5u); return;
}
__attribute__((noinline)) void fn_0099fef5(X86 *RECOMP_CTX c) {
    wr32(0xada394u, (uint32_t)(c->r[0]));  /* 0099fef5 MOV dword ptr [0xada394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fefa RET */
}
__attribute__((noinline)) void fn_0099ff00(X86 *RECOMP_CTX c) {
    {   /* 0099ff00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ff05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x99ff00u; recomp_jump(c, 0x99ff05u); return;
}
__attribute__((noinline)) void fn_0099ff05(X86 *RECOMP_CTX c) {
    wr32(0xada340u, (uint32_t)(c->r[0]));  /* 0099ff05 MOV dword ptr [0xada340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ff0a RET */
}
__attribute__((noinline)) void fn_0099ff10(X86 *RECOMP_CTX c) {
    {   /* 0099ff10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ff15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x99ff10u; recomp_jump(c, 0x99ff15u); return;
}
__attribute__((noinline)) void fn_0099ff15(X86 *RECOMP_CTX c) {
    wr32(0xada35cu, (uint32_t)(c->r[0]));  /* 0099ff15 MOV dword ptr [0xada35c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ff1a RET */
}
__attribute__((noinline)) void fn_0099ff20(X86 *RECOMP_CTX c) {
    {   /* 0099ff20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ff25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x99ff20u; recomp_jump(c, 0x99ff25u); return;
}
__attribute__((noinline)) void fn_0099ff25(X86 *RECOMP_CTX c) {
    wr32(0xada374u, (uint32_t)(c->r[0]));  /* 0099ff25 MOV dword ptr [0xada374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ff2a RET */
}
__attribute__((noinline)) void fn_0099ff30(X86 *RECOMP_CTX c) {
    {   /* 0099ff30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ff35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x99ff30u; recomp_jump(c, 0x99ff35u); return;
}
__attribute__((noinline)) void fn_0099ff35(X86 *RECOMP_CTX c) {
    wr32(0xada370u, (uint32_t)(c->r[0]));  /* 0099ff35 MOV dword ptr [0xada370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ff3a RET */
}
__attribute__((noinline)) void fn_0099ff40(X86 *RECOMP_CTX c) {
    {   /* 0099ff40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ff45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x99ff40u; recomp_jump(c, 0x99ff45u); return;
}
__attribute__((noinline)) void fn_0099ff45(X86 *RECOMP_CTX c) {
    wr32(0xada380u, (uint32_t)(c->r[0]));  /* 0099ff45 MOV dword ptr [0xada380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ff4a RET */
}
__attribute__((noinline)) void fn_0099ff50(X86 *RECOMP_CTX c) {
    {   /* 0099ff50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ff55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x99ff50u; recomp_jump(c, 0x99ff55u); return;
}
__attribute__((noinline)) void fn_0099ff55(X86 *RECOMP_CTX c) {
    wr32(0xada36cu, (uint32_t)(c->r[0]));  /* 0099ff55 MOV dword ptr [0xada36c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ff5a RET */
}
__attribute__((noinline)) void fn_0099ff60(X86 *RECOMP_CTX c) {
    {   /* 0099ff60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ff65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x99ff60u; recomp_jump(c, 0x99ff65u); return;
}
__attribute__((noinline)) void fn_0099ff65(X86 *RECOMP_CTX c) {
    wr32(0xada350u, (uint32_t)(c->r[0]));  /* 0099ff65 MOV dword ptr [0xada350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ff6a RET */
}
__attribute__((noinline)) void fn_0099ff70(X86 *RECOMP_CTX c) {
    {   /* 0099ff70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ff75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x99ff70u; recomp_jump(c, 0x99ff75u); return;
}
__attribute__((noinline)) void fn_0099ff75(X86 *RECOMP_CTX c) {
    wr32(0xada388u, (uint32_t)(c->r[0]));  /* 0099ff75 MOV dword ptr [0xada388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ff7a RET */
}
__attribute__((noinline)) void fn_0099ff80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xada390u;  /* 0099ff80 MOV ECX,0xada390 */
    c->eip = 0x99ff85u; recomp_jump(c, 0x6f0c20u); return;  /* 0099ff85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_0099ff90(X86 *RECOMP_CTX c) {
    {   /* 0099ff90 PUSH 0x9fdb4c */
        uint32_t v_ = 0x9fdb4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ff95 PUSH 0x9fdb34 */
        uint32_t v_ = 0x9fdb34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada378u;  /* 0099ff9a MOV ECX,0xada378 */
    {   /* 0099ff9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ffa4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99ff9fu; recomp_jump(c, 0x99ffa4u); return;
}
__attribute__((noinline)) void fn_0099ffa4(X86 *RECOMP_CTX c) {
    {   /* 0099ffa4 PUSH 0x9dfeb0 */
        uint32_t v_ = 0x9dfeb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ffa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ffaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ffa9u; recomp_jump(c, 0x99ffaeu); return;
}
__attribute__((noinline)) void fn_0099ffae(X86 *RECOMP_CTX c) {
    {   /* 0099ffae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ffaf RET */
}
__attribute__((noinline)) void fn_0099ffb0(X86 *RECOMP_CTX c) {
    {   /* 0099ffb0 PUSH 0x9fdb84 */
        uint32_t v_ = 0x9fdb84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ffb5 PUSH 0x9fdb6c */
        uint32_t v_ = 0x9fdb6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada360u;  /* 0099ffba MOV ECX,0xada360 */
    {   /* 0099ffbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ffc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x99ffbfu; recomp_jump(c, 0x99ffc4u); return;
}
__attribute__((noinline)) void fn_0099ffc4(X86 *RECOMP_CTX c) {
    {   /* 0099ffc4 PUSH 0x9dfec0 */
        uint32_t v_ = 0x9dfec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0099ffc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x99ffceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x99ffc9u; recomp_jump(c, 0x99ffceu); return;
}
__attribute__((noinline)) void fn_0099ffce(X86 *RECOMP_CTX c) {
    {   /* 0099ffce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ffcf RET */
}
__attribute__((noinline)) void fn_0099ffd0(X86 *RECOMP_CTX c) {
    {   /* 0099ffd0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ffd5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x99ffd0u; recomp_jump(c, 0x99ffd5u); return;
}
__attribute__((noinline)) void fn_0099ffd5(X86 *RECOMP_CTX c) {
    wr32(0xada470u, (uint32_t)(c->r[0]));  /* 0099ffd5 MOV dword ptr [0xada470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ffda RET */
}
__attribute__((noinline)) void fn_0099ffe0(X86 *RECOMP_CTX c) {
    {   /* 0099ffe0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x99ffe5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x99ffe0u; recomp_jump(c, 0x99ffe5u); return;
}
__attribute__((noinline)) void fn_0099ffe5(X86 *RECOMP_CTX c) {
    wr32(0xada40cu, (uint32_t)(c->r[0]));  /* 0099ffe5 MOV dword ptr [0xada40c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099ffea RET */
}
__attribute__((noinline)) void fn_0099fff0(X86 *RECOMP_CTX c) {
    {   /* 0099fff0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x99fff5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x99fff0u; recomp_jump(c, 0x99fff5u); return;
}
__attribute__((noinline)) void fn_0099fff5(X86 *RECOMP_CTX c) {
    wr32(0xada44cu, (uint32_t)(c->r[0]));  /* 0099fff5 MOV dword ptr [0xada44c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0099fffa RET */
}
bool unit_0099bb95(X86* c, uint32_t va) {
    switch (va) {
    case 0x99bb95: fn_0099bb95(c); return true;
    case 0x99bba0: fn_0099bba0(c); return true;
    case 0x99bba5: fn_0099bba5(c); return true;
    case 0x99bbb0: fn_0099bbb0(c); return true;
    case 0x99bbb5: fn_0099bbb5(c); return true;
    case 0x99bbc0: fn_0099bbc0(c); return true;
    case 0x99bbc5: fn_0099bbc5(c); return true;
    case 0x99bbd0: fn_0099bbd0(c); return true;
    case 0x99bbd5: fn_0099bbd5(c); return true;
    case 0x99bbe0: fn_0099bbe0(c); return true;
    case 0x99bbe5: fn_0099bbe5(c); return true;
    case 0x99bbf0: fn_0099bbf0(c); return true;
    case 0x99bbf5: fn_0099bbf5(c); return true;
    case 0x99bc00: fn_0099bc00(c); return true;
    case 0x99bc05: fn_0099bc05(c); return true;
    case 0x99bc10: fn_0099bc10(c); return true;
    case 0x99bc15: fn_0099bc15(c); return true;
    case 0x99bc20: fn_0099bc20(c); return true;
    case 0x99bc25: fn_0099bc25(c); return true;
    case 0x99bc30: fn_0099bc30(c); return true;
    case 0x99bc35: fn_0099bc35(c); return true;
    case 0x99bc40: fn_0099bc40(c); return true;
    case 0x99bc45: fn_0099bc45(c); return true;
    case 0x99bc50: fn_0099bc50(c); return true;
    case 0x99bc55: fn_0099bc55(c); return true;
    case 0x99bc60: fn_0099bc60(c); return true;
    case 0x99bc70: fn_0099bc70(c); return true;
    case 0x99bc81: fn_0099bc81(c); return true;
    case 0x99bc8b: fn_0099bc8b(c); return true;
    case 0x99bc90: fn_0099bc90(c); return true;
    case 0x99bc95: fn_0099bc95(c); return true;
    case 0x99bca0: fn_0099bca0(c); return true;
    case 0x99bca5: fn_0099bca5(c); return true;
    case 0x99bcb0: fn_0099bcb0(c); return true;
    case 0x99bcb5: fn_0099bcb5(c); return true;
    case 0x99bcc0: fn_0099bcc0(c); return true;
    case 0x99bcc5: fn_0099bcc5(c); return true;
    case 0x99bcd0: fn_0099bcd0(c); return true;
    case 0x99bcd5: fn_0099bcd5(c); return true;
    case 0x99bce0: fn_0099bce0(c); return true;
    case 0x99bce5: fn_0099bce5(c); return true;
    case 0x99bcf0: fn_0099bcf0(c); return true;
    case 0x99bcf5: fn_0099bcf5(c); return true;
    case 0x99bd00: fn_0099bd00(c); return true;
    case 0x99bd05: fn_0099bd05(c); return true;
    case 0x99bd10: fn_0099bd10(c); return true;
    case 0x99bd15: fn_0099bd15(c); return true;
    case 0x99bd20: fn_0099bd20(c); return true;
    case 0x99bd25: fn_0099bd25(c); return true;
    case 0x99bd30: fn_0099bd30(c); return true;
    case 0x99bd35: fn_0099bd35(c); return true;
    case 0x99bd40: fn_0099bd40(c); return true;
    case 0x99bd45: fn_0099bd45(c); return true;
    case 0x99bd50: fn_0099bd50(c); return true;
    case 0x99bd55: fn_0099bd55(c); return true;
    case 0x99bd60: fn_0099bd60(c); return true;
    case 0x99bd65: fn_0099bd65(c); return true;
    case 0x99bd70: fn_0099bd70(c); return true;
    case 0x99bd75: fn_0099bd75(c); return true;
    case 0x99bd80: fn_0099bd80(c); return true;
    case 0x99bd85: fn_0099bd85(c); return true;
    case 0x99bd90: fn_0099bd90(c); return true;
    case 0x99bd95: fn_0099bd95(c); return true;
    case 0x99bda0: fn_0099bda0(c); return true;
    case 0x99bda5: fn_0099bda5(c); return true;
    case 0x99bdb0: fn_0099bdb0(c); return true;
    case 0x99bdb5: fn_0099bdb5(c); return true;
    case 0x99bdc0: fn_0099bdc0(c); return true;
    case 0x99bdc5: fn_0099bdc5(c); return true;
    case 0x99bdd0: fn_0099bdd0(c); return true;
    case 0x99bdd5: fn_0099bdd5(c); return true;
    case 0x99bde0: fn_0099bde0(c); return true;
    case 0x99bdf0: fn_0099bdf0(c); return true;
    case 0x99bdf5: fn_0099bdf5(c); return true;
    case 0x99be00: fn_0099be00(c); return true;
    case 0x99be05: fn_0099be05(c); return true;
    case 0x99be10: fn_0099be10(c); return true;
    case 0x99be15: fn_0099be15(c); return true;
    case 0x99be20: fn_0099be20(c); return true;
    case 0x99be25: fn_0099be25(c); return true;
    case 0x99be30: fn_0099be30(c); return true;
    case 0x99be35: fn_0099be35(c); return true;
    case 0x99be40: fn_0099be40(c); return true;
    case 0x99be45: fn_0099be45(c); return true;
    case 0x99be50: fn_0099be50(c); return true;
    case 0x99be55: fn_0099be55(c); return true;
    case 0x99be60: fn_0099be60(c); return true;
    case 0x99be65: fn_0099be65(c); return true;
    case 0x99be70: fn_0099be70(c); return true;
    case 0x99be75: fn_0099be75(c); return true;
    case 0x99be80: fn_0099be80(c); return true;
    case 0x99be85: fn_0099be85(c); return true;
    case 0x99be90: fn_0099be90(c); return true;
    case 0x99be95: fn_0099be95(c); return true;
    case 0x99bea0: fn_0099bea0(c); return true;
    case 0x99bea5: fn_0099bea5(c); return true;
    case 0x99beb0: fn_0099beb0(c); return true;
    case 0x99beb5: fn_0099beb5(c); return true;
    case 0x99bec0: fn_0099bec0(c); return true;
    case 0x99bec5: fn_0099bec5(c); return true;
    case 0x99bed0: fn_0099bed0(c); return true;
    case 0x99bed5: fn_0099bed5(c); return true;
    case 0x99bee0: fn_0099bee0(c); return true;
    case 0x99bee5: fn_0099bee5(c); return true;
    case 0x99bef0: fn_0099bef0(c); return true;
    case 0x99bef5: fn_0099bef5(c); return true;
    case 0x99bf00: fn_0099bf00(c); return true;
    case 0x99bf05: fn_0099bf05(c); return true;
    case 0x99bf10: fn_0099bf10(c); return true;
    case 0x99bf15: fn_0099bf15(c); return true;
    case 0x99bf20: fn_0099bf20(c); return true;
    case 0x99bf25: fn_0099bf25(c); return true;
    case 0x99bf30: fn_0099bf30(c); return true;
    case 0x99bf35: fn_0099bf35(c); return true;
    case 0x99bf40: fn_0099bf40(c); return true;
    case 0x99bf50: fn_0099bf50(c); return true;
    case 0x99bf5a: fn_0099bf5a(c); return true;
    case 0x99bf60: fn_0099bf60(c); return true;
    case 0x99bf6f: fn_0099bf6f(c); return true;
    case 0x99bf79: fn_0099bf79(c); return true;
    case 0x99bf80: fn_0099bf80(c); return true;
    case 0x99bf8a: fn_0099bf8a(c); return true;
    case 0x99bf99: fn_0099bf99(c); return true;
    case 0x99bfa0: fn_0099bfa0(c); return true;
    case 0x99bfb1: fn_0099bfb1(c); return true;
    case 0x99bfbb: fn_0099bfbb(c); return true;
    case 0x99bfc0: fn_0099bfc0(c); return true;
    case 0x99bfd1: fn_0099bfd1(c); return true;
    case 0x99bfdb: fn_0099bfdb(c); return true;
    case 0x99bfe0: fn_0099bfe0(c); return true;
    case 0x99bfe5: fn_0099bfe5(c); return true;
    case 0x99bff0: fn_0099bff0(c); return true;
    case 0x99bff5: fn_0099bff5(c); return true;
    case 0x99c000: fn_0099c000(c); return true;
    case 0x99c005: fn_0099c005(c); return true;
    case 0x99c010: fn_0099c010(c); return true;
    case 0x99c015: fn_0099c015(c); return true;
    case 0x99c020: fn_0099c020(c); return true;
    case 0x99c025: fn_0099c025(c); return true;
    case 0x99c030: fn_0099c030(c); return true;
    case 0x99c035: fn_0099c035(c); return true;
    case 0x99c040: fn_0099c040(c); return true;
    case 0x99c045: fn_0099c045(c); return true;
    case 0x99c050: fn_0099c050(c); return true;
    case 0x99c055: fn_0099c055(c); return true;
    case 0x99c060: fn_0099c060(c); return true;
    case 0x99c065: fn_0099c065(c); return true;
    case 0x99c070: fn_0099c070(c); return true;
    case 0x99c075: fn_0099c075(c); return true;
    case 0x99c080: fn_0099c080(c); return true;
    case 0x99c085: fn_0099c085(c); return true;
    case 0x99c090: fn_0099c090(c); return true;
    case 0x99c095: fn_0099c095(c); return true;
    case 0x99c0a0: fn_0099c0a0(c); return true;
    case 0x99c0a5: fn_0099c0a5(c); return true;
    case 0x99c0b0: fn_0099c0b0(c); return true;
    case 0x99c0b5: fn_0099c0b5(c); return true;
    case 0x99c0c0: fn_0099c0c0(c); return true;
    case 0x99c0c5: fn_0099c0c5(c); return true;
    case 0x99c0d0: fn_0099c0d0(c); return true;
    case 0x99c0d5: fn_0099c0d5(c); return true;
    case 0x99c0e0: fn_0099c0e0(c); return true;
    case 0x99c0e5: fn_0099c0e5(c); return true;
    case 0x99c0f0: fn_0099c0f0(c); return true;
    case 0x99c0f5: fn_0099c0f5(c); return true;
    case 0x99c100: fn_0099c100(c); return true;
    case 0x99c105: fn_0099c105(c); return true;
    case 0x99c110: fn_0099c110(c); return true;
    case 0x99c115: fn_0099c115(c); return true;
    case 0x99c120: fn_0099c120(c); return true;
    case 0x99c125: fn_0099c125(c); return true;
    case 0x99c130: fn_0099c130(c); return true;
    case 0x99c140: fn_0099c140(c); return true;
    case 0x99c145: fn_0099c145(c); return true;
    case 0x99c150: fn_0099c150(c); return true;
    case 0x99c155: fn_0099c155(c); return true;
    case 0x99c160: fn_0099c160(c); return true;
    case 0x99c165: fn_0099c165(c); return true;
    case 0x99c170: fn_0099c170(c); return true;
    case 0x99c175: fn_0099c175(c); return true;
    case 0x99c180: fn_0099c180(c); return true;
    case 0x99c185: fn_0099c185(c); return true;
    case 0x99c190: fn_0099c190(c); return true;
    case 0x99c195: fn_0099c195(c); return true;
    case 0x99c1a0: fn_0099c1a0(c); return true;
    case 0x99c1a5: fn_0099c1a5(c); return true;
    case 0x99c1b0: fn_0099c1b0(c); return true;
    case 0x99c1b5: fn_0099c1b5(c); return true;
    case 0x99c1c0: fn_0099c1c0(c); return true;
    case 0x99c1c5: fn_0099c1c5(c); return true;
    case 0x99c1d0: fn_0099c1d0(c); return true;
    case 0x99c1d5: fn_0099c1d5(c); return true;
    case 0x99c1e0: fn_0099c1e0(c); return true;
    case 0x99c1e5: fn_0099c1e5(c); return true;
    case 0x99c1f0: fn_0099c1f0(c); return true;
    case 0x99c1f5: fn_0099c1f5(c); return true;
    case 0x99c200: fn_0099c200(c); return true;
    case 0x99c205: fn_0099c205(c); return true;
    case 0x99c210: fn_0099c210(c); return true;
    case 0x99c215: fn_0099c215(c); return true;
    case 0x99c220: fn_0099c220(c); return true;
    case 0x99c225: fn_0099c225(c); return true;
    case 0x99c230: fn_0099c230(c); return true;
    case 0x99c235: fn_0099c235(c); return true;
    case 0x99c240: fn_0099c240(c); return true;
    case 0x99c245: fn_0099c245(c); return true;
    case 0x99c250: fn_0099c250(c); return true;
    case 0x99c255: fn_0099c255(c); return true;
    case 0x99c260: fn_0099c260(c); return true;
    case 0x99c265: fn_0099c265(c); return true;
    case 0x99c270: fn_0099c270(c); return true;
    case 0x99c275: fn_0099c275(c); return true;
    case 0x99c280: fn_0099c280(c); return true;
    case 0x99c285: fn_0099c285(c); return true;
    case 0x99c290: fn_0099c290(c); return true;
    case 0x99c2a0: fn_0099c2a0(c); return true;
    case 0x99c2a5: fn_0099c2a5(c); return true;
    case 0x99c2b0: fn_0099c2b0(c); return true;
    case 0x99c2b5: fn_0099c2b5(c); return true;
    case 0x99c2c0: fn_0099c2c0(c); return true;
    case 0x99c2c5: fn_0099c2c5(c); return true;
    case 0x99c2d0: fn_0099c2d0(c); return true;
    case 0x99c2d5: fn_0099c2d5(c); return true;
    case 0x99c2e0: fn_0099c2e0(c); return true;
    case 0x99c2e5: fn_0099c2e5(c); return true;
    case 0x99c2f0: fn_0099c2f0(c); return true;
    case 0x99c2f5: fn_0099c2f5(c); return true;
    case 0x99c300: fn_0099c300(c); return true;
    case 0x99c305: fn_0099c305(c); return true;
    case 0x99c310: fn_0099c310(c); return true;
    case 0x99c315: fn_0099c315(c); return true;
    case 0x99c320: fn_0099c320(c); return true;
    case 0x99c325: fn_0099c325(c); return true;
    case 0x99c330: fn_0099c330(c); return true;
    case 0x99c335: fn_0099c335(c); return true;
    case 0x99c340: fn_0099c340(c); return true;
    case 0x99c345: fn_0099c345(c); return true;
    case 0x99c350: fn_0099c350(c); return true;
    case 0x99c355: fn_0099c355(c); return true;
    case 0x99c360: fn_0099c360(c); return true;
    case 0x99c365: fn_0099c365(c); return true;
    case 0x99c370: fn_0099c370(c); return true;
    case 0x99c375: fn_0099c375(c); return true;
    case 0x99c380: fn_0099c380(c); return true;
    case 0x99c385: fn_0099c385(c); return true;
    case 0x99c390: fn_0099c390(c); return true;
    case 0x99c395: fn_0099c395(c); return true;
    case 0x99c3a0: fn_0099c3a0(c); return true;
    case 0x99c3a5: fn_0099c3a5(c); return true;
    case 0x99c3b0: fn_0099c3b0(c); return true;
    case 0x99c3b5: fn_0099c3b5(c); return true;
    case 0x99c3c0: fn_0099c3c0(c); return true;
    case 0x99c3c5: fn_0099c3c5(c); return true;
    case 0x99c3d0: fn_0099c3d0(c); return true;
    case 0x99c3d5: fn_0099c3d5(c); return true;
    case 0x99c3e0: fn_0099c3e0(c); return true;
    case 0x99c3e5: fn_0099c3e5(c); return true;
    case 0x99c3f0: fn_0099c3f0(c); return true;
    case 0x99c400: fn_0099c400(c); return true;
    case 0x99c414: fn_0099c414(c); return true;
    case 0x99c41e: fn_0099c41e(c); return true;
    case 0x99c420: fn_0099c420(c); return true;
    case 0x99c434: fn_0099c434(c); return true;
    case 0x99c43e: fn_0099c43e(c); return true;
    case 0x99c440: fn_0099c440(c); return true;
    case 0x99c451: fn_0099c451(c); return true;
    case 0x99c45b: fn_0099c45b(c); return true;
    case 0x99c460: fn_0099c460(c); return true;
    case 0x99c471: fn_0099c471(c); return true;
    case 0x99c47b: fn_0099c47b(c); return true;
    case 0x99c480: fn_0099c480(c); return true;
    case 0x99c485: fn_0099c485(c); return true;
    case 0x99c490: fn_0099c490(c); return true;
    case 0x99c495: fn_0099c495(c); return true;
    case 0x99c4a0: fn_0099c4a0(c); return true;
    case 0x99c4a5: fn_0099c4a5(c); return true;
    case 0x99c4b0: fn_0099c4b0(c); return true;
    case 0x99c4b5: fn_0099c4b5(c); return true;
    case 0x99c4c0: fn_0099c4c0(c); return true;
    case 0x99c4c5: fn_0099c4c5(c); return true;
    case 0x99c4d0: fn_0099c4d0(c); return true;
    case 0x99c4d5: fn_0099c4d5(c); return true;
    case 0x99c4e0: fn_0099c4e0(c); return true;
    case 0x99c4e5: fn_0099c4e5(c); return true;
    case 0x99c4f0: fn_0099c4f0(c); return true;
    case 0x99c4f5: fn_0099c4f5(c); return true;
    case 0x99c500: fn_0099c500(c); return true;
    case 0x99c505: fn_0099c505(c); return true;
    case 0x99c510: fn_0099c510(c); return true;
    case 0x99c515: fn_0099c515(c); return true;
    case 0x99c520: fn_0099c520(c); return true;
    case 0x99c525: fn_0099c525(c); return true;
    case 0x99c530: fn_0099c530(c); return true;
    case 0x99c535: fn_0099c535(c); return true;
    case 0x99c540: fn_0099c540(c); return true;
    case 0x99c545: fn_0099c545(c); return true;
    case 0x99c550: fn_0099c550(c); return true;
    case 0x99c555: fn_0099c555(c); return true;
    case 0x99c560: fn_0099c560(c); return true;
    case 0x99c565: fn_0099c565(c); return true;
    case 0x99c570: fn_0099c570(c); return true;
    case 0x99c575: fn_0099c575(c); return true;
    case 0x99c580: fn_0099c580(c); return true;
    case 0x99c585: fn_0099c585(c); return true;
    case 0x99c590: fn_0099c590(c); return true;
    case 0x99c595: fn_0099c595(c); return true;
    case 0x99c5a0: fn_0099c5a0(c); return true;
    case 0x99c5a5: fn_0099c5a5(c); return true;
    case 0x99c5b0: fn_0099c5b0(c); return true;
    case 0x99c5b5: fn_0099c5b5(c); return true;
    case 0x99c5c0: fn_0099c5c0(c); return true;
    case 0x99c5c5: fn_0099c5c5(c); return true;
    case 0x99c5d0: fn_0099c5d0(c); return true;
    case 0x99c5e0: fn_0099c5e0(c); return true;
    case 0x99c5f4: fn_0099c5f4(c); return true;
    case 0x99c5fe: fn_0099c5fe(c); return true;
    case 0x99c600: fn_0099c600(c); return true;
    case 0x99c611: fn_0099c611(c); return true;
    case 0x99c61b: fn_0099c61b(c); return true;
    case 0x99c620: fn_0099c620(c); return true;
    case 0x99c62a: fn_0099c62a(c); return true;
    case 0x99c634: fn_0099c634(c); return true;
    case 0x99c640: fn_0099c640(c); return true;
    case 0x99c654: fn_0099c654(c); return true;
    case 0x99c660: fn_0099c660(c); return true;
    case 0x99c674: fn_0099c674(c); return true;
    case 0x99c680: fn_0099c680(c); return true;
    case 0x99c686: fn_0099c686(c); return true;
    case 0x99c6b0: fn_0099c6b0(c); return true;
    case 0x99c6c4: fn_0099c6c4(c); return true;
    case 0x99c6ce: fn_0099c6ce(c); return true;
    case 0x99c6d0: fn_0099c6d0(c); return true;
    case 0x99c6dc: fn_0099c6dc(c); return true;
    case 0x99c6e6: fn_0099c6e6(c); return true;
    case 0x99c6f0: fn_0099c6f0(c); return true;
    case 0x99c6fb: fn_0099c6fb(c); return true;
    case 0x99c705: fn_0099c705(c); return true;
    case 0x99c710: fn_0099c710(c); return true;
    case 0x99c715: fn_0099c715(c); return true;
    case 0x99c720: fn_0099c720(c); return true;
    case 0x99c725: fn_0099c725(c); return true;
    case 0x99c730: fn_0099c730(c); return true;
    case 0x99c735: fn_0099c735(c); return true;
    case 0x99c740: fn_0099c740(c); return true;
    case 0x99c745: fn_0099c745(c); return true;
    case 0x99c750: fn_0099c750(c); return true;
    case 0x99c755: fn_0099c755(c); return true;
    case 0x99c760: fn_0099c760(c); return true;
    case 0x99c765: fn_0099c765(c); return true;
    case 0x99c770: fn_0099c770(c); return true;
    case 0x99c775: fn_0099c775(c); return true;
    case 0x99c780: fn_0099c780(c); return true;
    case 0x99c785: fn_0099c785(c); return true;
    case 0x99c790: fn_0099c790(c); return true;
    case 0x99c795: fn_0099c795(c); return true;
    case 0x99c7a0: fn_0099c7a0(c); return true;
    case 0x99c7a5: fn_0099c7a5(c); return true;
    case 0x99c7b0: fn_0099c7b0(c); return true;
    case 0x99c7b5: fn_0099c7b5(c); return true;
    case 0x99c7c0: fn_0099c7c0(c); return true;
    case 0x99c7c5: fn_0099c7c5(c); return true;
    case 0x99c7d0: fn_0099c7d0(c); return true;
    case 0x99c7d5: fn_0099c7d5(c); return true;
    case 0x99c7e0: fn_0099c7e0(c); return true;
    case 0x99c7e5: fn_0099c7e5(c); return true;
    case 0x99c7f0: fn_0099c7f0(c); return true;
    case 0x99c7f5: fn_0099c7f5(c); return true;
    case 0x99c800: fn_0099c800(c); return true;
    case 0x99c805: fn_0099c805(c); return true;
    case 0x99c810: fn_0099c810(c); return true;
    case 0x99c815: fn_0099c815(c); return true;
    case 0x99c820: fn_0099c820(c); return true;
    case 0x99c825: fn_0099c825(c); return true;
    case 0x99c830: fn_0099c830(c); return true;
    case 0x99c835: fn_0099c835(c); return true;
    case 0x99c840: fn_0099c840(c); return true;
    case 0x99c845: fn_0099c845(c); return true;
    case 0x99c850: fn_0099c850(c); return true;
    case 0x99c855: fn_0099c855(c); return true;
    case 0x99c860: fn_0099c860(c); return true;
    case 0x99c870: fn_0099c870(c); return true;
    case 0x99c884: fn_0099c884(c); return true;
    case 0x99c88e: fn_0099c88e(c); return true;
    case 0x99c890: fn_0099c890(c); return true;
    case 0x99c8a4: fn_0099c8a4(c); return true;
    case 0x99c8ae: fn_0099c8ae(c); return true;
    case 0x99c8b0: fn_0099c8b0(c); return true;
    case 0x99c8c4: fn_0099c8c4(c); return true;
    case 0x99c8ce: fn_0099c8ce(c); return true;
    case 0x99c8d0: fn_0099c8d0(c); return true;
    case 0x99c8e4: fn_0099c8e4(c); return true;
    case 0x99c8ee: fn_0099c8ee(c); return true;
    case 0x99c8f0: fn_0099c8f0(c); return true;
    case 0x99c8f5: fn_0099c8f5(c); return true;
    case 0x99c900: fn_0099c900(c); return true;
    case 0x99c905: fn_0099c905(c); return true;
    case 0x99c910: fn_0099c910(c); return true;
    case 0x99c915: fn_0099c915(c); return true;
    case 0x99c920: fn_0099c920(c); return true;
    case 0x99c925: fn_0099c925(c); return true;
    case 0x99c930: fn_0099c930(c); return true;
    case 0x99c935: fn_0099c935(c); return true;
    case 0x99c940: fn_0099c940(c); return true;
    case 0x99c945: fn_0099c945(c); return true;
    case 0x99c950: fn_0099c950(c); return true;
    case 0x99c955: fn_0099c955(c); return true;
    case 0x99c960: fn_0099c960(c); return true;
    case 0x99c965: fn_0099c965(c); return true;
    case 0x99c970: fn_0099c970(c); return true;
    case 0x99c975: fn_0099c975(c); return true;
    case 0x99c980: fn_0099c980(c); return true;
    case 0x99c985: fn_0099c985(c); return true;
    case 0x99c990: fn_0099c990(c); return true;
    case 0x99c995: fn_0099c995(c); return true;
    case 0x99c9a0: fn_0099c9a0(c); return true;
    case 0x99c9a5: fn_0099c9a5(c); return true;
    case 0x99c9b0: fn_0099c9b0(c); return true;
    case 0x99c9b5: fn_0099c9b5(c); return true;
    case 0x99c9c0: fn_0099c9c0(c); return true;
    case 0x99c9c5: fn_0099c9c5(c); return true;
    case 0x99c9d0: fn_0099c9d0(c); return true;
    case 0x99c9d5: fn_0099c9d5(c); return true;
    case 0x99c9e0: fn_0099c9e0(c); return true;
    case 0x99c9e5: fn_0099c9e5(c); return true;
    case 0x99c9f0: fn_0099c9f0(c); return true;
    case 0x99c9f5: fn_0099c9f5(c); return true;
    case 0x99ca00: fn_0099ca00(c); return true;
    case 0x99ca05: fn_0099ca05(c); return true;
    case 0x99ca10: fn_0099ca10(c); return true;
    case 0x99ca15: fn_0099ca15(c); return true;
    case 0x99ca20: fn_0099ca20(c); return true;
    case 0x99ca25: fn_0099ca25(c); return true;
    case 0x99ca30: fn_0099ca30(c); return true;
    case 0x99ca35: fn_0099ca35(c); return true;
    case 0x99ca40: fn_0099ca40(c); return true;
    case 0x99ca50: fn_0099ca50(c); return true;
    case 0x99ca61: fn_0099ca61(c); return true;
    case 0x99ca6b: fn_0099ca6b(c); return true;
    case 0x99ca70: fn_0099ca70(c); return true;
    case 0x99ca75: fn_0099ca75(c); return true;
    case 0x99ca80: fn_0099ca80(c); return true;
    case 0x99ca85: fn_0099ca85(c); return true;
    case 0x99ca90: fn_0099ca90(c); return true;
    case 0x99ca95: fn_0099ca95(c); return true;
    case 0x99caa0: fn_0099caa0(c); return true;
    case 0x99caa5: fn_0099caa5(c); return true;
    case 0x99cab0: fn_0099cab0(c); return true;
    case 0x99cab5: fn_0099cab5(c); return true;
    case 0x99cac0: fn_0099cac0(c); return true;
    case 0x99cac5: fn_0099cac5(c); return true;
    case 0x99cad0: fn_0099cad0(c); return true;
    case 0x99cad5: fn_0099cad5(c); return true;
    case 0x99cae0: fn_0099cae0(c); return true;
    case 0x99cae5: fn_0099cae5(c); return true;
    case 0x99caf0: fn_0099caf0(c); return true;
    case 0x99caf5: fn_0099caf5(c); return true;
    case 0x99cb00: fn_0099cb00(c); return true;
    case 0x99cb05: fn_0099cb05(c); return true;
    case 0x99cb10: fn_0099cb10(c); return true;
    case 0x99cb15: fn_0099cb15(c); return true;
    case 0x99cb20: fn_0099cb20(c); return true;
    case 0x99cb25: fn_0099cb25(c); return true;
    case 0x99cb30: fn_0099cb30(c); return true;
    case 0x99cb35: fn_0099cb35(c); return true;
    case 0x99cb40: fn_0099cb40(c); return true;
    case 0x99cb45: fn_0099cb45(c); return true;
    case 0x99cb50: fn_0099cb50(c); return true;
    case 0x99cb55: fn_0099cb55(c); return true;
    case 0x99cb60: fn_0099cb60(c); return true;
    case 0x99cb65: fn_0099cb65(c); return true;
    case 0x99cb70: fn_0099cb70(c); return true;
    case 0x99cb75: fn_0099cb75(c); return true;
    case 0x99cb80: fn_0099cb80(c); return true;
    case 0x99cb85: fn_0099cb85(c); return true;
    case 0x99cb90: fn_0099cb90(c); return true;
    case 0x99cb95: fn_0099cb95(c); return true;
    case 0x99cba0: fn_0099cba0(c); return true;
    case 0x99cba5: fn_0099cba5(c); return true;
    case 0x99cbb0: fn_0099cbb0(c); return true;
    case 0x99cbb5: fn_0099cbb5(c); return true;
    case 0x99cbc0: fn_0099cbc0(c); return true;
    case 0x99cbd0: fn_0099cbd0(c); return true;
    case 0x99cbe1: fn_0099cbe1(c); return true;
    case 0x99cbeb: fn_0099cbeb(c); return true;
    case 0x99cbf0: fn_0099cbf0(c); return true;
    case 0x99cc01: fn_0099cc01(c); return true;
    case 0x99cc0b: fn_0099cc0b(c); return true;
    case 0x99cc10: fn_0099cc10(c); return true;
    case 0x99cc21: fn_0099cc21(c); return true;
    case 0x99cc2b: fn_0099cc2b(c); return true;
    case 0x99cc30: fn_0099cc30(c); return true;
    case 0x99cc41: fn_0099cc41(c); return true;
    case 0x99cc4b: fn_0099cc4b(c); return true;
    case 0x99cc50: fn_0099cc50(c); return true;
    case 0x99cc64: fn_0099cc64(c); return true;
    case 0x99cc6e: fn_0099cc6e(c); return true;
    case 0x99cc70: fn_0099cc70(c); return true;
    case 0x99cc81: fn_0099cc81(c); return true;
    case 0x99cc8b: fn_0099cc8b(c); return true;
    case 0x99cc90: fn_0099cc90(c); return true;
    case 0x99cc9a: fn_0099cc9a(c); return true;
    case 0x99cca0: fn_0099cca0(c); return true;
    case 0x99cca5: fn_0099cca5(c); return true;
    case 0x99ccb0: fn_0099ccb0(c); return true;
    case 0x99ccb5: fn_0099ccb5(c); return true;
    case 0x99ccc0: fn_0099ccc0(c); return true;
    case 0x99ccc5: fn_0099ccc5(c); return true;
    case 0x99ccd0: fn_0099ccd0(c); return true;
    case 0x99ccd5: fn_0099ccd5(c); return true;
    case 0x99cce0: fn_0099cce0(c); return true;
    case 0x99cce5: fn_0099cce5(c); return true;
    case 0x99ccf0: fn_0099ccf0(c); return true;
    case 0x99ccf5: fn_0099ccf5(c); return true;
    case 0x99cd00: fn_0099cd00(c); return true;
    case 0x99cd05: fn_0099cd05(c); return true;
    case 0x99cd10: fn_0099cd10(c); return true;
    case 0x99cd15: fn_0099cd15(c); return true;
    case 0x99cd20: fn_0099cd20(c); return true;
    case 0x99cd25: fn_0099cd25(c); return true;
    case 0x99cd30: fn_0099cd30(c); return true;
    case 0x99cd35: fn_0099cd35(c); return true;
    case 0x99cd40: fn_0099cd40(c); return true;
    case 0x99cd45: fn_0099cd45(c); return true;
    case 0x99cd50: fn_0099cd50(c); return true;
    case 0x99cd55: fn_0099cd55(c); return true;
    case 0x99cd60: fn_0099cd60(c); return true;
    case 0x99cd65: fn_0099cd65(c); return true;
    case 0x99cd70: fn_0099cd70(c); return true;
    case 0x99cd75: fn_0099cd75(c); return true;
    case 0x99cd80: fn_0099cd80(c); return true;
    case 0x99cd85: fn_0099cd85(c); return true;
    case 0x99cd90: fn_0099cd90(c); return true;
    case 0x99cd95: fn_0099cd95(c); return true;
    case 0x99cda0: fn_0099cda0(c); return true;
    case 0x99cda5: fn_0099cda5(c); return true;
    case 0x99cdb0: fn_0099cdb0(c); return true;
    case 0x99cdb5: fn_0099cdb5(c); return true;
    case 0x99cdc0: fn_0099cdc0(c); return true;
    case 0x99cdc5: fn_0099cdc5(c); return true;
    case 0x99cdd0: fn_0099cdd0(c); return true;
    case 0x99cdd5: fn_0099cdd5(c); return true;
    case 0x99cde0: fn_0099cde0(c); return true;
    case 0x99cde5: fn_0099cde5(c); return true;
    case 0x99cdf0: fn_0099cdf0(c); return true;
    case 0x99ce00: fn_0099ce00(c); return true;
    case 0x99ce05: fn_0099ce05(c); return true;
    case 0x99ce10: fn_0099ce10(c); return true;
    case 0x99ce15: fn_0099ce15(c); return true;
    case 0x99ce20: fn_0099ce20(c); return true;
    case 0x99ce25: fn_0099ce25(c); return true;
    case 0x99ce30: fn_0099ce30(c); return true;
    case 0x99ce35: fn_0099ce35(c); return true;
    case 0x99ce40: fn_0099ce40(c); return true;
    case 0x99ce45: fn_0099ce45(c); return true;
    case 0x99ce50: fn_0099ce50(c); return true;
    case 0x99ce55: fn_0099ce55(c); return true;
    case 0x99ce60: fn_0099ce60(c); return true;
    case 0x99ce65: fn_0099ce65(c); return true;
    case 0x99ce70: fn_0099ce70(c); return true;
    case 0x99ce75: fn_0099ce75(c); return true;
    case 0x99ce80: fn_0099ce80(c); return true;
    case 0x99ce85: fn_0099ce85(c); return true;
    case 0x99ce90: fn_0099ce90(c); return true;
    case 0x99ce95: fn_0099ce95(c); return true;
    case 0x99cea0: fn_0099cea0(c); return true;
    case 0x99cea5: fn_0099cea5(c); return true;
    case 0x99ceb0: fn_0099ceb0(c); return true;
    case 0x99ceb5: fn_0099ceb5(c); return true;
    case 0x99cec0: fn_0099cec0(c); return true;
    case 0x99cec5: fn_0099cec5(c); return true;
    case 0x99ced0: fn_0099ced0(c); return true;
    case 0x99ced5: fn_0099ced5(c); return true;
    case 0x99cee0: fn_0099cee0(c); return true;
    case 0x99cee5: fn_0099cee5(c); return true;
    case 0x99cef0: fn_0099cef0(c); return true;
    case 0x99cef5: fn_0099cef5(c); return true;
    case 0x99cf00: fn_0099cf00(c); return true;
    case 0x99cf05: fn_0099cf05(c); return true;
    case 0x99cf10: fn_0099cf10(c); return true;
    case 0x99cf15: fn_0099cf15(c); return true;
    case 0x99cf20: fn_0099cf20(c); return true;
    case 0x99cf25: fn_0099cf25(c); return true;
    case 0x99cf30: fn_0099cf30(c); return true;
    case 0x99cf35: fn_0099cf35(c); return true;
    case 0x99cf40: fn_0099cf40(c); return true;
    case 0x99cf45: fn_0099cf45(c); return true;
    case 0x99cf50: fn_0099cf50(c); return true;
    case 0x99cf60: fn_0099cf60(c); return true;
    case 0x99cf71: fn_0099cf71(c); return true;
    case 0x99cf7b: fn_0099cf7b(c); return true;
    case 0x99cf80: fn_0099cf80(c); return true;
    case 0x99cf91: fn_0099cf91(c); return true;
    case 0x99cf9b: fn_0099cf9b(c); return true;
    case 0x99cfa0: fn_0099cfa0(c); return true;
    case 0x99cfb1: fn_0099cfb1(c); return true;
    case 0x99cfbb: fn_0099cfbb(c); return true;
    case 0x99cfc0: fn_0099cfc0(c); return true;
    case 0x99cfd1: fn_0099cfd1(c); return true;
    case 0x99cfdb: fn_0099cfdb(c); return true;
    case 0x99cfe0: fn_0099cfe0(c); return true;
    case 0x99cff4: fn_0099cff4(c); return true;
    case 0x99cffe: fn_0099cffe(c); return true;
    case 0x99d000: fn_0099d000(c); return true;
    case 0x99d014: fn_0099d014(c); return true;
    case 0x99d01e: fn_0099d01e(c); return true;
    case 0x99d020: fn_0099d020(c); return true;
    case 0x99d034: fn_0099d034(c); return true;
    case 0x99d03e: fn_0099d03e(c); return true;
    case 0x99d040: fn_0099d040(c); return true;
    case 0x99d054: fn_0099d054(c); return true;
    case 0x99d05e: fn_0099d05e(c); return true;
    case 0x99d060: fn_0099d060(c); return true;
    case 0x99d074: fn_0099d074(c); return true;
    case 0x99d07e: fn_0099d07e(c); return true;
    case 0x99d080: fn_0099d080(c); return true;
    case 0x99d094: fn_0099d094(c); return true;
    case 0x99d09e: fn_0099d09e(c); return true;
    case 0x99d0a0: fn_0099d0a0(c); return true;
    case 0x99d0b4: fn_0099d0b4(c); return true;
    case 0x99d0be: fn_0099d0be(c); return true;
    case 0x99d0c0: fn_0099d0c0(c); return true;
    case 0x99d0d4: fn_0099d0d4(c); return true;
    case 0x99d0de: fn_0099d0de(c); return true;
    case 0x99d0e0: fn_0099d0e0(c); return true;
    case 0x99d0f4: fn_0099d0f4(c); return true;
    case 0x99d0fe: fn_0099d0fe(c); return true;
    case 0x99d100: fn_0099d100(c); return true;
    case 0x99d111: fn_0099d111(c); return true;
    case 0x99d11b: fn_0099d11b(c); return true;
    case 0x99d120: fn_0099d120(c); return true;
    case 0x99d125: fn_0099d125(c); return true;
    case 0x99d130: fn_0099d130(c); return true;
    case 0x99d135: fn_0099d135(c); return true;
    case 0x99d140: fn_0099d140(c); return true;
    case 0x99d145: fn_0099d145(c); return true;
    case 0x99d150: fn_0099d150(c); return true;
    case 0x99d155: fn_0099d155(c); return true;
    case 0x99d160: fn_0099d160(c); return true;
    case 0x99d165: fn_0099d165(c); return true;
    case 0x99d170: fn_0099d170(c); return true;
    case 0x99d175: fn_0099d175(c); return true;
    case 0x99d180: fn_0099d180(c); return true;
    case 0x99d185: fn_0099d185(c); return true;
    case 0x99d190: fn_0099d190(c); return true;
    case 0x99d195: fn_0099d195(c); return true;
    case 0x99d1a0: fn_0099d1a0(c); return true;
    case 0x99d1a5: fn_0099d1a5(c); return true;
    case 0x99d1b0: fn_0099d1b0(c); return true;
    case 0x99d1b5: fn_0099d1b5(c); return true;
    case 0x99d1c0: fn_0099d1c0(c); return true;
    case 0x99d1c5: fn_0099d1c5(c); return true;
    case 0x99d1d0: fn_0099d1d0(c); return true;
    case 0x99d1d5: fn_0099d1d5(c); return true;
    case 0x99d1e0: fn_0099d1e0(c); return true;
    case 0x99d1e5: fn_0099d1e5(c); return true;
    case 0x99d1f0: fn_0099d1f0(c); return true;
    case 0x99d1f5: fn_0099d1f5(c); return true;
    case 0x99d200: fn_0099d200(c); return true;
    case 0x99d205: fn_0099d205(c); return true;
    case 0x99d210: fn_0099d210(c); return true;
    case 0x99d215: fn_0099d215(c); return true;
    case 0x99d220: fn_0099d220(c); return true;
    case 0x99d225: fn_0099d225(c); return true;
    case 0x99d230: fn_0099d230(c); return true;
    case 0x99d235: fn_0099d235(c); return true;
    case 0x99d240: fn_0099d240(c); return true;
    case 0x99d245: fn_0099d245(c); return true;
    case 0x99d250: fn_0099d250(c); return true;
    case 0x99d255: fn_0099d255(c); return true;
    case 0x99d260: fn_0099d260(c); return true;
    case 0x99d265: fn_0099d265(c); return true;
    case 0x99d270: fn_0099d270(c); return true;
    case 0x99d280: fn_0099d280(c); return true;
    case 0x99d285: fn_0099d285(c); return true;
    case 0x99d290: fn_0099d290(c); return true;
    case 0x99d295: fn_0099d295(c); return true;
    case 0x99d2a0: fn_0099d2a0(c); return true;
    case 0x99d2a5: fn_0099d2a5(c); return true;
    case 0x99d2b0: fn_0099d2b0(c); return true;
    case 0x99d2b5: fn_0099d2b5(c); return true;
    case 0x99d2c0: fn_0099d2c0(c); return true;
    case 0x99d2c5: fn_0099d2c5(c); return true;
    case 0x99d2d0: fn_0099d2d0(c); return true;
    case 0x99d2d5: fn_0099d2d5(c); return true;
    case 0x99d2e0: fn_0099d2e0(c); return true;
    case 0x99d2e5: fn_0099d2e5(c); return true;
    case 0x99d2f0: fn_0099d2f0(c); return true;
    case 0x99d2f5: fn_0099d2f5(c); return true;
    case 0x99d300: fn_0099d300(c); return true;
    case 0x99d305: fn_0099d305(c); return true;
    case 0x99d310: fn_0099d310(c); return true;
    case 0x99d315: fn_0099d315(c); return true;
    case 0x99d320: fn_0099d320(c); return true;
    case 0x99d325: fn_0099d325(c); return true;
    case 0x99d330: fn_0099d330(c); return true;
    case 0x99d335: fn_0099d335(c); return true;
    case 0x99d340: fn_0099d340(c); return true;
    case 0x99d345: fn_0099d345(c); return true;
    case 0x99d350: fn_0099d350(c); return true;
    case 0x99d355: fn_0099d355(c); return true;
    case 0x99d360: fn_0099d360(c); return true;
    case 0x99d365: fn_0099d365(c); return true;
    case 0x99d370: fn_0099d370(c); return true;
    case 0x99d375: fn_0099d375(c); return true;
    case 0x99d380: fn_0099d380(c); return true;
    case 0x99d385: fn_0099d385(c); return true;
    case 0x99d390: fn_0099d390(c); return true;
    case 0x99d395: fn_0099d395(c); return true;
    case 0x99d3a0: fn_0099d3a0(c); return true;
    case 0x99d3a5: fn_0099d3a5(c); return true;
    case 0x99d3b0: fn_0099d3b0(c); return true;
    case 0x99d3b5: fn_0099d3b5(c); return true;
    case 0x99d3c0: fn_0099d3c0(c); return true;
    case 0x99d3c5: fn_0099d3c5(c); return true;
    case 0x99d3d0: fn_0099d3d0(c); return true;
    case 0x99d3e0: fn_0099d3e0(c); return true;
    case 0x99d3f1: fn_0099d3f1(c); return true;
    case 0x99d3fb: fn_0099d3fb(c); return true;
    case 0x99d400: fn_0099d400(c); return true;
    case 0x99d414: fn_0099d414(c); return true;
    case 0x99d41e: fn_0099d41e(c); return true;
    case 0x99d420: fn_0099d420(c); return true;
    case 0x99d434: fn_0099d434(c); return true;
    case 0x99d43e: fn_0099d43e(c); return true;
    case 0x99d440: fn_0099d440(c); return true;
    case 0x99d451: fn_0099d451(c); return true;
    case 0x99d45b: fn_0099d45b(c); return true;
    case 0x99d460: fn_0099d460(c); return true;
    case 0x99d471: fn_0099d471(c); return true;
    case 0x99d47b: fn_0099d47b(c); return true;
    case 0x99d480: fn_0099d480(c); return true;
    case 0x99d491: fn_0099d491(c); return true;
    case 0x99d49b: fn_0099d49b(c); return true;
    case 0x99d4a0: fn_0099d4a0(c); return true;
    case 0x99d4b1: fn_0099d4b1(c); return true;
    case 0x99d4bb: fn_0099d4bb(c); return true;
    case 0x99d4c0: fn_0099d4c0(c); return true;
    case 0x99d4d1: fn_0099d4d1(c); return true;
    case 0x99d4db: fn_0099d4db(c); return true;
    case 0x99d4e0: fn_0099d4e0(c); return true;
    case 0x99d4f1: fn_0099d4f1(c); return true;
    case 0x99d4fb: fn_0099d4fb(c); return true;
    case 0x99d500: fn_0099d500(c); return true;
    case 0x99d511: fn_0099d511(c); return true;
    case 0x99d51b: fn_0099d51b(c); return true;
    case 0x99d520: fn_0099d520(c); return true;
    case 0x99d531: fn_0099d531(c); return true;
    case 0x99d53b: fn_0099d53b(c); return true;
    case 0x99d540: fn_0099d540(c); return true;
    case 0x99d551: fn_0099d551(c); return true;
    case 0x99d55b: fn_0099d55b(c); return true;
    case 0x99d560: fn_0099d560(c); return true;
    case 0x99d571: fn_0099d571(c); return true;
    case 0x99d57b: fn_0099d57b(c); return true;
    case 0x99d580: fn_0099d580(c); return true;
    case 0x99d591: fn_0099d591(c); return true;
    case 0x99d59b: fn_0099d59b(c); return true;
    case 0x99d5a0: fn_0099d5a0(c); return true;
    case 0x99d5b1: fn_0099d5b1(c); return true;
    case 0x99d5bb: fn_0099d5bb(c); return true;
    case 0x99d5c0: fn_0099d5c0(c); return true;
    case 0x99d5d1: fn_0099d5d1(c); return true;
    case 0x99d5db: fn_0099d5db(c); return true;
    case 0x99d5e0: fn_0099d5e0(c); return true;
    case 0x99d5f1: fn_0099d5f1(c); return true;
    case 0x99d5fb: fn_0099d5fb(c); return true;
    case 0x99d600: fn_0099d600(c); return true;
    case 0x99d611: fn_0099d611(c); return true;
    case 0x99d61b: fn_0099d61b(c); return true;
    case 0x99d620: fn_0099d620(c); return true;
    case 0x99d631: fn_0099d631(c); return true;
    case 0x99d63b: fn_0099d63b(c); return true;
    case 0x99d640: fn_0099d640(c); return true;
    case 0x99d651: fn_0099d651(c); return true;
    case 0x99d65b: fn_0099d65b(c); return true;
    case 0x99d660: fn_0099d660(c); return true;
    case 0x99d671: fn_0099d671(c); return true;
    case 0x99d67b: fn_0099d67b(c); return true;
    case 0x99d680: fn_0099d680(c); return true;
    case 0x99d691: fn_0099d691(c); return true;
    case 0x99d69b: fn_0099d69b(c); return true;
    case 0x99d6a0: fn_0099d6a0(c); return true;
    case 0x99d6b1: fn_0099d6b1(c); return true;
    case 0x99d6bb: fn_0099d6bb(c); return true;
    case 0x99d6c0: fn_0099d6c0(c); return true;
    case 0x99d6d1: fn_0099d6d1(c); return true;
    case 0x99d6db: fn_0099d6db(c); return true;
    case 0x99d6e0: fn_0099d6e0(c); return true;
    case 0x99d6f1: fn_0099d6f1(c); return true;
    case 0x99d6fb: fn_0099d6fb(c); return true;
    case 0x99d700: fn_0099d700(c); return true;
    case 0x99d711: fn_0099d711(c); return true;
    case 0x99d71b: fn_0099d71b(c); return true;
    case 0x99d720: fn_0099d720(c); return true;
    case 0x99d731: fn_0099d731(c); return true;
    case 0x99d73b: fn_0099d73b(c); return true;
    case 0x99d740: fn_0099d740(c); return true;
    case 0x99d751: fn_0099d751(c); return true;
    case 0x99d75b: fn_0099d75b(c); return true;
    case 0x99d760: fn_0099d760(c); return true;
    case 0x99d771: fn_0099d771(c); return true;
    case 0x99d77b: fn_0099d77b(c); return true;
    case 0x99d780: fn_0099d780(c); return true;
    case 0x99d791: fn_0099d791(c); return true;
    case 0x99d79b: fn_0099d79b(c); return true;
    case 0x99d7a0: fn_0099d7a0(c); return true;
    case 0x99d7b1: fn_0099d7b1(c); return true;
    case 0x99d7bb: fn_0099d7bb(c); return true;
    case 0x99d7c0: fn_0099d7c0(c); return true;
    case 0x99d7d4: fn_0099d7d4(c); return true;
    case 0x99d7de: fn_0099d7de(c); return true;
    case 0x99d7e0: fn_0099d7e0(c); return true;
    case 0x99d7f4: fn_0099d7f4(c); return true;
    case 0x99d7fe: fn_0099d7fe(c); return true;
    case 0x99d800: fn_0099d800(c); return true;
    case 0x99d814: fn_0099d814(c); return true;
    case 0x99d81e: fn_0099d81e(c); return true;
    case 0x99d820: fn_0099d820(c); return true;
    case 0x99d834: fn_0099d834(c); return true;
    case 0x99d83e: fn_0099d83e(c); return true;
    case 0x99d840: fn_0099d840(c); return true;
    case 0x99d851: fn_0099d851(c); return true;
    case 0x99d85b: fn_0099d85b(c); return true;
    case 0x99d860: fn_0099d860(c); return true;
    case 0x99d874: fn_0099d874(c); return true;
    case 0x99d87e: fn_0099d87e(c); return true;
    case 0x99d880: fn_0099d880(c); return true;
    case 0x99d894: fn_0099d894(c); return true;
    case 0x99d89e: fn_0099d89e(c); return true;
    case 0x99d8a0: fn_0099d8a0(c); return true;
    case 0x99d8b4: fn_0099d8b4(c); return true;
    case 0x99d8be: fn_0099d8be(c); return true;
    case 0x99d8c0: fn_0099d8c0(c); return true;
    case 0x99d8d4: fn_0099d8d4(c); return true;
    case 0x99d8de: fn_0099d8de(c); return true;
    case 0x99d8e0: fn_0099d8e0(c); return true;
    case 0x99d8f4: fn_0099d8f4(c); return true;
    case 0x99d8fe: fn_0099d8fe(c); return true;
    case 0x99d900: fn_0099d900(c); return true;
    case 0x99d914: fn_0099d914(c); return true;
    case 0x99d91e: fn_0099d91e(c); return true;
    case 0x99d920: fn_0099d920(c); return true;
    case 0x99d931: fn_0099d931(c); return true;
    case 0x99d93b: fn_0099d93b(c); return true;
    case 0x99d940: fn_0099d940(c); return true;
    case 0x99d951: fn_0099d951(c); return true;
    case 0x99d95b: fn_0099d95b(c); return true;
    case 0x99d960: fn_0099d960(c); return true;
    case 0x99d971: fn_0099d971(c); return true;
    case 0x99d97b: fn_0099d97b(c); return true;
    case 0x99d980: fn_0099d980(c); return true;
    case 0x99d991: fn_0099d991(c); return true;
    case 0x99d99b: fn_0099d99b(c); return true;
    case 0x99d9a0: fn_0099d9a0(c); return true;
    case 0x99d9b1: fn_0099d9b1(c); return true;
    case 0x99d9bb: fn_0099d9bb(c); return true;
    case 0x99d9c0: fn_0099d9c0(c); return true;
    case 0x99d9d1: fn_0099d9d1(c); return true;
    case 0x99d9db: fn_0099d9db(c); return true;
    case 0x99d9e0: fn_0099d9e0(c); return true;
    case 0x99d9f1: fn_0099d9f1(c); return true;
    case 0x99d9fb: fn_0099d9fb(c); return true;
    case 0x99da00: fn_0099da00(c); return true;
    case 0x99da14: fn_0099da14(c); return true;
    case 0x99da1e: fn_0099da1e(c); return true;
    case 0x99da20: fn_0099da20(c); return true;
    case 0x99da31: fn_0099da31(c); return true;
    case 0x99da3b: fn_0099da3b(c); return true;
    case 0x99da40: fn_0099da40(c); return true;
    case 0x99da51: fn_0099da51(c); return true;
    case 0x99da5b: fn_0099da5b(c); return true;
    case 0x99da60: fn_0099da60(c); return true;
    case 0x99da71: fn_0099da71(c); return true;
    case 0x99da7b: fn_0099da7b(c); return true;
    case 0x99da80: fn_0099da80(c); return true;
    case 0x99da94: fn_0099da94(c); return true;
    case 0x99da9e: fn_0099da9e(c); return true;
    case 0x99daa0: fn_0099daa0(c); return true;
    case 0x99dab4: fn_0099dab4(c); return true;
    case 0x99dabe: fn_0099dabe(c); return true;
    case 0x99dac0: fn_0099dac0(c); return true;
    case 0x99dad4: fn_0099dad4(c); return true;
    case 0x99dade: fn_0099dade(c); return true;
    case 0x99dae0: fn_0099dae0(c); return true;
    case 0x99daf1: fn_0099daf1(c); return true;
    case 0x99dafb: fn_0099dafb(c); return true;
    case 0x99db00: fn_0099db00(c); return true;
    case 0x99db14: fn_0099db14(c); return true;
    case 0x99db1e: fn_0099db1e(c); return true;
    case 0x99db20: fn_0099db20(c); return true;
    case 0x99db34: fn_0099db34(c); return true;
    case 0x99db3e: fn_0099db3e(c); return true;
    case 0x99db40: fn_0099db40(c); return true;
    case 0x99db54: fn_0099db54(c); return true;
    case 0x99db5e: fn_0099db5e(c); return true;
    case 0x99db60: fn_0099db60(c); return true;
    case 0x99db74: fn_0099db74(c); return true;
    case 0x99db7e: fn_0099db7e(c); return true;
    case 0x99db80: fn_0099db80(c); return true;
    case 0x99db94: fn_0099db94(c); return true;
    case 0x99db9e: fn_0099db9e(c); return true;
    case 0x99dba0: fn_0099dba0(c); return true;
    case 0x99dbb4: fn_0099dbb4(c); return true;
    case 0x99dbbe: fn_0099dbbe(c); return true;
    case 0x99dbc0: fn_0099dbc0(c); return true;
    case 0x99dbd4: fn_0099dbd4(c); return true;
    case 0x99dbde: fn_0099dbde(c); return true;
    case 0x99dbe0: fn_0099dbe0(c); return true;
    case 0x99dbf4: fn_0099dbf4(c); return true;
    case 0x99dbfe: fn_0099dbfe(c); return true;
    case 0x99dc00: fn_0099dc00(c); return true;
    case 0x99dc14: fn_0099dc14(c); return true;
    case 0x99dc1e: fn_0099dc1e(c); return true;
    case 0x99dc20: fn_0099dc20(c); return true;
    case 0x99dc34: fn_0099dc34(c); return true;
    case 0x99dc3e: fn_0099dc3e(c); return true;
    case 0x99dc40: fn_0099dc40(c); return true;
    case 0x99dc51: fn_0099dc51(c); return true;
    case 0x99dc5b: fn_0099dc5b(c); return true;
    case 0x99dc60: fn_0099dc60(c); return true;
    case 0x99dc74: fn_0099dc74(c); return true;
    case 0x99dc7e: fn_0099dc7e(c); return true;
    case 0x99dc80: fn_0099dc80(c); return true;
    case 0x99dc94: fn_0099dc94(c); return true;
    case 0x99dc9e: fn_0099dc9e(c); return true;
    case 0x99dca0: fn_0099dca0(c); return true;
    case 0x99dcb4: fn_0099dcb4(c); return true;
    case 0x99dcbe: fn_0099dcbe(c); return true;
    case 0x99dcc0: fn_0099dcc0(c); return true;
    case 0x99dcd4: fn_0099dcd4(c); return true;
    case 0x99dcde: fn_0099dcde(c); return true;
    case 0x99dce0: fn_0099dce0(c); return true;
    case 0x99dcf4: fn_0099dcf4(c); return true;
    case 0x99dcfe: fn_0099dcfe(c); return true;
    case 0x99dd00: fn_0099dd00(c); return true;
    case 0x99dd14: fn_0099dd14(c); return true;
    case 0x99dd1e: fn_0099dd1e(c); return true;
    case 0x99dd20: fn_0099dd20(c); return true;
    case 0x99dd34: fn_0099dd34(c); return true;
    case 0x99dd3e: fn_0099dd3e(c); return true;
    case 0x99dd40: fn_0099dd40(c); return true;
    case 0x99dd54: fn_0099dd54(c); return true;
    case 0x99dd5e: fn_0099dd5e(c); return true;
    case 0x99dd60: fn_0099dd60(c); return true;
    case 0x99dd74: fn_0099dd74(c); return true;
    case 0x99dd7e: fn_0099dd7e(c); return true;
    case 0x99dd80: fn_0099dd80(c); return true;
    case 0x99dd94: fn_0099dd94(c); return true;
    case 0x99dd9e: fn_0099dd9e(c); return true;
    case 0x99dda0: fn_0099dda0(c); return true;
    case 0x99ddb4: fn_0099ddb4(c); return true;
    case 0x99ddbe: fn_0099ddbe(c); return true;
    case 0x99ddc0: fn_0099ddc0(c); return true;
    case 0x99ddd4: fn_0099ddd4(c); return true;
    case 0x99ddde: fn_0099ddde(c); return true;
    case 0x99dde0: fn_0099dde0(c); return true;
    case 0x99ddf4: fn_0099ddf4(c); return true;
    case 0x99ddfe: fn_0099ddfe(c); return true;
    case 0x99de00: fn_0099de00(c); return true;
    case 0x99de14: fn_0099de14(c); return true;
    case 0x99de1e: fn_0099de1e(c); return true;
    case 0x99de20: fn_0099de20(c); return true;
    case 0x99de34: fn_0099de34(c); return true;
    case 0x99de3e: fn_0099de3e(c); return true;
    case 0x99de40: fn_0099de40(c); return true;
    case 0x99de54: fn_0099de54(c); return true;
    case 0x99de5e: fn_0099de5e(c); return true;
    case 0x99de60: fn_0099de60(c); return true;
    case 0x99de74: fn_0099de74(c); return true;
    case 0x99de7e: fn_0099de7e(c); return true;
    case 0x99de80: fn_0099de80(c); return true;
    case 0x99de91: fn_0099de91(c); return true;
    case 0x99de9b: fn_0099de9b(c); return true;
    case 0x99dea0: fn_0099dea0(c); return true;
    case 0x99deb1: fn_0099deb1(c); return true;
    case 0x99debb: fn_0099debb(c); return true;
    case 0x99dec0: fn_0099dec0(c); return true;
    case 0x99ded1: fn_0099ded1(c); return true;
    case 0x99dedb: fn_0099dedb(c); return true;
    case 0x99dee0: fn_0099dee0(c); return true;
    case 0x99def1: fn_0099def1(c); return true;
    case 0x99defb: fn_0099defb(c); return true;
    case 0x99df00: fn_0099df00(c); return true;
    case 0x99df14: fn_0099df14(c); return true;
    case 0x99df1e: fn_0099df1e(c); return true;
    case 0x99df20: fn_0099df20(c); return true;
    case 0x99df31: fn_0099df31(c); return true;
    case 0x99df3b: fn_0099df3b(c); return true;
    case 0x99df40: fn_0099df40(c); return true;
    case 0x99df51: fn_0099df51(c); return true;
    case 0x99df5b: fn_0099df5b(c); return true;
    case 0x99df60: fn_0099df60(c); return true;
    case 0x99df71: fn_0099df71(c); return true;
    case 0x99df7b: fn_0099df7b(c); return true;
    case 0x99df80: fn_0099df80(c); return true;
    case 0x99df91: fn_0099df91(c); return true;
    case 0x99df9b: fn_0099df9b(c); return true;
    case 0x99dfa0: fn_0099dfa0(c); return true;
    case 0x99dfb1: fn_0099dfb1(c); return true;
    case 0x99dfbb: fn_0099dfbb(c); return true;
    case 0x99dfc0: fn_0099dfc0(c); return true;
    case 0x99dfd1: fn_0099dfd1(c); return true;
    case 0x99dfdb: fn_0099dfdb(c); return true;
    case 0x99dfe0: fn_0099dfe0(c); return true;
    case 0x99dff1: fn_0099dff1(c); return true;
    case 0x99dffb: fn_0099dffb(c); return true;
    case 0x99e000: fn_0099e000(c); return true;
    case 0x99e011: fn_0099e011(c); return true;
    case 0x99e01b: fn_0099e01b(c); return true;
    case 0x99e020: fn_0099e020(c); return true;
    case 0x99e034: fn_0099e034(c); return true;
    case 0x99e03e: fn_0099e03e(c); return true;
    case 0x99e040: fn_0099e040(c); return true;
    case 0x99e051: fn_0099e051(c); return true;
    case 0x99e05b: fn_0099e05b(c); return true;
    case 0x99e060: fn_0099e060(c); return true;
    case 0x99e071: fn_0099e071(c); return true;
    case 0x99e07b: fn_0099e07b(c); return true;
    case 0x99e080: fn_0099e080(c); return true;
    case 0x99e094: fn_0099e094(c); return true;
    case 0x99e09e: fn_0099e09e(c); return true;
    case 0x99e0a0: fn_0099e0a0(c); return true;
    case 0x99e0b1: fn_0099e0b1(c); return true;
    case 0x99e0bb: fn_0099e0bb(c); return true;
    case 0x99e0c0: fn_0099e0c0(c); return true;
    case 0x99e0ca: fn_0099e0ca(c); return true;
    case 0x99e0d0: fn_0099e0d0(c); return true;
    case 0x99e100: fn_0099e100(c); return true;
    case 0x99e114: fn_0099e114(c); return true;
    case 0x99e11e: fn_0099e11e(c); return true;
    case 0x99e120: fn_0099e120(c); return true;
    case 0x99e134: fn_0099e134(c); return true;
    case 0x99e13e: fn_0099e13e(c); return true;
    case 0x99e140: fn_0099e140(c); return true;
    case 0x99e154: fn_0099e154(c); return true;
    case 0x99e15e: fn_0099e15e(c); return true;
    case 0x99e160: fn_0099e160(c); return true;
    case 0x99e174: fn_0099e174(c); return true;
    case 0x99e17e: fn_0099e17e(c); return true;
    case 0x99e180: fn_0099e180(c); return true;
    case 0x99e194: fn_0099e194(c); return true;
    case 0x99e19e: fn_0099e19e(c); return true;
    case 0x99e1a0: fn_0099e1a0(c); return true;
    case 0x99e1b4: fn_0099e1b4(c); return true;
    case 0x99e1be: fn_0099e1be(c); return true;
    case 0x99e1c0: fn_0099e1c0(c); return true;
    case 0x99e1d4: fn_0099e1d4(c); return true;
    case 0x99e1de: fn_0099e1de(c); return true;
    case 0x99e1e0: fn_0099e1e0(c); return true;
    case 0x99e1f4: fn_0099e1f4(c); return true;
    case 0x99e1fe: fn_0099e1fe(c); return true;
    case 0x99e200: fn_0099e200(c); return true;
    case 0x99e214: fn_0099e214(c); return true;
    case 0x99e21e: fn_0099e21e(c); return true;
    case 0x99e220: fn_0099e220(c); return true;
    case 0x99e234: fn_0099e234(c); return true;
    case 0x99e23e: fn_0099e23e(c); return true;
    case 0x99e240: fn_0099e240(c); return true;
    case 0x99e254: fn_0099e254(c); return true;
    case 0x99e25e: fn_0099e25e(c); return true;
    case 0x99e260: fn_0099e260(c); return true;
    case 0x99e274: fn_0099e274(c); return true;
    case 0x99e27e: fn_0099e27e(c); return true;
    case 0x99e280: fn_0099e280(c); return true;
    case 0x99e294: fn_0099e294(c); return true;
    case 0x99e29e: fn_0099e29e(c); return true;
    case 0x99e2a0: fn_0099e2a0(c); return true;
    case 0x99e2b4: fn_0099e2b4(c); return true;
    case 0x99e2be: fn_0099e2be(c); return true;
    case 0x99e2c0: fn_0099e2c0(c); return true;
    case 0x99e2d4: fn_0099e2d4(c); return true;
    case 0x99e2de: fn_0099e2de(c); return true;
    case 0x99e2e0: fn_0099e2e0(c); return true;
    case 0x99e2f4: fn_0099e2f4(c); return true;
    case 0x99e2fe: fn_0099e2fe(c); return true;
    case 0x99e300: fn_0099e300(c); return true;
    case 0x99e314: fn_0099e314(c); return true;
    case 0x99e31e: fn_0099e31e(c); return true;
    case 0x99e320: fn_0099e320(c); return true;
    case 0x99e334: fn_0099e334(c); return true;
    case 0x99e33e: fn_0099e33e(c); return true;
    case 0x99e340: fn_0099e340(c); return true;
    case 0x99e354: fn_0099e354(c); return true;
    case 0x99e35e: fn_0099e35e(c); return true;
    case 0x99e360: fn_0099e360(c); return true;
    case 0x99e374: fn_0099e374(c); return true;
    case 0x99e37e: fn_0099e37e(c); return true;
    case 0x99e380: fn_0099e380(c); return true;
    case 0x99e394: fn_0099e394(c); return true;
    case 0x99e39e: fn_0099e39e(c); return true;
    case 0x99e3a0: fn_0099e3a0(c); return true;
    case 0x99e3b4: fn_0099e3b4(c); return true;
    case 0x99e3be: fn_0099e3be(c); return true;
    case 0x99e3c0: fn_0099e3c0(c); return true;
    case 0x99e3d4: fn_0099e3d4(c); return true;
    case 0x99e3de: fn_0099e3de(c); return true;
    case 0x99e3e0: fn_0099e3e0(c); return true;
    case 0x99e3f4: fn_0099e3f4(c); return true;
    case 0x99e3fe: fn_0099e3fe(c); return true;
    case 0x99e400: fn_0099e400(c); return true;
    case 0x99e414: fn_0099e414(c); return true;
    case 0x99e41e: fn_0099e41e(c); return true;
    case 0x99e420: fn_0099e420(c); return true;
    case 0x99e434: fn_0099e434(c); return true;
    case 0x99e43e: fn_0099e43e(c); return true;
    case 0x99e440: fn_0099e440(c); return true;
    case 0x99e454: fn_0099e454(c); return true;
    case 0x99e45e: fn_0099e45e(c); return true;
    case 0x99e460: fn_0099e460(c); return true;
    case 0x99e474: fn_0099e474(c); return true;
    case 0x99e47e: fn_0099e47e(c); return true;
    case 0x99e480: fn_0099e480(c); return true;
    case 0x99e494: fn_0099e494(c); return true;
    case 0x99e49e: fn_0099e49e(c); return true;
    case 0x99e4a0: fn_0099e4a0(c); return true;
    case 0x99e4b4: fn_0099e4b4(c); return true;
    case 0x99e4be: fn_0099e4be(c); return true;
    case 0x99e4c0: fn_0099e4c0(c); return true;
    case 0x99e4d4: fn_0099e4d4(c); return true;
    case 0x99e4de: fn_0099e4de(c); return true;
    case 0x99e4e0: fn_0099e4e0(c); return true;
    case 0x99e4f4: fn_0099e4f4(c); return true;
    case 0x99e4fe: fn_0099e4fe(c); return true;
    case 0x99e500: fn_0099e500(c); return true;
    case 0x99e514: fn_0099e514(c); return true;
    case 0x99e51e: fn_0099e51e(c); return true;
    case 0x99e520: fn_0099e520(c); return true;
    case 0x99e534: fn_0099e534(c); return true;
    case 0x99e53e: fn_0099e53e(c); return true;
    case 0x99e540: fn_0099e540(c); return true;
    case 0x99e554: fn_0099e554(c); return true;
    case 0x99e55e: fn_0099e55e(c); return true;
    case 0x99e560: fn_0099e560(c); return true;
    case 0x99e574: fn_0099e574(c); return true;
    case 0x99e57e: fn_0099e57e(c); return true;
    case 0x99e580: fn_0099e580(c); return true;
    case 0x99e594: fn_0099e594(c); return true;
    case 0x99e59e: fn_0099e59e(c); return true;
    case 0x99e5a0: fn_0099e5a0(c); return true;
    case 0x99e5b4: fn_0099e5b4(c); return true;
    case 0x99e5be: fn_0099e5be(c); return true;
    case 0x99e5c0: fn_0099e5c0(c); return true;
    case 0x99e5c5: fn_0099e5c5(c); return true;
    case 0x99e5d0: fn_0099e5d0(c); return true;
    case 0x99e5d5: fn_0099e5d5(c); return true;
    case 0x99e5e0: fn_0099e5e0(c); return true;
    case 0x99e5e5: fn_0099e5e5(c); return true;
    case 0x99e5f0: fn_0099e5f0(c); return true;
    case 0x99e5f5: fn_0099e5f5(c); return true;
    case 0x99e600: fn_0099e600(c); return true;
    case 0x99e605: fn_0099e605(c); return true;
    case 0x99e610: fn_0099e610(c); return true;
    case 0x99e615: fn_0099e615(c); return true;
    case 0x99e620: fn_0099e620(c); return true;
    case 0x99e625: fn_0099e625(c); return true;
    case 0x99e630: fn_0099e630(c); return true;
    case 0x99e635: fn_0099e635(c); return true;
    case 0x99e640: fn_0099e640(c); return true;
    case 0x99e645: fn_0099e645(c); return true;
    case 0x99e650: fn_0099e650(c); return true;
    case 0x99e655: fn_0099e655(c); return true;
    case 0x99e660: fn_0099e660(c); return true;
    case 0x99e665: fn_0099e665(c); return true;
    case 0x99e670: fn_0099e670(c); return true;
    case 0x99e675: fn_0099e675(c); return true;
    case 0x99e680: fn_0099e680(c); return true;
    case 0x99e685: fn_0099e685(c); return true;
    case 0x99e690: fn_0099e690(c); return true;
    case 0x99e695: fn_0099e695(c); return true;
    case 0x99e6a0: fn_0099e6a0(c); return true;
    case 0x99e6a5: fn_0099e6a5(c); return true;
    case 0x99e6b0: fn_0099e6b0(c); return true;
    case 0x99e6b5: fn_0099e6b5(c); return true;
    case 0x99e6c0: fn_0099e6c0(c); return true;
    case 0x99e6c5: fn_0099e6c5(c); return true;
    case 0x99e6d0: fn_0099e6d0(c); return true;
    case 0x99e6d5: fn_0099e6d5(c); return true;
    case 0x99e6e0: fn_0099e6e0(c); return true;
    case 0x99e6e5: fn_0099e6e5(c); return true;
    case 0x99e6f0: fn_0099e6f0(c); return true;
    case 0x99e6f5: fn_0099e6f5(c); return true;
    case 0x99e700: fn_0099e700(c); return true;
    case 0x99e705: fn_0099e705(c); return true;
    case 0x99e710: fn_0099e710(c); return true;
    case 0x99e720: fn_0099e720(c); return true;
    case 0x99e734: fn_0099e734(c); return true;
    case 0x99e73e: fn_0099e73e(c); return true;
    case 0x99e740: fn_0099e740(c); return true;
    case 0x99e754: fn_0099e754(c); return true;
    case 0x99e75e: fn_0099e75e(c); return true;
    case 0x99e760: fn_0099e760(c); return true;
    case 0x99e771: fn_0099e771(c); return true;
    case 0x99e77b: fn_0099e77b(c); return true;
    case 0x99e780: fn_0099e780(c); return true;
    case 0x99e791: fn_0099e791(c); return true;
    case 0x99e79b: fn_0099e79b(c); return true;
    case 0x99e7a0: fn_0099e7a0(c); return true;
    case 0x99e7b1: fn_0099e7b1(c); return true;
    case 0x99e7bb: fn_0099e7bb(c); return true;
    case 0x99e7c0: fn_0099e7c0(c); return true;
    case 0x99e7d1: fn_0099e7d1(c); return true;
    case 0x99e7db: fn_0099e7db(c); return true;
    case 0x99e7e0: fn_0099e7e0(c); return true;
    case 0x99e7f1: fn_0099e7f1(c); return true;
    case 0x99e7fb: fn_0099e7fb(c); return true;
    case 0x99e800: fn_0099e800(c); return true;
    case 0x99e811: fn_0099e811(c); return true;
    case 0x99e81b: fn_0099e81b(c); return true;
    case 0x99e820: fn_0099e820(c); return true;
    case 0x99e831: fn_0099e831(c); return true;
    case 0x99e83b: fn_0099e83b(c); return true;
    case 0x99e840: fn_0099e840(c); return true;
    case 0x99e851: fn_0099e851(c); return true;
    case 0x99e85b: fn_0099e85b(c); return true;
    case 0x99e860: fn_0099e860(c); return true;
    case 0x99e86a: fn_0099e86a(c); return true;
    case 0x99e870: fn_0099e870(c); return true;
    case 0x99e87a: fn_0099e87a(c); return true;
    case 0x99e880: fn_0099e880(c); return true;
    case 0x99e891: fn_0099e891(c); return true;
    case 0x99e89b: fn_0099e89b(c); return true;
    case 0x99e8a0: fn_0099e8a0(c); return true;
    case 0x99e8b1: fn_0099e8b1(c); return true;
    case 0x99e8bb: fn_0099e8bb(c); return true;
    case 0x99e8c0: fn_0099e8c0(c); return true;
    case 0x99e8d1: fn_0099e8d1(c); return true;
    case 0x99e8db: fn_0099e8db(c); return true;
    case 0x99e8e0: fn_0099e8e0(c); return true;
    case 0x99e8f1: fn_0099e8f1(c); return true;
    case 0x99e8fb: fn_0099e8fb(c); return true;
    case 0x99e900: fn_0099e900(c); return true;
    case 0x99e911: fn_0099e911(c); return true;
    case 0x99e91b: fn_0099e91b(c); return true;
    case 0x99e920: fn_0099e920(c); return true;
    case 0x99e934: fn_0099e934(c); return true;
    case 0x99e93e: fn_0099e93e(c); return true;
    case 0x99e940: fn_0099e940(c); return true;
    case 0x99e951: fn_0099e951(c); return true;
    case 0x99e95b: fn_0099e95b(c); return true;
    case 0x99e960: fn_0099e960(c); return true;
    case 0x99e974: fn_0099e974(c); return true;
    case 0x99e97e: fn_0099e97e(c); return true;
    case 0x99e980: fn_0099e980(c); return true;
    case 0x99e994: fn_0099e994(c); return true;
    case 0x99e99e: fn_0099e99e(c); return true;
    case 0x99e9a0: fn_0099e9a0(c); return true;
    case 0x99e9b4: fn_0099e9b4(c); return true;
    case 0x99e9be: fn_0099e9be(c); return true;
    case 0x99e9c0: fn_0099e9c0(c); return true;
    case 0x99e9d4: fn_0099e9d4(c); return true;
    case 0x99e9de: fn_0099e9de(c); return true;
    case 0x99e9e0: fn_0099e9e0(c); return true;
    case 0x99e9f1: fn_0099e9f1(c); return true;
    case 0x99e9fb: fn_0099e9fb(c); return true;
    case 0x99ea00: fn_0099ea00(c); return true;
    case 0x99ea11: fn_0099ea11(c); return true;
    case 0x99ea1b: fn_0099ea1b(c); return true;
    case 0x99ea20: fn_0099ea20(c); return true;
    case 0x99ea34: fn_0099ea34(c); return true;
    case 0x99ea3e: fn_0099ea3e(c); return true;
    case 0x99ea40: fn_0099ea40(c); return true;
    case 0x99ea45: fn_0099ea45(c); return true;
    case 0x99ea50: fn_0099ea50(c); return true;
    case 0x99ea55: fn_0099ea55(c); return true;
    case 0x99ea60: fn_0099ea60(c); return true;
    case 0x99ea65: fn_0099ea65(c); return true;
    case 0x99ea70: fn_0099ea70(c); return true;
    case 0x99ea75: fn_0099ea75(c); return true;
    case 0x99ea80: fn_0099ea80(c); return true;
    case 0x99ea85: fn_0099ea85(c); return true;
    case 0x99ea90: fn_0099ea90(c); return true;
    case 0x99ea95: fn_0099ea95(c); return true;
    case 0x99eaa0: fn_0099eaa0(c); return true;
    case 0x99eaa5: fn_0099eaa5(c); return true;
    case 0x99eab0: fn_0099eab0(c); return true;
    case 0x99eab5: fn_0099eab5(c); return true;
    case 0x99eac0: fn_0099eac0(c); return true;
    case 0x99eac5: fn_0099eac5(c); return true;
    case 0x99ead0: fn_0099ead0(c); return true;
    case 0x99ead5: fn_0099ead5(c); return true;
    case 0x99eae0: fn_0099eae0(c); return true;
    case 0x99eae5: fn_0099eae5(c); return true;
    case 0x99eaf0: fn_0099eaf0(c); return true;
    case 0x99eaf5: fn_0099eaf5(c); return true;
    case 0x99eb00: fn_0099eb00(c); return true;
    case 0x99eb05: fn_0099eb05(c); return true;
    case 0x99eb10: fn_0099eb10(c); return true;
    case 0x99eb15: fn_0099eb15(c); return true;
    case 0x99eb20: fn_0099eb20(c); return true;
    case 0x99eb25: fn_0099eb25(c); return true;
    case 0x99eb30: fn_0099eb30(c); return true;
    case 0x99eb35: fn_0099eb35(c); return true;
    case 0x99eb40: fn_0099eb40(c); return true;
    case 0x99eb45: fn_0099eb45(c); return true;
    case 0x99eb50: fn_0099eb50(c); return true;
    case 0x99eb55: fn_0099eb55(c); return true;
    case 0x99eb60: fn_0099eb60(c); return true;
    case 0x99eb65: fn_0099eb65(c); return true;
    case 0x99eb70: fn_0099eb70(c); return true;
    case 0x99eb75: fn_0099eb75(c); return true;
    case 0x99eb80: fn_0099eb80(c); return true;
    case 0x99eb85: fn_0099eb85(c); return true;
    case 0x99eb90: fn_0099eb90(c); return true;
    case 0x99eba0: fn_0099eba0(c); return true;
    case 0x99ebb4: fn_0099ebb4(c); return true;
    case 0x99ebc0: fn_0099ebc0(c); return true;
    case 0x99ebd4: fn_0099ebd4(c); return true;
    case 0x99ebe0: fn_0099ebe0(c); return true;
    case 0x99ebe5: fn_0099ebe5(c); return true;
    case 0x99ebf0: fn_0099ebf0(c); return true;
    case 0x99ebf5: fn_0099ebf5(c); return true;
    case 0x99ec00: fn_0099ec00(c); return true;
    case 0x99ec05: fn_0099ec05(c); return true;
    case 0x99ec10: fn_0099ec10(c); return true;
    case 0x99ec15: fn_0099ec15(c); return true;
    case 0x99ec20: fn_0099ec20(c); return true;
    case 0x99ec25: fn_0099ec25(c); return true;
    case 0x99ec30: fn_0099ec30(c); return true;
    case 0x99ec35: fn_0099ec35(c); return true;
    case 0x99ec40: fn_0099ec40(c); return true;
    case 0x99ec45: fn_0099ec45(c); return true;
    case 0x99ec50: fn_0099ec50(c); return true;
    case 0x99ec55: fn_0099ec55(c); return true;
    case 0x99ec60: fn_0099ec60(c); return true;
    case 0x99ec65: fn_0099ec65(c); return true;
    case 0x99ec70: fn_0099ec70(c); return true;
    case 0x99ec75: fn_0099ec75(c); return true;
    case 0x99ec80: fn_0099ec80(c); return true;
    case 0x99ec85: fn_0099ec85(c); return true;
    case 0x99ec90: fn_0099ec90(c); return true;
    case 0x99ec95: fn_0099ec95(c); return true;
    case 0x99eca0: fn_0099eca0(c); return true;
    case 0x99eca5: fn_0099eca5(c); return true;
    case 0x99ecb0: fn_0099ecb0(c); return true;
    case 0x99ecb5: fn_0099ecb5(c); return true;
    case 0x99ecc0: fn_0099ecc0(c); return true;
    case 0x99ecc5: fn_0099ecc5(c); return true;
    case 0x99ecd0: fn_0099ecd0(c); return true;
    case 0x99ecd5: fn_0099ecd5(c); return true;
    case 0x99ece0: fn_0099ece0(c); return true;
    case 0x99ece5: fn_0099ece5(c); return true;
    case 0x99ecf0: fn_0099ecf0(c); return true;
    case 0x99ecf5: fn_0099ecf5(c); return true;
    case 0x99ed00: fn_0099ed00(c); return true;
    case 0x99ed05: fn_0099ed05(c); return true;
    case 0x99ed10: fn_0099ed10(c); return true;
    case 0x99ed15: fn_0099ed15(c); return true;
    case 0x99ed20: fn_0099ed20(c); return true;
    case 0x99ed25: fn_0099ed25(c); return true;
    case 0x99ed30: fn_0099ed30(c); return true;
    case 0x99ed40: fn_0099ed40(c); return true;
    case 0x99ed54: fn_0099ed54(c); return true;
    case 0x99ed60: fn_0099ed60(c); return true;
    case 0x99ed65: fn_0099ed65(c); return true;
    case 0x99ed70: fn_0099ed70(c); return true;
    case 0x99ed75: fn_0099ed75(c); return true;
    case 0x99ed80: fn_0099ed80(c); return true;
    case 0x99ed85: fn_0099ed85(c); return true;
    case 0x99ed90: fn_0099ed90(c); return true;
    case 0x99ed95: fn_0099ed95(c); return true;
    case 0x99eda0: fn_0099eda0(c); return true;
    case 0x99eda5: fn_0099eda5(c); return true;
    case 0x99edb0: fn_0099edb0(c); return true;
    case 0x99edb5: fn_0099edb5(c); return true;
    case 0x99edc0: fn_0099edc0(c); return true;
    case 0x99edc5: fn_0099edc5(c); return true;
    case 0x99edd0: fn_0099edd0(c); return true;
    case 0x99edd5: fn_0099edd5(c); return true;
    case 0x99ede0: fn_0099ede0(c); return true;
    case 0x99ede5: fn_0099ede5(c); return true;
    case 0x99edf0: fn_0099edf0(c); return true;
    case 0x99edf5: fn_0099edf5(c); return true;
    case 0x99ee00: fn_0099ee00(c); return true;
    case 0x99ee05: fn_0099ee05(c); return true;
    case 0x99ee10: fn_0099ee10(c); return true;
    case 0x99ee15: fn_0099ee15(c); return true;
    case 0x99ee20: fn_0099ee20(c); return true;
    case 0x99ee25: fn_0099ee25(c); return true;
    case 0x99ee30: fn_0099ee30(c); return true;
    case 0x99ee35: fn_0099ee35(c); return true;
    case 0x99ee40: fn_0099ee40(c); return true;
    case 0x99ee45: fn_0099ee45(c); return true;
    case 0x99ee50: fn_0099ee50(c); return true;
    case 0x99ee55: fn_0099ee55(c); return true;
    case 0x99ee60: fn_0099ee60(c); return true;
    case 0x99ee65: fn_0099ee65(c); return true;
    case 0x99ee70: fn_0099ee70(c); return true;
    case 0x99ee75: fn_0099ee75(c); return true;
    case 0x99ee80: fn_0099ee80(c); return true;
    case 0x99ee85: fn_0099ee85(c); return true;
    case 0x99ee90: fn_0099ee90(c); return true;
    case 0x99ee95: fn_0099ee95(c); return true;
    case 0x99eea0: fn_0099eea0(c); return true;
    case 0x99eea5: fn_0099eea5(c); return true;
    case 0x99eeb0: fn_0099eeb0(c); return true;
    case 0x99eec0: fn_0099eec0(c); return true;
    case 0x99eed4: fn_0099eed4(c); return true;
    case 0x99eee0: fn_0099eee0(c); return true;
    case 0x99eef4: fn_0099eef4(c); return true;
    case 0x99eefe: fn_0099eefe(c); return true;
    case 0x99ef00: fn_0099ef00(c); return true;
    case 0x99ef0a: fn_0099ef0a(c); return true;
    case 0x99ef10: fn_0099ef10(c); return true;
    case 0x99ef24: fn_0099ef24(c); return true;
    case 0x99ef30: fn_0099ef30(c); return true;
    case 0x99ef44: fn_0099ef44(c); return true;
    case 0x99ef50: fn_0099ef50(c); return true;
    case 0x99ef64: fn_0099ef64(c); return true;
    case 0x99ef70: fn_0099ef70(c); return true;
    case 0x99ef7a: fn_0099ef7a(c); return true;
    case 0x99ef80: fn_0099ef80(c); return true;
    case 0x99ef8b: fn_0099ef8b(c); return true;
    case 0x99ef95: fn_0099ef95(c); return true;
    case 0x99efa0: fn_0099efa0(c); return true;
    case 0x99efb4: fn_0099efb4(c); return true;
    case 0x99efc0: fn_0099efc0(c); return true;
    case 0x99efd4: fn_0099efd4(c); return true;
    case 0x99efe0: fn_0099efe0(c); return true;
    case 0x99efea: fn_0099efea(c); return true;
    case 0x99eff0: fn_0099eff0(c); return true;
    case 0x99f004: fn_0099f004(c); return true;
    case 0x99f00e: fn_0099f00e(c); return true;
    case 0x99f010: fn_0099f010(c); return true;
    case 0x99f024: fn_0099f024(c); return true;
    case 0x99f02e: fn_0099f02e(c); return true;
    case 0x99f030: fn_0099f030(c); return true;
    case 0x99f044: fn_0099f044(c); return true;
    case 0x99f04e: fn_0099f04e(c); return true;
    case 0x99f050: fn_0099f050(c); return true;
    case 0x99f064: fn_0099f064(c); return true;
    case 0x99f06e: fn_0099f06e(c); return true;
    case 0x99f070: fn_0099f070(c); return true;
    case 0x99f084: fn_0099f084(c); return true;
    case 0x99f08e: fn_0099f08e(c); return true;
    case 0x99f090: fn_0099f090(c); return true;
    case 0x99f0a4: fn_0099f0a4(c); return true;
    case 0x99f0ae: fn_0099f0ae(c); return true;
    case 0x99f0b0: fn_0099f0b0(c); return true;
    case 0x99f0c4: fn_0099f0c4(c); return true;
    case 0x99f0ce: fn_0099f0ce(c); return true;
    case 0x99f0d0: fn_0099f0d0(c); return true;
    case 0x99f0e4: fn_0099f0e4(c); return true;
    case 0x99f0ee: fn_0099f0ee(c); return true;
    case 0x99f0f0: fn_0099f0f0(c); return true;
    case 0x99f101: fn_0099f101(c); return true;
    case 0x99f10b: fn_0099f10b(c); return true;
    case 0x99f110: fn_0099f110(c); return true;
    case 0x99f121: fn_0099f121(c); return true;
    case 0x99f12b: fn_0099f12b(c); return true;
    case 0x99f130: fn_0099f130(c); return true;
    case 0x99f141: fn_0099f141(c); return true;
    case 0x99f14b: fn_0099f14b(c); return true;
    case 0x99f150: fn_0099f150(c); return true;
    case 0x99f161: fn_0099f161(c); return true;
    case 0x99f16b: fn_0099f16b(c); return true;
    case 0x99f170: fn_0099f170(c); return true;
    case 0x99f175: fn_0099f175(c); return true;
    case 0x99f180: fn_0099f180(c); return true;
    case 0x99f185: fn_0099f185(c); return true;
    case 0x99f190: fn_0099f190(c); return true;
    case 0x99f195: fn_0099f195(c); return true;
    case 0x99f1a0: fn_0099f1a0(c); return true;
    case 0x99f1a5: fn_0099f1a5(c); return true;
    case 0x99f1b0: fn_0099f1b0(c); return true;
    case 0x99f1b5: fn_0099f1b5(c); return true;
    case 0x99f1c0: fn_0099f1c0(c); return true;
    case 0x99f1c5: fn_0099f1c5(c); return true;
    case 0x99f1d0: fn_0099f1d0(c); return true;
    case 0x99f1d5: fn_0099f1d5(c); return true;
    case 0x99f1e0: fn_0099f1e0(c); return true;
    case 0x99f1e5: fn_0099f1e5(c); return true;
    case 0x99f1f0: fn_0099f1f0(c); return true;
    case 0x99f1f5: fn_0099f1f5(c); return true;
    case 0x99f200: fn_0099f200(c); return true;
    case 0x99f205: fn_0099f205(c); return true;
    case 0x99f210: fn_0099f210(c); return true;
    case 0x99f215: fn_0099f215(c); return true;
    case 0x99f220: fn_0099f220(c); return true;
    case 0x99f225: fn_0099f225(c); return true;
    case 0x99f230: fn_0099f230(c); return true;
    case 0x99f235: fn_0099f235(c); return true;
    case 0x99f240: fn_0099f240(c); return true;
    case 0x99f245: fn_0099f245(c); return true;
    case 0x99f250: fn_0099f250(c); return true;
    case 0x99f255: fn_0099f255(c); return true;
    case 0x99f260: fn_0099f260(c); return true;
    case 0x99f265: fn_0099f265(c); return true;
    case 0x99f270: fn_0099f270(c); return true;
    case 0x99f275: fn_0099f275(c); return true;
    case 0x99f280: fn_0099f280(c); return true;
    case 0x99f285: fn_0099f285(c); return true;
    case 0x99f290: fn_0099f290(c); return true;
    case 0x99f295: fn_0099f295(c); return true;
    case 0x99f2a0: fn_0099f2a0(c); return true;
    case 0x99f2a5: fn_0099f2a5(c); return true;
    case 0x99f2b0: fn_0099f2b0(c); return true;
    case 0x99f2b5: fn_0099f2b5(c); return true;
    case 0x99f2c0: fn_0099f2c0(c); return true;
    case 0x99f2d0: fn_0099f2d0(c); return true;
    case 0x99f2da: fn_0099f2da(c); return true;
    case 0x99f2e0: fn_0099f2e0(c); return true;
    case 0x99f2ea: fn_0099f2ea(c); return true;
    case 0x99f2f0: fn_0099f2f0(c); return true;
    case 0x99f2ff: fn_0099f2ff(c); return true;
    case 0x99f309: fn_0099f309(c); return true;
    case 0x99f310: fn_0099f310(c); return true;
    case 0x99f31a: fn_0099f31a(c); return true;
    case 0x99f324: fn_0099f324(c); return true;
    case 0x99f330: fn_0099f330(c); return true;
    case 0x99f33a: fn_0099f33a(c); return true;
    case 0x99f344: fn_0099f344(c); return true;
    case 0x99f350: fn_0099f350(c); return true;
    case 0x99f361: fn_0099f361(c); return true;
    case 0x99f36b: fn_0099f36b(c); return true;
    case 0x99f370: fn_0099f370(c); return true;
    case 0x99f375: fn_0099f375(c); return true;
    case 0x99f380: fn_0099f380(c); return true;
    case 0x99f385: fn_0099f385(c); return true;
    case 0x99f390: fn_0099f390(c); return true;
    case 0x99f395: fn_0099f395(c); return true;
    case 0x99f3a0: fn_0099f3a0(c); return true;
    case 0x99f3a5: fn_0099f3a5(c); return true;
    case 0x99f3b0: fn_0099f3b0(c); return true;
    case 0x99f3b5: fn_0099f3b5(c); return true;
    case 0x99f3c0: fn_0099f3c0(c); return true;
    case 0x99f3c5: fn_0099f3c5(c); return true;
    case 0x99f3d0: fn_0099f3d0(c); return true;
    case 0x99f3d5: fn_0099f3d5(c); return true;
    case 0x99f3e0: fn_0099f3e0(c); return true;
    case 0x99f3e5: fn_0099f3e5(c); return true;
    case 0x99f3f0: fn_0099f3f0(c); return true;
    case 0x99f3f5: fn_0099f3f5(c); return true;
    case 0x99f400: fn_0099f400(c); return true;
    case 0x99f405: fn_0099f405(c); return true;
    case 0x99f410: fn_0099f410(c); return true;
    case 0x99f415: fn_0099f415(c); return true;
    case 0x99f420: fn_0099f420(c); return true;
    case 0x99f425: fn_0099f425(c); return true;
    case 0x99f430: fn_0099f430(c); return true;
    case 0x99f435: fn_0099f435(c); return true;
    case 0x99f440: fn_0099f440(c); return true;
    case 0x99f445: fn_0099f445(c); return true;
    case 0x99f450: fn_0099f450(c); return true;
    case 0x99f455: fn_0099f455(c); return true;
    case 0x99f460: fn_0099f460(c); return true;
    case 0x99f465: fn_0099f465(c); return true;
    case 0x99f470: fn_0099f470(c); return true;
    case 0x99f475: fn_0099f475(c); return true;
    case 0x99f480: fn_0099f480(c); return true;
    case 0x99f485: fn_0099f485(c); return true;
    case 0x99f490: fn_0099f490(c); return true;
    case 0x99f495: fn_0099f495(c); return true;
    case 0x99f4a0: fn_0099f4a0(c); return true;
    case 0x99f4a5: fn_0099f4a5(c); return true;
    case 0x99f4b0: fn_0099f4b0(c); return true;
    case 0x99f4b5: fn_0099f4b5(c); return true;
    case 0x99f4c0: fn_0099f4c0(c); return true;
    case 0x99f4d0: fn_0099f4d0(c); return true;
    case 0x99f4e1: fn_0099f4e1(c); return true;
    case 0x99f4eb: fn_0099f4eb(c); return true;
    case 0x99f4f0: fn_0099f4f0(c); return true;
    case 0x99f501: fn_0099f501(c); return true;
    case 0x99f50b: fn_0099f50b(c); return true;
    case 0x99f510: fn_0099f510(c); return true;
    case 0x99f521: fn_0099f521(c); return true;
    case 0x99f52b: fn_0099f52b(c); return true;
    case 0x99f530: fn_0099f530(c); return true;
    case 0x99f544: fn_0099f544(c); return true;
    case 0x99f54e: fn_0099f54e(c); return true;
    case 0x99f550: fn_0099f550(c); return true;
    case 0x99f564: fn_0099f564(c); return true;
    case 0x99f56e: fn_0099f56e(c); return true;
    case 0x99f570: fn_0099f570(c); return true;
    case 0x99f584: fn_0099f584(c); return true;
    case 0x99f58e: fn_0099f58e(c); return true;
    case 0x99f590: fn_0099f590(c); return true;
    case 0x99f5a4: fn_0099f5a4(c); return true;
    case 0x99f5ae: fn_0099f5ae(c); return true;
    case 0x99f5b0: fn_0099f5b0(c); return true;
    case 0x99f5c4: fn_0099f5c4(c); return true;
    case 0x99f5ce: fn_0099f5ce(c); return true;
    case 0x99f5d0: fn_0099f5d0(c); return true;
    case 0x99f5e4: fn_0099f5e4(c); return true;
    case 0x99f5ee: fn_0099f5ee(c); return true;
    case 0x99f5f0: fn_0099f5f0(c); return true;
    case 0x99f604: fn_0099f604(c); return true;
    case 0x99f60e: fn_0099f60e(c); return true;
    case 0x99f610: fn_0099f610(c); return true;
    case 0x99f624: fn_0099f624(c); return true;
    case 0x99f62e: fn_0099f62e(c); return true;
    case 0x99f630: fn_0099f630(c); return true;
    case 0x99f641: fn_0099f641(c); return true;
    case 0x99f64b: fn_0099f64b(c); return true;
    case 0x99f650: fn_0099f650(c); return true;
    case 0x99f661: fn_0099f661(c); return true;
    case 0x99f66b: fn_0099f66b(c); return true;
    case 0x99f670: fn_0099f670(c); return true;
    case 0x99f684: fn_0099f684(c); return true;
    case 0x99f68e: fn_0099f68e(c); return true;
    case 0x99f690: fn_0099f690(c); return true;
    case 0x99f6a4: fn_0099f6a4(c); return true;
    case 0x99f6ae: fn_0099f6ae(c); return true;
    case 0x99f6b0: fn_0099f6b0(c); return true;
    case 0x99f6c4: fn_0099f6c4(c); return true;
    case 0x99f6ce: fn_0099f6ce(c); return true;
    case 0x99f6d0: fn_0099f6d0(c); return true;
    case 0x99f6e1: fn_0099f6e1(c); return true;
    case 0x99f6eb: fn_0099f6eb(c); return true;
    case 0x99f6f0: fn_0099f6f0(c); return true;
    case 0x99f704: fn_0099f704(c); return true;
    case 0x99f70e: fn_0099f70e(c); return true;
    case 0x99f710: fn_0099f710(c); return true;
    case 0x99f724: fn_0099f724(c); return true;
    case 0x99f72e: fn_0099f72e(c); return true;
    case 0x99f730: fn_0099f730(c); return true;
    case 0x99f741: fn_0099f741(c); return true;
    case 0x99f74b: fn_0099f74b(c); return true;
    case 0x99f750: fn_0099f750(c); return true;
    case 0x99f761: fn_0099f761(c); return true;
    case 0x99f76b: fn_0099f76b(c); return true;
    case 0x99f770: fn_0099f770(c); return true;
    case 0x99f781: fn_0099f781(c); return true;
    case 0x99f78b: fn_0099f78b(c); return true;
    case 0x99f790: fn_0099f790(c); return true;
    case 0x99f7a1: fn_0099f7a1(c); return true;
    case 0x99f7ab: fn_0099f7ab(c); return true;
    case 0x99f7b0: fn_0099f7b0(c); return true;
    case 0x99f7c1: fn_0099f7c1(c); return true;
    case 0x99f7cb: fn_0099f7cb(c); return true;
    case 0x99f7d0: fn_0099f7d0(c); return true;
    case 0x99f7e4: fn_0099f7e4(c); return true;
    case 0x99f7ee: fn_0099f7ee(c); return true;
    case 0x99f7f0: fn_0099f7f0(c); return true;
    case 0x99f804: fn_0099f804(c); return true;
    case 0x99f80e: fn_0099f80e(c); return true;
    case 0x99f810: fn_0099f810(c); return true;
    case 0x99f824: fn_0099f824(c); return true;
    case 0x99f82e: fn_0099f82e(c); return true;
    case 0x99f830: fn_0099f830(c); return true;
    case 0x99f844: fn_0099f844(c); return true;
    case 0x99f84e: fn_0099f84e(c); return true;
    case 0x99f850: fn_0099f850(c); return true;
    case 0x99f864: fn_0099f864(c); return true;
    case 0x99f86e: fn_0099f86e(c); return true;
    case 0x99f870: fn_0099f870(c); return true;
    case 0x99f884: fn_0099f884(c); return true;
    case 0x99f88e: fn_0099f88e(c); return true;
    case 0x99f890: fn_0099f890(c); return true;
    case 0x99f8a4: fn_0099f8a4(c); return true;
    case 0x99f8ae: fn_0099f8ae(c); return true;
    case 0x99f8b0: fn_0099f8b0(c); return true;
    case 0x99f8c4: fn_0099f8c4(c); return true;
    case 0x99f8ce: fn_0099f8ce(c); return true;
    case 0x99f8d0: fn_0099f8d0(c); return true;
    case 0x99f8e4: fn_0099f8e4(c); return true;
    case 0x99f8ee: fn_0099f8ee(c); return true;
    case 0x99f8f0: fn_0099f8f0(c); return true;
    case 0x99f901: fn_0099f901(c); return true;
    case 0x99f90b: fn_0099f90b(c); return true;
    case 0x99f910: fn_0099f910(c); return true;
    case 0x99f924: fn_0099f924(c); return true;
    case 0x99f92e: fn_0099f92e(c); return true;
    case 0x99f930: fn_0099f930(c); return true;
    case 0x99f944: fn_0099f944(c); return true;
    case 0x99f94e: fn_0099f94e(c); return true;
    case 0x99f950: fn_0099f950(c); return true;
    case 0x99f964: fn_0099f964(c); return true;
    case 0x99f96e: fn_0099f96e(c); return true;
    case 0x99f970: fn_0099f970(c); return true;
    case 0x99f984: fn_0099f984(c); return true;
    case 0x99f98e: fn_0099f98e(c); return true;
    case 0x99f990: fn_0099f990(c); return true;
    case 0x99f9a4: fn_0099f9a4(c); return true;
    case 0x99f9ae: fn_0099f9ae(c); return true;
    case 0x99f9b0: fn_0099f9b0(c); return true;
    case 0x99f9c4: fn_0099f9c4(c); return true;
    case 0x99f9ce: fn_0099f9ce(c); return true;
    case 0x99f9d0: fn_0099f9d0(c); return true;
    case 0x99f9e4: fn_0099f9e4(c); return true;
    case 0x99f9ee: fn_0099f9ee(c); return true;
    case 0x99f9f0: fn_0099f9f0(c); return true;
    case 0x99fa04: fn_0099fa04(c); return true;
    case 0x99fa0e: fn_0099fa0e(c); return true;
    case 0x99fa10: fn_0099fa10(c); return true;
    case 0x99fa24: fn_0099fa24(c); return true;
    case 0x99fa2e: fn_0099fa2e(c); return true;
    case 0x99fa30: fn_0099fa30(c); return true;
    case 0x99fa41: fn_0099fa41(c); return true;
    case 0x99fa4b: fn_0099fa4b(c); return true;
    case 0x99fa50: fn_0099fa50(c); return true;
    case 0x99fa64: fn_0099fa64(c); return true;
    case 0x99fa6e: fn_0099fa6e(c); return true;
    case 0x99fa70: fn_0099fa70(c); return true;
    case 0x99fa84: fn_0099fa84(c); return true;
    case 0x99fa8e: fn_0099fa8e(c); return true;
    case 0x99fa90: fn_0099fa90(c); return true;
    case 0x99faa4: fn_0099faa4(c); return true;
    case 0x99faae: fn_0099faae(c); return true;
    case 0x99fab0: fn_0099fab0(c); return true;
    case 0x99fac1: fn_0099fac1(c); return true;
    case 0x99facb: fn_0099facb(c); return true;
    case 0x99fad0: fn_0099fad0(c); return true;
    case 0x99fae4: fn_0099fae4(c); return true;
    case 0x99faee: fn_0099faee(c); return true;
    case 0x99faf0: fn_0099faf0(c); return true;
    case 0x99fb04: fn_0099fb04(c); return true;
    case 0x99fb0e: fn_0099fb0e(c); return true;
    case 0x99fb10: fn_0099fb10(c); return true;
    case 0x99fb24: fn_0099fb24(c); return true;
    case 0x99fb2e: fn_0099fb2e(c); return true;
    case 0x99fb30: fn_0099fb30(c); return true;
    case 0x99fb44: fn_0099fb44(c); return true;
    case 0x99fb4e: fn_0099fb4e(c); return true;
    case 0x99fb50: fn_0099fb50(c); return true;
    case 0x99fb64: fn_0099fb64(c); return true;
    case 0x99fb6e: fn_0099fb6e(c); return true;
    case 0x99fb70: fn_0099fb70(c); return true;
    case 0x99fb84: fn_0099fb84(c); return true;
    case 0x99fb8e: fn_0099fb8e(c); return true;
    case 0x99fb90: fn_0099fb90(c); return true;
    case 0x99fba1: fn_0099fba1(c); return true;
    case 0x99fbab: fn_0099fbab(c); return true;
    case 0x99fbb0: fn_0099fbb0(c); return true;
    case 0x99fbc1: fn_0099fbc1(c); return true;
    case 0x99fbcb: fn_0099fbcb(c); return true;
    case 0x99fbd0: fn_0099fbd0(c); return true;
    case 0x99fbe1: fn_0099fbe1(c); return true;
    case 0x99fbeb: fn_0099fbeb(c); return true;
    case 0x99fbf0: fn_0099fbf0(c); return true;
    case 0x99fc01: fn_0099fc01(c); return true;
    case 0x99fc0b: fn_0099fc0b(c); return true;
    case 0x99fc10: fn_0099fc10(c); return true;
    case 0x99fc21: fn_0099fc21(c); return true;
    case 0x99fc2b: fn_0099fc2b(c); return true;
    case 0x99fc30: fn_0099fc30(c); return true;
    case 0x99fc41: fn_0099fc41(c); return true;
    case 0x99fc4b: fn_0099fc4b(c); return true;
    case 0x99fc50: fn_0099fc50(c); return true;
    case 0x99fc61: fn_0099fc61(c); return true;
    case 0x99fc6b: fn_0099fc6b(c); return true;
    case 0x99fc70: fn_0099fc70(c); return true;
    case 0x99fc81: fn_0099fc81(c); return true;
    case 0x99fc8b: fn_0099fc8b(c); return true;
    case 0x99fc90: fn_0099fc90(c); return true;
    case 0x99fca4: fn_0099fca4(c); return true;
    case 0x99fcae: fn_0099fcae(c); return true;
    case 0x99fcb0: fn_0099fcb0(c); return true;
    case 0x99fcba: fn_0099fcba(c); return true;
    case 0x99fcc4: fn_0099fcc4(c); return true;
    case 0x99fcd0: fn_0099fcd0(c); return true;
    case 0x99fcd5: fn_0099fcd5(c); return true;
    case 0x99fce0: fn_0099fce0(c); return true;
    case 0x99fce5: fn_0099fce5(c); return true;
    case 0x99fcf0: fn_0099fcf0(c); return true;
    case 0x99fcf5: fn_0099fcf5(c); return true;
    case 0x99fd00: fn_0099fd00(c); return true;
    case 0x99fd05: fn_0099fd05(c); return true;
    case 0x99fd10: fn_0099fd10(c); return true;
    case 0x99fd15: fn_0099fd15(c); return true;
    case 0x99fd20: fn_0099fd20(c); return true;
    case 0x99fd25: fn_0099fd25(c); return true;
    case 0x99fd30: fn_0099fd30(c); return true;
    case 0x99fd35: fn_0099fd35(c); return true;
    case 0x99fd40: fn_0099fd40(c); return true;
    case 0x99fd45: fn_0099fd45(c); return true;
    case 0x99fd50: fn_0099fd50(c); return true;
    case 0x99fd55: fn_0099fd55(c); return true;
    case 0x99fd60: fn_0099fd60(c); return true;
    case 0x99fd65: fn_0099fd65(c); return true;
    case 0x99fd70: fn_0099fd70(c); return true;
    case 0x99fd75: fn_0099fd75(c); return true;
    case 0x99fd80: fn_0099fd80(c); return true;
    case 0x99fd85: fn_0099fd85(c); return true;
    case 0x99fd90: fn_0099fd90(c); return true;
    case 0x99fd95: fn_0099fd95(c); return true;
    case 0x99fda0: fn_0099fda0(c); return true;
    case 0x99fda5: fn_0099fda5(c); return true;
    case 0x99fdb0: fn_0099fdb0(c); return true;
    case 0x99fdb5: fn_0099fdb5(c); return true;
    case 0x99fdc0: fn_0099fdc0(c); return true;
    case 0x99fdc5: fn_0099fdc5(c); return true;
    case 0x99fdd0: fn_0099fdd0(c); return true;
    case 0x99fdd5: fn_0099fdd5(c); return true;
    case 0x99fde0: fn_0099fde0(c); return true;
    case 0x99fde5: fn_0099fde5(c); return true;
    case 0x99fdf0: fn_0099fdf0(c); return true;
    case 0x99fdf5: fn_0099fdf5(c); return true;
    case 0x99fe00: fn_0099fe00(c); return true;
    case 0x99fe05: fn_0099fe05(c); return true;
    case 0x99fe10: fn_0099fe10(c); return true;
    case 0x99fe15: fn_0099fe15(c); return true;
    case 0x99fe20: fn_0099fe20(c); return true;
    case 0x99fe30: fn_0099fe30(c); return true;
    case 0x99fe35: fn_0099fe35(c); return true;
    case 0x99fe40: fn_0099fe40(c); return true;
    case 0x99fe45: fn_0099fe45(c); return true;
    case 0x99fe50: fn_0099fe50(c); return true;
    case 0x99fe55: fn_0099fe55(c); return true;
    case 0x99fe60: fn_0099fe60(c); return true;
    case 0x99fe65: fn_0099fe65(c); return true;
    case 0x99fe70: fn_0099fe70(c); return true;
    case 0x99fe75: fn_0099fe75(c); return true;
    case 0x99fe80: fn_0099fe80(c); return true;
    case 0x99fe85: fn_0099fe85(c); return true;
    case 0x99fe90: fn_0099fe90(c); return true;
    case 0x99fe95: fn_0099fe95(c); return true;
    case 0x99fea0: fn_0099fea0(c); return true;
    case 0x99fea5: fn_0099fea5(c); return true;
    case 0x99feb0: fn_0099feb0(c); return true;
    case 0x99feb5: fn_0099feb5(c); return true;
    case 0x99fec0: fn_0099fec0(c); return true;
    case 0x99fec5: fn_0099fec5(c); return true;
    case 0x99fed0: fn_0099fed0(c); return true;
    case 0x99fed5: fn_0099fed5(c); return true;
    case 0x99fee0: fn_0099fee0(c); return true;
    case 0x99fee5: fn_0099fee5(c); return true;
    case 0x99fef0: fn_0099fef0(c); return true;
    case 0x99fef5: fn_0099fef5(c); return true;
    case 0x99ff00: fn_0099ff00(c); return true;
    case 0x99ff05: fn_0099ff05(c); return true;
    case 0x99ff10: fn_0099ff10(c); return true;
    case 0x99ff15: fn_0099ff15(c); return true;
    case 0x99ff20: fn_0099ff20(c); return true;
    case 0x99ff25: fn_0099ff25(c); return true;
    case 0x99ff30: fn_0099ff30(c); return true;
    case 0x99ff35: fn_0099ff35(c); return true;
    case 0x99ff40: fn_0099ff40(c); return true;
    case 0x99ff45: fn_0099ff45(c); return true;
    case 0x99ff50: fn_0099ff50(c); return true;
    case 0x99ff55: fn_0099ff55(c); return true;
    case 0x99ff60: fn_0099ff60(c); return true;
    case 0x99ff65: fn_0099ff65(c); return true;
    case 0x99ff70: fn_0099ff70(c); return true;
    case 0x99ff75: fn_0099ff75(c); return true;
    case 0x99ff80: fn_0099ff80(c); return true;
    case 0x99ff90: fn_0099ff90(c); return true;
    case 0x99ffa4: fn_0099ffa4(c); return true;
    case 0x99ffae: fn_0099ffae(c); return true;
    case 0x99ffb0: fn_0099ffb0(c); return true;
    case 0x99ffc4: fn_0099ffc4(c); return true;
    case 0x99ffce: fn_0099ffce(c); return true;
    case 0x99ffd0: fn_0099ffd0(c); return true;
    case 0x99ffd5: fn_0099ffd5(c); return true;
    case 0x99ffe0: fn_0099ffe0(c); return true;
    case 0x99ffe5: fn_0099ffe5(c); return true;
    case 0x99fff0: fn_0099fff0(c); return true;
    case 0x99fff5: fn_0099fff5(c); return true;
    default: return false;
    }
}
