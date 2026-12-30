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
__attribute__((noinline)) void fn_009c8b05(X86 *RECOMP_CTX c) {
    wr32(0xae7558u, (uint32_t)(c->r[0]));  /* 009c8b05 MOV dword ptr [0xae7558],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b0a RET */
}
__attribute__((noinline)) void fn_009c8b10(X86 *RECOMP_CTX c) {
    {   /* 009c8b10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c8b10u; recomp_jump(c, 0x9c8b15u); return;
}
__attribute__((noinline)) void fn_009c8b15(X86 *RECOMP_CTX c) {
    wr32(0xae7560u, (uint32_t)(c->r[0]));  /* 009c8b15 MOV dword ptr [0xae7560],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b1a RET */
}
__attribute__((noinline)) void fn_009c8b20(X86 *RECOMP_CTX c) {
    {   /* 009c8b20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c8b20u; recomp_jump(c, 0x9c8b25u); return;
}
__attribute__((noinline)) void fn_009c8b25(X86 *RECOMP_CTX c) {
    wr32(0xae75a0u, (uint32_t)(c->r[0]));  /* 009c8b25 MOV dword ptr [0xae75a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b2a RET */
}
__attribute__((noinline)) void fn_009c8b30(X86 *RECOMP_CTX c) {
    {   /* 009c8b30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c8b30u; recomp_jump(c, 0x9c8b35u); return;
}
__attribute__((noinline)) void fn_009c8b35(X86 *RECOMP_CTX c) {
    wr32(0xae7588u, (uint32_t)(c->r[0]));  /* 009c8b35 MOV dword ptr [0xae7588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b3a RET */
}
__attribute__((noinline)) void fn_009c8b40(X86 *RECOMP_CTX c) {
    {   /* 009c8b40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c8b40u; recomp_jump(c, 0x9c8b45u); return;
}
__attribute__((noinline)) void fn_009c8b45(X86 *RECOMP_CTX c) {
    wr32(0xae755cu, (uint32_t)(c->r[0]));  /* 009c8b45 MOV dword ptr [0xae755c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b4a RET */
}
__attribute__((noinline)) void fn_009c8b50(X86 *RECOMP_CTX c) {
    {   /* 009c8b50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c8b50u; recomp_jump(c, 0x9c8b55u); return;
}
__attribute__((noinline)) void fn_009c8b55(X86 *RECOMP_CTX c) {
    wr32(0xae7598u, (uint32_t)(c->r[0]));  /* 009c8b55 MOV dword ptr [0xae7598],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b5a RET */
}
__attribute__((noinline)) void fn_009c8b60(X86 *RECOMP_CTX c) {
    {   /* 009c8b60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8b60u; recomp_jump(c, 0x9c8b65u); return;
}
__attribute__((noinline)) void fn_009c8b65(X86 *RECOMP_CTX c) {
    wr32(0xae7554u, (uint32_t)(c->r[0]));  /* 009c8b65 MOV dword ptr [0xae7554],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b6a RET */
}
__attribute__((noinline)) void fn_009c8b70(X86 *RECOMP_CTX c) {
    {   /* 009c8b70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8b70u; recomp_jump(c, 0x9c8b75u); return;
}
__attribute__((noinline)) void fn_009c8b75(X86 *RECOMP_CTX c) {
    wr32(0xae7570u, (uint32_t)(c->r[0]));  /* 009c8b75 MOV dword ptr [0xae7570],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b7a RET */
}
__attribute__((noinline)) void fn_009c8b80(X86 *RECOMP_CTX c) {
    {   /* 009c8b80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8b80u; recomp_jump(c, 0x9c8b85u); return;
}
__attribute__((noinline)) void fn_009c8b85(X86 *RECOMP_CTX c) {
    wr32(0xae7580u, (uint32_t)(c->r[0]));  /* 009c8b85 MOV dword ptr [0xae7580],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b8a RET */
}
__attribute__((noinline)) void fn_009c8b90(X86 *RECOMP_CTX c) {
    {   /* 009c8b90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c8b90u; recomp_jump(c, 0x9c8b95u); return;
}
__attribute__((noinline)) void fn_009c8b95(X86 *RECOMP_CTX c) {
    wr32(0xae757cu, (uint32_t)(c->r[0]));  /* 009c8b95 MOV dword ptr [0xae757c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8b9a RET */
}
__attribute__((noinline)) void fn_009c8ba0(X86 *RECOMP_CTX c) {
    {   /* 009c8ba0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ba5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c8ba0u; recomp_jump(c, 0x9c8ba5u); return;
}
__attribute__((noinline)) void fn_009c8ba5(X86 *RECOMP_CTX c) {
    wr32(0xae7584u, (uint32_t)(c->r[0]));  /* 009c8ba5 MOV dword ptr [0xae7584],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8baa RET */
}
__attribute__((noinline)) void fn_009c8bb0(X86 *RECOMP_CTX c) {
    {   /* 009c8bb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8bb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c8bb0u; recomp_jump(c, 0x9c8bb5u); return;
}
__attribute__((noinline)) void fn_009c8bb5(X86 *RECOMP_CTX c) {
    wr32(0xae7578u, (uint32_t)(c->r[0]));  /* 009c8bb5 MOV dword ptr [0xae7578],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8bba RET */
}
__attribute__((noinline)) void fn_009c8bc0(X86 *RECOMP_CTX c) {
    {   /* 009c8bc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8bc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c8bc0u; recomp_jump(c, 0x9c8bc5u); return;
}
__attribute__((noinline)) void fn_009c8bc5(X86 *RECOMP_CTX c) {
    wr32(0xae7564u, (uint32_t)(c->r[0]));  /* 009c8bc5 MOV dword ptr [0xae7564],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8bca RET */
}
__attribute__((noinline)) void fn_009c8bd0(X86 *RECOMP_CTX c) {
    {   /* 009c8bd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8bd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c8bd0u; recomp_jump(c, 0x9c8bd5u); return;
}
__attribute__((noinline)) void fn_009c8bd5(X86 *RECOMP_CTX c) {
    wr32(0xae758cu, (uint32_t)(c->r[0]));  /* 009c8bd5 MOV dword ptr [0xae758c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8bda RET */
}
__attribute__((noinline)) void fn_009c8be0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7594u;  /* 009c8be0 MOV ECX,0xae7594 */
    c->eip = 0x9c8be5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c8be5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c8bf0(X86 *RECOMP_CTX c) {
    {   /* 009c8bf0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8bf5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c8bf0u; recomp_jump(c, 0x9c8bf5u); return;
}
__attribute__((noinline)) void fn_009c8bf5(X86 *RECOMP_CTX c) {
    wr32(0xae75d8u, (uint32_t)(c->r[0]));  /* 009c8bf5 MOV dword ptr [0xae75d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8bfa RET */
}
__attribute__((noinline)) void fn_009c8c00(X86 *RECOMP_CTX c) {
    {   /* 009c8c00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c8c00u; recomp_jump(c, 0x9c8c05u); return;
}
__attribute__((noinline)) void fn_009c8c05(X86 *RECOMP_CTX c) {
    wr32(0xae75bcu, (uint32_t)(c->r[0]));  /* 009c8c05 MOV dword ptr [0xae75bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c0a RET */
}
__attribute__((noinline)) void fn_009c8c10(X86 *RECOMP_CTX c) {
    {   /* 009c8c10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c8c10u; recomp_jump(c, 0x9c8c15u); return;
}
__attribute__((noinline)) void fn_009c8c15(X86 *RECOMP_CTX c) {
    wr32(0xae75d4u, (uint32_t)(c->r[0]));  /* 009c8c15 MOV dword ptr [0xae75d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c1a RET */
}
__attribute__((noinline)) void fn_009c8c20(X86 *RECOMP_CTX c) {
    {   /* 009c8c20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c8c20u; recomp_jump(c, 0x9c8c25u); return;
}
__attribute__((noinline)) void fn_009c8c25(X86 *RECOMP_CTX c) {
    wr32(0xae75fcu, (uint32_t)(c->r[0]));  /* 009c8c25 MOV dword ptr [0xae75fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c2a RET */
}
__attribute__((noinline)) void fn_009c8c30(X86 *RECOMP_CTX c) {
    {   /* 009c8c30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c8c30u; recomp_jump(c, 0x9c8c35u); return;
}
__attribute__((noinline)) void fn_009c8c35(X86 *RECOMP_CTX c) {
    wr32(0xae75e0u, (uint32_t)(c->r[0]));  /* 009c8c35 MOV dword ptr [0xae75e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c3a RET */
}
__attribute__((noinline)) void fn_009c8c40(X86 *RECOMP_CTX c) {
    {   /* 009c8c40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c8c40u; recomp_jump(c, 0x9c8c45u); return;
}
__attribute__((noinline)) void fn_009c8c45(X86 *RECOMP_CTX c) {
    wr32(0xae75b8u, (uint32_t)(c->r[0]));  /* 009c8c45 MOV dword ptr [0xae75b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c4a RET */
}
__attribute__((noinline)) void fn_009c8c50(X86 *RECOMP_CTX c) {
    {   /* 009c8c50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c8c50u; recomp_jump(c, 0x9c8c55u); return;
}
__attribute__((noinline)) void fn_009c8c55(X86 *RECOMP_CTX c) {
    wr32(0xae7608u, (uint32_t)(c->r[0]));  /* 009c8c55 MOV dword ptr [0xae7608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c5a RET */
}
__attribute__((noinline)) void fn_009c8c60(X86 *RECOMP_CTX c) {
    {   /* 009c8c60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c8c60u; recomp_jump(c, 0x9c8c65u); return;
}
__attribute__((noinline)) void fn_009c8c65(X86 *RECOMP_CTX c) {
    wr32(0xae75c4u, (uint32_t)(c->r[0]));  /* 009c8c65 MOV dword ptr [0xae75c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c6a RET */
}
__attribute__((noinline)) void fn_009c8c70(X86 *RECOMP_CTX c) {
    {   /* 009c8c70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c8c70u; recomp_jump(c, 0x9c8c75u); return;
}
__attribute__((noinline)) void fn_009c8c75(X86 *RECOMP_CTX c) {
    wr32(0xae75ccu, (uint32_t)(c->r[0]));  /* 009c8c75 MOV dword ptr [0xae75cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c7a RET */
}
__attribute__((noinline)) void fn_009c8c80(X86 *RECOMP_CTX c) {
    {   /* 009c8c80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c8c80u; recomp_jump(c, 0x9c8c85u); return;
}
__attribute__((noinline)) void fn_009c8c85(X86 *RECOMP_CTX c) {
    wr32(0xae760cu, (uint32_t)(c->r[0]));  /* 009c8c85 MOV dword ptr [0xae760c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c8a RET */
}
__attribute__((noinline)) void fn_009c8c90(X86 *RECOMP_CTX c) {
    {   /* 009c8c90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8c95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c8c90u; recomp_jump(c, 0x9c8c95u); return;
}
__attribute__((noinline)) void fn_009c8c95(X86 *RECOMP_CTX c) {
    wr32(0xae75f4u, (uint32_t)(c->r[0]));  /* 009c8c95 MOV dword ptr [0xae75f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8c9a RET */
}
__attribute__((noinline)) void fn_009c8ca0(X86 *RECOMP_CTX c) {
    {   /* 009c8ca0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ca5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c8ca0u; recomp_jump(c, 0x9c8ca5u); return;
}
__attribute__((noinline)) void fn_009c8ca5(X86 *RECOMP_CTX c) {
    wr32(0xae75c8u, (uint32_t)(c->r[0]));  /* 009c8ca5 MOV dword ptr [0xae75c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8caa RET */
}
__attribute__((noinline)) void fn_009c8cb0(X86 *RECOMP_CTX c) {
    {   /* 009c8cb0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8cb5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c8cb0u; recomp_jump(c, 0x9c8cb5u); return;
}
__attribute__((noinline)) void fn_009c8cb5(X86 *RECOMP_CTX c) {
    wr32(0xae7604u, (uint32_t)(c->r[0]));  /* 009c8cb5 MOV dword ptr [0xae7604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8cba RET */
}
__attribute__((noinline)) void fn_009c8cc0(X86 *RECOMP_CTX c) {
    {   /* 009c8cc0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8cc5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8cc0u; recomp_jump(c, 0x9c8cc5u); return;
}
__attribute__((noinline)) void fn_009c8cc5(X86 *RECOMP_CTX c) {
    wr32(0xae75c0u, (uint32_t)(c->r[0]));  /* 009c8cc5 MOV dword ptr [0xae75c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8cca RET */
}
__attribute__((noinline)) void fn_009c8cd0(X86 *RECOMP_CTX c) {
    {   /* 009c8cd0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8cd5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8cd0u; recomp_jump(c, 0x9c8cd5u); return;
}
__attribute__((noinline)) void fn_009c8cd5(X86 *RECOMP_CTX c) {
    wr32(0xae75dcu, (uint32_t)(c->r[0]));  /* 009c8cd5 MOV dword ptr [0xae75dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8cda RET */
}
__attribute__((noinline)) void fn_009c8ce0(X86 *RECOMP_CTX c) {
    {   /* 009c8ce0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ce5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8ce0u; recomp_jump(c, 0x9c8ce5u); return;
}
__attribute__((noinline)) void fn_009c8ce5(X86 *RECOMP_CTX c) {
    wr32(0xae75ecu, (uint32_t)(c->r[0]));  /* 009c8ce5 MOV dword ptr [0xae75ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8cea RET */
}
__attribute__((noinline)) void fn_009c8cf0(X86 *RECOMP_CTX c) {
    {   /* 009c8cf0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8cf5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c8cf0u; recomp_jump(c, 0x9c8cf5u); return;
}
__attribute__((noinline)) void fn_009c8cf5(X86 *RECOMP_CTX c) {
    wr32(0xae75e8u, (uint32_t)(c->r[0]));  /* 009c8cf5 MOV dword ptr [0xae75e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8cfa RET */
}
__attribute__((noinline)) void fn_009c8d00(X86 *RECOMP_CTX c) {
    {   /* 009c8d00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8d05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c8d00u; recomp_jump(c, 0x9c8d05u); return;
}
__attribute__((noinline)) void fn_009c8d05(X86 *RECOMP_CTX c) {
    wr32(0xae75f0u, (uint32_t)(c->r[0]));  /* 009c8d05 MOV dword ptr [0xae75f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8d0a RET */
}
__attribute__((noinline)) void fn_009c8d10(X86 *RECOMP_CTX c) {
    {   /* 009c8d10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8d15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c8d10u; recomp_jump(c, 0x9c8d15u); return;
}
__attribute__((noinline)) void fn_009c8d15(X86 *RECOMP_CTX c) {
    wr32(0xae75e4u, (uint32_t)(c->r[0]));  /* 009c8d15 MOV dword ptr [0xae75e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8d1a RET */
}
__attribute__((noinline)) void fn_009c8d20(X86 *RECOMP_CTX c) {
    {   /* 009c8d20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8d25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c8d20u; recomp_jump(c, 0x9c8d25u); return;
}
__attribute__((noinline)) void fn_009c8d25(X86 *RECOMP_CTX c) {
    wr32(0xae75d0u, (uint32_t)(c->r[0]));  /* 009c8d25 MOV dword ptr [0xae75d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8d2a RET */
}
__attribute__((noinline)) void fn_009c8d30(X86 *RECOMP_CTX c) {
    {   /* 009c8d30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8d35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c8d30u; recomp_jump(c, 0x9c8d35u); return;
}
__attribute__((noinline)) void fn_009c8d35(X86 *RECOMP_CTX c) {
    wr32(0xae75f8u, (uint32_t)(c->r[0]));  /* 009c8d35 MOV dword ptr [0xae75f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8d3a RET */
}
__attribute__((noinline)) void fn_009c8d40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7600u;  /* 009c8d40 MOV ECX,0xae7600 */
    c->eip = 0x9c8d45u; recomp_jump(c, 0x6f0c20u); return;  /* 009c8d45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c8d50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf820u);  /* 009c8d50 MOV EAX,dword ptr [0xacf820] */
    c->r[1] = rd32(0xacf824u);  /* 009c8d55 MOV ECX,dword ptr [0xacf824] */
    c->r[2] = rd32(0xacf828u);  /* 009c8d5b MOV EDX,dword ptr [0xacf828] */
    wr32(0xae75a8u, (uint32_t)(c->r[0]));  /* 009c8d61 MOV dword ptr [0xae75a8],EAX */
    c->r[0] = rd32(0xacf82cu);  /* 009c8d66 MOV EAX,dword ptr [0xacf82c] */
    wr32(0xae75acu, (uint32_t)(c->r[1]));  /* 009c8d6b MOV dword ptr [0xae75ac],ECX */
    wr32(0xae75b0u, (uint32_t)(c->r[2]));  /* 009c8d71 MOV dword ptr [0xae75b0],EDX */
    wr32(0xae75b4u, (uint32_t)(c->r[0]));  /* 009c8d77 MOV dword ptr [0xae75b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8d7c RET */
}
__attribute__((noinline)) void fn_009c8d80(X86 *RECOMP_CTX c) {
    {   /* 009c8d80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8d85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c8d80u; recomp_jump(c, 0x9c8d85u); return;
}
__attribute__((noinline)) void fn_009c8d85(X86 *RECOMP_CTX c) {
    wr32(0xae7634u, (uint32_t)(c->r[0]));  /* 009c8d85 MOV dword ptr [0xae7634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8d8a RET */
}
__attribute__((noinline)) void fn_009c8d90(X86 *RECOMP_CTX c) {
    {   /* 009c8d90 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8d95u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c8d90u; recomp_jump(c, 0x9c8d95u); return;
}
__attribute__((noinline)) void fn_009c8d95(X86 *RECOMP_CTX c) {
    wr32(0xae7618u, (uint32_t)(c->r[0]));  /* 009c8d95 MOV dword ptr [0xae7618],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8d9a RET */
}
__attribute__((noinline)) void fn_009c8da0(X86 *RECOMP_CTX c) {
    {   /* 009c8da0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8da5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c8da0u; recomp_jump(c, 0x9c8da5u); return;
}
__attribute__((noinline)) void fn_009c8da5(X86 *RECOMP_CTX c) {
    wr32(0xae7630u, (uint32_t)(c->r[0]));  /* 009c8da5 MOV dword ptr [0xae7630],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8daa RET */
}
__attribute__((noinline)) void fn_009c8db0(X86 *RECOMP_CTX c) {
    {   /* 009c8db0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8db5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c8db0u; recomp_jump(c, 0x9c8db5u); return;
}
__attribute__((noinline)) void fn_009c8db5(X86 *RECOMP_CTX c) {
    wr32(0xae7658u, (uint32_t)(c->r[0]));  /* 009c8db5 MOV dword ptr [0xae7658],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8dba RET */
}
__attribute__((noinline)) void fn_009c8dc0(X86 *RECOMP_CTX c) {
    {   /* 009c8dc0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8dc5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c8dc0u; recomp_jump(c, 0x9c8dc5u); return;
}
__attribute__((noinline)) void fn_009c8dc5(X86 *RECOMP_CTX c) {
    wr32(0xae763cu, (uint32_t)(c->r[0]));  /* 009c8dc5 MOV dword ptr [0xae763c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8dca RET */
}
__attribute__((noinline)) void fn_009c8dd0(X86 *RECOMP_CTX c) {
    {   /* 009c8dd0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8dd5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c8dd0u; recomp_jump(c, 0x9c8dd5u); return;
}
__attribute__((noinline)) void fn_009c8dd5(X86 *RECOMP_CTX c) {
    wr32(0xae7614u, (uint32_t)(c->r[0]));  /* 009c8dd5 MOV dword ptr [0xae7614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8dda RET */
}
__attribute__((noinline)) void fn_009c8de0(X86 *RECOMP_CTX c) {
    {   /* 009c8de0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8de5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c8de0u; recomp_jump(c, 0x9c8de5u); return;
}
__attribute__((noinline)) void fn_009c8de5(X86 *RECOMP_CTX c) {
    wr32(0xae7664u, (uint32_t)(c->r[0]));  /* 009c8de5 MOV dword ptr [0xae7664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8dea RET */
}
__attribute__((noinline)) void fn_009c8df0(X86 *RECOMP_CTX c) {
    {   /* 009c8df0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8df5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c8df0u; recomp_jump(c, 0x9c8df5u); return;
}
__attribute__((noinline)) void fn_009c8df5(X86 *RECOMP_CTX c) {
    wr32(0xae7620u, (uint32_t)(c->r[0]));  /* 009c8df5 MOV dword ptr [0xae7620],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8dfa RET */
}
__attribute__((noinline)) void fn_009c8e00(X86 *RECOMP_CTX c) {
    {   /* 009c8e00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c8e00u; recomp_jump(c, 0x9c8e05u); return;
}
__attribute__((noinline)) void fn_009c8e05(X86 *RECOMP_CTX c) {
    wr32(0xae7628u, (uint32_t)(c->r[0]));  /* 009c8e05 MOV dword ptr [0xae7628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e0a RET */
}
__attribute__((noinline)) void fn_009c8e10(X86 *RECOMP_CTX c) {
    {   /* 009c8e10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c8e10u; recomp_jump(c, 0x9c8e15u); return;
}
__attribute__((noinline)) void fn_009c8e15(X86 *RECOMP_CTX c) {
    wr32(0xae7668u, (uint32_t)(c->r[0]));  /* 009c8e15 MOV dword ptr [0xae7668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e1a RET */
}
__attribute__((noinline)) void fn_009c8e20(X86 *RECOMP_CTX c) {
    {   /* 009c8e20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c8e20u; recomp_jump(c, 0x9c8e25u); return;
}
__attribute__((noinline)) void fn_009c8e25(X86 *RECOMP_CTX c) {
    wr32(0xae7650u, (uint32_t)(c->r[0]));  /* 009c8e25 MOV dword ptr [0xae7650],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e2a RET */
}
__attribute__((noinline)) void fn_009c8e30(X86 *RECOMP_CTX c) {
    {   /* 009c8e30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c8e30u; recomp_jump(c, 0x9c8e35u); return;
}
__attribute__((noinline)) void fn_009c8e35(X86 *RECOMP_CTX c) {
    wr32(0xae7624u, (uint32_t)(c->r[0]));  /* 009c8e35 MOV dword ptr [0xae7624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e3a RET */
}
__attribute__((noinline)) void fn_009c8e40(X86 *RECOMP_CTX c) {
    {   /* 009c8e40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c8e40u; recomp_jump(c, 0x9c8e45u); return;
}
__attribute__((noinline)) void fn_009c8e45(X86 *RECOMP_CTX c) {
    wr32(0xae7660u, (uint32_t)(c->r[0]));  /* 009c8e45 MOV dword ptr [0xae7660],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e4a RET */
}
__attribute__((noinline)) void fn_009c8e50(X86 *RECOMP_CTX c) {
    {   /* 009c8e50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8e50u; recomp_jump(c, 0x9c8e55u); return;
}
__attribute__((noinline)) void fn_009c8e55(X86 *RECOMP_CTX c) {
    wr32(0xae761cu, (uint32_t)(c->r[0]));  /* 009c8e55 MOV dword ptr [0xae761c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e5a RET */
}
__attribute__((noinline)) void fn_009c8e60(X86 *RECOMP_CTX c) {
    {   /* 009c8e60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8e60u; recomp_jump(c, 0x9c8e65u); return;
}
__attribute__((noinline)) void fn_009c8e65(X86 *RECOMP_CTX c) {
    wr32(0xae7638u, (uint32_t)(c->r[0]));  /* 009c8e65 MOV dword ptr [0xae7638],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e6a RET */
}
__attribute__((noinline)) void fn_009c8e70(X86 *RECOMP_CTX c) {
    {   /* 009c8e70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8e70u; recomp_jump(c, 0x9c8e75u); return;
}
__attribute__((noinline)) void fn_009c8e75(X86 *RECOMP_CTX c) {
    wr32(0xae7648u, (uint32_t)(c->r[0]));  /* 009c8e75 MOV dword ptr [0xae7648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e7a RET */
}
__attribute__((noinline)) void fn_009c8e80(X86 *RECOMP_CTX c) {
    {   /* 009c8e80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c8e80u; recomp_jump(c, 0x9c8e85u); return;
}
__attribute__((noinline)) void fn_009c8e85(X86 *RECOMP_CTX c) {
    wr32(0xae7644u, (uint32_t)(c->r[0]));  /* 009c8e85 MOV dword ptr [0xae7644],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e8a RET */
}
__attribute__((noinline)) void fn_009c8e90(X86 *RECOMP_CTX c) {
    {   /* 009c8e90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8e95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c8e90u; recomp_jump(c, 0x9c8e95u); return;
}
__attribute__((noinline)) void fn_009c8e95(X86 *RECOMP_CTX c) {
    wr32(0xae764cu, (uint32_t)(c->r[0]));  /* 009c8e95 MOV dword ptr [0xae764c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8e9a RET */
}
__attribute__((noinline)) void fn_009c8ea0(X86 *RECOMP_CTX c) {
    {   /* 009c8ea0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ea5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c8ea0u; recomp_jump(c, 0x9c8ea5u); return;
}
__attribute__((noinline)) void fn_009c8ea5(X86 *RECOMP_CTX c) {
    wr32(0xae7640u, (uint32_t)(c->r[0]));  /* 009c8ea5 MOV dword ptr [0xae7640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8eaa RET */
}
__attribute__((noinline)) void fn_009c8eb0(X86 *RECOMP_CTX c) {
    {   /* 009c8eb0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8eb5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c8eb0u; recomp_jump(c, 0x9c8eb5u); return;
}
__attribute__((noinline)) void fn_009c8eb5(X86 *RECOMP_CTX c) {
    wr32(0xae762cu, (uint32_t)(c->r[0]));  /* 009c8eb5 MOV dword ptr [0xae762c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8eba RET */
}
__attribute__((noinline)) void fn_009c8ec0(X86 *RECOMP_CTX c) {
    {   /* 009c8ec0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ec5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c8ec0u; recomp_jump(c, 0x9c8ec5u); return;
}
__attribute__((noinline)) void fn_009c8ec5(X86 *RECOMP_CTX c) {
    wr32(0xae7654u, (uint32_t)(c->r[0]));  /* 009c8ec5 MOV dword ptr [0xae7654],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8eca RET */
}
__attribute__((noinline)) void fn_009c8ed0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae765cu;  /* 009c8ed0 MOV ECX,0xae765c */
    c->eip = 0x9c8ed5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c8ed5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c8ee0(X86 *RECOMP_CTX c) {
    {   /* 009c8ee0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ee5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c8ee0u; recomp_jump(c, 0x9c8ee5u); return;
}
__attribute__((noinline)) void fn_009c8ee5(X86 *RECOMP_CTX c) {
    wr32(0xae7690u, (uint32_t)(c->r[0]));  /* 009c8ee5 MOV dword ptr [0xae7690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8eea RET */
}
__attribute__((noinline)) void fn_009c8ef0(X86 *RECOMP_CTX c) {
    {   /* 009c8ef0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ef5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c8ef0u; recomp_jump(c, 0x9c8ef5u); return;
}
__attribute__((noinline)) void fn_009c8ef5(X86 *RECOMP_CTX c) {
    wr32(0xae7674u, (uint32_t)(c->r[0]));  /* 009c8ef5 MOV dword ptr [0xae7674],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8efa RET */
}
__attribute__((noinline)) void fn_009c8f00(X86 *RECOMP_CTX c) {
    {   /* 009c8f00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c8f00u; recomp_jump(c, 0x9c8f05u); return;
}
__attribute__((noinline)) void fn_009c8f05(X86 *RECOMP_CTX c) {
    wr32(0xae768cu, (uint32_t)(c->r[0]));  /* 009c8f05 MOV dword ptr [0xae768c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f0a RET */
}
__attribute__((noinline)) void fn_009c8f10(X86 *RECOMP_CTX c) {
    {   /* 009c8f10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c8f10u; recomp_jump(c, 0x9c8f15u); return;
}
__attribute__((noinline)) void fn_009c8f15(X86 *RECOMP_CTX c) {
    wr32(0xae76b4u, (uint32_t)(c->r[0]));  /* 009c8f15 MOV dword ptr [0xae76b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f1a RET */
}
__attribute__((noinline)) void fn_009c8f20(X86 *RECOMP_CTX c) {
    {   /* 009c8f20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c8f20u; recomp_jump(c, 0x9c8f25u); return;
}
__attribute__((noinline)) void fn_009c8f25(X86 *RECOMP_CTX c) {
    wr32(0xae7698u, (uint32_t)(c->r[0]));  /* 009c8f25 MOV dword ptr [0xae7698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f2a RET */
}
__attribute__((noinline)) void fn_009c8f30(X86 *RECOMP_CTX c) {
    {   /* 009c8f30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c8f30u; recomp_jump(c, 0x9c8f35u); return;
}
__attribute__((noinline)) void fn_009c8f35(X86 *RECOMP_CTX c) {
    wr32(0xae7670u, (uint32_t)(c->r[0]));  /* 009c8f35 MOV dword ptr [0xae7670],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f3a RET */
}
__attribute__((noinline)) void fn_009c8f40(X86 *RECOMP_CTX c) {
    {   /* 009c8f40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c8f40u; recomp_jump(c, 0x9c8f45u); return;
}
__attribute__((noinline)) void fn_009c8f45(X86 *RECOMP_CTX c) {
    wr32(0xae76c0u, (uint32_t)(c->r[0]));  /* 009c8f45 MOV dword ptr [0xae76c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f4a RET */
}
__attribute__((noinline)) void fn_009c8f50(X86 *RECOMP_CTX c) {
    {   /* 009c8f50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c8f50u; recomp_jump(c, 0x9c8f55u); return;
}
__attribute__((noinline)) void fn_009c8f55(X86 *RECOMP_CTX c) {
    wr32(0xae767cu, (uint32_t)(c->r[0]));  /* 009c8f55 MOV dword ptr [0xae767c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f5a RET */
}
__attribute__((noinline)) void fn_009c8f60(X86 *RECOMP_CTX c) {
    {   /* 009c8f60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c8f60u; recomp_jump(c, 0x9c8f65u); return;
}
__attribute__((noinline)) void fn_009c8f65(X86 *RECOMP_CTX c) {
    wr32(0xae7684u, (uint32_t)(c->r[0]));  /* 009c8f65 MOV dword ptr [0xae7684],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f6a RET */
}
__attribute__((noinline)) void fn_009c8f70(X86 *RECOMP_CTX c) {
    {   /* 009c8f70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c8f70u; recomp_jump(c, 0x9c8f75u); return;
}
__attribute__((noinline)) void fn_009c8f75(X86 *RECOMP_CTX c) {
    wr32(0xae76c4u, (uint32_t)(c->r[0]));  /* 009c8f75 MOV dword ptr [0xae76c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f7a RET */
}
__attribute__((noinline)) void fn_009c8f80(X86 *RECOMP_CTX c) {
    {   /* 009c8f80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c8f80u; recomp_jump(c, 0x9c8f85u); return;
}
__attribute__((noinline)) void fn_009c8f85(X86 *RECOMP_CTX c) {
    wr32(0xae76acu, (uint32_t)(c->r[0]));  /* 009c8f85 MOV dword ptr [0xae76ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f8a RET */
}
__attribute__((noinline)) void fn_009c8f90(X86 *RECOMP_CTX c) {
    {   /* 009c8f90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8f95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c8f90u; recomp_jump(c, 0x9c8f95u); return;
}
__attribute__((noinline)) void fn_009c8f95(X86 *RECOMP_CTX c) {
    wr32(0xae7680u, (uint32_t)(c->r[0]));  /* 009c8f95 MOV dword ptr [0xae7680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8f9a RET */
}
__attribute__((noinline)) void fn_009c8fa0(X86 *RECOMP_CTX c) {
    {   /* 009c8fa0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8fa5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c8fa0u; recomp_jump(c, 0x9c8fa5u); return;
}
__attribute__((noinline)) void fn_009c8fa5(X86 *RECOMP_CTX c) {
    wr32(0xae76bcu, (uint32_t)(c->r[0]));  /* 009c8fa5 MOV dword ptr [0xae76bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8faa RET */
}
__attribute__((noinline)) void fn_009c8fb0(X86 *RECOMP_CTX c) {
    {   /* 009c8fb0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8fb5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8fb0u; recomp_jump(c, 0x9c8fb5u); return;
}
__attribute__((noinline)) void fn_009c8fb5(X86 *RECOMP_CTX c) {
    wr32(0xae7678u, (uint32_t)(c->r[0]));  /* 009c8fb5 MOV dword ptr [0xae7678],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8fba RET */
}
__attribute__((noinline)) void fn_009c8fc0(X86 *RECOMP_CTX c) {
    {   /* 009c8fc0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8fc5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8fc0u; recomp_jump(c, 0x9c8fc5u); return;
}
__attribute__((noinline)) void fn_009c8fc5(X86 *RECOMP_CTX c) {
    wr32(0xae7694u, (uint32_t)(c->r[0]));  /* 009c8fc5 MOV dword ptr [0xae7694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8fca RET */
}
__attribute__((noinline)) void fn_009c8fd0(X86 *RECOMP_CTX c) {
    {   /* 009c8fd0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8fd5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8fd0u; recomp_jump(c, 0x9c8fd5u); return;
}
__attribute__((noinline)) void fn_009c8fd5(X86 *RECOMP_CTX c) {
    wr32(0xae76a4u, (uint32_t)(c->r[0]));  /* 009c8fd5 MOV dword ptr [0xae76a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8fda RET */
}
__attribute__((noinline)) void fn_009c8fe0(X86 *RECOMP_CTX c) {
    {   /* 009c8fe0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8fe5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c8fe0u; recomp_jump(c, 0x9c8fe5u); return;
}
__attribute__((noinline)) void fn_009c8fe5(X86 *RECOMP_CTX c) {
    wr32(0xae76a0u, (uint32_t)(c->r[0]));  /* 009c8fe5 MOV dword ptr [0xae76a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8fea RET */
}
__attribute__((noinline)) void fn_009c8ff0(X86 *RECOMP_CTX c) {
    {   /* 009c8ff0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ff5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c8ff0u; recomp_jump(c, 0x9c8ff5u); return;
}
__attribute__((noinline)) void fn_009c8ff5(X86 *RECOMP_CTX c) {
    wr32(0xae76a8u, (uint32_t)(c->r[0]));  /* 009c8ff5 MOV dword ptr [0xae76a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8ffa RET */
}
__attribute__((noinline)) void fn_009c9000(X86 *RECOMP_CTX c) {
    {   /* 009c9000 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9005u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9000u; recomp_jump(c, 0x9c9005u); return;
}
__attribute__((noinline)) void fn_009c9005(X86 *RECOMP_CTX c) {
    wr32(0xae769cu, (uint32_t)(c->r[0]));  /* 009c9005 MOV dword ptr [0xae769c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c900a RET */
}
__attribute__((noinline)) void fn_009c9010(X86 *RECOMP_CTX c) {
    {   /* 009c9010 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9015u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9010u; recomp_jump(c, 0x9c9015u); return;
}
__attribute__((noinline)) void fn_009c9015(X86 *RECOMP_CTX c) {
    wr32(0xae7688u, (uint32_t)(c->r[0]));  /* 009c9015 MOV dword ptr [0xae7688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c901a RET */
}
__attribute__((noinline)) void fn_009c9020(X86 *RECOMP_CTX c) {
    {   /* 009c9020 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9025u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9020u; recomp_jump(c, 0x9c9025u); return;
}
__attribute__((noinline)) void fn_009c9025(X86 *RECOMP_CTX c) {
    wr32(0xae76b0u, (uint32_t)(c->r[0]));  /* 009c9025 MOV dword ptr [0xae76b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c902a RET */
}
__attribute__((noinline)) void fn_009c9030(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae76b8u;  /* 009c9030 MOV ECX,0xae76b8 */
    c->eip = 0x9c9035u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9035 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9040(X86 *RECOMP_CTX c) {
    {   /* 009c9040 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9045u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9040u; recomp_jump(c, 0x9c9045u); return;
}
__attribute__((noinline)) void fn_009c9045(X86 *RECOMP_CTX c) {
    wr32(0xae76ecu, (uint32_t)(c->r[0]));  /* 009c9045 MOV dword ptr [0xae76ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c904a RET */
}
__attribute__((noinline)) void fn_009c9050(X86 *RECOMP_CTX c) {
    {   /* 009c9050 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9055u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9050u; recomp_jump(c, 0x9c9055u); return;
}
__attribute__((noinline)) void fn_009c9055(X86 *RECOMP_CTX c) {
    wr32(0xae76d0u, (uint32_t)(c->r[0]));  /* 009c9055 MOV dword ptr [0xae76d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c905a RET */
}
__attribute__((noinline)) void fn_009c9060(X86 *RECOMP_CTX c) {
    {   /* 009c9060 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9065u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9060u; recomp_jump(c, 0x9c9065u); return;
}
__attribute__((noinline)) void fn_009c9065(X86 *RECOMP_CTX c) {
    wr32(0xae76e8u, (uint32_t)(c->r[0]));  /* 009c9065 MOV dword ptr [0xae76e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c906a RET */
}
__attribute__((noinline)) void fn_009c9070(X86 *RECOMP_CTX c) {
    {   /* 009c9070 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9075u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9070u; recomp_jump(c, 0x9c9075u); return;
}
__attribute__((noinline)) void fn_009c9075(X86 *RECOMP_CTX c) {
    wr32(0xae7710u, (uint32_t)(c->r[0]));  /* 009c9075 MOV dword ptr [0xae7710],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c907a RET */
}
__attribute__((noinline)) void fn_009c9080(X86 *RECOMP_CTX c) {
    {   /* 009c9080 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9085u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9080u; recomp_jump(c, 0x9c9085u); return;
}
__attribute__((noinline)) void fn_009c9085(X86 *RECOMP_CTX c) {
    wr32(0xae76f4u, (uint32_t)(c->r[0]));  /* 009c9085 MOV dword ptr [0xae76f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c908a RET */
}
__attribute__((noinline)) void fn_009c9090(X86 *RECOMP_CTX c) {
    {   /* 009c9090 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9095u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9090u; recomp_jump(c, 0x9c9095u); return;
}
__attribute__((noinline)) void fn_009c9095(X86 *RECOMP_CTX c) {
    wr32(0xae76ccu, (uint32_t)(c->r[0]));  /* 009c9095 MOV dword ptr [0xae76cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c909a RET */
}
__attribute__((noinline)) void fn_009c90a0(X86 *RECOMP_CTX c) {
    {   /* 009c90a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c90a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c90a0u; recomp_jump(c, 0x9c90a5u); return;
}
__attribute__((noinline)) void fn_009c90a5(X86 *RECOMP_CTX c) {
    wr32(0xae771cu, (uint32_t)(c->r[0]));  /* 009c90a5 MOV dword ptr [0xae771c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c90aa RET */
}
__attribute__((noinline)) void fn_009c90b0(X86 *RECOMP_CTX c) {
    {   /* 009c90b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c90b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c90b0u; recomp_jump(c, 0x9c90b5u); return;
}
__attribute__((noinline)) void fn_009c90b5(X86 *RECOMP_CTX c) {
    wr32(0xae76d8u, (uint32_t)(c->r[0]));  /* 009c90b5 MOV dword ptr [0xae76d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c90ba RET */
}
__attribute__((noinline)) void fn_009c90c0(X86 *RECOMP_CTX c) {
    {   /* 009c90c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c90c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c90c0u; recomp_jump(c, 0x9c90c5u); return;
}
__attribute__((noinline)) void fn_009c90c5(X86 *RECOMP_CTX c) {
    wr32(0xae76e0u, (uint32_t)(c->r[0]));  /* 009c90c5 MOV dword ptr [0xae76e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c90ca RET */
}
__attribute__((noinline)) void fn_009c90d0(X86 *RECOMP_CTX c) {
    {   /* 009c90d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c90d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c90d0u; recomp_jump(c, 0x9c90d5u); return;
}
__attribute__((noinline)) void fn_009c90d5(X86 *RECOMP_CTX c) {
    wr32(0xae7720u, (uint32_t)(c->r[0]));  /* 009c90d5 MOV dword ptr [0xae7720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c90da RET */
}
__attribute__((noinline)) void fn_009c90e0(X86 *RECOMP_CTX c) {
    {   /* 009c90e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c90e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c90e0u; recomp_jump(c, 0x9c90e5u); return;
}
__attribute__((noinline)) void fn_009c90e5(X86 *RECOMP_CTX c) {
    wr32(0xae7708u, (uint32_t)(c->r[0]));  /* 009c90e5 MOV dword ptr [0xae7708],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c90ea RET */
}
__attribute__((noinline)) void fn_009c90f0(X86 *RECOMP_CTX c) {
    {   /* 009c90f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c90f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c90f0u; recomp_jump(c, 0x9c90f5u); return;
}
__attribute__((noinline)) void fn_009c90f5(X86 *RECOMP_CTX c) {
    wr32(0xae76dcu, (uint32_t)(c->r[0]));  /* 009c90f5 MOV dword ptr [0xae76dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c90fa RET */
}
__attribute__((noinline)) void fn_009c9100(X86 *RECOMP_CTX c) {
    {   /* 009c9100 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9105u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9100u; recomp_jump(c, 0x9c9105u); return;
}
__attribute__((noinline)) void fn_009c9105(X86 *RECOMP_CTX c) {
    wr32(0xae7718u, (uint32_t)(c->r[0]));  /* 009c9105 MOV dword ptr [0xae7718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c910a RET */
}
__attribute__((noinline)) void fn_009c9110(X86 *RECOMP_CTX c) {
    {   /* 009c9110 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9115u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9110u; recomp_jump(c, 0x9c9115u); return;
}
__attribute__((noinline)) void fn_009c9115(X86 *RECOMP_CTX c) {
    wr32(0xae76d4u, (uint32_t)(c->r[0]));  /* 009c9115 MOV dword ptr [0xae76d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c911a RET */
}
__attribute__((noinline)) void fn_009c9120(X86 *RECOMP_CTX c) {
    {   /* 009c9120 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9125u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9120u; recomp_jump(c, 0x9c9125u); return;
}
__attribute__((noinline)) void fn_009c9125(X86 *RECOMP_CTX c) {
    wr32(0xae76f0u, (uint32_t)(c->r[0]));  /* 009c9125 MOV dword ptr [0xae76f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c912a RET */
}
__attribute__((noinline)) void fn_009c9130(X86 *RECOMP_CTX c) {
    {   /* 009c9130 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9135u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9130u; recomp_jump(c, 0x9c9135u); return;
}
__attribute__((noinline)) void fn_009c9135(X86 *RECOMP_CTX c) {
    wr32(0xae7700u, (uint32_t)(c->r[0]));  /* 009c9135 MOV dword ptr [0xae7700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c913a RET */
}
__attribute__((noinline)) void fn_009c9140(X86 *RECOMP_CTX c) {
    {   /* 009c9140 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9145u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9140u; recomp_jump(c, 0x9c9145u); return;
}
__attribute__((noinline)) void fn_009c9145(X86 *RECOMP_CTX c) {
    wr32(0xae76fcu, (uint32_t)(c->r[0]));  /* 009c9145 MOV dword ptr [0xae76fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c914a RET */
}
__attribute__((noinline)) void fn_009c9150(X86 *RECOMP_CTX c) {
    {   /* 009c9150 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9155u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9150u; recomp_jump(c, 0x9c9155u); return;
}
__attribute__((noinline)) void fn_009c9155(X86 *RECOMP_CTX c) {
    wr32(0xae7704u, (uint32_t)(c->r[0]));  /* 009c9155 MOV dword ptr [0xae7704],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c915a RET */
}
__attribute__((noinline)) void fn_009c9160(X86 *RECOMP_CTX c) {
    {   /* 009c9160 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9165u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9160u; recomp_jump(c, 0x9c9165u); return;
}
__attribute__((noinline)) void fn_009c9165(X86 *RECOMP_CTX c) {
    wr32(0xae76f8u, (uint32_t)(c->r[0]));  /* 009c9165 MOV dword ptr [0xae76f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c916a RET */
}
__attribute__((noinline)) void fn_009c9170(X86 *RECOMP_CTX c) {
    {   /* 009c9170 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9175u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9170u; recomp_jump(c, 0x9c9175u); return;
}
__attribute__((noinline)) void fn_009c9175(X86 *RECOMP_CTX c) {
    wr32(0xae76e4u, (uint32_t)(c->r[0]));  /* 009c9175 MOV dword ptr [0xae76e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c917a RET */
}
__attribute__((noinline)) void fn_009c9180(X86 *RECOMP_CTX c) {
    {   /* 009c9180 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9185u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9180u; recomp_jump(c, 0x9c9185u); return;
}
__attribute__((noinline)) void fn_009c9185(X86 *RECOMP_CTX c) {
    wr32(0xae770cu, (uint32_t)(c->r[0]));  /* 009c9185 MOV dword ptr [0xae770c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c918a RET */
}
__attribute__((noinline)) void fn_009c9190(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7714u;  /* 009c9190 MOV ECX,0xae7714 */
    c->eip = 0x9c9195u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9195 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c91a0(X86 *RECOMP_CTX c) {
    {   /* 009c91a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c91a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c91a0u; recomp_jump(c, 0x9c91a5u); return;
}
__attribute__((noinline)) void fn_009c91a5(X86 *RECOMP_CTX c) {
    wr32(0xae7748u, (uint32_t)(c->r[0]));  /* 009c91a5 MOV dword ptr [0xae7748],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c91aa RET */
}
__attribute__((noinline)) void fn_009c91b0(X86 *RECOMP_CTX c) {
    {   /* 009c91b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c91b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c91b0u; recomp_jump(c, 0x9c91b5u); return;
}
__attribute__((noinline)) void fn_009c91b5(X86 *RECOMP_CTX c) {
    wr32(0xae772cu, (uint32_t)(c->r[0]));  /* 009c91b5 MOV dword ptr [0xae772c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c91ba RET */
}
__attribute__((noinline)) void fn_009c91c0(X86 *RECOMP_CTX c) {
    {   /* 009c91c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c91c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c91c0u; recomp_jump(c, 0x9c91c5u); return;
}
__attribute__((noinline)) void fn_009c91c5(X86 *RECOMP_CTX c) {
    wr32(0xae7744u, (uint32_t)(c->r[0]));  /* 009c91c5 MOV dword ptr [0xae7744],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c91ca RET */
}
__attribute__((noinline)) void fn_009c91d0(X86 *RECOMP_CTX c) {
    {   /* 009c91d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c91d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c91d0u; recomp_jump(c, 0x9c91d5u); return;
}
__attribute__((noinline)) void fn_009c91d5(X86 *RECOMP_CTX c) {
    wr32(0xae776cu, (uint32_t)(c->r[0]));  /* 009c91d5 MOV dword ptr [0xae776c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c91da RET */
}
__attribute__((noinline)) void fn_009c91e0(X86 *RECOMP_CTX c) {
    {   /* 009c91e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c91e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c91e0u; recomp_jump(c, 0x9c91e5u); return;
}
__attribute__((noinline)) void fn_009c91e5(X86 *RECOMP_CTX c) {
    wr32(0xae7750u, (uint32_t)(c->r[0]));  /* 009c91e5 MOV dword ptr [0xae7750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c91ea RET */
}
__attribute__((noinline)) void fn_009c91f0(X86 *RECOMP_CTX c) {
    {   /* 009c91f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c91f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c91f0u; recomp_jump(c, 0x9c91f5u); return;
}
__attribute__((noinline)) void fn_009c91f5(X86 *RECOMP_CTX c) {
    wr32(0xae7728u, (uint32_t)(c->r[0]));  /* 009c91f5 MOV dword ptr [0xae7728],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c91fa RET */
}
__attribute__((noinline)) void fn_009c9200(X86 *RECOMP_CTX c) {
    {   /* 009c9200 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9205u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9200u; recomp_jump(c, 0x9c9205u); return;
}
__attribute__((noinline)) void fn_009c9205(X86 *RECOMP_CTX c) {
    wr32(0xae7778u, (uint32_t)(c->r[0]));  /* 009c9205 MOV dword ptr [0xae7778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c920a RET */
}
__attribute__((noinline)) void fn_009c9210(X86 *RECOMP_CTX c) {
    {   /* 009c9210 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9215u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9210u; recomp_jump(c, 0x9c9215u); return;
}
__attribute__((noinline)) void fn_009c9215(X86 *RECOMP_CTX c) {
    wr32(0xae7734u, (uint32_t)(c->r[0]));  /* 009c9215 MOV dword ptr [0xae7734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c921a RET */
}
__attribute__((noinline)) void fn_009c9220(X86 *RECOMP_CTX c) {
    {   /* 009c9220 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9225u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9220u; recomp_jump(c, 0x9c9225u); return;
}
__attribute__((noinline)) void fn_009c9225(X86 *RECOMP_CTX c) {
    wr32(0xae773cu, (uint32_t)(c->r[0]));  /* 009c9225 MOV dword ptr [0xae773c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c922a RET */
}
__attribute__((noinline)) void fn_009c9230(X86 *RECOMP_CTX c) {
    {   /* 009c9230 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9235u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9230u; recomp_jump(c, 0x9c9235u); return;
}
__attribute__((noinline)) void fn_009c9235(X86 *RECOMP_CTX c) {
    wr32(0xae777cu, (uint32_t)(c->r[0]));  /* 009c9235 MOV dword ptr [0xae777c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c923a RET */
}
__attribute__((noinline)) void fn_009c9240(X86 *RECOMP_CTX c) {
    {   /* 009c9240 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9245u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c9240u; recomp_jump(c, 0x9c9245u); return;
}
__attribute__((noinline)) void fn_009c9245(X86 *RECOMP_CTX c) {
    wr32(0xae7764u, (uint32_t)(c->r[0]));  /* 009c9245 MOV dword ptr [0xae7764],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c924a RET */
}
__attribute__((noinline)) void fn_009c9250(X86 *RECOMP_CTX c) {
    {   /* 009c9250 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9255u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c9250u; recomp_jump(c, 0x9c9255u); return;
}
__attribute__((noinline)) void fn_009c9255(X86 *RECOMP_CTX c) {
    wr32(0xae7738u, (uint32_t)(c->r[0]));  /* 009c9255 MOV dword ptr [0xae7738],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c925a RET */
}
__attribute__((noinline)) void fn_009c9260(X86 *RECOMP_CTX c) {
    {   /* 009c9260 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9265u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9260u; recomp_jump(c, 0x9c9265u); return;
}
__attribute__((noinline)) void fn_009c9265(X86 *RECOMP_CTX c) {
    wr32(0xae7774u, (uint32_t)(c->r[0]));  /* 009c9265 MOV dword ptr [0xae7774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c926a RET */
}
__attribute__((noinline)) void fn_009c9270(X86 *RECOMP_CTX c) {
    {   /* 009c9270 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9275u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9270u; recomp_jump(c, 0x9c9275u); return;
}
__attribute__((noinline)) void fn_009c9275(X86 *RECOMP_CTX c) {
    wr32(0xae7730u, (uint32_t)(c->r[0]));  /* 009c9275 MOV dword ptr [0xae7730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c927a RET */
}
__attribute__((noinline)) void fn_009c9280(X86 *RECOMP_CTX c) {
    {   /* 009c9280 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9285u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9280u; recomp_jump(c, 0x9c9285u); return;
}
__attribute__((noinline)) void fn_009c9285(X86 *RECOMP_CTX c) {
    wr32(0xae774cu, (uint32_t)(c->r[0]));  /* 009c9285 MOV dword ptr [0xae774c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c928a RET */
}
__attribute__((noinline)) void fn_009c9290(X86 *RECOMP_CTX c) {
    {   /* 009c9290 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9295u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9290u; recomp_jump(c, 0x9c9295u); return;
}
__attribute__((noinline)) void fn_009c9295(X86 *RECOMP_CTX c) {
    wr32(0xae775cu, (uint32_t)(c->r[0]));  /* 009c9295 MOV dword ptr [0xae775c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c929a RET */
}
__attribute__((noinline)) void fn_009c92a0(X86 *RECOMP_CTX c) {
    {   /* 009c92a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c92a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c92a0u; recomp_jump(c, 0x9c92a5u); return;
}
__attribute__((noinline)) void fn_009c92a5(X86 *RECOMP_CTX c) {
    wr32(0xae7758u, (uint32_t)(c->r[0]));  /* 009c92a5 MOV dword ptr [0xae7758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c92aa RET */
}
__attribute__((noinline)) void fn_009c92b0(X86 *RECOMP_CTX c) {
    {   /* 009c92b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c92b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c92b0u; recomp_jump(c, 0x9c92b5u); return;
}
__attribute__((noinline)) void fn_009c92b5(X86 *RECOMP_CTX c) {
    wr32(0xae7760u, (uint32_t)(c->r[0]));  /* 009c92b5 MOV dword ptr [0xae7760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c92ba RET */
}
__attribute__((noinline)) void fn_009c92c0(X86 *RECOMP_CTX c) {
    {   /* 009c92c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c92c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c92c0u; recomp_jump(c, 0x9c92c5u); return;
}
__attribute__((noinline)) void fn_009c92c5(X86 *RECOMP_CTX c) {
    wr32(0xae7754u, (uint32_t)(c->r[0]));  /* 009c92c5 MOV dword ptr [0xae7754],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c92ca RET */
}
__attribute__((noinline)) void fn_009c92d0(X86 *RECOMP_CTX c) {
    {   /* 009c92d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c92d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c92d0u; recomp_jump(c, 0x9c92d5u); return;
}
__attribute__((noinline)) void fn_009c92d5(X86 *RECOMP_CTX c) {
    wr32(0xae7740u, (uint32_t)(c->r[0]));  /* 009c92d5 MOV dword ptr [0xae7740],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c92da RET */
}
__attribute__((noinline)) void fn_009c92e0(X86 *RECOMP_CTX c) {
    {   /* 009c92e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c92e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c92e0u; recomp_jump(c, 0x9c92e5u); return;
}
__attribute__((noinline)) void fn_009c92e5(X86 *RECOMP_CTX c) {
    wr32(0xae7768u, (uint32_t)(c->r[0]));  /* 009c92e5 MOV dword ptr [0xae7768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c92ea RET */
}
__attribute__((noinline)) void fn_009c92f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7770u;  /* 009c92f0 MOV ECX,0xae7770 */
    c->eip = 0x9c92f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c92f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9300(X86 *RECOMP_CTX c) {
    {   /* 009c9300 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9305u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9300u; recomp_jump(c, 0x9c9305u); return;
}
__attribute__((noinline)) void fn_009c9305(X86 *RECOMP_CTX c) {
    wr32(0xae77a4u, (uint32_t)(c->r[0]));  /* 009c9305 MOV dword ptr [0xae77a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c930a RET */
}
__attribute__((noinline)) void fn_009c9310(X86 *RECOMP_CTX c) {
    {   /* 009c9310 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9315u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9310u; recomp_jump(c, 0x9c9315u); return;
}
__attribute__((noinline)) void fn_009c9315(X86 *RECOMP_CTX c) {
    wr32(0xae7788u, (uint32_t)(c->r[0]));  /* 009c9315 MOV dword ptr [0xae7788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c931a RET */
}
__attribute__((noinline)) void fn_009c9320(X86 *RECOMP_CTX c) {
    {   /* 009c9320 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9325u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9320u; recomp_jump(c, 0x9c9325u); return;
}
__attribute__((noinline)) void fn_009c9325(X86 *RECOMP_CTX c) {
    wr32(0xae77a0u, (uint32_t)(c->r[0]));  /* 009c9325 MOV dword ptr [0xae77a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c932a RET */
}
__attribute__((noinline)) void fn_009c9330(X86 *RECOMP_CTX c) {
    {   /* 009c9330 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9335u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9330u; recomp_jump(c, 0x9c9335u); return;
}
__attribute__((noinline)) void fn_009c9335(X86 *RECOMP_CTX c) {
    wr32(0xae77c8u, (uint32_t)(c->r[0]));  /* 009c9335 MOV dword ptr [0xae77c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c933a RET */
}
__attribute__((noinline)) void fn_009c9340(X86 *RECOMP_CTX c) {
    {   /* 009c9340 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9345u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9340u; recomp_jump(c, 0x9c9345u); return;
}
__attribute__((noinline)) void fn_009c9345(X86 *RECOMP_CTX c) {
    wr32(0xae77acu, (uint32_t)(c->r[0]));  /* 009c9345 MOV dword ptr [0xae77ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c934a RET */
}
__attribute__((noinline)) void fn_009c9350(X86 *RECOMP_CTX c) {
    {   /* 009c9350 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9355u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9350u; recomp_jump(c, 0x9c9355u); return;
}
__attribute__((noinline)) void fn_009c9355(X86 *RECOMP_CTX c) {
    wr32(0xae7784u, (uint32_t)(c->r[0]));  /* 009c9355 MOV dword ptr [0xae7784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c935a RET */
}
__attribute__((noinline)) void fn_009c9360(X86 *RECOMP_CTX c) {
    {   /* 009c9360 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9365u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9360u; recomp_jump(c, 0x9c9365u); return;
}
__attribute__((noinline)) void fn_009c9365(X86 *RECOMP_CTX c) {
    wr32(0xae77d4u, (uint32_t)(c->r[0]));  /* 009c9365 MOV dword ptr [0xae77d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c936a RET */
}
__attribute__((noinline)) void fn_009c9370(X86 *RECOMP_CTX c) {
    {   /* 009c9370 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9375u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9370u; recomp_jump(c, 0x9c9375u); return;
}
__attribute__((noinline)) void fn_009c9375(X86 *RECOMP_CTX c) {
    wr32(0xae7790u, (uint32_t)(c->r[0]));  /* 009c9375 MOV dword ptr [0xae7790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c937a RET */
}
__attribute__((noinline)) void fn_009c9380(X86 *RECOMP_CTX c) {
    {   /* 009c9380 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9385u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9380u; recomp_jump(c, 0x9c9385u); return;
}
__attribute__((noinline)) void fn_009c9385(X86 *RECOMP_CTX c) {
    wr32(0xae7798u, (uint32_t)(c->r[0]));  /* 009c9385 MOV dword ptr [0xae7798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c938a RET */
}
__attribute__((noinline)) void fn_009c9390(X86 *RECOMP_CTX c) {
    {   /* 009c9390 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9395u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9390u; recomp_jump(c, 0x9c9395u); return;
}
__attribute__((noinline)) void fn_009c9395(X86 *RECOMP_CTX c) {
    wr32(0xae77d8u, (uint32_t)(c->r[0]));  /* 009c9395 MOV dword ptr [0xae77d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c939a RET */
}
__attribute__((noinline)) void fn_009c93a0(X86 *RECOMP_CTX c) {
    {   /* 009c93a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c93a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c93a0u; recomp_jump(c, 0x9c93a5u); return;
}
__attribute__((noinline)) void fn_009c93a5(X86 *RECOMP_CTX c) {
    wr32(0xae77c0u, (uint32_t)(c->r[0]));  /* 009c93a5 MOV dword ptr [0xae77c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c93aa RET */
}
__attribute__((noinline)) void fn_009c93b0(X86 *RECOMP_CTX c) {
    {   /* 009c93b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c93b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c93b0u; recomp_jump(c, 0x9c93b5u); return;
}
__attribute__((noinline)) void fn_009c93b5(X86 *RECOMP_CTX c) {
    wr32(0xae7794u, (uint32_t)(c->r[0]));  /* 009c93b5 MOV dword ptr [0xae7794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c93ba RET */
}
__attribute__((noinline)) void fn_009c93c0(X86 *RECOMP_CTX c) {
    {   /* 009c93c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c93c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c93c0u; recomp_jump(c, 0x9c93c5u); return;
}
__attribute__((noinline)) void fn_009c93c5(X86 *RECOMP_CTX c) {
    wr32(0xae77d0u, (uint32_t)(c->r[0]));  /* 009c93c5 MOV dword ptr [0xae77d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c93ca RET */
}
__attribute__((noinline)) void fn_009c93d0(X86 *RECOMP_CTX c) {
    {   /* 009c93d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c93d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c93d0u; recomp_jump(c, 0x9c93d5u); return;
}
__attribute__((noinline)) void fn_009c93d5(X86 *RECOMP_CTX c) {
    wr32(0xae778cu, (uint32_t)(c->r[0]));  /* 009c93d5 MOV dword ptr [0xae778c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c93da RET */
}
__attribute__((noinline)) void fn_009c93e0(X86 *RECOMP_CTX c) {
    {   /* 009c93e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c93e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c93e0u; recomp_jump(c, 0x9c93e5u); return;
}
__attribute__((noinline)) void fn_009c93e5(X86 *RECOMP_CTX c) {
    wr32(0xae77a8u, (uint32_t)(c->r[0]));  /* 009c93e5 MOV dword ptr [0xae77a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c93ea RET */
}
__attribute__((noinline)) void fn_009c93f0(X86 *RECOMP_CTX c) {
    {   /* 009c93f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c93f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c93f0u; recomp_jump(c, 0x9c93f5u); return;
}
__attribute__((noinline)) void fn_009c93f5(X86 *RECOMP_CTX c) {
    wr32(0xae77b8u, (uint32_t)(c->r[0]));  /* 009c93f5 MOV dword ptr [0xae77b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c93fa RET */
}
__attribute__((noinline)) void fn_009c9400(X86 *RECOMP_CTX c) {
    {   /* 009c9400 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9405u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9400u; recomp_jump(c, 0x9c9405u); return;
}
__attribute__((noinline)) void fn_009c9405(X86 *RECOMP_CTX c) {
    wr32(0xae77b4u, (uint32_t)(c->r[0]));  /* 009c9405 MOV dword ptr [0xae77b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c940a RET */
}
__attribute__((noinline)) void fn_009c9410(X86 *RECOMP_CTX c) {
    {   /* 009c9410 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9415u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9410u; recomp_jump(c, 0x9c9415u); return;
}
__attribute__((noinline)) void fn_009c9415(X86 *RECOMP_CTX c) {
    wr32(0xae77bcu, (uint32_t)(c->r[0]));  /* 009c9415 MOV dword ptr [0xae77bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c941a RET */
}
__attribute__((noinline)) void fn_009c9420(X86 *RECOMP_CTX c) {
    {   /* 009c9420 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9425u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9420u; recomp_jump(c, 0x9c9425u); return;
}
__attribute__((noinline)) void fn_009c9425(X86 *RECOMP_CTX c) {
    wr32(0xae77b0u, (uint32_t)(c->r[0]));  /* 009c9425 MOV dword ptr [0xae77b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c942a RET */
}
__attribute__((noinline)) void fn_009c9430(X86 *RECOMP_CTX c) {
    {   /* 009c9430 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9435u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9430u; recomp_jump(c, 0x9c9435u); return;
}
__attribute__((noinline)) void fn_009c9435(X86 *RECOMP_CTX c) {
    wr32(0xae779cu, (uint32_t)(c->r[0]));  /* 009c9435 MOV dword ptr [0xae779c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c943a RET */
}
__attribute__((noinline)) void fn_009c9440(X86 *RECOMP_CTX c) {
    {   /* 009c9440 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9445u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9440u; recomp_jump(c, 0x9c9445u); return;
}
__attribute__((noinline)) void fn_009c9445(X86 *RECOMP_CTX c) {
    wr32(0xae77c4u, (uint32_t)(c->r[0]));  /* 009c9445 MOV dword ptr [0xae77c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c944a RET */
}
__attribute__((noinline)) void fn_009c9450(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae77ccu;  /* 009c9450 MOV ECX,0xae77cc */
    c->eip = 0x9c9455u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9455 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9460(X86 *RECOMP_CTX c) {
    {   /* 009c9460 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9465u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9460u; recomp_jump(c, 0x9c9465u); return;
}
__attribute__((noinline)) void fn_009c9465(X86 *RECOMP_CTX c) {
    wr32(0xae7800u, (uint32_t)(c->r[0]));  /* 009c9465 MOV dword ptr [0xae7800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c946a RET */
}
__attribute__((noinline)) void fn_009c9470(X86 *RECOMP_CTX c) {
    {   /* 009c9470 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9475u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9470u; recomp_jump(c, 0x9c9475u); return;
}
__attribute__((noinline)) void fn_009c9475(X86 *RECOMP_CTX c) {
    wr32(0xae77e4u, (uint32_t)(c->r[0]));  /* 009c9475 MOV dword ptr [0xae77e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c947a RET */
}
__attribute__((noinline)) void fn_009c9480(X86 *RECOMP_CTX c) {
    {   /* 009c9480 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9485u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9480u; recomp_jump(c, 0x9c9485u); return;
}
__attribute__((noinline)) void fn_009c9485(X86 *RECOMP_CTX c) {
    wr32(0xae77fcu, (uint32_t)(c->r[0]));  /* 009c9485 MOV dword ptr [0xae77fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c948a RET */
}
__attribute__((noinline)) void fn_009c9490(X86 *RECOMP_CTX c) {
    {   /* 009c9490 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9495u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9490u; recomp_jump(c, 0x9c9495u); return;
}
__attribute__((noinline)) void fn_009c9495(X86 *RECOMP_CTX c) {
    wr32(0xae7824u, (uint32_t)(c->r[0]));  /* 009c9495 MOV dword ptr [0xae7824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c949a RET */
}
__attribute__((noinline)) void fn_009c94a0(X86 *RECOMP_CTX c) {
    {   /* 009c94a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c94a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c94a0u; recomp_jump(c, 0x9c94a5u); return;
}
__attribute__((noinline)) void fn_009c94a5(X86 *RECOMP_CTX c) {
    wr32(0xae7808u, (uint32_t)(c->r[0]));  /* 009c94a5 MOV dword ptr [0xae7808],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c94aa RET */
}
__attribute__((noinline)) void fn_009c94b0(X86 *RECOMP_CTX c) {
    {   /* 009c94b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c94b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c94b0u; recomp_jump(c, 0x9c94b5u); return;
}
__attribute__((noinline)) void fn_009c94b5(X86 *RECOMP_CTX c) {
    wr32(0xae77e0u, (uint32_t)(c->r[0]));  /* 009c94b5 MOV dword ptr [0xae77e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c94ba RET */
}
__attribute__((noinline)) void fn_009c94c0(X86 *RECOMP_CTX c) {
    {   /* 009c94c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c94c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c94c0u; recomp_jump(c, 0x9c94c5u); return;
}
__attribute__((noinline)) void fn_009c94c5(X86 *RECOMP_CTX c) {
    wr32(0xae7830u, (uint32_t)(c->r[0]));  /* 009c94c5 MOV dword ptr [0xae7830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c94ca RET */
}
__attribute__((noinline)) void fn_009c94d0(X86 *RECOMP_CTX c) {
    {   /* 009c94d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c94d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c94d0u; recomp_jump(c, 0x9c94d5u); return;
}
__attribute__((noinline)) void fn_009c94d5(X86 *RECOMP_CTX c) {
    wr32(0xae77ecu, (uint32_t)(c->r[0]));  /* 009c94d5 MOV dword ptr [0xae77ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c94da RET */
}
__attribute__((noinline)) void fn_009c94e0(X86 *RECOMP_CTX c) {
    {   /* 009c94e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c94e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c94e0u; recomp_jump(c, 0x9c94e5u); return;
}
__attribute__((noinline)) void fn_009c94e5(X86 *RECOMP_CTX c) {
    wr32(0xae77f4u, (uint32_t)(c->r[0]));  /* 009c94e5 MOV dword ptr [0xae77f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c94ea RET */
}
__attribute__((noinline)) void fn_009c94f0(X86 *RECOMP_CTX c) {
    {   /* 009c94f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c94f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c94f0u; recomp_jump(c, 0x9c94f5u); return;
}
__attribute__((noinline)) void fn_009c94f5(X86 *RECOMP_CTX c) {
    wr32(0xae7834u, (uint32_t)(c->r[0]));  /* 009c94f5 MOV dword ptr [0xae7834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c94fa RET */
}
__attribute__((noinline)) void fn_009c9500(X86 *RECOMP_CTX c) {
    {   /* 009c9500 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9505u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c9500u; recomp_jump(c, 0x9c9505u); return;
}
__attribute__((noinline)) void fn_009c9505(X86 *RECOMP_CTX c) {
    wr32(0xae781cu, (uint32_t)(c->r[0]));  /* 009c9505 MOV dword ptr [0xae781c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c950a RET */
}
__attribute__((noinline)) void fn_009c9510(X86 *RECOMP_CTX c) {
    {   /* 009c9510 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9515u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c9510u; recomp_jump(c, 0x9c9515u); return;
}
__attribute__((noinline)) void fn_009c9515(X86 *RECOMP_CTX c) {
    wr32(0xae77f0u, (uint32_t)(c->r[0]));  /* 009c9515 MOV dword ptr [0xae77f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c951a RET */
}
__attribute__((noinline)) void fn_009c9520(X86 *RECOMP_CTX c) {
    {   /* 009c9520 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9525u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9520u; recomp_jump(c, 0x9c9525u); return;
}
__attribute__((noinline)) void fn_009c9525(X86 *RECOMP_CTX c) {
    wr32(0xae782cu, (uint32_t)(c->r[0]));  /* 009c9525 MOV dword ptr [0xae782c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c952a RET */
}
__attribute__((noinline)) void fn_009c9530(X86 *RECOMP_CTX c) {
    {   /* 009c9530 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9535u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9530u; recomp_jump(c, 0x9c9535u); return;
}
__attribute__((noinline)) void fn_009c9535(X86 *RECOMP_CTX c) {
    wr32(0xae77e8u, (uint32_t)(c->r[0]));  /* 009c9535 MOV dword ptr [0xae77e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c953a RET */
}
__attribute__((noinline)) void fn_009c9540(X86 *RECOMP_CTX c) {
    {   /* 009c9540 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9545u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9540u; recomp_jump(c, 0x9c9545u); return;
}
__attribute__((noinline)) void fn_009c9545(X86 *RECOMP_CTX c) {
    wr32(0xae7804u, (uint32_t)(c->r[0]));  /* 009c9545 MOV dword ptr [0xae7804],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c954a RET */
}
__attribute__((noinline)) void fn_009c9550(X86 *RECOMP_CTX c) {
    {   /* 009c9550 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9555u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9550u; recomp_jump(c, 0x9c9555u); return;
}
__attribute__((noinline)) void fn_009c9555(X86 *RECOMP_CTX c) {
    wr32(0xae7814u, (uint32_t)(c->r[0]));  /* 009c9555 MOV dword ptr [0xae7814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c955a RET */
}
__attribute__((noinline)) void fn_009c9560(X86 *RECOMP_CTX c) {
    {   /* 009c9560 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9565u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9560u; recomp_jump(c, 0x9c9565u); return;
}
__attribute__((noinline)) void fn_009c9565(X86 *RECOMP_CTX c) {
    wr32(0xae7810u, (uint32_t)(c->r[0]));  /* 009c9565 MOV dword ptr [0xae7810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c956a RET */
}
__attribute__((noinline)) void fn_009c9570(X86 *RECOMP_CTX c) {
    {   /* 009c9570 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9575u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9570u; recomp_jump(c, 0x9c9575u); return;
}
__attribute__((noinline)) void fn_009c9575(X86 *RECOMP_CTX c) {
    wr32(0xae7818u, (uint32_t)(c->r[0]));  /* 009c9575 MOV dword ptr [0xae7818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c957a RET */
}
__attribute__((noinline)) void fn_009c9580(X86 *RECOMP_CTX c) {
    {   /* 009c9580 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9585u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9580u; recomp_jump(c, 0x9c9585u); return;
}
__attribute__((noinline)) void fn_009c9585(X86 *RECOMP_CTX c) {
    wr32(0xae780cu, (uint32_t)(c->r[0]));  /* 009c9585 MOV dword ptr [0xae780c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c958a RET */
}
__attribute__((noinline)) void fn_009c9590(X86 *RECOMP_CTX c) {
    {   /* 009c9590 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9595u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9590u; recomp_jump(c, 0x9c9595u); return;
}
__attribute__((noinline)) void fn_009c9595(X86 *RECOMP_CTX c) {
    wr32(0xae77f8u, (uint32_t)(c->r[0]));  /* 009c9595 MOV dword ptr [0xae77f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c959a RET */
}
__attribute__((noinline)) void fn_009c95a0(X86 *RECOMP_CTX c) {
    {   /* 009c95a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c95a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c95a0u; recomp_jump(c, 0x9c95a5u); return;
}
__attribute__((noinline)) void fn_009c95a5(X86 *RECOMP_CTX c) {
    wr32(0xae7820u, (uint32_t)(c->r[0]));  /* 009c95a5 MOV dword ptr [0xae7820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c95aa RET */
}
__attribute__((noinline)) void fn_009c95b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7828u;  /* 009c95b0 MOV ECX,0xae7828 */
    c->eip = 0x9c95b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c95b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c95c0(X86 *RECOMP_CTX c) {
    {   /* 009c95c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c95c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c95c0u; recomp_jump(c, 0x9c95c5u); return;
}
__attribute__((noinline)) void fn_009c95c5(X86 *RECOMP_CTX c) {
    wr32(0xae785cu, (uint32_t)(c->r[0]));  /* 009c95c5 MOV dword ptr [0xae785c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c95ca RET */
}
__attribute__((noinline)) void fn_009c95d0(X86 *RECOMP_CTX c) {
    {   /* 009c95d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c95d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c95d0u; recomp_jump(c, 0x9c95d5u); return;
}
__attribute__((noinline)) void fn_009c95d5(X86 *RECOMP_CTX c) {
    wr32(0xae7840u, (uint32_t)(c->r[0]));  /* 009c95d5 MOV dword ptr [0xae7840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c95da RET */
}
__attribute__((noinline)) void fn_009c95e0(X86 *RECOMP_CTX c) {
    {   /* 009c95e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c95e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c95e0u; recomp_jump(c, 0x9c95e5u); return;
}
__attribute__((noinline)) void fn_009c95e5(X86 *RECOMP_CTX c) {
    wr32(0xae7858u, (uint32_t)(c->r[0]));  /* 009c95e5 MOV dword ptr [0xae7858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c95ea RET */
}
__attribute__((noinline)) void fn_009c95f0(X86 *RECOMP_CTX c) {
    {   /* 009c95f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c95f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c95f0u; recomp_jump(c, 0x9c95f5u); return;
}
__attribute__((noinline)) void fn_009c95f5(X86 *RECOMP_CTX c) {
    wr32(0xae7880u, (uint32_t)(c->r[0]));  /* 009c95f5 MOV dword ptr [0xae7880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c95fa RET */
}
__attribute__((noinline)) void fn_009c9600(X86 *RECOMP_CTX c) {
    {   /* 009c9600 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9605u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9600u; recomp_jump(c, 0x9c9605u); return;
}
__attribute__((noinline)) void fn_009c9605(X86 *RECOMP_CTX c) {
    wr32(0xae7864u, (uint32_t)(c->r[0]));  /* 009c9605 MOV dword ptr [0xae7864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c960a RET */
}
__attribute__((noinline)) void fn_009c9610(X86 *RECOMP_CTX c) {
    {   /* 009c9610 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9615u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9610u; recomp_jump(c, 0x9c9615u); return;
}
__attribute__((noinline)) void fn_009c9615(X86 *RECOMP_CTX c) {
    wr32(0xae783cu, (uint32_t)(c->r[0]));  /* 009c9615 MOV dword ptr [0xae783c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c961a RET */
}
__attribute__((noinline)) void fn_009c9620(X86 *RECOMP_CTX c) {
    {   /* 009c9620 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9625u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9620u; recomp_jump(c, 0x9c9625u); return;
}
__attribute__((noinline)) void fn_009c9625(X86 *RECOMP_CTX c) {
    wr32(0xae788cu, (uint32_t)(c->r[0]));  /* 009c9625 MOV dword ptr [0xae788c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c962a RET */
}
__attribute__((noinline)) void fn_009c9630(X86 *RECOMP_CTX c) {
    {   /* 009c9630 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9635u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9630u; recomp_jump(c, 0x9c9635u); return;
}
__attribute__((noinline)) void fn_009c9635(X86 *RECOMP_CTX c) {
    wr32(0xae7848u, (uint32_t)(c->r[0]));  /* 009c9635 MOV dword ptr [0xae7848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c963a RET */
}
__attribute__((noinline)) void fn_009c9640(X86 *RECOMP_CTX c) {
    {   /* 009c9640 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9645u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9640u; recomp_jump(c, 0x9c9645u); return;
}
__attribute__((noinline)) void fn_009c9645(X86 *RECOMP_CTX c) {
    wr32(0xae7850u, (uint32_t)(c->r[0]));  /* 009c9645 MOV dword ptr [0xae7850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c964a RET */
}
__attribute__((noinline)) void fn_009c9650(X86 *RECOMP_CTX c) {
    {   /* 009c9650 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9655u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9650u; recomp_jump(c, 0x9c9655u); return;
}
__attribute__((noinline)) void fn_009c9655(X86 *RECOMP_CTX c) {
    wr32(0xae7890u, (uint32_t)(c->r[0]));  /* 009c9655 MOV dword ptr [0xae7890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c965a RET */
}
__attribute__((noinline)) void fn_009c9660(X86 *RECOMP_CTX c) {
    {   /* 009c9660 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9665u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c9660u; recomp_jump(c, 0x9c9665u); return;
}
__attribute__((noinline)) void fn_009c9665(X86 *RECOMP_CTX c) {
    wr32(0xae7878u, (uint32_t)(c->r[0]));  /* 009c9665 MOV dword ptr [0xae7878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c966a RET */
}
__attribute__((noinline)) void fn_009c9670(X86 *RECOMP_CTX c) {
    {   /* 009c9670 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9675u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c9670u; recomp_jump(c, 0x9c9675u); return;
}
__attribute__((noinline)) void fn_009c9675(X86 *RECOMP_CTX c) {
    wr32(0xae784cu, (uint32_t)(c->r[0]));  /* 009c9675 MOV dword ptr [0xae784c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c967a RET */
}
__attribute__((noinline)) void fn_009c9680(X86 *RECOMP_CTX c) {
    {   /* 009c9680 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9685u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9680u; recomp_jump(c, 0x9c9685u); return;
}
__attribute__((noinline)) void fn_009c9685(X86 *RECOMP_CTX c) {
    wr32(0xae7888u, (uint32_t)(c->r[0]));  /* 009c9685 MOV dword ptr [0xae7888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c968a RET */
}
__attribute__((noinline)) void fn_009c9690(X86 *RECOMP_CTX c) {
    {   /* 009c9690 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9695u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9690u; recomp_jump(c, 0x9c9695u); return;
}
__attribute__((noinline)) void fn_009c9695(X86 *RECOMP_CTX c) {
    wr32(0xae7844u, (uint32_t)(c->r[0]));  /* 009c9695 MOV dword ptr [0xae7844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c969a RET */
}
__attribute__((noinline)) void fn_009c96a0(X86 *RECOMP_CTX c) {
    {   /* 009c96a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c96a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c96a0u; recomp_jump(c, 0x9c96a5u); return;
}
__attribute__((noinline)) void fn_009c96a5(X86 *RECOMP_CTX c) {
    wr32(0xae7860u, (uint32_t)(c->r[0]));  /* 009c96a5 MOV dword ptr [0xae7860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c96aa RET */
}
__attribute__((noinline)) void fn_009c96b0(X86 *RECOMP_CTX c) {
    {   /* 009c96b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c96b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c96b0u; recomp_jump(c, 0x9c96b5u); return;
}
__attribute__((noinline)) void fn_009c96b5(X86 *RECOMP_CTX c) {
    wr32(0xae7870u, (uint32_t)(c->r[0]));  /* 009c96b5 MOV dword ptr [0xae7870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c96ba RET */
}
__attribute__((noinline)) void fn_009c96c0(X86 *RECOMP_CTX c) {
    {   /* 009c96c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c96c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c96c0u; recomp_jump(c, 0x9c96c5u); return;
}
__attribute__((noinline)) void fn_009c96c5(X86 *RECOMP_CTX c) {
    wr32(0xae786cu, (uint32_t)(c->r[0]));  /* 009c96c5 MOV dword ptr [0xae786c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c96ca RET */
}
__attribute__((noinline)) void fn_009c96d0(X86 *RECOMP_CTX c) {
    {   /* 009c96d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c96d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c96d0u; recomp_jump(c, 0x9c96d5u); return;
}
__attribute__((noinline)) void fn_009c96d5(X86 *RECOMP_CTX c) {
    wr32(0xae7874u, (uint32_t)(c->r[0]));  /* 009c96d5 MOV dword ptr [0xae7874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c96da RET */
}
__attribute__((noinline)) void fn_009c96e0(X86 *RECOMP_CTX c) {
    {   /* 009c96e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c96e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c96e0u; recomp_jump(c, 0x9c96e5u); return;
}
__attribute__((noinline)) void fn_009c96e5(X86 *RECOMP_CTX c) {
    wr32(0xae7868u, (uint32_t)(c->r[0]));  /* 009c96e5 MOV dword ptr [0xae7868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c96ea RET */
}
__attribute__((noinline)) void fn_009c96f0(X86 *RECOMP_CTX c) {
    {   /* 009c96f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c96f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c96f0u; recomp_jump(c, 0x9c96f5u); return;
}
__attribute__((noinline)) void fn_009c96f5(X86 *RECOMP_CTX c) {
    wr32(0xae7854u, (uint32_t)(c->r[0]));  /* 009c96f5 MOV dword ptr [0xae7854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c96fa RET */
}
__attribute__((noinline)) void fn_009c9700(X86 *RECOMP_CTX c) {
    {   /* 009c9700 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9705u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9700u; recomp_jump(c, 0x9c9705u); return;
}
__attribute__((noinline)) void fn_009c9705(X86 *RECOMP_CTX c) {
    wr32(0xae787cu, (uint32_t)(c->r[0]));  /* 009c9705 MOV dword ptr [0xae787c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c970a RET */
}
__attribute__((noinline)) void fn_009c9710(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7884u;  /* 009c9710 MOV ECX,0xae7884 */
    c->eip = 0x9c9715u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9715 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9720(X86 *RECOMP_CTX c) {
    {   /* 009c9720 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9725u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9720u; recomp_jump(c, 0x9c9725u); return;
}
__attribute__((noinline)) void fn_009c9725(X86 *RECOMP_CTX c) {
    wr32(0xae78b8u, (uint32_t)(c->r[0]));  /* 009c9725 MOV dword ptr [0xae78b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c972a RET */
}
__attribute__((noinline)) void fn_009c9730(X86 *RECOMP_CTX c) {
    {   /* 009c9730 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9735u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9730u; recomp_jump(c, 0x9c9735u); return;
}
__attribute__((noinline)) void fn_009c9735(X86 *RECOMP_CTX c) {
    wr32(0xae789cu, (uint32_t)(c->r[0]));  /* 009c9735 MOV dword ptr [0xae789c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c973a RET */
}
__attribute__((noinline)) void fn_009c9740(X86 *RECOMP_CTX c) {
    {   /* 009c9740 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9745u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9740u; recomp_jump(c, 0x9c9745u); return;
}
__attribute__((noinline)) void fn_009c9745(X86 *RECOMP_CTX c) {
    wr32(0xae78b4u, (uint32_t)(c->r[0]));  /* 009c9745 MOV dword ptr [0xae78b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c974a RET */
}
__attribute__((noinline)) void fn_009c9750(X86 *RECOMP_CTX c) {
    {   /* 009c9750 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9755u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9750u; recomp_jump(c, 0x9c9755u); return;
}
__attribute__((noinline)) void fn_009c9755(X86 *RECOMP_CTX c) {
    wr32(0xae78dcu, (uint32_t)(c->r[0]));  /* 009c9755 MOV dword ptr [0xae78dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c975a RET */
}
__attribute__((noinline)) void fn_009c9760(X86 *RECOMP_CTX c) {
    {   /* 009c9760 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9765u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9760u; recomp_jump(c, 0x9c9765u); return;
}
__attribute__((noinline)) void fn_009c9765(X86 *RECOMP_CTX c) {
    wr32(0xae78c0u, (uint32_t)(c->r[0]));  /* 009c9765 MOV dword ptr [0xae78c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c976a RET */
}
__attribute__((noinline)) void fn_009c9770(X86 *RECOMP_CTX c) {
    {   /* 009c9770 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9775u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9770u; recomp_jump(c, 0x9c9775u); return;
}
__attribute__((noinline)) void fn_009c9775(X86 *RECOMP_CTX c) {
    wr32(0xae7898u, (uint32_t)(c->r[0]));  /* 009c9775 MOV dword ptr [0xae7898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c977a RET */
}
__attribute__((noinline)) void fn_009c9780(X86 *RECOMP_CTX c) {
    {   /* 009c9780 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9785u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9780u; recomp_jump(c, 0x9c9785u); return;
}
__attribute__((noinline)) void fn_009c9785(X86 *RECOMP_CTX c) {
    wr32(0xae78e8u, (uint32_t)(c->r[0]));  /* 009c9785 MOV dword ptr [0xae78e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c978a RET */
}
__attribute__((noinline)) void fn_009c9790(X86 *RECOMP_CTX c) {
    {   /* 009c9790 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9795u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9790u; recomp_jump(c, 0x9c9795u); return;
}
__attribute__((noinline)) void fn_009c9795(X86 *RECOMP_CTX c) {
    wr32(0xae78a4u, (uint32_t)(c->r[0]));  /* 009c9795 MOV dword ptr [0xae78a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c979a RET */
}
__attribute__((noinline)) void fn_009c97a0(X86 *RECOMP_CTX c) {
    {   /* 009c97a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c97a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c97a0u; recomp_jump(c, 0x9c97a5u); return;
}
__attribute__((noinline)) void fn_009c97a5(X86 *RECOMP_CTX c) {
    wr32(0xae78acu, (uint32_t)(c->r[0]));  /* 009c97a5 MOV dword ptr [0xae78ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c97aa RET */
}
__attribute__((noinline)) void fn_009c97b0(X86 *RECOMP_CTX c) {
    {   /* 009c97b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c97b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c97b0u; recomp_jump(c, 0x9c97b5u); return;
}
__attribute__((noinline)) void fn_009c97b5(X86 *RECOMP_CTX c) {
    wr32(0xae78ecu, (uint32_t)(c->r[0]));  /* 009c97b5 MOV dword ptr [0xae78ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c97ba RET */
}
__attribute__((noinline)) void fn_009c97c0(X86 *RECOMP_CTX c) {
    {   /* 009c97c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c97c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c97c0u; recomp_jump(c, 0x9c97c5u); return;
}
__attribute__((noinline)) void fn_009c97c5(X86 *RECOMP_CTX c) {
    wr32(0xae78d4u, (uint32_t)(c->r[0]));  /* 009c97c5 MOV dword ptr [0xae78d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c97ca RET */
}
__attribute__((noinline)) void fn_009c97d0(X86 *RECOMP_CTX c) {
    {   /* 009c97d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c97d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c97d0u; recomp_jump(c, 0x9c97d5u); return;
}
__attribute__((noinline)) void fn_009c97d5(X86 *RECOMP_CTX c) {
    wr32(0xae78a8u, (uint32_t)(c->r[0]));  /* 009c97d5 MOV dword ptr [0xae78a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c97da RET */
}
__attribute__((noinline)) void fn_009c97e0(X86 *RECOMP_CTX c) {
    {   /* 009c97e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c97e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c97e0u; recomp_jump(c, 0x9c97e5u); return;
}
__attribute__((noinline)) void fn_009c97e5(X86 *RECOMP_CTX c) {
    wr32(0xae78e4u, (uint32_t)(c->r[0]));  /* 009c97e5 MOV dword ptr [0xae78e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c97ea RET */
}
__attribute__((noinline)) void fn_009c97f0(X86 *RECOMP_CTX c) {
    {   /* 009c97f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c97f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c97f0u; recomp_jump(c, 0x9c97f5u); return;
}
__attribute__((noinline)) void fn_009c97f5(X86 *RECOMP_CTX c) {
    wr32(0xae78a0u, (uint32_t)(c->r[0]));  /* 009c97f5 MOV dword ptr [0xae78a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c97fa RET */
}
__attribute__((noinline)) void fn_009c9800(X86 *RECOMP_CTX c) {
    {   /* 009c9800 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9805u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9800u; recomp_jump(c, 0x9c9805u); return;
}
__attribute__((noinline)) void fn_009c9805(X86 *RECOMP_CTX c) {
    wr32(0xae78bcu, (uint32_t)(c->r[0]));  /* 009c9805 MOV dword ptr [0xae78bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c980a RET */
}
__attribute__((noinline)) void fn_009c9810(X86 *RECOMP_CTX c) {
    {   /* 009c9810 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9815u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9810u; recomp_jump(c, 0x9c9815u); return;
}
__attribute__((noinline)) void fn_009c9815(X86 *RECOMP_CTX c) {
    wr32(0xae78ccu, (uint32_t)(c->r[0]));  /* 009c9815 MOV dword ptr [0xae78cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c981a RET */
}
__attribute__((noinline)) void fn_009c9820(X86 *RECOMP_CTX c) {
    {   /* 009c9820 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9825u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9820u; recomp_jump(c, 0x9c9825u); return;
}
__attribute__((noinline)) void fn_009c9825(X86 *RECOMP_CTX c) {
    wr32(0xae78c8u, (uint32_t)(c->r[0]));  /* 009c9825 MOV dword ptr [0xae78c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c982a RET */
}
__attribute__((noinline)) void fn_009c9830(X86 *RECOMP_CTX c) {
    {   /* 009c9830 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9835u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9830u; recomp_jump(c, 0x9c9835u); return;
}
__attribute__((noinline)) void fn_009c9835(X86 *RECOMP_CTX c) {
    wr32(0xae78d0u, (uint32_t)(c->r[0]));  /* 009c9835 MOV dword ptr [0xae78d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c983a RET */
}
__attribute__((noinline)) void fn_009c9840(X86 *RECOMP_CTX c) {
    {   /* 009c9840 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9845u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9840u; recomp_jump(c, 0x9c9845u); return;
}
__attribute__((noinline)) void fn_009c9845(X86 *RECOMP_CTX c) {
    wr32(0xae78c4u, (uint32_t)(c->r[0]));  /* 009c9845 MOV dword ptr [0xae78c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c984a RET */
}
__attribute__((noinline)) void fn_009c9850(X86 *RECOMP_CTX c) {
    {   /* 009c9850 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9855u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9850u; recomp_jump(c, 0x9c9855u); return;
}
__attribute__((noinline)) void fn_009c9855(X86 *RECOMP_CTX c) {
    wr32(0xae78b0u, (uint32_t)(c->r[0]));  /* 009c9855 MOV dword ptr [0xae78b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c985a RET */
}
__attribute__((noinline)) void fn_009c9860(X86 *RECOMP_CTX c) {
    {   /* 009c9860 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9865u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9860u; recomp_jump(c, 0x9c9865u); return;
}
__attribute__((noinline)) void fn_009c9865(X86 *RECOMP_CTX c) {
    wr32(0xae78d8u, (uint32_t)(c->r[0]));  /* 009c9865 MOV dword ptr [0xae78d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c986a RET */
}
__attribute__((noinline)) void fn_009c9870(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae78e0u;  /* 009c9870 MOV ECX,0xae78e0 */
    c->eip = 0x9c9875u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9875 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9880(X86 *RECOMP_CTX c) {
    {   /* 009c9880 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9885u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9880u; recomp_jump(c, 0x9c9885u); return;
}
__attribute__((noinline)) void fn_009c9885(X86 *RECOMP_CTX c) {
    wr32(0xae7914u, (uint32_t)(c->r[0]));  /* 009c9885 MOV dword ptr [0xae7914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c988a RET */
}
__attribute__((noinline)) void fn_009c9890(X86 *RECOMP_CTX c) {
    {   /* 009c9890 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9895u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9890u; recomp_jump(c, 0x9c9895u); return;
}
__attribute__((noinline)) void fn_009c9895(X86 *RECOMP_CTX c) {
    wr32(0xae78f8u, (uint32_t)(c->r[0]));  /* 009c9895 MOV dword ptr [0xae78f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c989a RET */
}
__attribute__((noinline)) void fn_009c98a0(X86 *RECOMP_CTX c) {
    {   /* 009c98a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c98a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c98a0u; recomp_jump(c, 0x9c98a5u); return;
}
__attribute__((noinline)) void fn_009c98a5(X86 *RECOMP_CTX c) {
    wr32(0xae7910u, (uint32_t)(c->r[0]));  /* 009c98a5 MOV dword ptr [0xae7910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c98aa RET */
}
__attribute__((noinline)) void fn_009c98b0(X86 *RECOMP_CTX c) {
    {   /* 009c98b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c98b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c98b0u; recomp_jump(c, 0x9c98b5u); return;
}
__attribute__((noinline)) void fn_009c98b5(X86 *RECOMP_CTX c) {
    wr32(0xae7938u, (uint32_t)(c->r[0]));  /* 009c98b5 MOV dword ptr [0xae7938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c98ba RET */
}
__attribute__((noinline)) void fn_009c98c0(X86 *RECOMP_CTX c) {
    {   /* 009c98c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c98c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c98c0u; recomp_jump(c, 0x9c98c5u); return;
}
__attribute__((noinline)) void fn_009c98c5(X86 *RECOMP_CTX c) {
    wr32(0xae791cu, (uint32_t)(c->r[0]));  /* 009c98c5 MOV dword ptr [0xae791c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c98ca RET */
}
__attribute__((noinline)) void fn_009c98d0(X86 *RECOMP_CTX c) {
    {   /* 009c98d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c98d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c98d0u; recomp_jump(c, 0x9c98d5u); return;
}
__attribute__((noinline)) void fn_009c98d5(X86 *RECOMP_CTX c) {
    wr32(0xae78f4u, (uint32_t)(c->r[0]));  /* 009c98d5 MOV dword ptr [0xae78f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c98da RET */
}
__attribute__((noinline)) void fn_009c98e0(X86 *RECOMP_CTX c) {
    {   /* 009c98e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c98e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c98e0u; recomp_jump(c, 0x9c98e5u); return;
}
__attribute__((noinline)) void fn_009c98e5(X86 *RECOMP_CTX c) {
    wr32(0xae7944u, (uint32_t)(c->r[0]));  /* 009c98e5 MOV dword ptr [0xae7944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c98ea RET */
}
__attribute__((noinline)) void fn_009c98f0(X86 *RECOMP_CTX c) {
    {   /* 009c98f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c98f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c98f0u; recomp_jump(c, 0x9c98f5u); return;
}
__attribute__((noinline)) void fn_009c98f5(X86 *RECOMP_CTX c) {
    wr32(0xae7900u, (uint32_t)(c->r[0]));  /* 009c98f5 MOV dword ptr [0xae7900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c98fa RET */
}
__attribute__((noinline)) void fn_009c9900(X86 *RECOMP_CTX c) {
    {   /* 009c9900 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9905u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9900u; recomp_jump(c, 0x9c9905u); return;
}
__attribute__((noinline)) void fn_009c9905(X86 *RECOMP_CTX c) {
    wr32(0xae7908u, (uint32_t)(c->r[0]));  /* 009c9905 MOV dword ptr [0xae7908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c990a RET */
}
__attribute__((noinline)) void fn_009c9910(X86 *RECOMP_CTX c) {
    {   /* 009c9910 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9915u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9910u; recomp_jump(c, 0x9c9915u); return;
}
__attribute__((noinline)) void fn_009c9915(X86 *RECOMP_CTX c) {
    wr32(0xae7948u, (uint32_t)(c->r[0]));  /* 009c9915 MOV dword ptr [0xae7948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c991a RET */
}
__attribute__((noinline)) void fn_009c9920(X86 *RECOMP_CTX c) {
    {   /* 009c9920 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9925u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c9920u; recomp_jump(c, 0x9c9925u); return;
}
__attribute__((noinline)) void fn_009c9925(X86 *RECOMP_CTX c) {
    wr32(0xae7930u, (uint32_t)(c->r[0]));  /* 009c9925 MOV dword ptr [0xae7930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c992a RET */
}
__attribute__((noinline)) void fn_009c9930(X86 *RECOMP_CTX c) {
    {   /* 009c9930 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9935u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c9930u; recomp_jump(c, 0x9c9935u); return;
}
__attribute__((noinline)) void fn_009c9935(X86 *RECOMP_CTX c) {
    wr32(0xae7904u, (uint32_t)(c->r[0]));  /* 009c9935 MOV dword ptr [0xae7904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c993a RET */
}
__attribute__((noinline)) void fn_009c9940(X86 *RECOMP_CTX c) {
    {   /* 009c9940 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9945u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9940u; recomp_jump(c, 0x9c9945u); return;
}
__attribute__((noinline)) void fn_009c9945(X86 *RECOMP_CTX c) {
    wr32(0xae7940u, (uint32_t)(c->r[0]));  /* 009c9945 MOV dword ptr [0xae7940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c994a RET */
}
__attribute__((noinline)) void fn_009c9950(X86 *RECOMP_CTX c) {
    {   /* 009c9950 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9955u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9950u; recomp_jump(c, 0x9c9955u); return;
}
__attribute__((noinline)) void fn_009c9955(X86 *RECOMP_CTX c) {
    wr32(0xae78fcu, (uint32_t)(c->r[0]));  /* 009c9955 MOV dword ptr [0xae78fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c995a RET */
}
__attribute__((noinline)) void fn_009c9960(X86 *RECOMP_CTX c) {
    {   /* 009c9960 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9965u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9960u; recomp_jump(c, 0x9c9965u); return;
}
__attribute__((noinline)) void fn_009c9965(X86 *RECOMP_CTX c) {
    wr32(0xae7918u, (uint32_t)(c->r[0]));  /* 009c9965 MOV dword ptr [0xae7918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c996a RET */
}
__attribute__((noinline)) void fn_009c9970(X86 *RECOMP_CTX c) {
    {   /* 009c9970 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9975u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9970u; recomp_jump(c, 0x9c9975u); return;
}
__attribute__((noinline)) void fn_009c9975(X86 *RECOMP_CTX c) {
    wr32(0xae7928u, (uint32_t)(c->r[0]));  /* 009c9975 MOV dword ptr [0xae7928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c997a RET */
}
__attribute__((noinline)) void fn_009c9980(X86 *RECOMP_CTX c) {
    {   /* 009c9980 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9985u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9980u; recomp_jump(c, 0x9c9985u); return;
}
__attribute__((noinline)) void fn_009c9985(X86 *RECOMP_CTX c) {
    wr32(0xae7924u, (uint32_t)(c->r[0]));  /* 009c9985 MOV dword ptr [0xae7924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c998a RET */
}
__attribute__((noinline)) void fn_009c9990(X86 *RECOMP_CTX c) {
    {   /* 009c9990 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9995u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9990u; recomp_jump(c, 0x9c9995u); return;
}
__attribute__((noinline)) void fn_009c9995(X86 *RECOMP_CTX c) {
    wr32(0xae792cu, (uint32_t)(c->r[0]));  /* 009c9995 MOV dword ptr [0xae792c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c999a RET */
}
__attribute__((noinline)) void fn_009c99a0(X86 *RECOMP_CTX c) {
    {   /* 009c99a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c99a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c99a0u; recomp_jump(c, 0x9c99a5u); return;
}
__attribute__((noinline)) void fn_009c99a5(X86 *RECOMP_CTX c) {
    wr32(0xae7920u, (uint32_t)(c->r[0]));  /* 009c99a5 MOV dword ptr [0xae7920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c99aa RET */
}
__attribute__((noinline)) void fn_009c99b0(X86 *RECOMP_CTX c) {
    {   /* 009c99b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c99b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c99b0u; recomp_jump(c, 0x9c99b5u); return;
}
__attribute__((noinline)) void fn_009c99b5(X86 *RECOMP_CTX c) {
    wr32(0xae790cu, (uint32_t)(c->r[0]));  /* 009c99b5 MOV dword ptr [0xae790c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c99ba RET */
}
__attribute__((noinline)) void fn_009c99c0(X86 *RECOMP_CTX c) {
    {   /* 009c99c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c99c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c99c0u; recomp_jump(c, 0x9c99c5u); return;
}
__attribute__((noinline)) void fn_009c99c5(X86 *RECOMP_CTX c) {
    wr32(0xae7934u, (uint32_t)(c->r[0]));  /* 009c99c5 MOV dword ptr [0xae7934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c99ca RET */
}
__attribute__((noinline)) void fn_009c99d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae793cu;  /* 009c99d0 MOV ECX,0xae793c */
    c->eip = 0x9c99d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c99d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c99e0(X86 *RECOMP_CTX c) {
    {   /* 009c99e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c99e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c99e0u; recomp_jump(c, 0x9c99e5u); return;
}
__attribute__((noinline)) void fn_009c99e5(X86 *RECOMP_CTX c) {
    wr32(0xae7970u, (uint32_t)(c->r[0]));  /* 009c99e5 MOV dword ptr [0xae7970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c99ea RET */
}
__attribute__((noinline)) void fn_009c99f0(X86 *RECOMP_CTX c) {
    {   /* 009c99f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c99f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c99f0u; recomp_jump(c, 0x9c99f5u); return;
}
__attribute__((noinline)) void fn_009c99f5(X86 *RECOMP_CTX c) {
    wr32(0xae7954u, (uint32_t)(c->r[0]));  /* 009c99f5 MOV dword ptr [0xae7954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c99fa RET */
}
__attribute__((noinline)) void fn_009c9a00(X86 *RECOMP_CTX c) {
    {   /* 009c9a00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9a00u; recomp_jump(c, 0x9c9a05u); return;
}
__attribute__((noinline)) void fn_009c9a05(X86 *RECOMP_CTX c) {
    wr32(0xae796cu, (uint32_t)(c->r[0]));  /* 009c9a05 MOV dword ptr [0xae796c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a0a RET */
}
__attribute__((noinline)) void fn_009c9a10(X86 *RECOMP_CTX c) {
    {   /* 009c9a10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9a10u; recomp_jump(c, 0x9c9a15u); return;
}
__attribute__((noinline)) void fn_009c9a15(X86 *RECOMP_CTX c) {
    wr32(0xae7994u, (uint32_t)(c->r[0]));  /* 009c9a15 MOV dword ptr [0xae7994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a1a RET */
}
__attribute__((noinline)) void fn_009c9a20(X86 *RECOMP_CTX c) {
    {   /* 009c9a20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9a20u; recomp_jump(c, 0x9c9a25u); return;
}
__attribute__((noinline)) void fn_009c9a25(X86 *RECOMP_CTX c) {
    wr32(0xae7978u, (uint32_t)(c->r[0]));  /* 009c9a25 MOV dword ptr [0xae7978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a2a RET */
}
__attribute__((noinline)) void fn_009c9a30(X86 *RECOMP_CTX c) {
    {   /* 009c9a30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9a30u; recomp_jump(c, 0x9c9a35u); return;
}
__attribute__((noinline)) void fn_009c9a35(X86 *RECOMP_CTX c) {
    wr32(0xae7950u, (uint32_t)(c->r[0]));  /* 009c9a35 MOV dword ptr [0xae7950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a3a RET */
}
__attribute__((noinline)) void fn_009c9a40(X86 *RECOMP_CTX c) {
    {   /* 009c9a40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9a40u; recomp_jump(c, 0x9c9a45u); return;
}
__attribute__((noinline)) void fn_009c9a45(X86 *RECOMP_CTX c) {
    wr32(0xae79a0u, (uint32_t)(c->r[0]));  /* 009c9a45 MOV dword ptr [0xae79a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a4a RET */
}
__attribute__((noinline)) void fn_009c9a50(X86 *RECOMP_CTX c) {
    {   /* 009c9a50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9a50u; recomp_jump(c, 0x9c9a55u); return;
}
__attribute__((noinline)) void fn_009c9a55(X86 *RECOMP_CTX c) {
    wr32(0xae795cu, (uint32_t)(c->r[0]));  /* 009c9a55 MOV dword ptr [0xae795c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a5a RET */
}
__attribute__((noinline)) void fn_009c9a60(X86 *RECOMP_CTX c) {
    {   /* 009c9a60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9a60u; recomp_jump(c, 0x9c9a65u); return;
}
__attribute__((noinline)) void fn_009c9a65(X86 *RECOMP_CTX c) {
    wr32(0xae7964u, (uint32_t)(c->r[0]));  /* 009c9a65 MOV dword ptr [0xae7964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a6a RET */
}
__attribute__((noinline)) void fn_009c9a70(X86 *RECOMP_CTX c) {
    {   /* 009c9a70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9a70u; recomp_jump(c, 0x9c9a75u); return;
}
__attribute__((noinline)) void fn_009c9a75(X86 *RECOMP_CTX c) {
    wr32(0xae79a4u, (uint32_t)(c->r[0]));  /* 009c9a75 MOV dword ptr [0xae79a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a7a RET */
}
__attribute__((noinline)) void fn_009c9a80(X86 *RECOMP_CTX c) {
    {   /* 009c9a80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c9a80u; recomp_jump(c, 0x9c9a85u); return;
}
__attribute__((noinline)) void fn_009c9a85(X86 *RECOMP_CTX c) {
    wr32(0xae798cu, (uint32_t)(c->r[0]));  /* 009c9a85 MOV dword ptr [0xae798c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a8a RET */
}
__attribute__((noinline)) void fn_009c9a90(X86 *RECOMP_CTX c) {
    {   /* 009c9a90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9a95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c9a90u; recomp_jump(c, 0x9c9a95u); return;
}
__attribute__((noinline)) void fn_009c9a95(X86 *RECOMP_CTX c) {
    wr32(0xae7960u, (uint32_t)(c->r[0]));  /* 009c9a95 MOV dword ptr [0xae7960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9a9a RET */
}
__attribute__((noinline)) void fn_009c9aa0(X86 *RECOMP_CTX c) {
    {   /* 009c9aa0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9aa5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9aa0u; recomp_jump(c, 0x9c9aa5u); return;
}
__attribute__((noinline)) void fn_009c9aa5(X86 *RECOMP_CTX c) {
    wr32(0xae799cu, (uint32_t)(c->r[0]));  /* 009c9aa5 MOV dword ptr [0xae799c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9aaa RET */
}
__attribute__((noinline)) void fn_009c9ab0(X86 *RECOMP_CTX c) {
    {   /* 009c9ab0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ab5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9ab0u; recomp_jump(c, 0x9c9ab5u); return;
}
__attribute__((noinline)) void fn_009c9ab5(X86 *RECOMP_CTX c) {
    wr32(0xae7958u, (uint32_t)(c->r[0]));  /* 009c9ab5 MOV dword ptr [0xae7958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9aba RET */
}
__attribute__((noinline)) void fn_009c9ac0(X86 *RECOMP_CTX c) {
    {   /* 009c9ac0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ac5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9ac0u; recomp_jump(c, 0x9c9ac5u); return;
}
__attribute__((noinline)) void fn_009c9ac5(X86 *RECOMP_CTX c) {
    wr32(0xae7974u, (uint32_t)(c->r[0]));  /* 009c9ac5 MOV dword ptr [0xae7974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9aca RET */
}
__attribute__((noinline)) void fn_009c9ad0(X86 *RECOMP_CTX c) {
    {   /* 009c9ad0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ad5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9ad0u; recomp_jump(c, 0x9c9ad5u); return;
}
__attribute__((noinline)) void fn_009c9ad5(X86 *RECOMP_CTX c) {
    wr32(0xae7984u, (uint32_t)(c->r[0]));  /* 009c9ad5 MOV dword ptr [0xae7984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9ada RET */
}
__attribute__((noinline)) void fn_009c9ae0(X86 *RECOMP_CTX c) {
    {   /* 009c9ae0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ae5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9ae0u; recomp_jump(c, 0x9c9ae5u); return;
}
__attribute__((noinline)) void fn_009c9ae5(X86 *RECOMP_CTX c) {
    wr32(0xae7980u, (uint32_t)(c->r[0]));  /* 009c9ae5 MOV dword ptr [0xae7980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9aea RET */
}
__attribute__((noinline)) void fn_009c9af0(X86 *RECOMP_CTX c) {
    {   /* 009c9af0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9af5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9af0u; recomp_jump(c, 0x9c9af5u); return;
}
__attribute__((noinline)) void fn_009c9af5(X86 *RECOMP_CTX c) {
    wr32(0xae7988u, (uint32_t)(c->r[0]));  /* 009c9af5 MOV dword ptr [0xae7988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9afa RET */
}
__attribute__((noinline)) void fn_009c9b00(X86 *RECOMP_CTX c) {
    {   /* 009c9b00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9b00u; recomp_jump(c, 0x9c9b05u); return;
}
__attribute__((noinline)) void fn_009c9b05(X86 *RECOMP_CTX c) {
    wr32(0xae797cu, (uint32_t)(c->r[0]));  /* 009c9b05 MOV dword ptr [0xae797c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b0a RET */
}
__attribute__((noinline)) void fn_009c9b10(X86 *RECOMP_CTX c) {
    {   /* 009c9b10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9b10u; recomp_jump(c, 0x9c9b15u); return;
}
__attribute__((noinline)) void fn_009c9b15(X86 *RECOMP_CTX c) {
    wr32(0xae7968u, (uint32_t)(c->r[0]));  /* 009c9b15 MOV dword ptr [0xae7968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b1a RET */
}
__attribute__((noinline)) void fn_009c9b20(X86 *RECOMP_CTX c) {
    {   /* 009c9b20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9b20u; recomp_jump(c, 0x9c9b25u); return;
}
__attribute__((noinline)) void fn_009c9b25(X86 *RECOMP_CTX c) {
    wr32(0xae7990u, (uint32_t)(c->r[0]));  /* 009c9b25 MOV dword ptr [0xae7990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b2a RET */
}
__attribute__((noinline)) void fn_009c9b30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7998u;  /* 009c9b30 MOV ECX,0xae7998 */
    c->eip = 0x9c9b35u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9b35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9b40(X86 *RECOMP_CTX c) {
    {   /* 009c9b40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9b40u; recomp_jump(c, 0x9c9b45u); return;
}
__attribute__((noinline)) void fn_009c9b45(X86 *RECOMP_CTX c) {
    wr32(0xae79ccu, (uint32_t)(c->r[0]));  /* 009c9b45 MOV dword ptr [0xae79cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b4a RET */
}
__attribute__((noinline)) void fn_009c9b50(X86 *RECOMP_CTX c) {
    {   /* 009c9b50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9b50u; recomp_jump(c, 0x9c9b55u); return;
}
__attribute__((noinline)) void fn_009c9b55(X86 *RECOMP_CTX c) {
    wr32(0xae79b0u, (uint32_t)(c->r[0]));  /* 009c9b55 MOV dword ptr [0xae79b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b5a RET */
}
__attribute__((noinline)) void fn_009c9b60(X86 *RECOMP_CTX c) {
    {   /* 009c9b60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9b60u; recomp_jump(c, 0x9c9b65u); return;
}
__attribute__((noinline)) void fn_009c9b65(X86 *RECOMP_CTX c) {
    wr32(0xae79c8u, (uint32_t)(c->r[0]));  /* 009c9b65 MOV dword ptr [0xae79c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b6a RET */
}
__attribute__((noinline)) void fn_009c9b70(X86 *RECOMP_CTX c) {
    {   /* 009c9b70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9b70u; recomp_jump(c, 0x9c9b75u); return;
}
__attribute__((noinline)) void fn_009c9b75(X86 *RECOMP_CTX c) {
    wr32(0xae79f0u, (uint32_t)(c->r[0]));  /* 009c9b75 MOV dword ptr [0xae79f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b7a RET */
}
__attribute__((noinline)) void fn_009c9b80(X86 *RECOMP_CTX c) {
    {   /* 009c9b80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9b80u; recomp_jump(c, 0x9c9b85u); return;
}
__attribute__((noinline)) void fn_009c9b85(X86 *RECOMP_CTX c) {
    wr32(0xae79d4u, (uint32_t)(c->r[0]));  /* 009c9b85 MOV dword ptr [0xae79d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b8a RET */
}
__attribute__((noinline)) void fn_009c9b90(X86 *RECOMP_CTX c) {
    {   /* 009c9b90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9b95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9b90u; recomp_jump(c, 0x9c9b95u); return;
}
__attribute__((noinline)) void fn_009c9b95(X86 *RECOMP_CTX c) {
    wr32(0xae79acu, (uint32_t)(c->r[0]));  /* 009c9b95 MOV dword ptr [0xae79ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9b9a RET */
}
__attribute__((noinline)) void fn_009c9ba0(X86 *RECOMP_CTX c) {
    {   /* 009c9ba0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ba5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9ba0u; recomp_jump(c, 0x9c9ba5u); return;
}
__attribute__((noinline)) void fn_009c9ba5(X86 *RECOMP_CTX c) {
    wr32(0xae79fcu, (uint32_t)(c->r[0]));  /* 009c9ba5 MOV dword ptr [0xae79fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9baa RET */
}
__attribute__((noinline)) void fn_009c9bb0(X86 *RECOMP_CTX c) {
    {   /* 009c9bb0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9bb5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9bb0u; recomp_jump(c, 0x9c9bb5u); return;
}
__attribute__((noinline)) void fn_009c9bb5(X86 *RECOMP_CTX c) {
    wr32(0xae79b8u, (uint32_t)(c->r[0]));  /* 009c9bb5 MOV dword ptr [0xae79b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9bba RET */
}
__attribute__((noinline)) void fn_009c9bc0(X86 *RECOMP_CTX c) {
    {   /* 009c9bc0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9bc5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9bc0u; recomp_jump(c, 0x9c9bc5u); return;
}
__attribute__((noinline)) void fn_009c9bc5(X86 *RECOMP_CTX c) {
    wr32(0xae79c0u, (uint32_t)(c->r[0]));  /* 009c9bc5 MOV dword ptr [0xae79c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9bca RET */
}
__attribute__((noinline)) void fn_009c9bd0(X86 *RECOMP_CTX c) {
    {   /* 009c9bd0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9bd5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9bd0u; recomp_jump(c, 0x9c9bd5u); return;
}
__attribute__((noinline)) void fn_009c9bd5(X86 *RECOMP_CTX c) {
    wr32(0xae7a00u, (uint32_t)(c->r[0]));  /* 009c9bd5 MOV dword ptr [0xae7a00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9bda RET */
}
__attribute__((noinline)) void fn_009c9be0(X86 *RECOMP_CTX c) {
    {   /* 009c9be0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9be5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c9be0u; recomp_jump(c, 0x9c9be5u); return;
}
__attribute__((noinline)) void fn_009c9be5(X86 *RECOMP_CTX c) {
    wr32(0xae79e8u, (uint32_t)(c->r[0]));  /* 009c9be5 MOV dword ptr [0xae79e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9bea RET */
}
__attribute__((noinline)) void fn_009c9bf0(X86 *RECOMP_CTX c) {
    {   /* 009c9bf0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9bf5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c9bf0u; recomp_jump(c, 0x9c9bf5u); return;
}
__attribute__((noinline)) void fn_009c9bf5(X86 *RECOMP_CTX c) {
    wr32(0xae79bcu, (uint32_t)(c->r[0]));  /* 009c9bf5 MOV dword ptr [0xae79bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9bfa RET */
}
__attribute__((noinline)) void fn_009c9c00(X86 *RECOMP_CTX c) {
    {   /* 009c9c00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9c00u; recomp_jump(c, 0x9c9c05u); return;
}
__attribute__((noinline)) void fn_009c9c05(X86 *RECOMP_CTX c) {
    wr32(0xae79f8u, (uint32_t)(c->r[0]));  /* 009c9c05 MOV dword ptr [0xae79f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c0a RET */
}
__attribute__((noinline)) void fn_009c9c10(X86 *RECOMP_CTX c) {
    {   /* 009c9c10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9c10u; recomp_jump(c, 0x9c9c15u); return;
}
__attribute__((noinline)) void fn_009c9c15(X86 *RECOMP_CTX c) {
    wr32(0xae79b4u, (uint32_t)(c->r[0]));  /* 009c9c15 MOV dword ptr [0xae79b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c1a RET */
}
__attribute__((noinline)) void fn_009c9c20(X86 *RECOMP_CTX c) {
    {   /* 009c9c20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9c20u; recomp_jump(c, 0x9c9c25u); return;
}
__attribute__((noinline)) void fn_009c9c25(X86 *RECOMP_CTX c) {
    wr32(0xae79d0u, (uint32_t)(c->r[0]));  /* 009c9c25 MOV dword ptr [0xae79d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c2a RET */
}
__attribute__((noinline)) void fn_009c9c30(X86 *RECOMP_CTX c) {
    {   /* 009c9c30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9c30u; recomp_jump(c, 0x9c9c35u); return;
}
__attribute__((noinline)) void fn_009c9c35(X86 *RECOMP_CTX c) {
    wr32(0xae79e0u, (uint32_t)(c->r[0]));  /* 009c9c35 MOV dword ptr [0xae79e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c3a RET */
}
__attribute__((noinline)) void fn_009c9c40(X86 *RECOMP_CTX c) {
    {   /* 009c9c40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9c40u; recomp_jump(c, 0x9c9c45u); return;
}
__attribute__((noinline)) void fn_009c9c45(X86 *RECOMP_CTX c) {
    wr32(0xae79dcu, (uint32_t)(c->r[0]));  /* 009c9c45 MOV dword ptr [0xae79dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c4a RET */
}
__attribute__((noinline)) void fn_009c9c50(X86 *RECOMP_CTX c) {
    {   /* 009c9c50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9c50u; recomp_jump(c, 0x9c9c55u); return;
}
__attribute__((noinline)) void fn_009c9c55(X86 *RECOMP_CTX c) {
    wr32(0xae79e4u, (uint32_t)(c->r[0]));  /* 009c9c55 MOV dword ptr [0xae79e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c5a RET */
}
__attribute__((noinline)) void fn_009c9c60(X86 *RECOMP_CTX c) {
    {   /* 009c9c60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9c60u; recomp_jump(c, 0x9c9c65u); return;
}
__attribute__((noinline)) void fn_009c9c65(X86 *RECOMP_CTX c) {
    wr32(0xae79d8u, (uint32_t)(c->r[0]));  /* 009c9c65 MOV dword ptr [0xae79d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c6a RET */
}
__attribute__((noinline)) void fn_009c9c70(X86 *RECOMP_CTX c) {
    {   /* 009c9c70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9c70u; recomp_jump(c, 0x9c9c75u); return;
}
__attribute__((noinline)) void fn_009c9c75(X86 *RECOMP_CTX c) {
    wr32(0xae79c4u, (uint32_t)(c->r[0]));  /* 009c9c75 MOV dword ptr [0xae79c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c7a RET */
}
__attribute__((noinline)) void fn_009c9c80(X86 *RECOMP_CTX c) {
    {   /* 009c9c80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9c85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9c80u; recomp_jump(c, 0x9c9c85u); return;
}
__attribute__((noinline)) void fn_009c9c85(X86 *RECOMP_CTX c) {
    wr32(0xae79ecu, (uint32_t)(c->r[0]));  /* 009c9c85 MOV dword ptr [0xae79ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9c8a RET */
}
__attribute__((noinline)) void fn_009c9c90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae79f4u;  /* 009c9c90 MOV ECX,0xae79f4 */
    c->eip = 0x9c9c95u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9c95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9ca0(X86 *RECOMP_CTX c) {
    {   /* 009c9ca0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ca5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9ca0u; recomp_jump(c, 0x9c9ca5u); return;
}
__attribute__((noinline)) void fn_009c9ca5(X86 *RECOMP_CTX c) {
    wr32(0xae7a28u, (uint32_t)(c->r[0]));  /* 009c9ca5 MOV dword ptr [0xae7a28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9caa RET */
}
__attribute__((noinline)) void fn_009c9cb0(X86 *RECOMP_CTX c) {
    {   /* 009c9cb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9cb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9cb0u; recomp_jump(c, 0x9c9cb5u); return;
}
__attribute__((noinline)) void fn_009c9cb5(X86 *RECOMP_CTX c) {
    wr32(0xae7a0cu, (uint32_t)(c->r[0]));  /* 009c9cb5 MOV dword ptr [0xae7a0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9cba RET */
}
__attribute__((noinline)) void fn_009c9cc0(X86 *RECOMP_CTX c) {
    {   /* 009c9cc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9cc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9cc0u; recomp_jump(c, 0x9c9cc5u); return;
}
__attribute__((noinline)) void fn_009c9cc5(X86 *RECOMP_CTX c) {
    wr32(0xae7a24u, (uint32_t)(c->r[0]));  /* 009c9cc5 MOV dword ptr [0xae7a24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9cca RET */
}
__attribute__((noinline)) void fn_009c9cd0(X86 *RECOMP_CTX c) {
    {   /* 009c9cd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9cd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9cd0u; recomp_jump(c, 0x9c9cd5u); return;
}
__attribute__((noinline)) void fn_009c9cd5(X86 *RECOMP_CTX c) {
    wr32(0xae7a4cu, (uint32_t)(c->r[0]));  /* 009c9cd5 MOV dword ptr [0xae7a4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9cda RET */
}
__attribute__((noinline)) void fn_009c9ce0(X86 *RECOMP_CTX c) {
    {   /* 009c9ce0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ce5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9ce0u; recomp_jump(c, 0x9c9ce5u); return;
}
__attribute__((noinline)) void fn_009c9ce5(X86 *RECOMP_CTX c) {
    wr32(0xae7a30u, (uint32_t)(c->r[0]));  /* 009c9ce5 MOV dword ptr [0xae7a30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9cea RET */
}
__attribute__((noinline)) void fn_009c9cf0(X86 *RECOMP_CTX c) {
    {   /* 009c9cf0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9cf5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9cf0u; recomp_jump(c, 0x9c9cf5u); return;
}
__attribute__((noinline)) void fn_009c9cf5(X86 *RECOMP_CTX c) {
    wr32(0xae7a08u, (uint32_t)(c->r[0]));  /* 009c9cf5 MOV dword ptr [0xae7a08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9cfa RET */
}
__attribute__((noinline)) void fn_009c9d00(X86 *RECOMP_CTX c) {
    {   /* 009c9d00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9d00u; recomp_jump(c, 0x9c9d05u); return;
}
__attribute__((noinline)) void fn_009c9d05(X86 *RECOMP_CTX c) {
    wr32(0xae7a58u, (uint32_t)(c->r[0]));  /* 009c9d05 MOV dword ptr [0xae7a58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d0a RET */
}
__attribute__((noinline)) void fn_009c9d10(X86 *RECOMP_CTX c) {
    {   /* 009c9d10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9d10u; recomp_jump(c, 0x9c9d15u); return;
}
__attribute__((noinline)) void fn_009c9d15(X86 *RECOMP_CTX c) {
    wr32(0xae7a14u, (uint32_t)(c->r[0]));  /* 009c9d15 MOV dword ptr [0xae7a14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d1a RET */
}
__attribute__((noinline)) void fn_009c9d20(X86 *RECOMP_CTX c) {
    {   /* 009c9d20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9d20u; recomp_jump(c, 0x9c9d25u); return;
}
__attribute__((noinline)) void fn_009c9d25(X86 *RECOMP_CTX c) {
    wr32(0xae7a1cu, (uint32_t)(c->r[0]));  /* 009c9d25 MOV dword ptr [0xae7a1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d2a RET */
}
__attribute__((noinline)) void fn_009c9d30(X86 *RECOMP_CTX c) {
    {   /* 009c9d30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9d30u; recomp_jump(c, 0x9c9d35u); return;
}
__attribute__((noinline)) void fn_009c9d35(X86 *RECOMP_CTX c) {
    wr32(0xae7a5cu, (uint32_t)(c->r[0]));  /* 009c9d35 MOV dword ptr [0xae7a5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d3a RET */
}
__attribute__((noinline)) void fn_009c9d40(X86 *RECOMP_CTX c) {
    {   /* 009c9d40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c9d40u; recomp_jump(c, 0x9c9d45u); return;
}
__attribute__((noinline)) void fn_009c9d45(X86 *RECOMP_CTX c) {
    wr32(0xae7a44u, (uint32_t)(c->r[0]));  /* 009c9d45 MOV dword ptr [0xae7a44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d4a RET */
}
__attribute__((noinline)) void fn_009c9d50(X86 *RECOMP_CTX c) {
    {   /* 009c9d50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c9d50u; recomp_jump(c, 0x9c9d55u); return;
}
__attribute__((noinline)) void fn_009c9d55(X86 *RECOMP_CTX c) {
    wr32(0xae7a18u, (uint32_t)(c->r[0]));  /* 009c9d55 MOV dword ptr [0xae7a18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d5a RET */
}
__attribute__((noinline)) void fn_009c9d60(X86 *RECOMP_CTX c) {
    {   /* 009c9d60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9d60u; recomp_jump(c, 0x9c9d65u); return;
}
__attribute__((noinline)) void fn_009c9d65(X86 *RECOMP_CTX c) {
    wr32(0xae7a54u, (uint32_t)(c->r[0]));  /* 009c9d65 MOV dword ptr [0xae7a54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d6a RET */
}
__attribute__((noinline)) void fn_009c9d70(X86 *RECOMP_CTX c) {
    {   /* 009c9d70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9d70u; recomp_jump(c, 0x9c9d75u); return;
}
__attribute__((noinline)) void fn_009c9d75(X86 *RECOMP_CTX c) {
    wr32(0xae7a10u, (uint32_t)(c->r[0]));  /* 009c9d75 MOV dword ptr [0xae7a10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d7a RET */
}
__attribute__((noinline)) void fn_009c9d80(X86 *RECOMP_CTX c) {
    {   /* 009c9d80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9d80u; recomp_jump(c, 0x9c9d85u); return;
}
__attribute__((noinline)) void fn_009c9d85(X86 *RECOMP_CTX c) {
    wr32(0xae7a2cu, (uint32_t)(c->r[0]));  /* 009c9d85 MOV dword ptr [0xae7a2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d8a RET */
}
__attribute__((noinline)) void fn_009c9d90(X86 *RECOMP_CTX c) {
    {   /* 009c9d90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9d95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9d90u; recomp_jump(c, 0x9c9d95u); return;
}
__attribute__((noinline)) void fn_009c9d95(X86 *RECOMP_CTX c) {
    wr32(0xae7a3cu, (uint32_t)(c->r[0]));  /* 009c9d95 MOV dword ptr [0xae7a3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9d9a RET */
}
__attribute__((noinline)) void fn_009c9da0(X86 *RECOMP_CTX c) {
    {   /* 009c9da0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9da5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9da0u; recomp_jump(c, 0x9c9da5u); return;
}
__attribute__((noinline)) void fn_009c9da5(X86 *RECOMP_CTX c) {
    wr32(0xae7a38u, (uint32_t)(c->r[0]));  /* 009c9da5 MOV dword ptr [0xae7a38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9daa RET */
}
__attribute__((noinline)) void fn_009c9db0(X86 *RECOMP_CTX c) {
    {   /* 009c9db0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9db5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9db0u; recomp_jump(c, 0x9c9db5u); return;
}
__attribute__((noinline)) void fn_009c9db5(X86 *RECOMP_CTX c) {
    wr32(0xae7a40u, (uint32_t)(c->r[0]));  /* 009c9db5 MOV dword ptr [0xae7a40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9dba RET */
}
__attribute__((noinline)) void fn_009c9dc0(X86 *RECOMP_CTX c) {
    {   /* 009c9dc0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9dc5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9dc0u; recomp_jump(c, 0x9c9dc5u); return;
}
__attribute__((noinline)) void fn_009c9dc5(X86 *RECOMP_CTX c) {
    wr32(0xae7a34u, (uint32_t)(c->r[0]));  /* 009c9dc5 MOV dword ptr [0xae7a34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9dca RET */
}
__attribute__((noinline)) void fn_009c9dd0(X86 *RECOMP_CTX c) {
    {   /* 009c9dd0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9dd5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9dd0u; recomp_jump(c, 0x9c9dd5u); return;
}
__attribute__((noinline)) void fn_009c9dd5(X86 *RECOMP_CTX c) {
    wr32(0xae7a20u, (uint32_t)(c->r[0]));  /* 009c9dd5 MOV dword ptr [0xae7a20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9dda RET */
}
__attribute__((noinline)) void fn_009c9de0(X86 *RECOMP_CTX c) {
    {   /* 009c9de0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9de5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9de0u; recomp_jump(c, 0x9c9de5u); return;
}
__attribute__((noinline)) void fn_009c9de5(X86 *RECOMP_CTX c) {
    wr32(0xae7a48u, (uint32_t)(c->r[0]));  /* 009c9de5 MOV dword ptr [0xae7a48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9dea RET */
}
__attribute__((noinline)) void fn_009c9df0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7a50u;  /* 009c9df0 MOV ECX,0xae7a50 */
    c->eip = 0x9c9df5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9df5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9e00(X86 *RECOMP_CTX c) {
    {   /* 009c9e00 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e05u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9e00u; recomp_jump(c, 0x9c9e05u); return;
}
__attribute__((noinline)) void fn_009c9e05(X86 *RECOMP_CTX c) {
    wr32(0xae7a84u, (uint32_t)(c->r[0]));  /* 009c9e05 MOV dword ptr [0xae7a84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e0a RET */
}
__attribute__((noinline)) void fn_009c9e10(X86 *RECOMP_CTX c) {
    {   /* 009c9e10 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e15u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9e10u; recomp_jump(c, 0x9c9e15u); return;
}
__attribute__((noinline)) void fn_009c9e15(X86 *RECOMP_CTX c) {
    wr32(0xae7a68u, (uint32_t)(c->r[0]));  /* 009c9e15 MOV dword ptr [0xae7a68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e1a RET */
}
__attribute__((noinline)) void fn_009c9e20(X86 *RECOMP_CTX c) {
    {   /* 009c9e20 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e25u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9e20u; recomp_jump(c, 0x9c9e25u); return;
}
__attribute__((noinline)) void fn_009c9e25(X86 *RECOMP_CTX c) {
    wr32(0xae7a80u, (uint32_t)(c->r[0]));  /* 009c9e25 MOV dword ptr [0xae7a80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e2a RET */
}
__attribute__((noinline)) void fn_009c9e30(X86 *RECOMP_CTX c) {
    {   /* 009c9e30 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e35u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9e30u; recomp_jump(c, 0x9c9e35u); return;
}
__attribute__((noinline)) void fn_009c9e35(X86 *RECOMP_CTX c) {
    wr32(0xae7aa8u, (uint32_t)(c->r[0]));  /* 009c9e35 MOV dword ptr [0xae7aa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e3a RET */
}
__attribute__((noinline)) void fn_009c9e40(X86 *RECOMP_CTX c) {
    {   /* 009c9e40 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e45u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9e40u; recomp_jump(c, 0x9c9e45u); return;
}
__attribute__((noinline)) void fn_009c9e45(X86 *RECOMP_CTX c) {
    wr32(0xae7a8cu, (uint32_t)(c->r[0]));  /* 009c9e45 MOV dword ptr [0xae7a8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e4a RET */
}
__attribute__((noinline)) void fn_009c9e50(X86 *RECOMP_CTX c) {
    {   /* 009c9e50 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e55u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9e50u; recomp_jump(c, 0x9c9e55u); return;
}
__attribute__((noinline)) void fn_009c9e55(X86 *RECOMP_CTX c) {
    wr32(0xae7a64u, (uint32_t)(c->r[0]));  /* 009c9e55 MOV dword ptr [0xae7a64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e5a RET */
}
__attribute__((noinline)) void fn_009c9e60(X86 *RECOMP_CTX c) {
    {   /* 009c9e60 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e65u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9e60u; recomp_jump(c, 0x9c9e65u); return;
}
__attribute__((noinline)) void fn_009c9e65(X86 *RECOMP_CTX c) {
    wr32(0xae7ab4u, (uint32_t)(c->r[0]));  /* 009c9e65 MOV dword ptr [0xae7ab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e6a RET */
}
__attribute__((noinline)) void fn_009c9e70(X86 *RECOMP_CTX c) {
    {   /* 009c9e70 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e75u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9e70u; recomp_jump(c, 0x9c9e75u); return;
}
__attribute__((noinline)) void fn_009c9e75(X86 *RECOMP_CTX c) {
    wr32(0xae7a70u, (uint32_t)(c->r[0]));  /* 009c9e75 MOV dword ptr [0xae7a70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e7a RET */
}
__attribute__((noinline)) void fn_009c9e80(X86 *RECOMP_CTX c) {
    {   /* 009c9e80 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e85u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9e80u; recomp_jump(c, 0x9c9e85u); return;
}
__attribute__((noinline)) void fn_009c9e85(X86 *RECOMP_CTX c) {
    wr32(0xae7a78u, (uint32_t)(c->r[0]));  /* 009c9e85 MOV dword ptr [0xae7a78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e8a RET */
}
__attribute__((noinline)) void fn_009c9e90(X86 *RECOMP_CTX c) {
    {   /* 009c9e90 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9e95u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9e90u; recomp_jump(c, 0x9c9e95u); return;
}
__attribute__((noinline)) void fn_009c9e95(X86 *RECOMP_CTX c) {
    wr32(0xae7ab8u, (uint32_t)(c->r[0]));  /* 009c9e95 MOV dword ptr [0xae7ab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9e9a RET */
}
__attribute__((noinline)) void fn_009c9ea0(X86 *RECOMP_CTX c) {
    {   /* 009c9ea0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ea5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c9ea0u; recomp_jump(c, 0x9c9ea5u); return;
}
__attribute__((noinline)) void fn_009c9ea5(X86 *RECOMP_CTX c) {
    wr32(0xae7aa0u, (uint32_t)(c->r[0]));  /* 009c9ea5 MOV dword ptr [0xae7aa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9eaa RET */
}
__attribute__((noinline)) void fn_009c9eb0(X86 *RECOMP_CTX c) {
    {   /* 009c9eb0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9eb5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c9eb0u; recomp_jump(c, 0x9c9eb5u); return;
}
__attribute__((noinline)) void fn_009c9eb5(X86 *RECOMP_CTX c) {
    wr32(0xae7a74u, (uint32_t)(c->r[0]));  /* 009c9eb5 MOV dword ptr [0xae7a74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9eba RET */
}
__attribute__((noinline)) void fn_009c9ec0(X86 *RECOMP_CTX c) {
    {   /* 009c9ec0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ec5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c9ec0u; recomp_jump(c, 0x9c9ec5u); return;
}
__attribute__((noinline)) void fn_009c9ec5(X86 *RECOMP_CTX c) {
    wr32(0xae7ab0u, (uint32_t)(c->r[0]));  /* 009c9ec5 MOV dword ptr [0xae7ab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9eca RET */
}
__attribute__((noinline)) void fn_009c9ed0(X86 *RECOMP_CTX c) {
    {   /* 009c9ed0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ed5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c9ed0u; recomp_jump(c, 0x9c9ed5u); return;
}
__attribute__((noinline)) void fn_009c9ed5(X86 *RECOMP_CTX c) {
    wr32(0xae7a6cu, (uint32_t)(c->r[0]));  /* 009c9ed5 MOV dword ptr [0xae7a6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9eda RET */
}
__attribute__((noinline)) void fn_009c9ee0(X86 *RECOMP_CTX c) {
    {   /* 009c9ee0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ee5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c9ee0u; recomp_jump(c, 0x9c9ee5u); return;
}
__attribute__((noinline)) void fn_009c9ee5(X86 *RECOMP_CTX c) {
    wr32(0xae7a88u, (uint32_t)(c->r[0]));  /* 009c9ee5 MOV dword ptr [0xae7a88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9eea RET */
}
__attribute__((noinline)) void fn_009c9ef0(X86 *RECOMP_CTX c) {
    {   /* 009c9ef0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ef5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c9ef0u; recomp_jump(c, 0x9c9ef5u); return;
}
__attribute__((noinline)) void fn_009c9ef5(X86 *RECOMP_CTX c) {
    wr32(0xae7a98u, (uint32_t)(c->r[0]));  /* 009c9ef5 MOV dword ptr [0xae7a98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9efa RET */
}
__attribute__((noinline)) void fn_009c9f00(X86 *RECOMP_CTX c) {
    {   /* 009c9f00 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f05u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c9f00u; recomp_jump(c, 0x9c9f05u); return;
}
__attribute__((noinline)) void fn_009c9f05(X86 *RECOMP_CTX c) {
    wr32(0xae7a94u, (uint32_t)(c->r[0]));  /* 009c9f05 MOV dword ptr [0xae7a94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f0a RET */
}
__attribute__((noinline)) void fn_009c9f10(X86 *RECOMP_CTX c) {
    {   /* 009c9f10 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f15u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c9f10u; recomp_jump(c, 0x9c9f15u); return;
}
__attribute__((noinline)) void fn_009c9f15(X86 *RECOMP_CTX c) {
    wr32(0xae7a9cu, (uint32_t)(c->r[0]));  /* 009c9f15 MOV dword ptr [0xae7a9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f1a RET */
}
__attribute__((noinline)) void fn_009c9f20(X86 *RECOMP_CTX c) {
    {   /* 009c9f20 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f25u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c9f20u; recomp_jump(c, 0x9c9f25u); return;
}
__attribute__((noinline)) void fn_009c9f25(X86 *RECOMP_CTX c) {
    wr32(0xae7a90u, (uint32_t)(c->r[0]));  /* 009c9f25 MOV dword ptr [0xae7a90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f2a RET */
}
__attribute__((noinline)) void fn_009c9f30(X86 *RECOMP_CTX c) {
    {   /* 009c9f30 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f35u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c9f30u; recomp_jump(c, 0x9c9f35u); return;
}
__attribute__((noinline)) void fn_009c9f35(X86 *RECOMP_CTX c) {
    wr32(0xae7a7cu, (uint32_t)(c->r[0]));  /* 009c9f35 MOV dword ptr [0xae7a7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f3a RET */
}
__attribute__((noinline)) void fn_009c9f40(X86 *RECOMP_CTX c) {
    {   /* 009c9f40 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f45u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c9f40u; recomp_jump(c, 0x9c9f45u); return;
}
__attribute__((noinline)) void fn_009c9f45(X86 *RECOMP_CTX c) {
    wr32(0xae7aa4u, (uint32_t)(c->r[0]));  /* 009c9f45 MOV dword ptr [0xae7aa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f4a RET */
}
__attribute__((noinline)) void fn_009c9f50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7aacu;  /* 009c9f50 MOV ECX,0xae7aac */
    c->eip = 0x9c9f55u; recomp_jump(c, 0x6f0c20u); return;  /* 009c9f55 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c9f60(X86 *RECOMP_CTX c) {
    {   /* 009c9f60 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f65u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c9f60u; recomp_jump(c, 0x9c9f65u); return;
}
__attribute__((noinline)) void fn_009c9f65(X86 *RECOMP_CTX c) {
    wr32(0xae7ae0u, (uint32_t)(c->r[0]));  /* 009c9f65 MOV dword ptr [0xae7ae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f6a RET */
}
__attribute__((noinline)) void fn_009c9f70(X86 *RECOMP_CTX c) {
    {   /* 009c9f70 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f75u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c9f70u; recomp_jump(c, 0x9c9f75u); return;
}
__attribute__((noinline)) void fn_009c9f75(X86 *RECOMP_CTX c) {
    wr32(0xae7ac4u, (uint32_t)(c->r[0]));  /* 009c9f75 MOV dword ptr [0xae7ac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f7a RET */
}
__attribute__((noinline)) void fn_009c9f80(X86 *RECOMP_CTX c) {
    {   /* 009c9f80 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f85u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c9f80u; recomp_jump(c, 0x9c9f85u); return;
}
__attribute__((noinline)) void fn_009c9f85(X86 *RECOMP_CTX c) {
    wr32(0xae7adcu, (uint32_t)(c->r[0]));  /* 009c9f85 MOV dword ptr [0xae7adc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f8a RET */
}
__attribute__((noinline)) void fn_009c9f90(X86 *RECOMP_CTX c) {
    {   /* 009c9f90 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9f95u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c9f90u; recomp_jump(c, 0x9c9f95u); return;
}
__attribute__((noinline)) void fn_009c9f95(X86 *RECOMP_CTX c) {
    wr32(0xae7b04u, (uint32_t)(c->r[0]));  /* 009c9f95 MOV dword ptr [0xae7b04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9f9a RET */
}
__attribute__((noinline)) void fn_009c9fa0(X86 *RECOMP_CTX c) {
    {   /* 009c9fa0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9fa5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c9fa0u; recomp_jump(c, 0x9c9fa5u); return;
}
__attribute__((noinline)) void fn_009c9fa5(X86 *RECOMP_CTX c) {
    wr32(0xae7ae8u, (uint32_t)(c->r[0]));  /* 009c9fa5 MOV dword ptr [0xae7ae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9faa RET */
}
__attribute__((noinline)) void fn_009c9fb0(X86 *RECOMP_CTX c) {
    {   /* 009c9fb0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9fb5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c9fb0u; recomp_jump(c, 0x9c9fb5u); return;
}
__attribute__((noinline)) void fn_009c9fb5(X86 *RECOMP_CTX c) {
    wr32(0xae7ac0u, (uint32_t)(c->r[0]));  /* 009c9fb5 MOV dword ptr [0xae7ac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9fba RET */
}
__attribute__((noinline)) void fn_009c9fc0(X86 *RECOMP_CTX c) {
    {   /* 009c9fc0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9fc5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c9fc0u; recomp_jump(c, 0x9c9fc5u); return;
}
__attribute__((noinline)) void fn_009c9fc5(X86 *RECOMP_CTX c) {
    wr32(0xae7b10u, (uint32_t)(c->r[0]));  /* 009c9fc5 MOV dword ptr [0xae7b10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9fca RET */
}
__attribute__((noinline)) void fn_009c9fd0(X86 *RECOMP_CTX c) {
    {   /* 009c9fd0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9fd5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c9fd0u; recomp_jump(c, 0x9c9fd5u); return;
}
__attribute__((noinline)) void fn_009c9fd5(X86 *RECOMP_CTX c) {
    wr32(0xae7accu, (uint32_t)(c->r[0]));  /* 009c9fd5 MOV dword ptr [0xae7acc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9fda RET */
}
__attribute__((noinline)) void fn_009c9fe0(X86 *RECOMP_CTX c) {
    {   /* 009c9fe0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9fe5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c9fe0u; recomp_jump(c, 0x9c9fe5u); return;
}
__attribute__((noinline)) void fn_009c9fe5(X86 *RECOMP_CTX c) {
    wr32(0xae7ad4u, (uint32_t)(c->r[0]));  /* 009c9fe5 MOV dword ptr [0xae7ad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9fea RET */
}
__attribute__((noinline)) void fn_009c9ff0(X86 *RECOMP_CTX c) {
    {   /* 009c9ff0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c9ff5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c9ff0u; recomp_jump(c, 0x9c9ff5u); return;
}
__attribute__((noinline)) void fn_009c9ff5(X86 *RECOMP_CTX c) {
    wr32(0xae7b14u, (uint32_t)(c->r[0]));  /* 009c9ff5 MOV dword ptr [0xae7b14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c9ffa RET */
}
__attribute__((noinline)) void fn_009ca000(X86 *RECOMP_CTX c) {
    {   /* 009ca000 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca005u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ca000u; recomp_jump(c, 0x9ca005u); return;
}
__attribute__((noinline)) void fn_009ca005(X86 *RECOMP_CTX c) {
    wr32(0xae7afcu, (uint32_t)(c->r[0]));  /* 009ca005 MOV dword ptr [0xae7afc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca00a RET */
}
__attribute__((noinline)) void fn_009ca010(X86 *RECOMP_CTX c) {
    {   /* 009ca010 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca015u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ca010u; recomp_jump(c, 0x9ca015u); return;
}
__attribute__((noinline)) void fn_009ca015(X86 *RECOMP_CTX c) {
    wr32(0xae7ad0u, (uint32_t)(c->r[0]));  /* 009ca015 MOV dword ptr [0xae7ad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca01a RET */
}
__attribute__((noinline)) void fn_009ca020(X86 *RECOMP_CTX c) {
    {   /* 009ca020 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca025u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ca020u; recomp_jump(c, 0x9ca025u); return;
}
__attribute__((noinline)) void fn_009ca025(X86 *RECOMP_CTX c) {
    wr32(0xae7b0cu, (uint32_t)(c->r[0]));  /* 009ca025 MOV dword ptr [0xae7b0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca02a RET */
}
__attribute__((noinline)) void fn_009ca030(X86 *RECOMP_CTX c) {
    {   /* 009ca030 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca035u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ca030u; recomp_jump(c, 0x9ca035u); return;
}
__attribute__((noinline)) void fn_009ca035(X86 *RECOMP_CTX c) {
    wr32(0xae7ac8u, (uint32_t)(c->r[0]));  /* 009ca035 MOV dword ptr [0xae7ac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca03a RET */
}
__attribute__((noinline)) void fn_009ca040(X86 *RECOMP_CTX c) {
    {   /* 009ca040 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca045u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ca040u; recomp_jump(c, 0x9ca045u); return;
}
__attribute__((noinline)) void fn_009ca045(X86 *RECOMP_CTX c) {
    wr32(0xae7ae4u, (uint32_t)(c->r[0]));  /* 009ca045 MOV dword ptr [0xae7ae4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca04a RET */
}
__attribute__((noinline)) void fn_009ca050(X86 *RECOMP_CTX c) {
    {   /* 009ca050 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca055u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ca050u; recomp_jump(c, 0x9ca055u); return;
}
__attribute__((noinline)) void fn_009ca055(X86 *RECOMP_CTX c) {
    wr32(0xae7af4u, (uint32_t)(c->r[0]));  /* 009ca055 MOV dword ptr [0xae7af4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca05a RET */
}
__attribute__((noinline)) void fn_009ca060(X86 *RECOMP_CTX c) {
    {   /* 009ca060 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca065u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ca060u; recomp_jump(c, 0x9ca065u); return;
}
__attribute__((noinline)) void fn_009ca065(X86 *RECOMP_CTX c) {
    wr32(0xae7af0u, (uint32_t)(c->r[0]));  /* 009ca065 MOV dword ptr [0xae7af0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca06a RET */
}
__attribute__((noinline)) void fn_009ca070(X86 *RECOMP_CTX c) {
    {   /* 009ca070 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca075u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ca070u; recomp_jump(c, 0x9ca075u); return;
}
__attribute__((noinline)) void fn_009ca075(X86 *RECOMP_CTX c) {
    wr32(0xae7af8u, (uint32_t)(c->r[0]));  /* 009ca075 MOV dword ptr [0xae7af8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca07a RET */
}
__attribute__((noinline)) void fn_009ca080(X86 *RECOMP_CTX c) {
    {   /* 009ca080 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca085u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ca080u; recomp_jump(c, 0x9ca085u); return;
}
__attribute__((noinline)) void fn_009ca085(X86 *RECOMP_CTX c) {
    wr32(0xae7aecu, (uint32_t)(c->r[0]));  /* 009ca085 MOV dword ptr [0xae7aec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca08a RET */
}
__attribute__((noinline)) void fn_009ca090(X86 *RECOMP_CTX c) {
    {   /* 009ca090 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca095u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ca090u; recomp_jump(c, 0x9ca095u); return;
}
__attribute__((noinline)) void fn_009ca095(X86 *RECOMP_CTX c) {
    wr32(0xae7ad8u, (uint32_t)(c->r[0]));  /* 009ca095 MOV dword ptr [0xae7ad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca09a RET */
}
__attribute__((noinline)) void fn_009ca0a0(X86 *RECOMP_CTX c) {
    {   /* 009ca0a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca0a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ca0a0u; recomp_jump(c, 0x9ca0a5u); return;
}
__attribute__((noinline)) void fn_009ca0a5(X86 *RECOMP_CTX c) {
    wr32(0xae7b00u, (uint32_t)(c->r[0]));  /* 009ca0a5 MOV dword ptr [0xae7b00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca0aa RET */
}
__attribute__((noinline)) void fn_009ca0b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae7b18u);  /* 009ca0b0 MOV EAX,dword ptr [0xae7b18] */
    c->r[1] = c->r[0];  /* 009ca0b5 MOV ECX,EAX */
    {   /* 009ca0b7 INC EAX */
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
    {   /* 009ca0b8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae7b18u, (uint32_t)(c->r[0]));  /* 009ca0ba MOV dword ptr [0xae7b18],EAX */
    if (!c->eflags_zf) { c->eip = 0x9ca0bfu; recomp_jump(c, 0x9ca0d3u); return; }  /* 009ca0bf JNE 0x9ca0d3 */
    c->eip = 0x9ca0bfu; recomp_jump(c, 0x9ca0c1u); return;
}
__attribute__((noinline)) void fn_009ca0c1(X86 *RECOMP_CTX c) {
    {   /* 009ca0c1 PUSH 0x6f0970 */
        uint32_t v_ = 0x6f0970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca0c6 PUSH 0x6f0530 */
        uint32_t v_ = 0x6f0530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca0cb CALL 0x705fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca0d0u);
        recomp_call(c, 0x705fe0u);
    }
    c->eip = 0x9ca0cbu; recomp_jump(c, 0x9ca0d0u); return;
}
__attribute__((noinline)) void fn_009ca0d0(X86 *RECOMP_CTX c) {
    {   /* 009ca0d0 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9ca0d0u; recomp_jump(c, 0x9ca0d3u); return;
}
__attribute__((noinline)) void fn_009ca0d3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca0d3 RET */
}
__attribute__((noinline)) void fn_009ca0e0(X86 *RECOMP_CTX c) {
    {   /* 009ca0e0 PUSH 0xae7d44 */
        uint32_t v_ = 0xae7d44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca0e5 PUSH 0xa39adc */
        uint32_t v_ = 0xa39adcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7d2cu;  /* 009ca0ea MOV ECX,0xae7d2c */
    {   /* 009ca0ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca0f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca0efu; recomp_jump(c, 0x9ca0f4u); return;
}
__attribute__((noinline)) void fn_009ca0f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca0f4 RET */
}
__attribute__((noinline)) void fn_009ca100(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7d34u;  /* 009ca100 MOV ECX,0xae7d34 */
    c->eip = 0x9ca105u; recomp_jump(c, 0x78c080u); return;  /* 009ca105 JMP 0x78c080 */
}
__attribute__((noinline)) void fn_009ca110(X86 *RECOMP_CTX c) {
    {   /* 009ca110 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca112 PUSH 0xa39b44 */
        uint32_t v_ = 0xa39b44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7d38u;  /* 009ca117 MOV ECX,0xae7d38 */
    {   /* 009ca11c CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca121u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca11cu; recomp_jump(c, 0x9ca121u); return;
}
__attribute__((noinline)) void fn_009ca121(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca121 RET */
}
__attribute__((noinline)) void fn_009ca130(X86 *RECOMP_CTX c) {
    {   /* 009ca130 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca135 PUSH 0xa39bc0 */
        uint32_t v_ = 0xa39bc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7d44u;  /* 009ca13a MOV ECX,0xae7d44 */
    {   /* 009ca13f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca144u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca13fu; recomp_jump(c, 0x9ca144u); return;
}
__attribute__((noinline)) void fn_009ca144(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca144 RET */
}
__attribute__((noinline)) void fn_009ca150(X86 *RECOMP_CTX c) {
    {   /* 009ca150 PUSH 0xae7d44 */
        uint32_t v_ = 0xae7d44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca155 PUSH 0xa39bcc */
        uint32_t v_ = 0xa39bccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7db4u;  /* 009ca15a MOV ECX,0xae7db4 */
    {   /* 009ca15f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca164u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca15fu; recomp_jump(c, 0x9ca164u); return;
}
__attribute__((noinline)) void fn_009ca164(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca164 RET */
}
__attribute__((noinline)) void fn_009ca170(X86 *RECOMP_CTX c) {
    {   /* 009ca170 PUSH 0xae7e80 */
        uint32_t v_ = 0xae7e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca175 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9ca17bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9ca175u; recomp_jump(c, 0x9ca17bu); return;
}
__attribute__((noinline)) void fn_009ca17b(X86 *RECOMP_CTX c) {
    {   /* 009ca17b PUSH 0x9e8e90 */
        uint32_t v_ = 0x9e8e90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca180 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca185u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca180u; recomp_jump(c, 0x9ca185u); return;
}
__attribute__((noinline)) void fn_009ca185(X86 *RECOMP_CTX c) {
    {   /* 009ca185 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca186 RET */
}
__attribute__((noinline)) void fn_009ca190(X86 *RECOMP_CTX c) {
    {   /* 009ca190 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca195 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca19a PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca19c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca19e PUSH 0xae7d8c */
        uint32_t v_ = 0xae7d8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca1a3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca1a8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9ca1a3u; recomp_jump(c, 0x9ca1a8u); return;
}
__attribute__((noinline)) void fn_009ca1a8(X86 *RECOMP_CTX c) {
    {   /* 009ca1a8 PUSH 0x9e8ea0 */
        uint32_t v_ = 0x9e8ea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca1ad CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca1b2u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca1adu; recomp_jump(c, 0x9ca1b2u); return;
}
__attribute__((noinline)) void fn_009ca1b2(X86 *RECOMP_CTX c) {
    {   /* 009ca1b2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca1b3 RET */
}
__attribute__((noinline)) void fn_009ca1c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7dc0u;  /* 009ca1c0 MOV ECX,0xae7dc0 */
    c->eip = 0x9ca1c5u; recomp_jump(c, 0x709ae0u); return;  /* 009ca1c5 JMP 0x709ae0 */
}
__attribute__((noinline)) void fn_009ca1d0(X86 *RECOMP_CTX c) {
    {   /* 009ca1d0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca1d5 PUSH 0xa39d54 */
        uint32_t v_ = 0xa39d54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae8010u;  /* 009ca1da MOV ECX,0xae8010 */
    {   /* 009ca1df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca1e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca1dfu; recomp_jump(c, 0x9ca1e4u); return;
}
__attribute__((noinline)) void fn_009ca1e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca1e4 RET */
}
__attribute__((noinline)) void fn_009ca1f0(X86 *RECOMP_CTX c) {
    {   /* 009ca1f0 PUSH 0xb4b9e4 */
        uint32_t v_ = 0xb4b9e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca1f5 PUSH 0xa39d60 */
        uint32_t v_ = 0xa39d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae8028u;  /* 009ca1fa MOV ECX,0xae8028 */
    {   /* 009ca1ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca204u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca1ffu; recomp_jump(c, 0x9ca204u); return;
}
__attribute__((noinline)) void fn_009ca204(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca204 RET */
}
__attribute__((noinline)) void fn_009ca210(X86 *RECOMP_CTX c) {
    {   /* 009ca210 PUSH 0xb49cdc */
        uint32_t v_ = 0xb49cdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca215 PUSH 0xa39d7c */
        uint32_t v_ = 0xa39d7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae8020u;  /* 009ca21a MOV ECX,0xae8020 */
    {   /* 009ca21f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca224u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca21fu; recomp_jump(c, 0x9ca224u); return;
}
__attribute__((noinline)) void fn_009ca224(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca224 RET */
}
__attribute__((noinline)) void fn_009ca230(X86 *RECOMP_CTX c) {
    {   /* 009ca230 PUSH 0xae7db4 */
        uint32_t v_ = 0xae7db4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca235 PUSH 0xa39e10 */
        uint32_t v_ = 0xa39e10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae8034u;  /* 009ca23a MOV ECX,0xae8034 */
    {   /* 009ca23f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca244u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca23fu; recomp_jump(c, 0x9ca244u); return;
}
__attribute__((noinline)) void fn_009ca244(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca244 RET */
}
__attribute__((noinline)) void fn_009ca250(X86 *RECOMP_CTX c) {
    {   /* 009ca250 PUSH 0xb48d80 */
        uint32_t v_ = 0xb48d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca255 PUSH 0xa3a44c */
        uint32_t v_ = 0xa3a44cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb480c0u;  /* 009ca25a MOV ECX,0xb480c0 */
    {   /* 009ca25f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca264u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca25fu; recomp_jump(c, 0x9ca264u); return;
}
__attribute__((noinline)) void fn_009ca264(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca264 RET */
}
__attribute__((noinline)) void fn_009ca270(X86 *RECOMP_CTX c) {
    {   /* 009ca270 PUSH 0xb48100 */
        uint32_t v_ = 0xb48100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca275 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9ca27bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9ca275u; recomp_jump(c, 0x9ca27bu); return;
}
__attribute__((noinline)) void fn_009ca27b(X86 *RECOMP_CTX c) {
    {   /* 009ca27b PUSH 0x9e8ec0 */
        uint32_t v_ = 0x9e8ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca280 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca285u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca280u; recomp_jump(c, 0x9ca285u); return;
}
__attribute__((noinline)) void fn_009ca285(X86 *RECOMP_CTX c) {
    {   /* 009ca285 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca286 RET */
}
__attribute__((noinline)) void fn_009ca290(X86 *RECOMP_CTX c) {
    {   /* 009ca290 PUSH 0xb49324 */
        uint32_t v_ = 0xb49324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca295 PUSH 0xa3a584 */
        uint32_t v_ = 0xa3a584u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4828cu;  /* 009ca29a MOV ECX,0xb4828c */
    {   /* 009ca29f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca2a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca29fu; recomp_jump(c, 0x9ca2a4u); return;
}
__attribute__((noinline)) void fn_009ca2a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca2a4 RET */
}
__attribute__((noinline)) void fn_009ca2b0(X86 *RECOMP_CTX c) {
    {   /* 009ca2b0 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca2b5 PUSH 0xa3a858 */
        uint32_t v_ = 0xa3a858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48294u;  /* 009ca2ba MOV ECX,0xb48294 */
    {   /* 009ca2bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca2c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca2bfu; recomp_jump(c, 0x9ca2c4u); return;
}
__attribute__((noinline)) void fn_009ca2c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca2c4 RET */
}
__attribute__((noinline)) void fn_009ca2d0(X86 *RECOMP_CTX c) {
    {   /* 009ca2d0 PUSH 0x9e8ed0 */
        uint32_t v_ = 0x9e8ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca2d5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca2dau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca2d5u; recomp_jump(c, 0x9ca2dau); return;
}
__attribute__((noinline)) void fn_009ca2da(X86 *RECOMP_CTX c) {
    {   /* 009ca2da POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca2db RET */
}
__attribute__((noinline)) void fn_009ca2e0(X86 *RECOMP_CTX c) {
    {   /* 009ca2e0 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca2e5 PUSH 0xa3a8f0 */
        uint32_t v_ = 0xa3a8f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb482a0u;  /* 009ca2ea MOV ECX,0xb482a0 */
    {   /* 009ca2ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca2f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca2efu; recomp_jump(c, 0x9ca2f4u); return;
}
__attribute__((noinline)) void fn_009ca2f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca2f4 RET */
}
__attribute__((noinline)) void fn_009ca300(X86 *RECOMP_CTX c) {
    {   /* 009ca300 PUSH 0x9e8f00 */
        uint32_t v_ = 0x9e8f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca305 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca30au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca305u; recomp_jump(c, 0x9ca30au); return;
}
__attribute__((noinline)) void fn_009ca30a(X86 *RECOMP_CTX c) {
    {   /* 009ca30a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca30b RET */
}
__attribute__((noinline)) void fn_009ca310(X86 *RECOMP_CTX c) {
    {   /* 009ca310 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca315 PUSH 0xa3a918 */
        uint32_t v_ = 0xa3a918u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb482b0u;  /* 009ca31a MOV ECX,0xb482b0 */
    {   /* 009ca31f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca324u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca31fu; recomp_jump(c, 0x9ca324u); return;
}
__attribute__((noinline)) void fn_009ca324(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca324 RET */
}
__attribute__((noinline)) void fn_009ca330(X86 *RECOMP_CTX c) {
    {   /* 009ca330 PUSH 0x9e8f30 */
        uint32_t v_ = 0x9e8f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca335 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca33au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca335u; recomp_jump(c, 0x9ca33au); return;
}
__attribute__((noinline)) void fn_009ca33a(X86 *RECOMP_CTX c) {
    {   /* 009ca33a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca33b RET */
}
__attribute__((noinline)) void fn_009ca340(X86 *RECOMP_CTX c) {
    {   /* 009ca340 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca345 PUSH 0xa3a9c8 */
        uint32_t v_ = 0xa3a9c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb482b8u;  /* 009ca34a MOV ECX,0xb482b8 */
    {   /* 009ca34f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca354u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca34fu; recomp_jump(c, 0x9ca354u); return;
}
__attribute__((noinline)) void fn_009ca354(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca354 RET */
}
__attribute__((noinline)) void fn_009ca360(X86 *RECOMP_CTX c) {
    {   /* 009ca360 PUSH 0x9e8f60 */
        uint32_t v_ = 0x9e8f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca365 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca36au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca365u; recomp_jump(c, 0x9ca36au); return;
}
__attribute__((noinline)) void fn_009ca36a(X86 *RECOMP_CTX c) {
    {   /* 009ca36a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca36b RET */
}
__attribute__((noinline)) void fn_009ca370(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 009ca370 FLD double ptr [0x9ebfb8] */
    fpush(c, 1.0);  /* 009ca376 FLD1 */
    {   /* 009ca378 FPATAN */
        fset(c, 1, fx87_exact(c, atan2(ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 009ca37a FMUL float ptr [0x9f83c4] */
        double v_ = (double)rdf32(0x9f83c4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 009ca380 FSTP float ptr [0xb482cc] */
        wrf32(0xb482ccu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca386 RET */
}
__attribute__((noinline)) void fn_009ca390(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xb482ccu);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 009ca39c FSTP float ptr [0xb482c4] */
        wrf32(0xb482c4u, reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca3a2 RET */
}
__attribute__((noinline)) void fn_009ca3b0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb482ccu));  /* 009ca3b0 FLD float ptr [0xb482cc] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009ca3b6 FADD ST0,ST0 */
    {   /* 009ca3b8 FSTP float ptr [0xb482c8] */
        wrf32(0xb482c8u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca3be RET */
}
__attribute__((noinline)) void fn_009ca3c0(X86 *RECOMP_CTX c) {
    {   /* 009ca3c0 PUSH 0xae7d44 */
        uint32_t v_ = 0xae7d44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca3c5 PUSH 0xa3aba0 */
        uint32_t v_ = 0xa3aba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48380u;  /* 009ca3ca MOV ECX,0xb48380 */
    {   /* 009ca3cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca3d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca3cfu; recomp_jump(c, 0x9ca3d4u); return;
}
__attribute__((noinline)) void fn_009ca3d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca3d4 RET */
}
__attribute__((noinline)) void fn_009ca3e0(X86 *RECOMP_CTX c) {
    {   /* 009ca3e0 PUSH 0xb48300 */
        uint32_t v_ = 0xb48300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca3e5 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9ca3ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9ca3e5u; recomp_jump(c, 0x9ca3ebu); return;
}
__attribute__((noinline)) void fn_009ca3eb(X86 *RECOMP_CTX c) {
    {   /* 009ca3eb PUSH 0x9e8f90 */
        uint32_t v_ = 0x9e8f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca3f0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca3f5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca3f0u; recomp_jump(c, 0x9ca3f5u); return;
}
__attribute__((noinline)) void fn_009ca3f5(X86 *RECOMP_CTX c) {
    {   /* 009ca3f5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca3f6 RET */
}
__attribute__((noinline)) void fn_009ca400(X86 *RECOMP_CTX c) {
    {   /* 009ca400 PUSH 0xb48380 */
        uint32_t v_ = 0xb48380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca405 PUSH 0xa3ac78 */
        uint32_t v_ = 0xa3ac78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48388u;  /* 009ca40a MOV ECX,0xb48388 */
    {   /* 009ca40f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca414u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca40fu; recomp_jump(c, 0x9ca414u); return;
}
__attribute__((noinline)) void fn_009ca414(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca414 RET */
}
__attribute__((noinline)) void fn_009ca420(X86 *RECOMP_CTX c) {
    {   /* 009ca420 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca425u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ca420u; recomp_jump(c, 0x9ca425u); return;
}
__attribute__((noinline)) void fn_009ca425(X86 *RECOMP_CTX c) {
    wr32(0xb483b8u, (uint32_t)(c->r[0]));  /* 009ca425 MOV dword ptr [0xb483b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca42a RET */
}
__attribute__((noinline)) void fn_009ca430(X86 *RECOMP_CTX c) {
    {   /* 009ca430 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca435u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ca430u; recomp_jump(c, 0x9ca435u); return;
}
__attribute__((noinline)) void fn_009ca435(X86 *RECOMP_CTX c) {
    wr32(0xb4839cu, (uint32_t)(c->r[0]));  /* 009ca435 MOV dword ptr [0xb4839c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca43a RET */
}
__attribute__((noinline)) void fn_009ca440(X86 *RECOMP_CTX c) {
    {   /* 009ca440 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca445u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ca440u; recomp_jump(c, 0x9ca445u); return;
}
__attribute__((noinline)) void fn_009ca445(X86 *RECOMP_CTX c) {
    wr32(0xb483b4u, (uint32_t)(c->r[0]));  /* 009ca445 MOV dword ptr [0xb483b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca44a RET */
}
__attribute__((noinline)) void fn_009ca450(X86 *RECOMP_CTX c) {
    {   /* 009ca450 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca455u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ca450u; recomp_jump(c, 0x9ca455u); return;
}
__attribute__((noinline)) void fn_009ca455(X86 *RECOMP_CTX c) {
    wr32(0xb483dcu, (uint32_t)(c->r[0]));  /* 009ca455 MOV dword ptr [0xb483dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca45a RET */
}
__attribute__((noinline)) void fn_009ca460(X86 *RECOMP_CTX c) {
    {   /* 009ca460 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca465u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ca460u; recomp_jump(c, 0x9ca465u); return;
}
__attribute__((noinline)) void fn_009ca465(X86 *RECOMP_CTX c) {
    wr32(0xb483c0u, (uint32_t)(c->r[0]));  /* 009ca465 MOV dword ptr [0xb483c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca46a RET */
}
__attribute__((noinline)) void fn_009ca470(X86 *RECOMP_CTX c) {
    {   /* 009ca470 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca475u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ca470u; recomp_jump(c, 0x9ca475u); return;
}
__attribute__((noinline)) void fn_009ca475(X86 *RECOMP_CTX c) {
    wr32(0xb48398u, (uint32_t)(c->r[0]));  /* 009ca475 MOV dword ptr [0xb48398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca47a RET */
}
__attribute__((noinline)) void fn_009ca480(X86 *RECOMP_CTX c) {
    {   /* 009ca480 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca485u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ca480u; recomp_jump(c, 0x9ca485u); return;
}
__attribute__((noinline)) void fn_009ca485(X86 *RECOMP_CTX c) {
    wr32(0xb483e8u, (uint32_t)(c->r[0]));  /* 009ca485 MOV dword ptr [0xb483e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca48a RET */
}
__attribute__((noinline)) void fn_009ca490(X86 *RECOMP_CTX c) {
    {   /* 009ca490 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca495u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ca490u; recomp_jump(c, 0x9ca495u); return;
}
__attribute__((noinline)) void fn_009ca495(X86 *RECOMP_CTX c) {
    wr32(0xb483a4u, (uint32_t)(c->r[0]));  /* 009ca495 MOV dword ptr [0xb483a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca49a RET */
}
__attribute__((noinline)) void fn_009ca4a0(X86 *RECOMP_CTX c) {
    {   /* 009ca4a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca4a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ca4a0u; recomp_jump(c, 0x9ca4a5u); return;
}
__attribute__((noinline)) void fn_009ca4a5(X86 *RECOMP_CTX c) {
    wr32(0xb483acu, (uint32_t)(c->r[0]));  /* 009ca4a5 MOV dword ptr [0xb483ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca4aa RET */
}
__attribute__((noinline)) void fn_009ca4b0(X86 *RECOMP_CTX c) {
    {   /* 009ca4b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca4b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ca4b0u; recomp_jump(c, 0x9ca4b5u); return;
}
__attribute__((noinline)) void fn_009ca4b5(X86 *RECOMP_CTX c) {
    wr32(0xb483ecu, (uint32_t)(c->r[0]));  /* 009ca4b5 MOV dword ptr [0xb483ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca4ba RET */
}
__attribute__((noinline)) void fn_009ca4c0(X86 *RECOMP_CTX c) {
    {   /* 009ca4c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca4c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ca4c0u; recomp_jump(c, 0x9ca4c5u); return;
}
__attribute__((noinline)) void fn_009ca4c5(X86 *RECOMP_CTX c) {
    wr32(0xb483d4u, (uint32_t)(c->r[0]));  /* 009ca4c5 MOV dword ptr [0xb483d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca4ca RET */
}
__attribute__((noinline)) void fn_009ca4d0(X86 *RECOMP_CTX c) {
    {   /* 009ca4d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca4d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ca4d0u; recomp_jump(c, 0x9ca4d5u); return;
}
__attribute__((noinline)) void fn_009ca4d5(X86 *RECOMP_CTX c) {
    wr32(0xb483a8u, (uint32_t)(c->r[0]));  /* 009ca4d5 MOV dword ptr [0xb483a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca4da RET */
}
__attribute__((noinline)) void fn_009ca4e0(X86 *RECOMP_CTX c) {
    {   /* 009ca4e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca4e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ca4e0u; recomp_jump(c, 0x9ca4e5u); return;
}
__attribute__((noinline)) void fn_009ca4e5(X86 *RECOMP_CTX c) {
    wr32(0xb483e4u, (uint32_t)(c->r[0]));  /* 009ca4e5 MOV dword ptr [0xb483e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca4ea RET */
}
__attribute__((noinline)) void fn_009ca4f0(X86 *RECOMP_CTX c) {
    {   /* 009ca4f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca4f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ca4f0u; recomp_jump(c, 0x9ca4f5u); return;
}
__attribute__((noinline)) void fn_009ca4f5(X86 *RECOMP_CTX c) {
    wr32(0xb483a0u, (uint32_t)(c->r[0]));  /* 009ca4f5 MOV dword ptr [0xb483a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca4fa RET */
}
__attribute__((noinline)) void fn_009ca500(X86 *RECOMP_CTX c) {
    {   /* 009ca500 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca505u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ca500u; recomp_jump(c, 0x9ca505u); return;
}
__attribute__((noinline)) void fn_009ca505(X86 *RECOMP_CTX c) {
    wr32(0xb483bcu, (uint32_t)(c->r[0]));  /* 009ca505 MOV dword ptr [0xb483bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca50a RET */
}
__attribute__((noinline)) void fn_009ca510(X86 *RECOMP_CTX c) {
    {   /* 009ca510 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca515u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ca510u; recomp_jump(c, 0x9ca515u); return;
}
__attribute__((noinline)) void fn_009ca515(X86 *RECOMP_CTX c) {
    wr32(0xb483ccu, (uint32_t)(c->r[0]));  /* 009ca515 MOV dword ptr [0xb483cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca51a RET */
}
__attribute__((noinline)) void fn_009ca520(X86 *RECOMP_CTX c) {
    {   /* 009ca520 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca525u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ca520u; recomp_jump(c, 0x9ca525u); return;
}
__attribute__((noinline)) void fn_009ca525(X86 *RECOMP_CTX c) {
    wr32(0xb483c8u, (uint32_t)(c->r[0]));  /* 009ca525 MOV dword ptr [0xb483c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca52a RET */
}
__attribute__((noinline)) void fn_009ca530(X86 *RECOMP_CTX c) {
    {   /* 009ca530 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca535u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ca530u; recomp_jump(c, 0x9ca535u); return;
}
__attribute__((noinline)) void fn_009ca535(X86 *RECOMP_CTX c) {
    wr32(0xb483d0u, (uint32_t)(c->r[0]));  /* 009ca535 MOV dword ptr [0xb483d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca53a RET */
}
__attribute__((noinline)) void fn_009ca540(X86 *RECOMP_CTX c) {
    {   /* 009ca540 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca545u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ca540u; recomp_jump(c, 0x9ca545u); return;
}
__attribute__((noinline)) void fn_009ca545(X86 *RECOMP_CTX c) {
    wr32(0xb483c4u, (uint32_t)(c->r[0]));  /* 009ca545 MOV dword ptr [0xb483c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca54a RET */
}
__attribute__((noinline)) void fn_009ca550(X86 *RECOMP_CTX c) {
    {   /* 009ca550 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca555u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ca550u; recomp_jump(c, 0x9ca555u); return;
}
__attribute__((noinline)) void fn_009ca555(X86 *RECOMP_CTX c) {
    wr32(0xb483b0u, (uint32_t)(c->r[0]));  /* 009ca555 MOV dword ptr [0xb483b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca55a RET */
}
__attribute__((noinline)) void fn_009ca560(X86 *RECOMP_CTX c) {
    {   /* 009ca560 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca565u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ca560u; recomp_jump(c, 0x9ca565u); return;
}
__attribute__((noinline)) void fn_009ca565(X86 *RECOMP_CTX c) {
    wr32(0xb483d8u, (uint32_t)(c->r[0]));  /* 009ca565 MOV dword ptr [0xb483d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca56a RET */
}
__attribute__((noinline)) void fn_009ca570(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb483e0u;  /* 009ca570 MOV ECX,0xb483e0 */
    c->eip = 0x9ca575u; recomp_jump(c, 0x6f0c20u); return;  /* 009ca575 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ca580(X86 *RECOMP_CTX c) {
    {   /* 009ca580 PUSH 0xb48a94 */
        uint32_t v_ = 0xb48a94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca585 PUSH 0xa39590 */
        uint32_t v_ = 0xa39590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48390u;  /* 009ca58a MOV ECX,0xb48390 */
    {   /* 009ca58f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca594u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca58fu; recomp_jump(c, 0x9ca594u); return;
}
__attribute__((noinline)) void fn_009ca594(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca594 RET */
}
__attribute__((noinline)) void fn_009ca5a0(X86 *RECOMP_CTX c) {
    {   /* 009ca5a0 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca5a5 PUSH 0xa3aeac */
        uint32_t v_ = 0xa3aeacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48400u;  /* 009ca5aa MOV ECX,0xb48400 */
    {   /* 009ca5af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca5b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca5afu; recomp_jump(c, 0x9ca5b4u); return;
}
__attribute__((noinline)) void fn_009ca5b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca5b4 RET */
}
__attribute__((noinline)) void fn_009ca5c0(X86 *RECOMP_CTX c) {
    {   /* 009ca5c0 PUSH 0x9e8fa0 */
        uint32_t v_ = 0x9e8fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca5c5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca5cau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca5c5u; recomp_jump(c, 0x9ca5cau); return;
}
__attribute__((noinline)) void fn_009ca5ca(X86 *RECOMP_CTX c) {
    {   /* 009ca5ca POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca5cb RET */
}
__attribute__((noinline)) void fn_009ca5d0(X86 *RECOMP_CTX c) {
    {   /* 009ca5d0 PUSH 0xb48dac */
        uint32_t v_ = 0xb48dacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca5d5 PUSH 0xa3af5c */
        uint32_t v_ = 0xa3af5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48408u;  /* 009ca5da MOV ECX,0xb48408 */
    {   /* 009ca5df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca5e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca5dfu; recomp_jump(c, 0x9ca5e4u); return;
}
__attribute__((noinline)) void fn_009ca5e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca5e4 RET */
}
__attribute__((noinline)) void fn_009ca5f0(X86 *RECOMP_CTX c) {
    {   /* 009ca5f0 PUSH 0xb48380 */
        uint32_t v_ = 0xb48380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca5f5 PUSH 0xa3b044 */
        uint32_t v_ = 0xa3b044u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48418u;  /* 009ca5fa MOV ECX,0xb48418 */
    {   /* 009ca5ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca604u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca5ffu; recomp_jump(c, 0x9ca604u); return;
}
__attribute__((noinline)) void fn_009ca604(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca604 RET */
}
__attribute__((noinline)) void fn_009ca610(X86 *RECOMP_CTX c) {
    {   /* 009ca610 PUSH 0xb49ee0 */
        uint32_t v_ = 0xb49ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca615 PUSH 0xa3b0a8 */
        uint32_t v_ = 0xa3b0a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48428u;  /* 009ca61a MOV ECX,0xb48428 */
    {   /* 009ca61f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca624u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca61fu; recomp_jump(c, 0x9ca624u); return;
}
__attribute__((noinline)) void fn_009ca624(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca624 RET */
}
__attribute__((noinline)) void fn_009ca630(X86 *RECOMP_CTX c) {
    {   /* 009ca630 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca635u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ca630u; recomp_jump(c, 0x9ca635u); return;
}
__attribute__((noinline)) void fn_009ca635(X86 *RECOMP_CTX c) {
    wr32(0xb48458u, (uint32_t)(c->r[0]));  /* 009ca635 MOV dword ptr [0xb48458],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca63a RET */
}
__attribute__((noinline)) void fn_009ca640(X86 *RECOMP_CTX c) {
    {   /* 009ca640 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca645u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ca640u; recomp_jump(c, 0x9ca645u); return;
}
__attribute__((noinline)) void fn_009ca645(X86 *RECOMP_CTX c) {
    wr32(0xb4843cu, (uint32_t)(c->r[0]));  /* 009ca645 MOV dword ptr [0xb4843c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca64a RET */
}
__attribute__((noinline)) void fn_009ca650(X86 *RECOMP_CTX c) {
    {   /* 009ca650 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca655u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ca650u; recomp_jump(c, 0x9ca655u); return;
}
__attribute__((noinline)) void fn_009ca655(X86 *RECOMP_CTX c) {
    wr32(0xb48454u, (uint32_t)(c->r[0]));  /* 009ca655 MOV dword ptr [0xb48454],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca65a RET */
}
__attribute__((noinline)) void fn_009ca660(X86 *RECOMP_CTX c) {
    {   /* 009ca660 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca665u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ca660u; recomp_jump(c, 0x9ca665u); return;
}
__attribute__((noinline)) void fn_009ca665(X86 *RECOMP_CTX c) {
    wr32(0xb48484u, (uint32_t)(c->r[0]));  /* 009ca665 MOV dword ptr [0xb48484],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca66a RET */
}
__attribute__((noinline)) void fn_009ca670(X86 *RECOMP_CTX c) {
    {   /* 009ca670 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca675u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ca670u; recomp_jump(c, 0x9ca675u); return;
}
__attribute__((noinline)) void fn_009ca675(X86 *RECOMP_CTX c) {
    wr32(0xb48468u, (uint32_t)(c->r[0]));  /* 009ca675 MOV dword ptr [0xb48468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca67a RET */
}
__attribute__((noinline)) void fn_009ca680(X86 *RECOMP_CTX c) {
    {   /* 009ca680 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca685u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ca680u; recomp_jump(c, 0x9ca685u); return;
}
__attribute__((noinline)) void fn_009ca685(X86 *RECOMP_CTX c) {
    wr32(0xb48438u, (uint32_t)(c->r[0]));  /* 009ca685 MOV dword ptr [0xb48438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca68a RET */
}
__attribute__((noinline)) void fn_009ca690(X86 *RECOMP_CTX c) {
    {   /* 009ca690 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca695u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ca690u; recomp_jump(c, 0x9ca695u); return;
}
__attribute__((noinline)) void fn_009ca695(X86 *RECOMP_CTX c) {
    wr32(0xb48490u, (uint32_t)(c->r[0]));  /* 009ca695 MOV dword ptr [0xb48490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca69a RET */
}
__attribute__((noinline)) void fn_009ca6a0(X86 *RECOMP_CTX c) {
    {   /* 009ca6a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca6a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ca6a0u; recomp_jump(c, 0x9ca6a5u); return;
}
__attribute__((noinline)) void fn_009ca6a5(X86 *RECOMP_CTX c) {
    wr32(0xb48444u, (uint32_t)(c->r[0]));  /* 009ca6a5 MOV dword ptr [0xb48444],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca6aa RET */
}
__attribute__((noinline)) void fn_009ca6b0(X86 *RECOMP_CTX c) {
    {   /* 009ca6b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca6b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ca6b0u; recomp_jump(c, 0x9ca6b5u); return;
}
__attribute__((noinline)) void fn_009ca6b5(X86 *RECOMP_CTX c) {
    wr32(0xb4844cu, (uint32_t)(c->r[0]));  /* 009ca6b5 MOV dword ptr [0xb4844c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca6ba RET */
}
__attribute__((noinline)) void fn_009ca6c0(X86 *RECOMP_CTX c) {
    {   /* 009ca6c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca6c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ca6c0u; recomp_jump(c, 0x9ca6c5u); return;
}
__attribute__((noinline)) void fn_009ca6c5(X86 *RECOMP_CTX c) {
    wr32(0xb48494u, (uint32_t)(c->r[0]));  /* 009ca6c5 MOV dword ptr [0xb48494],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca6ca RET */
}
__attribute__((noinline)) void fn_009ca6d0(X86 *RECOMP_CTX c) {
    {   /* 009ca6d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca6d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ca6d0u; recomp_jump(c, 0x9ca6d5u); return;
}
__attribute__((noinline)) void fn_009ca6d5(X86 *RECOMP_CTX c) {
    wr32(0xb4847cu, (uint32_t)(c->r[0]));  /* 009ca6d5 MOV dword ptr [0xb4847c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca6da RET */
}
__attribute__((noinline)) void fn_009ca6e0(X86 *RECOMP_CTX c) {
    {   /* 009ca6e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca6e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ca6e0u; recomp_jump(c, 0x9ca6e5u); return;
}
__attribute__((noinline)) void fn_009ca6e5(X86 *RECOMP_CTX c) {
    wr32(0xb48448u, (uint32_t)(c->r[0]));  /* 009ca6e5 MOV dword ptr [0xb48448],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca6ea RET */
}
__attribute__((noinline)) void fn_009ca6f0(X86 *RECOMP_CTX c) {
    {   /* 009ca6f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca6f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ca6f0u; recomp_jump(c, 0x9ca6f5u); return;
}
__attribute__((noinline)) void fn_009ca6f5(X86 *RECOMP_CTX c) {
    wr32(0xb4848cu, (uint32_t)(c->r[0]));  /* 009ca6f5 MOV dword ptr [0xb4848c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca6fa RET */
}
__attribute__((noinline)) void fn_009ca700(X86 *RECOMP_CTX c) {
    {   /* 009ca700 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca705u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ca700u; recomp_jump(c, 0x9ca705u); return;
}
__attribute__((noinline)) void fn_009ca705(X86 *RECOMP_CTX c) {
    wr32(0xb48440u, (uint32_t)(c->r[0]));  /* 009ca705 MOV dword ptr [0xb48440],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca70a RET */
}
__attribute__((noinline)) void fn_009ca710(X86 *RECOMP_CTX c) {
    {   /* 009ca710 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca715u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ca710u; recomp_jump(c, 0x9ca715u); return;
}
__attribute__((noinline)) void fn_009ca715(X86 *RECOMP_CTX c) {
    wr32(0xb4845cu, (uint32_t)(c->r[0]));  /* 009ca715 MOV dword ptr [0xb4845c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca71a RET */
}
__attribute__((noinline)) void fn_009ca720(X86 *RECOMP_CTX c) {
    {   /* 009ca720 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca725u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ca720u; recomp_jump(c, 0x9ca725u); return;
}
__attribute__((noinline)) void fn_009ca725(X86 *RECOMP_CTX c) {
    wr32(0xb48474u, (uint32_t)(c->r[0]));  /* 009ca725 MOV dword ptr [0xb48474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca72a RET */
}
__attribute__((noinline)) void fn_009ca730(X86 *RECOMP_CTX c) {
    {   /* 009ca730 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca735u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ca730u; recomp_jump(c, 0x9ca735u); return;
}
__attribute__((noinline)) void fn_009ca735(X86 *RECOMP_CTX c) {
    wr32(0xb48470u, (uint32_t)(c->r[0]));  /* 009ca735 MOV dword ptr [0xb48470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca73a RET */
}
__attribute__((noinline)) void fn_009ca740(X86 *RECOMP_CTX c) {
    {   /* 009ca740 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca745u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ca740u; recomp_jump(c, 0x9ca745u); return;
}
__attribute__((noinline)) void fn_009ca745(X86 *RECOMP_CTX c) {
    wr32(0xb48478u, (uint32_t)(c->r[0]));  /* 009ca745 MOV dword ptr [0xb48478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca74a RET */
}
__attribute__((noinline)) void fn_009ca750(X86 *RECOMP_CTX c) {
    {   /* 009ca750 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca755u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ca750u; recomp_jump(c, 0x9ca755u); return;
}
__attribute__((noinline)) void fn_009ca755(X86 *RECOMP_CTX c) {
    wr32(0xb4846cu, (uint32_t)(c->r[0]));  /* 009ca755 MOV dword ptr [0xb4846c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca75a RET */
}
__attribute__((noinline)) void fn_009ca760(X86 *RECOMP_CTX c) {
    {   /* 009ca760 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca765u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ca760u; recomp_jump(c, 0x9ca765u); return;
}
__attribute__((noinline)) void fn_009ca765(X86 *RECOMP_CTX c) {
    wr32(0xb48450u, (uint32_t)(c->r[0]));  /* 009ca765 MOV dword ptr [0xb48450],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca76a RET */
}
__attribute__((noinline)) void fn_009ca770(X86 *RECOMP_CTX c) {
    {   /* 009ca770 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca775u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ca770u; recomp_jump(c, 0x9ca775u); return;
}
__attribute__((noinline)) void fn_009ca775(X86 *RECOMP_CTX c) {
    wr32(0xb48480u, (uint32_t)(c->r[0]));  /* 009ca775 MOV dword ptr [0xb48480],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca77a RET */
}
__attribute__((noinline)) void fn_009ca780(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48488u;  /* 009ca780 MOV ECX,0xb48488 */
    c->eip = 0x9ca785u; recomp_jump(c, 0x6f0c20u); return;  /* 009ca785 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ca790(X86 *RECOMP_CTX c) {
    {   /* 009ca790 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca795 PUSH 0xa3983c */
        uint32_t v_ = 0xa3983cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48460u;  /* 009ca79a MOV ECX,0xb48460 */
    {   /* 009ca79f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca7a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca79fu; recomp_jump(c, 0x9ca7a4u); return;
}
__attribute__((noinline)) void fn_009ca7a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca7a4 RET */
}
__attribute__((noinline)) void fn_009ca7b0(X86 *RECOMP_CTX c) {
    {   /* 009ca7b0 PUSH 0xb49dfc */
        uint32_t v_ = 0xb49dfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca7b5 PUSH 0xa3b3c0 */
        uint32_t v_ = 0xa3b3c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb484a0u;  /* 009ca7ba MOV ECX,0xb484a0 */
    {   /* 009ca7bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca7c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca7bfu; recomp_jump(c, 0x9ca7c4u); return;
}
__attribute__((noinline)) void fn_009ca7c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca7c4 RET */
}
__attribute__((noinline)) void fn_009ca7d0(X86 *RECOMP_CTX c) {
    {   /* 009ca7d0 PUSH 0xb48380 */
        uint32_t v_ = 0xb48380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca7d5 PUSH 0xa3b634 */
        uint32_t v_ = 0xa3b634u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48538u;  /* 009ca7da MOV ECX,0xb48538 */
    {   /* 009ca7df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca7e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca7dfu; recomp_jump(c, 0x9ca7e4u); return;
}
__attribute__((noinline)) void fn_009ca7e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca7e4 RET */
}
__attribute__((noinline)) void fn_009ca7f0(X86 *RECOMP_CTX c) {
    {   /* 009ca7f0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca7f5 PUSH 0xa3b720 */
        uint32_t v_ = 0xa3b720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48540u;  /* 009ca7fa MOV ECX,0xb48540 */
    {   /* 009ca7ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca804u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca7ffu; recomp_jump(c, 0x9ca804u); return;
}
__attribute__((noinline)) void fn_009ca804(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca804 RET */
}
__attribute__((noinline)) void fn_009ca810(X86 *RECOMP_CTX c) {
    {   /* 009ca810 PUSH 0xb4bd00 */
        uint32_t v_ = 0xb4bd00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca815 PUSH 0xa3c2a4 */
        uint32_t v_ = 0xa3c2a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4854cu;  /* 009ca81a MOV ECX,0xb4854c */
    {   /* 009ca81f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca824u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca81fu; recomp_jump(c, 0x9ca824u); return;
}
__attribute__((noinline)) void fn_009ca824(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca824 RET */
}
__attribute__((noinline)) void fn_009ca830(X86 *RECOMP_CTX c) {
    {   /* 009ca830 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca835 PUSH 0xa3c32c */
        uint32_t v_ = 0xa3c32cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48554u;  /* 009ca83a MOV ECX,0xb48554 */
    {   /* 009ca83f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca844u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca83fu; recomp_jump(c, 0x9ca844u); return;
}
__attribute__((noinline)) void fn_009ca844(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca844 RET */
}
__attribute__((noinline)) void fn_009ca850(X86 *RECOMP_CTX c) {
    {   /* 009ca850 PUSH 0xb48600 */
        uint32_t v_ = 0xb48600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca855 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9ca85bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9ca855u; recomp_jump(c, 0x9ca85bu); return;
}
__attribute__((noinline)) void fn_009ca85b(X86 *RECOMP_CTX c) {
    {   /* 009ca85b PUSH 0x9e9030 */
        uint32_t v_ = 0x9e9030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca860 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca865u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca860u; recomp_jump(c, 0x9ca865u); return;
}
__attribute__((noinline)) void fn_009ca865(X86 *RECOMP_CTX c) {
    {   /* 009ca865 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca866 RET */
}
__attribute__((noinline)) void fn_009ca870(X86 *RECOMP_CTX c) {
    {   /* 009ca870 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca872 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca874 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca876 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca878 CALL dword ptr [0x9eb130] */
        uint32_t t_ = rd32(0x9eb130u);
        c->r[4] -= 4; wr32(c->r[4], 0x9ca87eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9ca878u; recomp_jump(c, 0x9ca87eu); return;
}
__attribute__((noinline)) void fn_009ca87e(X86 *RECOMP_CTX c) {
    {   /* 009ca87e PUSH 0x9e9040 */
        uint32_t v_ = 0x9e9040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad0a04u, (uint32_t)(c->r[0]));  /* 009ca883 MOV dword ptr [0xad0a04],EAX */
    {   /* 009ca888 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca88du);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ca888u; recomp_jump(c, 0x9ca88du); return;
}
__attribute__((noinline)) void fn_009ca88d(X86 *RECOMP_CTX c) {
    {   /* 009ca88d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca88e RET */
}
__attribute__((noinline)) void fn_009ca890(X86 *RECOMP_CTX c) {
    {   /* 009ca890 PUSH 0xb48690 */
        uint32_t v_ = 0xb48690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca895 PUSH 0xa3c650 */
        uint32_t v_ = 0xa3c650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48684u;  /* 009ca89a MOV ECX,0xb48684 */
    {   /* 009ca89f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca8a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca89fu; recomp_jump(c, 0x9ca8a4u); return;
}
__attribute__((noinline)) void fn_009ca8a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca8a4 RET */
}
__attribute__((noinline)) void fn_009ca8b0(X86 *RECOMP_CTX c) {
    {   /* 009ca8b0 PUSH 0xb48dc8 */
        uint32_t v_ = 0xb48dc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ca8b5 PUSH 0xa3a018 */
        uint32_t v_ = 0xa3a018u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48690u;  /* 009ca8ba MOV ECX,0xb48690 */
    {   /* 009ca8bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca8c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ca8bfu; recomp_jump(c, 0x9ca8c4u); return;
}
__attribute__((noinline)) void fn_009ca8c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca8c4 RET */
}
__attribute__((noinline)) void fn_009ca8d0(X86 *RECOMP_CTX c) {
    {   /* 009ca8d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca8d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ca8d0u; recomp_jump(c, 0x9ca8d5u); return;
}
__attribute__((noinline)) void fn_009ca8d5(X86 *RECOMP_CTX c) {
    wr32(0xb486c0u, (uint32_t)(c->r[0]));  /* 009ca8d5 MOV dword ptr [0xb486c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca8da RET */
}
__attribute__((noinline)) void fn_009ca8e0(X86 *RECOMP_CTX c) {
    {   /* 009ca8e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca8e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ca8e0u; recomp_jump(c, 0x9ca8e5u); return;
}
__attribute__((noinline)) void fn_009ca8e5(X86 *RECOMP_CTX c) {
    wr32(0xb486a4u, (uint32_t)(c->r[0]));  /* 009ca8e5 MOV dword ptr [0xb486a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca8ea RET */
}
__attribute__((noinline)) void fn_009ca8f0(X86 *RECOMP_CTX c) {
    {   /* 009ca8f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca8f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ca8f0u; recomp_jump(c, 0x9ca8f5u); return;
}
__attribute__((noinline)) void fn_009ca8f5(X86 *RECOMP_CTX c) {
    wr32(0xb486bcu, (uint32_t)(c->r[0]));  /* 009ca8f5 MOV dword ptr [0xb486bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca8fa RET */
}
__attribute__((noinline)) void fn_009ca900(X86 *RECOMP_CTX c) {
    {   /* 009ca900 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca905u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ca900u; recomp_jump(c, 0x9ca905u); return;
}
__attribute__((noinline)) void fn_009ca905(X86 *RECOMP_CTX c) {
    wr32(0xb486f0u, (uint32_t)(c->r[0]));  /* 009ca905 MOV dword ptr [0xb486f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca90a RET */
}
__attribute__((noinline)) void fn_009ca910(X86 *RECOMP_CTX c) {
    {   /* 009ca910 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca915u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ca910u; recomp_jump(c, 0x9ca915u); return;
}
__attribute__((noinline)) void fn_009ca915(X86 *RECOMP_CTX c) {
    wr32(0xb486d0u, (uint32_t)(c->r[0]));  /* 009ca915 MOV dword ptr [0xb486d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca91a RET */
}
__attribute__((noinline)) void fn_009ca920(X86 *RECOMP_CTX c) {
    {   /* 009ca920 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca925u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ca920u; recomp_jump(c, 0x9ca925u); return;
}
__attribute__((noinline)) void fn_009ca925(X86 *RECOMP_CTX c) {
    wr32(0xb486a0u, (uint32_t)(c->r[0]));  /* 009ca925 MOV dword ptr [0xb486a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca92a RET */
}
__attribute__((noinline)) void fn_009ca930(X86 *RECOMP_CTX c) {
    {   /* 009ca930 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca935u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ca930u; recomp_jump(c, 0x9ca935u); return;
}
__attribute__((noinline)) void fn_009ca935(X86 *RECOMP_CTX c) {
    wr32(0xb486fcu, (uint32_t)(c->r[0]));  /* 009ca935 MOV dword ptr [0xb486fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca93a RET */
}
__attribute__((noinline)) void fn_009ca940(X86 *RECOMP_CTX c) {
    {   /* 009ca940 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca945u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ca940u; recomp_jump(c, 0x9ca945u); return;
}
__attribute__((noinline)) void fn_009ca945(X86 *RECOMP_CTX c) {
    wr32(0xb486acu, (uint32_t)(c->r[0]));  /* 009ca945 MOV dword ptr [0xb486ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca94a RET */
}
__attribute__((noinline)) void fn_009ca950(X86 *RECOMP_CTX c) {
    {   /* 009ca950 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca955u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ca950u; recomp_jump(c, 0x9ca955u); return;
}
__attribute__((noinline)) void fn_009ca955(X86 *RECOMP_CTX c) {
    wr32(0xb486b4u, (uint32_t)(c->r[0]));  /* 009ca955 MOV dword ptr [0xb486b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca95a RET */
}
__attribute__((noinline)) void fn_009ca960(X86 *RECOMP_CTX c) {
    {   /* 009ca960 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca965u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ca960u; recomp_jump(c, 0x9ca965u); return;
}
__attribute__((noinline)) void fn_009ca965(X86 *RECOMP_CTX c) {
    wr32(0xb48700u, (uint32_t)(c->r[0]));  /* 009ca965 MOV dword ptr [0xb48700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca96a RET */
}
__attribute__((noinline)) void fn_009ca970(X86 *RECOMP_CTX c) {
    {   /* 009ca970 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca975u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ca970u; recomp_jump(c, 0x9ca975u); return;
}
__attribute__((noinline)) void fn_009ca975(X86 *RECOMP_CTX c) {
    wr32(0xb486e8u, (uint32_t)(c->r[0]));  /* 009ca975 MOV dword ptr [0xb486e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca97a RET */
}
__attribute__((noinline)) void fn_009ca980(X86 *RECOMP_CTX c) {
    {   /* 009ca980 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca985u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ca980u; recomp_jump(c, 0x9ca985u); return;
}
__attribute__((noinline)) void fn_009ca985(X86 *RECOMP_CTX c) {
    wr32(0xb486b0u, (uint32_t)(c->r[0]));  /* 009ca985 MOV dword ptr [0xb486b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca98a RET */
}
__attribute__((noinline)) void fn_009ca990(X86 *RECOMP_CTX c) {
    {   /* 009ca990 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca995u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ca990u; recomp_jump(c, 0x9ca995u); return;
}
__attribute__((noinline)) void fn_009ca995(X86 *RECOMP_CTX c) {
    wr32(0xb486f8u, (uint32_t)(c->r[0]));  /* 009ca995 MOV dword ptr [0xb486f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca99a RET */
}
__attribute__((noinline)) void fn_009ca9a0(X86 *RECOMP_CTX c) {
    {   /* 009ca9a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca9a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ca9a0u; recomp_jump(c, 0x9ca9a5u); return;
}
__attribute__((noinline)) void fn_009ca9a5(X86 *RECOMP_CTX c) {
    wr32(0xb486a8u, (uint32_t)(c->r[0]));  /* 009ca9a5 MOV dword ptr [0xb486a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca9aa RET */
}
__attribute__((noinline)) void fn_009ca9b0(X86 *RECOMP_CTX c) {
    {   /* 009ca9b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca9b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ca9b0u; recomp_jump(c, 0x9ca9b5u); return;
}
__attribute__((noinline)) void fn_009ca9b5(X86 *RECOMP_CTX c) {
    wr32(0xb486ccu, (uint32_t)(c->r[0]));  /* 009ca9b5 MOV dword ptr [0xb486cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca9ba RET */
}
__attribute__((noinline)) void fn_009ca9c0(X86 *RECOMP_CTX c) {
    {   /* 009ca9c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca9c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ca9c0u; recomp_jump(c, 0x9ca9c5u); return;
}
__attribute__((noinline)) void fn_009ca9c5(X86 *RECOMP_CTX c) {
    wr32(0xb486dcu, (uint32_t)(c->r[0]));  /* 009ca9c5 MOV dword ptr [0xb486dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca9ca RET */
}
__attribute__((noinline)) void fn_009ca9d0(X86 *RECOMP_CTX c) {
    {   /* 009ca9d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca9d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ca9d0u; recomp_jump(c, 0x9ca9d5u); return;
}
__attribute__((noinline)) void fn_009ca9d5(X86 *RECOMP_CTX c) {
    wr32(0xb486d8u, (uint32_t)(c->r[0]));  /* 009ca9d5 MOV dword ptr [0xb486d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca9da RET */
}
__attribute__((noinline)) void fn_009ca9e0(X86 *RECOMP_CTX c) {
    {   /* 009ca9e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca9e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ca9e0u; recomp_jump(c, 0x9ca9e5u); return;
}
__attribute__((noinline)) void fn_009ca9e5(X86 *RECOMP_CTX c) {
    wr32(0xb486e4u, (uint32_t)(c->r[0]));  /* 009ca9e5 MOV dword ptr [0xb486e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca9ea RET */
}
__attribute__((noinline)) void fn_009ca9f0(X86 *RECOMP_CTX c) {
    {   /* 009ca9f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ca9f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ca9f0u; recomp_jump(c, 0x9ca9f5u); return;
}
__attribute__((noinline)) void fn_009ca9f5(X86 *RECOMP_CTX c) {
    wr32(0xb486d4u, (uint32_t)(c->r[0]));  /* 009ca9f5 MOV dword ptr [0xb486d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ca9fa RET */
}
__attribute__((noinline)) void fn_009caa00(X86 *RECOMP_CTX c) {
    {   /* 009caa00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caa05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9caa00u; recomp_jump(c, 0x9caa05u); return;
}
__attribute__((noinline)) void fn_009caa05(X86 *RECOMP_CTX c) {
    wr32(0xb486b8u, (uint32_t)(c->r[0]));  /* 009caa05 MOV dword ptr [0xb486b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caa0a RET */
}
__attribute__((noinline)) void fn_009caa10(X86 *RECOMP_CTX c) {
    {   /* 009caa10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caa15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9caa10u; recomp_jump(c, 0x9caa15u); return;
}
__attribute__((noinline)) void fn_009caa15(X86 *RECOMP_CTX c) {
    wr32(0xb486ecu, (uint32_t)(c->r[0]));  /* 009caa15 MOV dword ptr [0xb486ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caa1a RET */
}
__attribute__((noinline)) void fn_009caa20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb486f4u;  /* 009caa20 MOV ECX,0xb486f4 */
    c->eip = 0x9caa25u; recomp_jump(c, 0x6f0c20u); return;  /* 009caa25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009caa30(X86 *RECOMP_CTX c) {
    {   /* 009caa30 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caa35 PUSH 0xa39824 */
        uint32_t v_ = 0xa39824u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb486c4u;  /* 009caa3a MOV ECX,0xb486c4 */
    {   /* 009caa3f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caa44u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9caa3fu; recomp_jump(c, 0x9caa44u); return;
}
__attribute__((noinline)) void fn_009caa44(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caa44 RET */
}
__attribute__((noinline)) void fn_009caa50(X86 *RECOMP_CTX c) {
    {   /* 009caa50 PUSH 0x9e9080 */
        uint32_t v_ = 0x9e9080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caa55 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9caa5au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9caa55u; recomp_jump(c, 0x9caa5au); return;
}
__attribute__((noinline)) void fn_009caa5a(X86 *RECOMP_CTX c) {
    {   /* 009caa5a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caa5b RET */
}
__attribute__((noinline)) void fn_009caa60(X86 *RECOMP_CTX c) {
    {   /* 009caa60 PUSH 0xb4bd08 */
        uint32_t v_ = 0xb4bd08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caa65 PUSH 0xa3b470 */
        uint32_t v_ = 0xa3b470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48728u;  /* 009caa6a MOV ECX,0xb48728 */
    {   /* 009caa6f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caa74u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9caa6fu; recomp_jump(c, 0x9caa74u); return;
}
__attribute__((noinline)) void fn_009caa74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caa74 RET */
}
__attribute__((noinline)) void fn_009caa80(X86 *RECOMP_CTX c) {
    {   /* 009caa80 MOVAPS XMM0,xmmword ptr [0xb48730] */
        uint32_t s0_ = rd32(0xb48730u + 0u);
        uint32_t s1_ = rd32(0xb48730u + 4u);
        uint32_t s2_ = rd32(0xb48730u + 8u);
        uint32_t s3_ = rd32(0xb48730u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 009caa87 MOVAPS xmmword ptr [0xb48740],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(0xb48740u + 0u, s0_);
        wr32(0xb48740u + 4u, s1_);
        wr32(0xb48740u + 8u, s2_);
        wr32(0xb48740u + 12u, s3_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caa8e RET */
}
__attribute__((noinline)) void fn_009caa90(X86 *RECOMP_CTX c) {
    {   /* 009caa90 PUSH 0xb48554 */
        uint32_t v_ = 0xb48554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caa95 PUSH 0xa3ce98 */
        uint32_t v_ = 0xa3ce98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48880u;  /* 009caa9a MOV ECX,0xb48880 */
    {   /* 009caa9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caaa4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9caa9fu; recomp_jump(c, 0x9caaa4u); return;
}
__attribute__((noinline)) void fn_009caaa4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caaa4 RET */
}
__attribute__((noinline)) void fn_009caab0(X86 *RECOMP_CTX c) {
    {   /* 009caab0 PUSH 0xb48800 */
        uint32_t v_ = 0xb48800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caab5 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9caabbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9caab5u; recomp_jump(c, 0x9caabbu); return;
}
__attribute__((noinline)) void fn_009caabb(X86 *RECOMP_CTX c) {
    {   /* 009caabb PUSH 0x9e90b0 */
        uint32_t v_ = 0x9e90b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caac0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9caac5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9caac0u; recomp_jump(c, 0x9caac5u); return;
}
__attribute__((noinline)) void fn_009caac5(X86 *RECOMP_CTX c) {
    {   /* 009caac5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caac6 RET */
}
__attribute__((noinline)) void fn_009caad0(X86 *RECOMP_CTX c) {
    {   /* 009caad0 PUSH 0x9e9180 */
        uint32_t v_ = 0x9e9180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caad5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9caadau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9caad5u; recomp_jump(c, 0x9caadau); return;
}
__attribute__((noinline)) void fn_009caada(X86 *RECOMP_CTX c) {
    {   /* 009caada POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caadb RET */
}
__attribute__((noinline)) void fn_009caae0(X86 *RECOMP_CTX c) {
    {   /* 009caae0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caae5 PUSH 0xa3b460 */
        uint32_t v_ = 0xa3b460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb488bcu;  /* 009caaea MOV ECX,0xb488bc */
    {   /* 009caaef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caaf4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9caaefu; recomp_jump(c, 0x9caaf4u); return;
}
__attribute__((noinline)) void fn_009caaf4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caaf4 RET */
}
__attribute__((noinline)) void fn_009cab00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 009cab00 MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 009cab05 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 009cab0b MOV EDX,dword ptr [0xb482d8] */
    wr32(0xb488c4u, (uint32_t)(c->r[0]));  /* 009cab11 MOV dword ptr [0xb488c4],EAX */
    wr32(0xb488c8u, (uint32_t)(c->r[1]));  /* 009cab16 MOV dword ptr [0xb488c8],ECX */
    wr32(0xb488ccu, (uint32_t)(c->r[2]));  /* 009cab1c MOV dword ptr [0xb488cc],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cab22 RET */
}
__attribute__((noinline)) void fn_009cab30(X86 *RECOMP_CTX c) {
    {   /* 009cab30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cab35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cab30u; recomp_jump(c, 0x9cab35u); return;
}
__attribute__((noinline)) void fn_009cab35(X86 *RECOMP_CTX c) {
    wr32(0xb488f4u, (uint32_t)(c->r[0]));  /* 009cab35 MOV dword ptr [0xb488f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cab3a RET */
}
__attribute__((noinline)) void fn_009cab40(X86 *RECOMP_CTX c) {
    {   /* 009cab40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cab45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cab40u; recomp_jump(c, 0x9cab45u); return;
}
__attribute__((noinline)) void fn_009cab45(X86 *RECOMP_CTX c) {
    wr32(0xb488d8u, (uint32_t)(c->r[0]));  /* 009cab45 MOV dword ptr [0xb488d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cab4a RET */
}
__attribute__((noinline)) void fn_009cab50(X86 *RECOMP_CTX c) {
    {   /* 009cab50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cab55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cab50u; recomp_jump(c, 0x9cab55u); return;
}
__attribute__((noinline)) void fn_009cab55(X86 *RECOMP_CTX c) {
    wr32(0xb488f0u, (uint32_t)(c->r[0]));  /* 009cab55 MOV dword ptr [0xb488f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cab5a RET */
}
__attribute__((noinline)) void fn_009cab60(X86 *RECOMP_CTX c) {
    {   /* 009cab60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cab65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cab60u; recomp_jump(c, 0x9cab65u); return;
}
__attribute__((noinline)) void fn_009cab65(X86 *RECOMP_CTX c) {
    wr32(0xb48918u, (uint32_t)(c->r[0]));  /* 009cab65 MOV dword ptr [0xb48918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cab6a RET */
}
__attribute__((noinline)) void fn_009cab70(X86 *RECOMP_CTX c) {
    {   /* 009cab70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cab75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cab70u; recomp_jump(c, 0x9cab75u); return;
}
__attribute__((noinline)) void fn_009cab75(X86 *RECOMP_CTX c) {
    wr32(0xb488fcu, (uint32_t)(c->r[0]));  /* 009cab75 MOV dword ptr [0xb488fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cab7a RET */
}
__attribute__((noinline)) void fn_009cab80(X86 *RECOMP_CTX c) {
    {   /* 009cab80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cab85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cab80u; recomp_jump(c, 0x9cab85u); return;
}
__attribute__((noinline)) void fn_009cab85(X86 *RECOMP_CTX c) {
    wr32(0xb488d4u, (uint32_t)(c->r[0]));  /* 009cab85 MOV dword ptr [0xb488d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cab8a RET */
}
__attribute__((noinline)) void fn_009cab90(X86 *RECOMP_CTX c) {
    {   /* 009cab90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cab95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cab90u; recomp_jump(c, 0x9cab95u); return;
}
__attribute__((noinline)) void fn_009cab95(X86 *RECOMP_CTX c) {
    wr32(0xb48924u, (uint32_t)(c->r[0]));  /* 009cab95 MOV dword ptr [0xb48924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cab9a RET */
}
__attribute__((noinline)) void fn_009caba0(X86 *RECOMP_CTX c) {
    {   /* 009caba0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caba5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9caba0u; recomp_jump(c, 0x9caba5u); return;
}
__attribute__((noinline)) void fn_009caba5(X86 *RECOMP_CTX c) {
    wr32(0xb488e0u, (uint32_t)(c->r[0]));  /* 009caba5 MOV dword ptr [0xb488e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cabaa RET */
}
__attribute__((noinline)) void fn_009cabb0(X86 *RECOMP_CTX c) {
    {   /* 009cabb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cabb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cabb0u; recomp_jump(c, 0x9cabb5u); return;
}
__attribute__((noinline)) void fn_009cabb5(X86 *RECOMP_CTX c) {
    wr32(0xb488e8u, (uint32_t)(c->r[0]));  /* 009cabb5 MOV dword ptr [0xb488e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cabba RET */
}
__attribute__((noinline)) void fn_009cabc0(X86 *RECOMP_CTX c) {
    {   /* 009cabc0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cabc5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cabc0u; recomp_jump(c, 0x9cabc5u); return;
}
__attribute__((noinline)) void fn_009cabc5(X86 *RECOMP_CTX c) {
    wr32(0xb48928u, (uint32_t)(c->r[0]));  /* 009cabc5 MOV dword ptr [0xb48928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cabca RET */
}
__attribute__((noinline)) void fn_009cabd0(X86 *RECOMP_CTX c) {
    {   /* 009cabd0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cabd5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cabd0u; recomp_jump(c, 0x9cabd5u); return;
}
__attribute__((noinline)) void fn_009cabd5(X86 *RECOMP_CTX c) {
    wr32(0xb48910u, (uint32_t)(c->r[0]));  /* 009cabd5 MOV dword ptr [0xb48910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cabda RET */
}
__attribute__((noinline)) void fn_009cabe0(X86 *RECOMP_CTX c) {
    {   /* 009cabe0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cabe5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cabe0u; recomp_jump(c, 0x9cabe5u); return;
}
__attribute__((noinline)) void fn_009cabe5(X86 *RECOMP_CTX c) {
    wr32(0xb488e4u, (uint32_t)(c->r[0]));  /* 009cabe5 MOV dword ptr [0xb488e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cabea RET */
}
__attribute__((noinline)) void fn_009cabf0(X86 *RECOMP_CTX c) {
    {   /* 009cabf0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cabf5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cabf0u; recomp_jump(c, 0x9cabf5u); return;
}
__attribute__((noinline)) void fn_009cabf5(X86 *RECOMP_CTX c) {
    wr32(0xb48920u, (uint32_t)(c->r[0]));  /* 009cabf5 MOV dword ptr [0xb48920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cabfa RET */
}
__attribute__((noinline)) void fn_009cac00(X86 *RECOMP_CTX c) {
    {   /* 009cac00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cac05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cac00u; recomp_jump(c, 0x9cac05u); return;
}
__attribute__((noinline)) void fn_009cac05(X86 *RECOMP_CTX c) {
    wr32(0xb488dcu, (uint32_t)(c->r[0]));  /* 009cac05 MOV dword ptr [0xb488dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cac0a RET */
}
__attribute__((noinline)) void fn_009cac10(X86 *RECOMP_CTX c) {
    {   /* 009cac10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cac15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cac10u; recomp_jump(c, 0x9cac15u); return;
}
__attribute__((noinline)) void fn_009cac15(X86 *RECOMP_CTX c) {
    wr32(0xb488f8u, (uint32_t)(c->r[0]));  /* 009cac15 MOV dword ptr [0xb488f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cac1a RET */
}
__attribute__((noinline)) void fn_009cac20(X86 *RECOMP_CTX c) {
    {   /* 009cac20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cac25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cac20u; recomp_jump(c, 0x9cac25u); return;
}
__attribute__((noinline)) void fn_009cac25(X86 *RECOMP_CTX c) {
    wr32(0xb48908u, (uint32_t)(c->r[0]));  /* 009cac25 MOV dword ptr [0xb48908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cac2a RET */
}
__attribute__((noinline)) void fn_009cac30(X86 *RECOMP_CTX c) {
    {   /* 009cac30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cac35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cac30u; recomp_jump(c, 0x9cac35u); return;
}
__attribute__((noinline)) void fn_009cac35(X86 *RECOMP_CTX c) {
    wr32(0xb48904u, (uint32_t)(c->r[0]));  /* 009cac35 MOV dword ptr [0xb48904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cac3a RET */
}
__attribute__((noinline)) void fn_009cac40(X86 *RECOMP_CTX c) {
    {   /* 009cac40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cac45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cac40u; recomp_jump(c, 0x9cac45u); return;
}
__attribute__((noinline)) void fn_009cac45(X86 *RECOMP_CTX c) {
    wr32(0xb4890cu, (uint32_t)(c->r[0]));  /* 009cac45 MOV dword ptr [0xb4890c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cac4a RET */
}
__attribute__((noinline)) void fn_009cac50(X86 *RECOMP_CTX c) {
    {   /* 009cac50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cac55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cac50u; recomp_jump(c, 0x9cac55u); return;
}
__attribute__((noinline)) void fn_009cac55(X86 *RECOMP_CTX c) {
    wr32(0xb48900u, (uint32_t)(c->r[0]));  /* 009cac55 MOV dword ptr [0xb48900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cac5a RET */
}
__attribute__((noinline)) void fn_009cac60(X86 *RECOMP_CTX c) {
    {   /* 009cac60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cac65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cac60u; recomp_jump(c, 0x9cac65u); return;
}
__attribute__((noinline)) void fn_009cac65(X86 *RECOMP_CTX c) {
    wr32(0xb488ecu, (uint32_t)(c->r[0]));  /* 009cac65 MOV dword ptr [0xb488ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cac6a RET */
}
__attribute__((noinline)) void fn_009cac70(X86 *RECOMP_CTX c) {
    {   /* 009cac70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cac75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cac70u; recomp_jump(c, 0x9cac75u); return;
}
__attribute__((noinline)) void fn_009cac75(X86 *RECOMP_CTX c) {
    wr32(0xb48914u, (uint32_t)(c->r[0]));  /* 009cac75 MOV dword ptr [0xb48914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cac7a RET */
}
__attribute__((noinline)) void fn_009cac80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4891cu;  /* 009cac80 MOV ECX,0xb4891c */
    c->eip = 0x9cac85u; recomp_jump(c, 0x6f0c20u); return;  /* 009cac85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cac90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4892cu);  /* 009cac90 MOV EAX,dword ptr [0xb4892c] */
    c->r[1] = c->r[0];  /* 009cac95 MOV ECX,EAX */
    {   /* 009cac97 INC EAX */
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
    {   /* 009cac98 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4892cu, (uint32_t)(c->r[0]));  /* 009cac9a MOV dword ptr [0xb4892c],EAX */
    if (!c->eflags_zf) { c->eip = 0x9cac9fu; recomp_jump(c, 0x9cacb3u); return; }  /* 009cac9f JNE 0x9cacb3 */
    c->eip = 0x9cac9fu; recomp_jump(c, 0x9caca1u); return;
}
__attribute__((noinline)) void fn_009caca1(X86 *RECOMP_CTX c) {
    {   /* 009caca1 PUSH 0x721ae0 */
        uint32_t v_ = 0x721ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caca6 PUSH 0x7217a0 */
        uint32_t v_ = 0x7217a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cacab CALL 0x705fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cacb0u);
        recomp_call(c, 0x705fe0u);
    }
    c->eip = 0x9cacabu; recomp_jump(c, 0x9cacb0u); return;
}
__attribute__((noinline)) void fn_009cacb0(X86 *RECOMP_CTX c) {
    {   /* 009cacb0 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9cacb0u; recomp_jump(c, 0x9cacb3u); return;
}
__attribute__((noinline)) void fn_009cacb3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cacb3 RET */
}
__attribute__((noinline)) void fn_009cacc0(X86 *RECOMP_CTX c) {
    {   /* 009cacc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cacc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cacc0u; recomp_jump(c, 0x9cacc5u); return;
}
__attribute__((noinline)) void fn_009cacc5(X86 *RECOMP_CTX c) {
    wr32(0xb48950u, (uint32_t)(c->r[0]));  /* 009cacc5 MOV dword ptr [0xb48950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cacca RET */
}
__attribute__((noinline)) void fn_009cacd0(X86 *RECOMP_CTX c) {
    {   /* 009cacd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cacd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cacd0u; recomp_jump(c, 0x9cacd5u); return;
}
__attribute__((noinline)) void fn_009cacd5(X86 *RECOMP_CTX c) {
    wr32(0xb48934u, (uint32_t)(c->r[0]));  /* 009cacd5 MOV dword ptr [0xb48934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cacda RET */
}
__attribute__((noinline)) void fn_009cace0(X86 *RECOMP_CTX c) {
    {   /* 009cace0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cace5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cace0u; recomp_jump(c, 0x9cace5u); return;
}
__attribute__((noinline)) void fn_009cace5(X86 *RECOMP_CTX c) {
    wr32(0xb4894cu, (uint32_t)(c->r[0]));  /* 009cace5 MOV dword ptr [0xb4894c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cacea RET */
}
__attribute__((noinline)) void fn_009cacf0(X86 *RECOMP_CTX c) {
    {   /* 009cacf0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cacf5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cacf0u; recomp_jump(c, 0x9cacf5u); return;
}
__attribute__((noinline)) void fn_009cacf5(X86 *RECOMP_CTX c) {
    wr32(0xb48984u, (uint32_t)(c->r[0]));  /* 009cacf5 MOV dword ptr [0xb48984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cacfa RET */
}
__attribute__((noinline)) void fn_009cad00(X86 *RECOMP_CTX c) {
    {   /* 009cad00 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad05u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cad00u; recomp_jump(c, 0x9cad05u); return;
}
__attribute__((noinline)) void fn_009cad05(X86 *RECOMP_CTX c) {
    wr32(0xb48958u, (uint32_t)(c->r[0]));  /* 009cad05 MOV dword ptr [0xb48958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad0a RET */
}
__attribute__((noinline)) void fn_009cad10(X86 *RECOMP_CTX c) {
    {   /* 009cad10 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad15u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cad10u; recomp_jump(c, 0x9cad15u); return;
}
__attribute__((noinline)) void fn_009cad15(X86 *RECOMP_CTX c) {
    wr32(0xb48930u, (uint32_t)(c->r[0]));  /* 009cad15 MOV dword ptr [0xb48930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad1a RET */
}
__attribute__((noinline)) void fn_009cad20(X86 *RECOMP_CTX c) {
    {   /* 009cad20 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad25u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cad20u; recomp_jump(c, 0x9cad25u); return;
}
__attribute__((noinline)) void fn_009cad25(X86 *RECOMP_CTX c) {
    wr32(0xb48990u, (uint32_t)(c->r[0]));  /* 009cad25 MOV dword ptr [0xb48990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad2a RET */
}
__attribute__((noinline)) void fn_009cad30(X86 *RECOMP_CTX c) {
    {   /* 009cad30 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad35u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cad30u; recomp_jump(c, 0x9cad35u); return;
}
__attribute__((noinline)) void fn_009cad35(X86 *RECOMP_CTX c) {
    wr32(0xb4893cu, (uint32_t)(c->r[0]));  /* 009cad35 MOV dword ptr [0xb4893c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad3a RET */
}
__attribute__((noinline)) void fn_009cad40(X86 *RECOMP_CTX c) {
    {   /* 009cad40 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad45u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cad40u; recomp_jump(c, 0x9cad45u); return;
}
__attribute__((noinline)) void fn_009cad45(X86 *RECOMP_CTX c) {
    wr32(0xb48944u, (uint32_t)(c->r[0]));  /* 009cad45 MOV dword ptr [0xb48944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad4a RET */
}
__attribute__((noinline)) void fn_009cad50(X86 *RECOMP_CTX c) {
    {   /* 009cad50 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad55u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cad50u; recomp_jump(c, 0x9cad55u); return;
}
__attribute__((noinline)) void fn_009cad55(X86 *RECOMP_CTX c) {
    wr32(0xb48994u, (uint32_t)(c->r[0]));  /* 009cad55 MOV dword ptr [0xb48994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad5a RET */
}
__attribute__((noinline)) void fn_009cad60(X86 *RECOMP_CTX c) {
    {   /* 009cad60 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad65u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cad60u; recomp_jump(c, 0x9cad65u); return;
}
__attribute__((noinline)) void fn_009cad65(X86 *RECOMP_CTX c) {
    wr32(0xb4896cu, (uint32_t)(c->r[0]));  /* 009cad65 MOV dword ptr [0xb4896c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad6a RET */
}
__attribute__((noinline)) void fn_009cad70(X86 *RECOMP_CTX c) {
    {   /* 009cad70 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad75u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cad70u; recomp_jump(c, 0x9cad75u); return;
}
__attribute__((noinline)) void fn_009cad75(X86 *RECOMP_CTX c) {
    wr32(0xb48940u, (uint32_t)(c->r[0]));  /* 009cad75 MOV dword ptr [0xb48940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad7a RET */
}
__attribute__((noinline)) void fn_009cad80(X86 *RECOMP_CTX c) {
    {   /* 009cad80 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad85u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cad80u; recomp_jump(c, 0x9cad85u); return;
}
__attribute__((noinline)) void fn_009cad85(X86 *RECOMP_CTX c) {
    wr32(0xb4898cu, (uint32_t)(c->r[0]));  /* 009cad85 MOV dword ptr [0xb4898c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad8a RET */
}
__attribute__((noinline)) void fn_009cad90(X86 *RECOMP_CTX c) {
    {   /* 009cad90 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cad95u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cad90u; recomp_jump(c, 0x9cad95u); return;
}
__attribute__((noinline)) void fn_009cad95(X86 *RECOMP_CTX c) {
    wr32(0xb48938u, (uint32_t)(c->r[0]));  /* 009cad95 MOV dword ptr [0xb48938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cad9a RET */
}
__attribute__((noinline)) void fn_009cada0(X86 *RECOMP_CTX c) {
    {   /* 009cada0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cada5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cada0u; recomp_jump(c, 0x9cada5u); return;
}
__attribute__((noinline)) void fn_009cada5(X86 *RECOMP_CTX c) {
    wr32(0xb48954u, (uint32_t)(c->r[0]));  /* 009cada5 MOV dword ptr [0xb48954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cadaa RET */
}
__attribute__((noinline)) void fn_009cadb0(X86 *RECOMP_CTX c) {
    {   /* 009cadb0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cadb5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cadb0u; recomp_jump(c, 0x9cadb5u); return;
}
__attribute__((noinline)) void fn_009cadb5(X86 *RECOMP_CTX c) {
    wr32(0xb48964u, (uint32_t)(c->r[0]));  /* 009cadb5 MOV dword ptr [0xb48964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cadba RET */
}
__attribute__((noinline)) void fn_009cadc0(X86 *RECOMP_CTX c) {
    {   /* 009cadc0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cadc5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cadc0u; recomp_jump(c, 0x9cadc5u); return;
}
__attribute__((noinline)) void fn_009cadc5(X86 *RECOMP_CTX c) {
    wr32(0xb48960u, (uint32_t)(c->r[0]));  /* 009cadc5 MOV dword ptr [0xb48960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cadca RET */
}
__attribute__((noinline)) void fn_009cadd0(X86 *RECOMP_CTX c) {
    {   /* 009cadd0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cadd5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cadd0u; recomp_jump(c, 0x9cadd5u); return;
}
__attribute__((noinline)) void fn_009cadd5(X86 *RECOMP_CTX c) {
    wr32(0xb48968u, (uint32_t)(c->r[0]));  /* 009cadd5 MOV dword ptr [0xb48968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cadda RET */
}
__attribute__((noinline)) void fn_009cade0(X86 *RECOMP_CTX c) {
    {   /* 009cade0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cade5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cade0u; recomp_jump(c, 0x9cade5u); return;
}
__attribute__((noinline)) void fn_009cade5(X86 *RECOMP_CTX c) {
    wr32(0xb4895cu, (uint32_t)(c->r[0]));  /* 009cade5 MOV dword ptr [0xb4895c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cadea RET */
}
__attribute__((noinline)) void fn_009cadf0(X86 *RECOMP_CTX c) {
    {   /* 009cadf0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cadf5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cadf0u; recomp_jump(c, 0x9cadf5u); return;
}
__attribute__((noinline)) void fn_009cadf5(X86 *RECOMP_CTX c) {
    wr32(0xb48948u, (uint32_t)(c->r[0]));  /* 009cadf5 MOV dword ptr [0xb48948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cadfa RET */
}
__attribute__((noinline)) void fn_009cae00(X86 *RECOMP_CTX c) {
    {   /* 009cae00 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cae05u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cae00u; recomp_jump(c, 0x9cae05u); return;
}
__attribute__((noinline)) void fn_009cae05(X86 *RECOMP_CTX c) {
    wr32(0xb48970u, (uint32_t)(c->r[0]));  /* 009cae05 MOV dword ptr [0xb48970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cae0a RET */
}
__attribute__((noinline)) void fn_009cae10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48988u;  /* 009cae10 MOV ECX,0xb48988 */
    c->eip = 0x9cae15u; recomp_jump(c, 0x6f0c20u); return;  /* 009cae15 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cae20(X86 *RECOMP_CTX c) {
    {   /* 009cae20 PUSH 0xff7fffff */
        uint32_t v_ = 0xff7fffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cae25 PUSH 0xff7fffff */
        uint32_t v_ = 0xff7fffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cae2a PUSH 0xff7fffff */
        uint32_t v_ = 0xff7fffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cae2f PUSH 0xff7fffff */
        uint32_t v_ = 0xff7fffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48974u;  /* 009cae34 MOV ECX,0xb48974 */
    {   /* 009cae39 CALL 0x724490 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cae3eu);
        recomp_call(c, 0x724490u);
    }
    c->eip = 0x9cae39u; recomp_jump(c, 0x9cae3eu); return;
}
__attribute__((noinline)) void fn_009cae3e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cae3e RET */
}
__attribute__((noinline)) void fn_009cae40(X86 *RECOMP_CTX c) {
    {   /* 009cae40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cae45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cae40u; recomp_jump(c, 0x9cae45u); return;
}
__attribute__((noinline)) void fn_009cae45(X86 *RECOMP_CTX c) {
    wr32(0xb489bcu, (uint32_t)(c->r[0]));  /* 009cae45 MOV dword ptr [0xb489bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cae4a RET */
}
__attribute__((noinline)) void fn_009cae50(X86 *RECOMP_CTX c) {
    {   /* 009cae50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cae55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cae50u; recomp_jump(c, 0x9cae55u); return;
}
__attribute__((noinline)) void fn_009cae55(X86 *RECOMP_CTX c) {
    wr32(0xb489a0u, (uint32_t)(c->r[0]));  /* 009cae55 MOV dword ptr [0xb489a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cae5a RET */
}
__attribute__((noinline)) void fn_009cae60(X86 *RECOMP_CTX c) {
    {   /* 009cae60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cae65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cae60u; recomp_jump(c, 0x9cae65u); return;
}
__attribute__((noinline)) void fn_009cae65(X86 *RECOMP_CTX c) {
    wr32(0xb489b8u, (uint32_t)(c->r[0]));  /* 009cae65 MOV dword ptr [0xb489b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cae6a RET */
}
__attribute__((noinline)) void fn_009cae70(X86 *RECOMP_CTX c) {
    {   /* 009cae70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cae75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cae70u; recomp_jump(c, 0x9cae75u); return;
}
__attribute__((noinline)) void fn_009cae75(X86 *RECOMP_CTX c) {
    wr32(0xb489e8u, (uint32_t)(c->r[0]));  /* 009cae75 MOV dword ptr [0xb489e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cae7a RET */
}
__attribute__((noinline)) void fn_009cae80(X86 *RECOMP_CTX c) {
    {   /* 009cae80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cae85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cae80u; recomp_jump(c, 0x9cae85u); return;
}
__attribute__((noinline)) void fn_009cae85(X86 *RECOMP_CTX c) {
    wr32(0xb489c4u, (uint32_t)(c->r[0]));  /* 009cae85 MOV dword ptr [0xb489c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cae8a RET */
}
__attribute__((noinline)) void fn_009cae90(X86 *RECOMP_CTX c) {
    {   /* 009cae90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cae95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cae90u; recomp_jump(c, 0x9cae95u); return;
}
__attribute__((noinline)) void fn_009cae95(X86 *RECOMP_CTX c) {
    wr32(0xb4899cu, (uint32_t)(c->r[0]));  /* 009cae95 MOV dword ptr [0xb4899c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cae9a RET */
}
__attribute__((noinline)) void fn_009caea0(X86 *RECOMP_CTX c) {
    {   /* 009caea0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caea5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9caea0u; recomp_jump(c, 0x9caea5u); return;
}
__attribute__((noinline)) void fn_009caea5(X86 *RECOMP_CTX c) {
    wr32(0xb489f4u, (uint32_t)(c->r[0]));  /* 009caea5 MOV dword ptr [0xb489f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caeaa RET */
}
__attribute__((noinline)) void fn_009caeb0(X86 *RECOMP_CTX c) {
    {   /* 009caeb0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caeb5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9caeb0u; recomp_jump(c, 0x9caeb5u); return;
}
__attribute__((noinline)) void fn_009caeb5(X86 *RECOMP_CTX c) {
    wr32(0xb489a8u, (uint32_t)(c->r[0]));  /* 009caeb5 MOV dword ptr [0xb489a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caeba RET */
}
__attribute__((noinline)) void fn_009caec0(X86 *RECOMP_CTX c) {
    {   /* 009caec0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caec5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9caec0u; recomp_jump(c, 0x9caec5u); return;
}
__attribute__((noinline)) void fn_009caec5(X86 *RECOMP_CTX c) {
    wr32(0xb489b0u, (uint32_t)(c->r[0]));  /* 009caec5 MOV dword ptr [0xb489b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caeca RET */
}
__attribute__((noinline)) void fn_009caed0(X86 *RECOMP_CTX c) {
    {   /* 009caed0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caed5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9caed0u; recomp_jump(c, 0x9caed5u); return;
}
__attribute__((noinline)) void fn_009caed5(X86 *RECOMP_CTX c) {
    wr32(0xb489f8u, (uint32_t)(c->r[0]));  /* 009caed5 MOV dword ptr [0xb489f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caeda RET */
}
__attribute__((noinline)) void fn_009caee0(X86 *RECOMP_CTX c) {
    {   /* 009caee0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caee5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9caee0u; recomp_jump(c, 0x9caee5u); return;
}
__attribute__((noinline)) void fn_009caee5(X86 *RECOMP_CTX c) {
    wr32(0xb489e0u, (uint32_t)(c->r[0]));  /* 009caee5 MOV dword ptr [0xb489e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caeea RET */
}
__attribute__((noinline)) void fn_009caef0(X86 *RECOMP_CTX c) {
    {   /* 009caef0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caef5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9caef0u; recomp_jump(c, 0x9caef5u); return;
}
__attribute__((noinline)) void fn_009caef5(X86 *RECOMP_CTX c) {
    wr32(0xb489acu, (uint32_t)(c->r[0]));  /* 009caef5 MOV dword ptr [0xb489ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caefa RET */
}
__attribute__((noinline)) void fn_009caf00(X86 *RECOMP_CTX c) {
    {   /* 009caf00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9caf00u; recomp_jump(c, 0x9caf05u); return;
}
__attribute__((noinline)) void fn_009caf05(X86 *RECOMP_CTX c) {
    wr32(0xb489f0u, (uint32_t)(c->r[0]));  /* 009caf05 MOV dword ptr [0xb489f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf0a RET */
}
__attribute__((noinline)) void fn_009caf10(X86 *RECOMP_CTX c) {
    {   /* 009caf10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9caf10u; recomp_jump(c, 0x9caf15u); return;
}
__attribute__((noinline)) void fn_009caf15(X86 *RECOMP_CTX c) {
    wr32(0xb489a4u, (uint32_t)(c->r[0]));  /* 009caf15 MOV dword ptr [0xb489a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf1a RET */
}
__attribute__((noinline)) void fn_009caf20(X86 *RECOMP_CTX c) {
    {   /* 009caf20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9caf20u; recomp_jump(c, 0x9caf25u); return;
}
__attribute__((noinline)) void fn_009caf25(X86 *RECOMP_CTX c) {
    wr32(0xb489c0u, (uint32_t)(c->r[0]));  /* 009caf25 MOV dword ptr [0xb489c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf2a RET */
}
__attribute__((noinline)) void fn_009caf30(X86 *RECOMP_CTX c) {
    {   /* 009caf30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9caf30u; recomp_jump(c, 0x9caf35u); return;
}
__attribute__((noinline)) void fn_009caf35(X86 *RECOMP_CTX c) {
    wr32(0xb489d0u, (uint32_t)(c->r[0]));  /* 009caf35 MOV dword ptr [0xb489d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf3a RET */
}
__attribute__((noinline)) void fn_009caf40(X86 *RECOMP_CTX c) {
    {   /* 009caf40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9caf40u; recomp_jump(c, 0x9caf45u); return;
}
__attribute__((noinline)) void fn_009caf45(X86 *RECOMP_CTX c) {
    wr32(0xb489ccu, (uint32_t)(c->r[0]));  /* 009caf45 MOV dword ptr [0xb489cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf4a RET */
}
__attribute__((noinline)) void fn_009caf50(X86 *RECOMP_CTX c) {
    {   /* 009caf50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9caf50u; recomp_jump(c, 0x9caf55u); return;
}
__attribute__((noinline)) void fn_009caf55(X86 *RECOMP_CTX c) {
    wr32(0xb489dcu, (uint32_t)(c->r[0]));  /* 009caf55 MOV dword ptr [0xb489dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf5a RET */
}
__attribute__((noinline)) void fn_009caf60(X86 *RECOMP_CTX c) {
    {   /* 009caf60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9caf60u; recomp_jump(c, 0x9caf65u); return;
}
__attribute__((noinline)) void fn_009caf65(X86 *RECOMP_CTX c) {
    wr32(0xb489c8u, (uint32_t)(c->r[0]));  /* 009caf65 MOV dword ptr [0xb489c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf6a RET */
}
__attribute__((noinline)) void fn_009caf70(X86 *RECOMP_CTX c) {
    {   /* 009caf70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9caf70u; recomp_jump(c, 0x9caf75u); return;
}
__attribute__((noinline)) void fn_009caf75(X86 *RECOMP_CTX c) {
    wr32(0xb489b4u, (uint32_t)(c->r[0]));  /* 009caf75 MOV dword ptr [0xb489b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf7a RET */
}
__attribute__((noinline)) void fn_009caf80(X86 *RECOMP_CTX c) {
    {   /* 009caf80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9caf85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9caf80u; recomp_jump(c, 0x9caf85u); return;
}
__attribute__((noinline)) void fn_009caf85(X86 *RECOMP_CTX c) {
    wr32(0xb489e4u, (uint32_t)(c->r[0]));  /* 009caf85 MOV dword ptr [0xb489e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caf8a RET */
}
__attribute__((noinline)) void fn_009caf90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb489ecu;  /* 009caf90 MOV ECX,0xb489ec */
    c->eip = 0x9caf95u; recomp_jump(c, 0x6f0c20u); return;  /* 009caf95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cafa0(X86 *RECOMP_CTX c) {
    {   /* 009cafa0 PUSH 0xb48a6c */
        uint32_t v_ = 0xb48a6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cafa5 PUSH 0xa399f8 */
        uint32_t v_ = 0xa399f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb489d4u;  /* 009cafaa MOV ECX,0xb489d4 */
    {   /* 009cafaf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cafb4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cafafu; recomp_jump(c, 0x9cafb4u); return;
}
__attribute__((noinline)) void fn_009cafb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cafb4 RET */
}
__attribute__((noinline)) void fn_009cafc0(X86 *RECOMP_CTX c) {
    {   /* 009cafc0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cafc5 PUSH 0xa3dac8 */
        uint32_t v_ = 0xa3dac8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48a0cu;  /* 009cafca MOV ECX,0xb48a0c */
    {   /* 009cafcf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cafd4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cafcfu; recomp_jump(c, 0x9cafd4u); return;
}
__attribute__((noinline)) void fn_009cafd4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cafd4 RET */
}
__attribute__((noinline)) void fn_009cafe0(X86 *RECOMP_CTX c) {
    {   /* 009cafe0 PUSH 0xb48a14 */
        uint32_t v_ = 0xb48a14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cafe5 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9cafebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9cafe5u; recomp_jump(c, 0x9cafebu); return;
}
__attribute__((noinline)) void fn_009cafeb(X86 *RECOMP_CTX c) {
    {   /* 009cafeb PUSH 0x9e91b0 */
        uint32_t v_ = 0x9e91b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009caff0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9caff5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9caff0u; recomp_jump(c, 0x9caff5u); return;
}
__attribute__((noinline)) void fn_009caff5(X86 *RECOMP_CTX c) {
    {   /* 009caff5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009caff6 RET */
}
__attribute__((noinline)) void fn_009cb000(X86 *RECOMP_CTX c) {
    {   /* 009cb000 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb005u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cb000u; recomp_jump(c, 0x9cb005u); return;
}
__attribute__((noinline)) void fn_009cb005(X86 *RECOMP_CTX c) {
    wr32(0xb48a54u, (uint32_t)(c->r[0]));  /* 009cb005 MOV dword ptr [0xb48a54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb00a RET */
}
__attribute__((noinline)) void fn_009cb010(X86 *RECOMP_CTX c) {
    {   /* 009cb010 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb015u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cb010u; recomp_jump(c, 0x9cb015u); return;
}
__attribute__((noinline)) void fn_009cb015(X86 *RECOMP_CTX c) {
    wr32(0xb48a38u, (uint32_t)(c->r[0]));  /* 009cb015 MOV dword ptr [0xb48a38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb01a RET */
}
__attribute__((noinline)) void fn_009cb020(X86 *RECOMP_CTX c) {
    {   /* 009cb020 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb025u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cb020u; recomp_jump(c, 0x9cb025u); return;
}
__attribute__((noinline)) void fn_009cb025(X86 *RECOMP_CTX c) {
    wr32(0xb48a50u, (uint32_t)(c->r[0]));  /* 009cb025 MOV dword ptr [0xb48a50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb02a RET */
}
__attribute__((noinline)) void fn_009cb030(X86 *RECOMP_CTX c) {
    {   /* 009cb030 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb035u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cb030u; recomp_jump(c, 0x9cb035u); return;
}
__attribute__((noinline)) void fn_009cb035(X86 *RECOMP_CTX c) {
    wr32(0xb48a80u, (uint32_t)(c->r[0]));  /* 009cb035 MOV dword ptr [0xb48a80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb03a RET */
}
__attribute__((noinline)) void fn_009cb040(X86 *RECOMP_CTX c) {
    {   /* 009cb040 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb045u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cb040u; recomp_jump(c, 0x9cb045u); return;
}
__attribute__((noinline)) void fn_009cb045(X86 *RECOMP_CTX c) {
    wr32(0xb48a5cu, (uint32_t)(c->r[0]));  /* 009cb045 MOV dword ptr [0xb48a5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb04a RET */
}
__attribute__((noinline)) void fn_009cb050(X86 *RECOMP_CTX c) {
    {   /* 009cb050 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb055u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cb050u; recomp_jump(c, 0x9cb055u); return;
}
__attribute__((noinline)) void fn_009cb055(X86 *RECOMP_CTX c) {
    wr32(0xb48a34u, (uint32_t)(c->r[0]));  /* 009cb055 MOV dword ptr [0xb48a34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb05a RET */
}
__attribute__((noinline)) void fn_009cb060(X86 *RECOMP_CTX c) {
    {   /* 009cb060 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb065u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cb060u; recomp_jump(c, 0x9cb065u); return;
}
__attribute__((noinline)) void fn_009cb065(X86 *RECOMP_CTX c) {
    wr32(0xb48a8cu, (uint32_t)(c->r[0]));  /* 009cb065 MOV dword ptr [0xb48a8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb06a RET */
}
__attribute__((noinline)) void fn_009cb070(X86 *RECOMP_CTX c) {
    {   /* 009cb070 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb075u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cb070u; recomp_jump(c, 0x9cb075u); return;
}
__attribute__((noinline)) void fn_009cb075(X86 *RECOMP_CTX c) {
    wr32(0xb48a40u, (uint32_t)(c->r[0]));  /* 009cb075 MOV dword ptr [0xb48a40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb07a RET */
}
__attribute__((noinline)) void fn_009cb080(X86 *RECOMP_CTX c) {
    {   /* 009cb080 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb085u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cb080u; recomp_jump(c, 0x9cb085u); return;
}
__attribute__((noinline)) void fn_009cb085(X86 *RECOMP_CTX c) {
    wr32(0xb48a48u, (uint32_t)(c->r[0]));  /* 009cb085 MOV dword ptr [0xb48a48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb08a RET */
}
__attribute__((noinline)) void fn_009cb090(X86 *RECOMP_CTX c) {
    {   /* 009cb090 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb095u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cb090u; recomp_jump(c, 0x9cb095u); return;
}
__attribute__((noinline)) void fn_009cb095(X86 *RECOMP_CTX c) {
    wr32(0xb48a90u, (uint32_t)(c->r[0]));  /* 009cb095 MOV dword ptr [0xb48a90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb09a RET */
}
__attribute__((noinline)) void fn_009cb0a0(X86 *RECOMP_CTX c) {
    {   /* 009cb0a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb0a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cb0a0u; recomp_jump(c, 0x9cb0a5u); return;
}
__attribute__((noinline)) void fn_009cb0a5(X86 *RECOMP_CTX c) {
    wr32(0xb48a78u, (uint32_t)(c->r[0]));  /* 009cb0a5 MOV dword ptr [0xb48a78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb0aa RET */
}
__attribute__((noinline)) void fn_009cb0b0(X86 *RECOMP_CTX c) {
    {   /* 009cb0b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb0b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cb0b0u; recomp_jump(c, 0x9cb0b5u); return;
}
__attribute__((noinline)) void fn_009cb0b5(X86 *RECOMP_CTX c) {
    wr32(0xb48a44u, (uint32_t)(c->r[0]));  /* 009cb0b5 MOV dword ptr [0xb48a44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb0ba RET */
}
__attribute__((noinline)) void fn_009cb0c0(X86 *RECOMP_CTX c) {
    {   /* 009cb0c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb0c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cb0c0u; recomp_jump(c, 0x9cb0c5u); return;
}
__attribute__((noinline)) void fn_009cb0c5(X86 *RECOMP_CTX c) {
    wr32(0xb48a88u, (uint32_t)(c->r[0]));  /* 009cb0c5 MOV dword ptr [0xb48a88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb0ca RET */
}
__attribute__((noinline)) void fn_009cb0d0(X86 *RECOMP_CTX c) {
    {   /* 009cb0d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb0d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cb0d0u; recomp_jump(c, 0x9cb0d5u); return;
}
__attribute__((noinline)) void fn_009cb0d5(X86 *RECOMP_CTX c) {
    wr32(0xb48a3cu, (uint32_t)(c->r[0]));  /* 009cb0d5 MOV dword ptr [0xb48a3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb0da RET */
}
__attribute__((noinline)) void fn_009cb0e0(X86 *RECOMP_CTX c) {
    {   /* 009cb0e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb0e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cb0e0u; recomp_jump(c, 0x9cb0e5u); return;
}
__attribute__((noinline)) void fn_009cb0e5(X86 *RECOMP_CTX c) {
    wr32(0xb48a58u, (uint32_t)(c->r[0]));  /* 009cb0e5 MOV dword ptr [0xb48a58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb0ea RET */
}
__attribute__((noinline)) void fn_009cb0f0(X86 *RECOMP_CTX c) {
    {   /* 009cb0f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb0f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cb0f0u; recomp_jump(c, 0x9cb0f5u); return;
}
__attribute__((noinline)) void fn_009cb0f5(X86 *RECOMP_CTX c) {
    wr32(0xb48a68u, (uint32_t)(c->r[0]));  /* 009cb0f5 MOV dword ptr [0xb48a68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb0fa RET */
}
__attribute__((noinline)) void fn_009cb100(X86 *RECOMP_CTX c) {
    {   /* 009cb100 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb105u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cb100u; recomp_jump(c, 0x9cb105u); return;
}
__attribute__((noinline)) void fn_009cb105(X86 *RECOMP_CTX c) {
    wr32(0xb48a64u, (uint32_t)(c->r[0]));  /* 009cb105 MOV dword ptr [0xb48a64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb10a RET */
}
__attribute__((noinline)) void fn_009cb110(X86 *RECOMP_CTX c) {
    {   /* 009cb110 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb115u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cb110u; recomp_jump(c, 0x9cb115u); return;
}
__attribute__((noinline)) void fn_009cb115(X86 *RECOMP_CTX c) {
    wr32(0xb48a74u, (uint32_t)(c->r[0]));  /* 009cb115 MOV dword ptr [0xb48a74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb11a RET */
}
__attribute__((noinline)) void fn_009cb120(X86 *RECOMP_CTX c) {
    {   /* 009cb120 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb125u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cb120u; recomp_jump(c, 0x9cb125u); return;
}
__attribute__((noinline)) void fn_009cb125(X86 *RECOMP_CTX c) {
    wr32(0xb48a60u, (uint32_t)(c->r[0]));  /* 009cb125 MOV dword ptr [0xb48a60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb12a RET */
}
__attribute__((noinline)) void fn_009cb130(X86 *RECOMP_CTX c) {
    {   /* 009cb130 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb135u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cb130u; recomp_jump(c, 0x9cb135u); return;
}
__attribute__((noinline)) void fn_009cb135(X86 *RECOMP_CTX c) {
    wr32(0xb48a4cu, (uint32_t)(c->r[0]));  /* 009cb135 MOV dword ptr [0xb48a4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb13a RET */
}
__attribute__((noinline)) void fn_009cb140(X86 *RECOMP_CTX c) {
    {   /* 009cb140 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb145u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cb140u; recomp_jump(c, 0x9cb145u); return;
}
__attribute__((noinline)) void fn_009cb145(X86 *RECOMP_CTX c) {
    wr32(0xb48a7cu, (uint32_t)(c->r[0]));  /* 009cb145 MOV dword ptr [0xb48a7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb14a RET */
}
__attribute__((noinline)) void fn_009cb150(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48a84u;  /* 009cb150 MOV ECX,0xb48a84 */
    c->eip = 0x9cb155u; recomp_jump(c, 0x6f0c20u); return;  /* 009cb155 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cb160(X86 *RECOMP_CTX c) {
    {   /* 009cb160 PUSH 0xb4bb20 */
        uint32_t v_ = 0xb4bb20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb165 PUSH 0xa3dc50 */
        uint32_t v_ = 0xa3dc50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48a6cu;  /* 009cb16a MOV ECX,0xb48a6c */
    {   /* 009cb16f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb174u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb16fu; recomp_jump(c, 0x9cb174u); return;
}
__attribute__((noinline)) void fn_009cb174(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb174 RET */
}
__attribute__((noinline)) void fn_009cb180(X86 *RECOMP_CTX c) {
    {   /* 009cb180 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb185u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cb180u; recomp_jump(c, 0x9cb185u); return;
}
__attribute__((noinline)) void fn_009cb185(X86 *RECOMP_CTX c) {
    wr32(0xb48abcu, (uint32_t)(c->r[0]));  /* 009cb185 MOV dword ptr [0xb48abc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb18a RET */
}
__attribute__((noinline)) void fn_009cb190(X86 *RECOMP_CTX c) {
    {   /* 009cb190 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb195u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cb190u; recomp_jump(c, 0x9cb195u); return;
}
__attribute__((noinline)) void fn_009cb195(X86 *RECOMP_CTX c) {
    wr32(0xb48aa0u, (uint32_t)(c->r[0]));  /* 009cb195 MOV dword ptr [0xb48aa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb19a RET */
}
__attribute__((noinline)) void fn_009cb1a0(X86 *RECOMP_CTX c) {
    {   /* 009cb1a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb1a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cb1a0u; recomp_jump(c, 0x9cb1a5u); return;
}
__attribute__((noinline)) void fn_009cb1a5(X86 *RECOMP_CTX c) {
    wr32(0xb48ab8u, (uint32_t)(c->r[0]));  /* 009cb1a5 MOV dword ptr [0xb48ab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb1aa RET */
}
__attribute__((noinline)) void fn_009cb1b0(X86 *RECOMP_CTX c) {
    {   /* 009cb1b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb1b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cb1b0u; recomp_jump(c, 0x9cb1b5u); return;
}
__attribute__((noinline)) void fn_009cb1b5(X86 *RECOMP_CTX c) {
    wr32(0xb48ae0u, (uint32_t)(c->r[0]));  /* 009cb1b5 MOV dword ptr [0xb48ae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb1ba RET */
}
__attribute__((noinline)) void fn_009cb1c0(X86 *RECOMP_CTX c) {
    {   /* 009cb1c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb1c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cb1c0u; recomp_jump(c, 0x9cb1c5u); return;
}
__attribute__((noinline)) void fn_009cb1c5(X86 *RECOMP_CTX c) {
    wr32(0xb48ac4u, (uint32_t)(c->r[0]));  /* 009cb1c5 MOV dword ptr [0xb48ac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb1ca RET */
}
__attribute__((noinline)) void fn_009cb1d0(X86 *RECOMP_CTX c) {
    {   /* 009cb1d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb1d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cb1d0u; recomp_jump(c, 0x9cb1d5u); return;
}
__attribute__((noinline)) void fn_009cb1d5(X86 *RECOMP_CTX c) {
    wr32(0xb48a9cu, (uint32_t)(c->r[0]));  /* 009cb1d5 MOV dword ptr [0xb48a9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb1da RET */
}
__attribute__((noinline)) void fn_009cb1e0(X86 *RECOMP_CTX c) {
    {   /* 009cb1e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb1e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cb1e0u; recomp_jump(c, 0x9cb1e5u); return;
}
__attribute__((noinline)) void fn_009cb1e5(X86 *RECOMP_CTX c) {
    wr32(0xb48aecu, (uint32_t)(c->r[0]));  /* 009cb1e5 MOV dword ptr [0xb48aec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb1ea RET */
}
__attribute__((noinline)) void fn_009cb1f0(X86 *RECOMP_CTX c) {
    {   /* 009cb1f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb1f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cb1f0u; recomp_jump(c, 0x9cb1f5u); return;
}
__attribute__((noinline)) void fn_009cb1f5(X86 *RECOMP_CTX c) {
    wr32(0xb48aa8u, (uint32_t)(c->r[0]));  /* 009cb1f5 MOV dword ptr [0xb48aa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb1fa RET */
}
__attribute__((noinline)) void fn_009cb200(X86 *RECOMP_CTX c) {
    {   /* 009cb200 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb205u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cb200u; recomp_jump(c, 0x9cb205u); return;
}
__attribute__((noinline)) void fn_009cb205(X86 *RECOMP_CTX c) {
    wr32(0xb48ab0u, (uint32_t)(c->r[0]));  /* 009cb205 MOV dword ptr [0xb48ab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb20a RET */
}
__attribute__((noinline)) void fn_009cb210(X86 *RECOMP_CTX c) {
    {   /* 009cb210 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb215u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cb210u; recomp_jump(c, 0x9cb215u); return;
}
__attribute__((noinline)) void fn_009cb215(X86 *RECOMP_CTX c) {
    wr32(0xb48af0u, (uint32_t)(c->r[0]));  /* 009cb215 MOV dword ptr [0xb48af0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb21a RET */
}
__attribute__((noinline)) void fn_009cb220(X86 *RECOMP_CTX c) {
    {   /* 009cb220 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb225u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cb220u; recomp_jump(c, 0x9cb225u); return;
}
__attribute__((noinline)) void fn_009cb225(X86 *RECOMP_CTX c) {
    wr32(0xb48ad8u, (uint32_t)(c->r[0]));  /* 009cb225 MOV dword ptr [0xb48ad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb22a RET */
}
__attribute__((noinline)) void fn_009cb230(X86 *RECOMP_CTX c) {
    {   /* 009cb230 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb235u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cb230u; recomp_jump(c, 0x9cb235u); return;
}
__attribute__((noinline)) void fn_009cb235(X86 *RECOMP_CTX c) {
    wr32(0xb48aacu, (uint32_t)(c->r[0]));  /* 009cb235 MOV dword ptr [0xb48aac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb23a RET */
}
__attribute__((noinline)) void fn_009cb240(X86 *RECOMP_CTX c) {
    {   /* 009cb240 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb245u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cb240u; recomp_jump(c, 0x9cb245u); return;
}
__attribute__((noinline)) void fn_009cb245(X86 *RECOMP_CTX c) {
    wr32(0xb48ae8u, (uint32_t)(c->r[0]));  /* 009cb245 MOV dword ptr [0xb48ae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb24a RET */
}
__attribute__((noinline)) void fn_009cb250(X86 *RECOMP_CTX c) {
    {   /* 009cb250 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb255u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cb250u; recomp_jump(c, 0x9cb255u); return;
}
__attribute__((noinline)) void fn_009cb255(X86 *RECOMP_CTX c) {
    wr32(0xb48aa4u, (uint32_t)(c->r[0]));  /* 009cb255 MOV dword ptr [0xb48aa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb25a RET */
}
__attribute__((noinline)) void fn_009cb260(X86 *RECOMP_CTX c) {
    {   /* 009cb260 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb265u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cb260u; recomp_jump(c, 0x9cb265u); return;
}
__attribute__((noinline)) void fn_009cb265(X86 *RECOMP_CTX c) {
    wr32(0xb48ac0u, (uint32_t)(c->r[0]));  /* 009cb265 MOV dword ptr [0xb48ac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb26a RET */
}
__attribute__((noinline)) void fn_009cb270(X86 *RECOMP_CTX c) {
    {   /* 009cb270 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb275u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cb270u; recomp_jump(c, 0x9cb275u); return;
}
__attribute__((noinline)) void fn_009cb275(X86 *RECOMP_CTX c) {
    wr32(0xb48ad0u, (uint32_t)(c->r[0]));  /* 009cb275 MOV dword ptr [0xb48ad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb27a RET */
}
__attribute__((noinline)) void fn_009cb280(X86 *RECOMP_CTX c) {
    {   /* 009cb280 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb285u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cb280u; recomp_jump(c, 0x9cb285u); return;
}
__attribute__((noinline)) void fn_009cb285(X86 *RECOMP_CTX c) {
    wr32(0xb48accu, (uint32_t)(c->r[0]));  /* 009cb285 MOV dword ptr [0xb48acc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb28a RET */
}
__attribute__((noinline)) void fn_009cb290(X86 *RECOMP_CTX c) {
    {   /* 009cb290 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb295u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cb290u; recomp_jump(c, 0x9cb295u); return;
}
__attribute__((noinline)) void fn_009cb295(X86 *RECOMP_CTX c) {
    wr32(0xb48ad4u, (uint32_t)(c->r[0]));  /* 009cb295 MOV dword ptr [0xb48ad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb29a RET */
}
__attribute__((noinline)) void fn_009cb2a0(X86 *RECOMP_CTX c) {
    {   /* 009cb2a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb2a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cb2a0u; recomp_jump(c, 0x9cb2a5u); return;
}
__attribute__((noinline)) void fn_009cb2a5(X86 *RECOMP_CTX c) {
    wr32(0xb48ac8u, (uint32_t)(c->r[0]));  /* 009cb2a5 MOV dword ptr [0xb48ac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb2aa RET */
}
__attribute__((noinline)) void fn_009cb2b0(X86 *RECOMP_CTX c) {
    {   /* 009cb2b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb2b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cb2b0u; recomp_jump(c, 0x9cb2b5u); return;
}
__attribute__((noinline)) void fn_009cb2b5(X86 *RECOMP_CTX c) {
    wr32(0xb48ab4u, (uint32_t)(c->r[0]));  /* 009cb2b5 MOV dword ptr [0xb48ab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb2ba RET */
}
__attribute__((noinline)) void fn_009cb2c0(X86 *RECOMP_CTX c) {
    {   /* 009cb2c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb2c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cb2c0u; recomp_jump(c, 0x9cb2c5u); return;
}
__attribute__((noinline)) void fn_009cb2c5(X86 *RECOMP_CTX c) {
    wr32(0xb48adcu, (uint32_t)(c->r[0]));  /* 009cb2c5 MOV dword ptr [0xb48adc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb2ca RET */
}
__attribute__((noinline)) void fn_009cb2d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48ae4u;  /* 009cb2d0 MOV ECX,0xb48ae4 */
    c->eip = 0x9cb2d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cb2d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cb2e0(X86 *RECOMP_CTX c) {
    {   /* 009cb2e0 PUSH 0xb48bfc */
        uint32_t v_ = 0xb48bfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb2e5 PUSH 0xa3dd10 */
        uint32_t v_ = 0xa3dd10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48a94u;  /* 009cb2ea MOV ECX,0xb48a94 */
    {   /* 009cb2ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb2f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb2efu; recomp_jump(c, 0x9cb2f4u); return;
}
__attribute__((noinline)) void fn_009cb2f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb2f4 RET */
}
__attribute__((noinline)) void fn_009cb300(X86 *RECOMP_CTX c) {
    {   /* 009cb300 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb305u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cb300u; recomp_jump(c, 0x9cb305u); return;
}
__attribute__((noinline)) void fn_009cb305(X86 *RECOMP_CTX c) {
    wr32(0xb48b14u, (uint32_t)(c->r[0]));  /* 009cb305 MOV dword ptr [0xb48b14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb30a RET */
}
__attribute__((noinline)) void fn_009cb310(X86 *RECOMP_CTX c) {
    {   /* 009cb310 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb315u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cb310u; recomp_jump(c, 0x9cb315u); return;
}
__attribute__((noinline)) void fn_009cb315(X86 *RECOMP_CTX c) {
    wr32(0xb48af8u, (uint32_t)(c->r[0]));  /* 009cb315 MOV dword ptr [0xb48af8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb31a RET */
}
__attribute__((noinline)) void fn_009cb320(X86 *RECOMP_CTX c) {
    {   /* 009cb320 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb325u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cb320u; recomp_jump(c, 0x9cb325u); return;
}
__attribute__((noinline)) void fn_009cb325(X86 *RECOMP_CTX c) {
    wr32(0xb48b10u, (uint32_t)(c->r[0]));  /* 009cb325 MOV dword ptr [0xb48b10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb32a RET */
}
__attribute__((noinline)) void fn_009cb330(X86 *RECOMP_CTX c) {
    {   /* 009cb330 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb335u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cb330u; recomp_jump(c, 0x9cb335u); return;
}
__attribute__((noinline)) void fn_009cb335(X86 *RECOMP_CTX c) {
    wr32(0xb48b40u, (uint32_t)(c->r[0]));  /* 009cb335 MOV dword ptr [0xb48b40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb33a RET */
}
__attribute__((noinline)) void fn_009cb340(X86 *RECOMP_CTX c) {
    {   /* 009cb340 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb345u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cb340u; recomp_jump(c, 0x9cb345u); return;
}
__attribute__((noinline)) void fn_009cb345(X86 *RECOMP_CTX c) {
    wr32(0xb48b24u, (uint32_t)(c->r[0]));  /* 009cb345 MOV dword ptr [0xb48b24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb34a RET */
}
__attribute__((noinline)) void fn_009cb350(X86 *RECOMP_CTX c) {
    {   /* 009cb350 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb355u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cb350u; recomp_jump(c, 0x9cb355u); return;
}
__attribute__((noinline)) void fn_009cb355(X86 *RECOMP_CTX c) {
    wr32(0xb48af4u, (uint32_t)(c->r[0]));  /* 009cb355 MOV dword ptr [0xb48af4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb35a RET */
}
__attribute__((noinline)) void fn_009cb360(X86 *RECOMP_CTX c) {
    {   /* 009cb360 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb365u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cb360u; recomp_jump(c, 0x9cb365u); return;
}
__attribute__((noinline)) void fn_009cb365(X86 *RECOMP_CTX c) {
    wr32(0xb48b4cu, (uint32_t)(c->r[0]));  /* 009cb365 MOV dword ptr [0xb48b4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb36a RET */
}
__attribute__((noinline)) void fn_009cb370(X86 *RECOMP_CTX c) {
    {   /* 009cb370 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb375u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cb370u; recomp_jump(c, 0x9cb375u); return;
}
__attribute__((noinline)) void fn_009cb375(X86 *RECOMP_CTX c) {
    wr32(0xb48b00u, (uint32_t)(c->r[0]));  /* 009cb375 MOV dword ptr [0xb48b00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb37a RET */
}
__attribute__((noinline)) void fn_009cb380(X86 *RECOMP_CTX c) {
    {   /* 009cb380 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb385u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cb380u; recomp_jump(c, 0x9cb385u); return;
}
__attribute__((noinline)) void fn_009cb385(X86 *RECOMP_CTX c) {
    wr32(0xb48b08u, (uint32_t)(c->r[0]));  /* 009cb385 MOV dword ptr [0xb48b08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb38a RET */
}
__attribute__((noinline)) void fn_009cb390(X86 *RECOMP_CTX c) {
    {   /* 009cb390 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb395u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cb390u; recomp_jump(c, 0x9cb395u); return;
}
__attribute__((noinline)) void fn_009cb395(X86 *RECOMP_CTX c) {
    wr32(0xb48b50u, (uint32_t)(c->r[0]));  /* 009cb395 MOV dword ptr [0xb48b50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb39a RET */
}
__attribute__((noinline)) void fn_009cb3a0(X86 *RECOMP_CTX c) {
    {   /* 009cb3a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb3a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cb3a0u; recomp_jump(c, 0x9cb3a5u); return;
}
__attribute__((noinline)) void fn_009cb3a5(X86 *RECOMP_CTX c) {
    wr32(0xb48b38u, (uint32_t)(c->r[0]));  /* 009cb3a5 MOV dword ptr [0xb48b38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb3aa RET */
}
__attribute__((noinline)) void fn_009cb3b0(X86 *RECOMP_CTX c) {
    {   /* 009cb3b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb3b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cb3b0u; recomp_jump(c, 0x9cb3b5u); return;
}
__attribute__((noinline)) void fn_009cb3b5(X86 *RECOMP_CTX c) {
    wr32(0xb48b04u, (uint32_t)(c->r[0]));  /* 009cb3b5 MOV dword ptr [0xb48b04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb3ba RET */
}
__attribute__((noinline)) void fn_009cb3c0(X86 *RECOMP_CTX c) {
    {   /* 009cb3c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb3c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cb3c0u; recomp_jump(c, 0x9cb3c5u); return;
}
__attribute__((noinline)) void fn_009cb3c5(X86 *RECOMP_CTX c) {
    wr32(0xb48b48u, (uint32_t)(c->r[0]));  /* 009cb3c5 MOV dword ptr [0xb48b48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb3ca RET */
}
__attribute__((noinline)) void fn_009cb3d0(X86 *RECOMP_CTX c) {
    {   /* 009cb3d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb3d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cb3d0u; recomp_jump(c, 0x9cb3d5u); return;
}
__attribute__((noinline)) void fn_009cb3d5(X86 *RECOMP_CTX c) {
    wr32(0xb48afcu, (uint32_t)(c->r[0]));  /* 009cb3d5 MOV dword ptr [0xb48afc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb3da RET */
}
__attribute__((noinline)) void fn_009cb3e0(X86 *RECOMP_CTX c) {
    {   /* 009cb3e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb3e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cb3e0u; recomp_jump(c, 0x9cb3e5u); return;
}
__attribute__((noinline)) void fn_009cb3e5(X86 *RECOMP_CTX c) {
    wr32(0xb48b18u, (uint32_t)(c->r[0]));  /* 009cb3e5 MOV dword ptr [0xb48b18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb3ea RET */
}
__attribute__((noinline)) void fn_009cb3f0(X86 *RECOMP_CTX c) {
    {   /* 009cb3f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb3f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cb3f0u; recomp_jump(c, 0x9cb3f5u); return;
}
__attribute__((noinline)) void fn_009cb3f5(X86 *RECOMP_CTX c) {
    wr32(0xb48b30u, (uint32_t)(c->r[0]));  /* 009cb3f5 MOV dword ptr [0xb48b30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb3fa RET */
}
__attribute__((noinline)) void fn_009cb400(X86 *RECOMP_CTX c) {
    {   /* 009cb400 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb405u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cb400u; recomp_jump(c, 0x9cb405u); return;
}
__attribute__((noinline)) void fn_009cb405(X86 *RECOMP_CTX c) {
    wr32(0xb48b2cu, (uint32_t)(c->r[0]));  /* 009cb405 MOV dword ptr [0xb48b2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb40a RET */
}
__attribute__((noinline)) void fn_009cb410(X86 *RECOMP_CTX c) {
    {   /* 009cb410 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb415u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cb410u; recomp_jump(c, 0x9cb415u); return;
}
__attribute__((noinline)) void fn_009cb415(X86 *RECOMP_CTX c) {
    wr32(0xb48b34u, (uint32_t)(c->r[0]));  /* 009cb415 MOV dword ptr [0xb48b34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb41a RET */
}
__attribute__((noinline)) void fn_009cb420(X86 *RECOMP_CTX c) {
    {   /* 009cb420 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb425u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cb420u; recomp_jump(c, 0x9cb425u); return;
}
__attribute__((noinline)) void fn_009cb425(X86 *RECOMP_CTX c) {
    wr32(0xb48b28u, (uint32_t)(c->r[0]));  /* 009cb425 MOV dword ptr [0xb48b28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb42a RET */
}
__attribute__((noinline)) void fn_009cb430(X86 *RECOMP_CTX c) {
    {   /* 009cb430 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb435u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cb430u; recomp_jump(c, 0x9cb435u); return;
}
__attribute__((noinline)) void fn_009cb435(X86 *RECOMP_CTX c) {
    wr32(0xb48b0cu, (uint32_t)(c->r[0]));  /* 009cb435 MOV dword ptr [0xb48b0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb43a RET */
}
__attribute__((noinline)) void fn_009cb440(X86 *RECOMP_CTX c) {
    {   /* 009cb440 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb445u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cb440u; recomp_jump(c, 0x9cb445u); return;
}
__attribute__((noinline)) void fn_009cb445(X86 *RECOMP_CTX c) {
    wr32(0xb48b3cu, (uint32_t)(c->r[0]));  /* 009cb445 MOV dword ptr [0xb48b3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb44a RET */
}
__attribute__((noinline)) void fn_009cb450(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48b44u;  /* 009cb450 MOV ECX,0xb48b44 */
    c->eip = 0x9cb455u; recomp_jump(c, 0x6f0c20u); return;  /* 009cb455 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cb460(X86 *RECOMP_CTX c) {
    {   /* 009cb460 PUSH 0xb48a6c */
        uint32_t v_ = 0xb48a6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb465 PUSH 0xa39aa4 */
        uint32_t v_ = 0xa39aa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48b1cu;  /* 009cb46a MOV ECX,0xb48b1c */
    {   /* 009cb46f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb474u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb46fu; recomp_jump(c, 0x9cb474u); return;
}
__attribute__((noinline)) void fn_009cb474(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb474 RET */
}
__attribute__((noinline)) void fn_009cb480(X86 *RECOMP_CTX c) {
    {   /* 009cb480 PUSH 0xb4bb90 */
        uint32_t v_ = 0xb4bb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb485 PUSH 0xa3dd3c */
        uint32_t v_ = 0xa3dd3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48b54u;  /* 009cb48a MOV ECX,0xb48b54 */
    {   /* 009cb48f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb494u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb48fu; recomp_jump(c, 0x9cb494u); return;
}
__attribute__((noinline)) void fn_009cb494(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb494 RET */
}
__attribute__((noinline)) void fn_009cb4a0(X86 *RECOMP_CTX c) {
    {   /* 009cb4a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb4a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cb4a0u; recomp_jump(c, 0x9cb4a5u); return;
}
__attribute__((noinline)) void fn_009cb4a5(X86 *RECOMP_CTX c) {
    wr32(0xb48b7cu, (uint32_t)(c->r[0]));  /* 009cb4a5 MOV dword ptr [0xb48b7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb4aa RET */
}
__attribute__((noinline)) void fn_009cb4b0(X86 *RECOMP_CTX c) {
    {   /* 009cb4b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb4b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cb4b0u; recomp_jump(c, 0x9cb4b5u); return;
}
__attribute__((noinline)) void fn_009cb4b5(X86 *RECOMP_CTX c) {
    wr32(0xb48b60u, (uint32_t)(c->r[0]));  /* 009cb4b5 MOV dword ptr [0xb48b60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb4ba RET */
}
__attribute__((noinline)) void fn_009cb4c0(X86 *RECOMP_CTX c) {
    {   /* 009cb4c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb4c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cb4c0u; recomp_jump(c, 0x9cb4c5u); return;
}
__attribute__((noinline)) void fn_009cb4c5(X86 *RECOMP_CTX c) {
    wr32(0xb48b78u, (uint32_t)(c->r[0]));  /* 009cb4c5 MOV dword ptr [0xb48b78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb4ca RET */
}
__attribute__((noinline)) void fn_009cb4d0(X86 *RECOMP_CTX c) {
    {   /* 009cb4d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb4d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cb4d0u; recomp_jump(c, 0x9cb4d5u); return;
}
__attribute__((noinline)) void fn_009cb4d5(X86 *RECOMP_CTX c) {
    wr32(0xb48ba8u, (uint32_t)(c->r[0]));  /* 009cb4d5 MOV dword ptr [0xb48ba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb4da RET */
}
__attribute__((noinline)) void fn_009cb4e0(X86 *RECOMP_CTX c) {
    {   /* 009cb4e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb4e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cb4e0u; recomp_jump(c, 0x9cb4e5u); return;
}
__attribute__((noinline)) void fn_009cb4e5(X86 *RECOMP_CTX c) {
    wr32(0xb48b84u, (uint32_t)(c->r[0]));  /* 009cb4e5 MOV dword ptr [0xb48b84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb4ea RET */
}
__attribute__((noinline)) void fn_009cb4f0(X86 *RECOMP_CTX c) {
    {   /* 009cb4f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb4f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cb4f0u; recomp_jump(c, 0x9cb4f5u); return;
}
__attribute__((noinline)) void fn_009cb4f5(X86 *RECOMP_CTX c) {
    wr32(0xb48b5cu, (uint32_t)(c->r[0]));  /* 009cb4f5 MOV dword ptr [0xb48b5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb4fa RET */
}
__attribute__((noinline)) void fn_009cb500(X86 *RECOMP_CTX c) {
    {   /* 009cb500 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb505u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cb500u; recomp_jump(c, 0x9cb505u); return;
}
__attribute__((noinline)) void fn_009cb505(X86 *RECOMP_CTX c) {
    wr32(0xb48bb4u, (uint32_t)(c->r[0]));  /* 009cb505 MOV dword ptr [0xb48bb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb50a RET */
}
__attribute__((noinline)) void fn_009cb510(X86 *RECOMP_CTX c) {
    {   /* 009cb510 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb515u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cb510u; recomp_jump(c, 0x9cb515u); return;
}
__attribute__((noinline)) void fn_009cb515(X86 *RECOMP_CTX c) {
    wr32(0xb48b68u, (uint32_t)(c->r[0]));  /* 009cb515 MOV dword ptr [0xb48b68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb51a RET */
}
__attribute__((noinline)) void fn_009cb520(X86 *RECOMP_CTX c) {
    {   /* 009cb520 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb525u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cb520u; recomp_jump(c, 0x9cb525u); return;
}
__attribute__((noinline)) void fn_009cb525(X86 *RECOMP_CTX c) {
    wr32(0xb48b70u, (uint32_t)(c->r[0]));  /* 009cb525 MOV dword ptr [0xb48b70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb52a RET */
}
__attribute__((noinline)) void fn_009cb530(X86 *RECOMP_CTX c) {
    {   /* 009cb530 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb535u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cb530u; recomp_jump(c, 0x9cb535u); return;
}
__attribute__((noinline)) void fn_009cb535(X86 *RECOMP_CTX c) {
    wr32(0xb48bb8u, (uint32_t)(c->r[0]));  /* 009cb535 MOV dword ptr [0xb48bb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb53a RET */
}
__attribute__((noinline)) void fn_009cb540(X86 *RECOMP_CTX c) {
    {   /* 009cb540 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb545u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cb540u; recomp_jump(c, 0x9cb545u); return;
}
__attribute__((noinline)) void fn_009cb545(X86 *RECOMP_CTX c) {
    wr32(0xb48ba0u, (uint32_t)(c->r[0]));  /* 009cb545 MOV dword ptr [0xb48ba0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb54a RET */
}
__attribute__((noinline)) void fn_009cb550(X86 *RECOMP_CTX c) {
    {   /* 009cb550 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb555u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cb550u; recomp_jump(c, 0x9cb555u); return;
}
__attribute__((noinline)) void fn_009cb555(X86 *RECOMP_CTX c) {
    wr32(0xb48b6cu, (uint32_t)(c->r[0]));  /* 009cb555 MOV dword ptr [0xb48b6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb55a RET */
}
__attribute__((noinline)) void fn_009cb560(X86 *RECOMP_CTX c) {
    {   /* 009cb560 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb565u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cb560u; recomp_jump(c, 0x9cb565u); return;
}
__attribute__((noinline)) void fn_009cb565(X86 *RECOMP_CTX c) {
    wr32(0xb48bb0u, (uint32_t)(c->r[0]));  /* 009cb565 MOV dword ptr [0xb48bb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb56a RET */
}
__attribute__((noinline)) void fn_009cb570(X86 *RECOMP_CTX c) {
    {   /* 009cb570 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb575u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cb570u; recomp_jump(c, 0x9cb575u); return;
}
__attribute__((noinline)) void fn_009cb575(X86 *RECOMP_CTX c) {
    wr32(0xb48b64u, (uint32_t)(c->r[0]));  /* 009cb575 MOV dword ptr [0xb48b64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb57a RET */
}
__attribute__((noinline)) void fn_009cb580(X86 *RECOMP_CTX c) {
    {   /* 009cb580 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb585u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cb580u; recomp_jump(c, 0x9cb585u); return;
}
__attribute__((noinline)) void fn_009cb585(X86 *RECOMP_CTX c) {
    wr32(0xb48b80u, (uint32_t)(c->r[0]));  /* 009cb585 MOV dword ptr [0xb48b80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb58a RET */
}
__attribute__((noinline)) void fn_009cb590(X86 *RECOMP_CTX c) {
    {   /* 009cb590 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb595u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cb590u; recomp_jump(c, 0x9cb595u); return;
}
__attribute__((noinline)) void fn_009cb595(X86 *RECOMP_CTX c) {
    wr32(0xb48b90u, (uint32_t)(c->r[0]));  /* 009cb595 MOV dword ptr [0xb48b90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb59a RET */
}
__attribute__((noinline)) void fn_009cb5a0(X86 *RECOMP_CTX c) {
    {   /* 009cb5a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb5a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cb5a0u; recomp_jump(c, 0x9cb5a5u); return;
}
__attribute__((noinline)) void fn_009cb5a5(X86 *RECOMP_CTX c) {
    wr32(0xb48b8cu, (uint32_t)(c->r[0]));  /* 009cb5a5 MOV dword ptr [0xb48b8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb5aa RET */
}
__attribute__((noinline)) void fn_009cb5b0(X86 *RECOMP_CTX c) {
    {   /* 009cb5b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb5b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cb5b0u; recomp_jump(c, 0x9cb5b5u); return;
}
__attribute__((noinline)) void fn_009cb5b5(X86 *RECOMP_CTX c) {
    wr32(0xb48b9cu, (uint32_t)(c->r[0]));  /* 009cb5b5 MOV dword ptr [0xb48b9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb5ba RET */
}
__attribute__((noinline)) void fn_009cb5c0(X86 *RECOMP_CTX c) {
    {   /* 009cb5c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb5c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cb5c0u; recomp_jump(c, 0x9cb5c5u); return;
}
__attribute__((noinline)) void fn_009cb5c5(X86 *RECOMP_CTX c) {
    wr32(0xb48b88u, (uint32_t)(c->r[0]));  /* 009cb5c5 MOV dword ptr [0xb48b88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb5ca RET */
}
__attribute__((noinline)) void fn_009cb5d0(X86 *RECOMP_CTX c) {
    {   /* 009cb5d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb5d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cb5d0u; recomp_jump(c, 0x9cb5d5u); return;
}
__attribute__((noinline)) void fn_009cb5d5(X86 *RECOMP_CTX c) {
    wr32(0xb48b74u, (uint32_t)(c->r[0]));  /* 009cb5d5 MOV dword ptr [0xb48b74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb5da RET */
}
__attribute__((noinline)) void fn_009cb5e0(X86 *RECOMP_CTX c) {
    {   /* 009cb5e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb5e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cb5e0u; recomp_jump(c, 0x9cb5e5u); return;
}
__attribute__((noinline)) void fn_009cb5e5(X86 *RECOMP_CTX c) {
    wr32(0xb48ba4u, (uint32_t)(c->r[0]));  /* 009cb5e5 MOV dword ptr [0xb48ba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb5ea RET */
}
__attribute__((noinline)) void fn_009cb5f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48bacu;  /* 009cb5f0 MOV ECX,0xb48bac */
    c->eip = 0x9cb5f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cb5f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cb600(X86 *RECOMP_CTX c) {
    {   /* 009cb600 PUSH 0xb48bfc */
        uint32_t v_ = 0xb48bfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb605 PUSH 0xa39698 */
        uint32_t v_ = 0xa39698u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48b94u;  /* 009cb60a MOV ECX,0xb48b94 */
    {   /* 009cb60f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb614u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb60fu; recomp_jump(c, 0x9cb614u); return;
}
__attribute__((noinline)) void fn_009cb614(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb614 RET */
}
__attribute__((noinline)) void fn_009cb620(X86 *RECOMP_CTX c) {
    {   /* 009cb620 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb625 PUSH 0xa3ddc8 */
        uint32_t v_ = 0xa3ddc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48bbcu;  /* 009cb62a MOV ECX,0xb48bbc */
    {   /* 009cb62f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb634u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb62fu; recomp_jump(c, 0x9cb634u); return;
}
__attribute__((noinline)) void fn_009cb634(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb634 RET */
}
__attribute__((noinline)) void fn_009cb640(X86 *RECOMP_CTX c) {
    {   /* 009cb640 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb645u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cb640u; recomp_jump(c, 0x9cb645u); return;
}
__attribute__((noinline)) void fn_009cb645(X86 *RECOMP_CTX c) {
    wr32(0xb48be4u, (uint32_t)(c->r[0]));  /* 009cb645 MOV dword ptr [0xb48be4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb64a RET */
}
__attribute__((noinline)) void fn_009cb650(X86 *RECOMP_CTX c) {
    {   /* 009cb650 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb655u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cb650u; recomp_jump(c, 0x9cb655u); return;
}
__attribute__((noinline)) void fn_009cb655(X86 *RECOMP_CTX c) {
    wr32(0xb48bc8u, (uint32_t)(c->r[0]));  /* 009cb655 MOV dword ptr [0xb48bc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb65a RET */
}
__attribute__((noinline)) void fn_009cb660(X86 *RECOMP_CTX c) {
    {   /* 009cb660 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb665u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cb660u; recomp_jump(c, 0x9cb665u); return;
}
__attribute__((noinline)) void fn_009cb665(X86 *RECOMP_CTX c) {
    wr32(0xb48be0u, (uint32_t)(c->r[0]));  /* 009cb665 MOV dword ptr [0xb48be0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb66a RET */
}
__attribute__((noinline)) void fn_009cb670(X86 *RECOMP_CTX c) {
    {   /* 009cb670 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb675u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cb670u; recomp_jump(c, 0x9cb675u); return;
}
__attribute__((noinline)) void fn_009cb675(X86 *RECOMP_CTX c) {
    wr32(0xb48c10u, (uint32_t)(c->r[0]));  /* 009cb675 MOV dword ptr [0xb48c10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb67a RET */
}
__attribute__((noinline)) void fn_009cb680(X86 *RECOMP_CTX c) {
    {   /* 009cb680 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb685u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cb680u; recomp_jump(c, 0x9cb685u); return;
}
__attribute__((noinline)) void fn_009cb685(X86 *RECOMP_CTX c) {
    wr32(0xb48becu, (uint32_t)(c->r[0]));  /* 009cb685 MOV dword ptr [0xb48bec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb68a RET */
}
__attribute__((noinline)) void fn_009cb690(X86 *RECOMP_CTX c) {
    {   /* 009cb690 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb695u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cb690u; recomp_jump(c, 0x9cb695u); return;
}
__attribute__((noinline)) void fn_009cb695(X86 *RECOMP_CTX c) {
    wr32(0xb48bc4u, (uint32_t)(c->r[0]));  /* 009cb695 MOV dword ptr [0xb48bc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb69a RET */
}
__attribute__((noinline)) void fn_009cb6a0(X86 *RECOMP_CTX c) {
    {   /* 009cb6a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb6a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cb6a0u; recomp_jump(c, 0x9cb6a5u); return;
}
__attribute__((noinline)) void fn_009cb6a5(X86 *RECOMP_CTX c) {
    wr32(0xb48c1cu, (uint32_t)(c->r[0]));  /* 009cb6a5 MOV dword ptr [0xb48c1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb6aa RET */
}
__attribute__((noinline)) void fn_009cb6b0(X86 *RECOMP_CTX c) {
    {   /* 009cb6b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb6b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cb6b0u; recomp_jump(c, 0x9cb6b5u); return;
}
__attribute__((noinline)) void fn_009cb6b5(X86 *RECOMP_CTX c) {
    wr32(0xb48bd0u, (uint32_t)(c->r[0]));  /* 009cb6b5 MOV dword ptr [0xb48bd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb6ba RET */
}
__attribute__((noinline)) void fn_009cb6c0(X86 *RECOMP_CTX c) {
    {   /* 009cb6c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb6c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cb6c0u; recomp_jump(c, 0x9cb6c5u); return;
}
__attribute__((noinline)) void fn_009cb6c5(X86 *RECOMP_CTX c) {
    wr32(0xb48bd8u, (uint32_t)(c->r[0]));  /* 009cb6c5 MOV dword ptr [0xb48bd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb6ca RET */
}
__attribute__((noinline)) void fn_009cb6d0(X86 *RECOMP_CTX c) {
    {   /* 009cb6d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb6d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cb6d0u; recomp_jump(c, 0x9cb6d5u); return;
}
__attribute__((noinline)) void fn_009cb6d5(X86 *RECOMP_CTX c) {
    wr32(0xb48c20u, (uint32_t)(c->r[0]));  /* 009cb6d5 MOV dword ptr [0xb48c20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb6da RET */
}
__attribute__((noinline)) void fn_009cb6e0(X86 *RECOMP_CTX c) {
    {   /* 009cb6e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb6e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cb6e0u; recomp_jump(c, 0x9cb6e5u); return;
}
__attribute__((noinline)) void fn_009cb6e5(X86 *RECOMP_CTX c) {
    wr32(0xb48c08u, (uint32_t)(c->r[0]));  /* 009cb6e5 MOV dword ptr [0xb48c08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb6ea RET */
}
__attribute__((noinline)) void fn_009cb6f0(X86 *RECOMP_CTX c) {
    {   /* 009cb6f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb6f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cb6f0u; recomp_jump(c, 0x9cb6f5u); return;
}
__attribute__((noinline)) void fn_009cb6f5(X86 *RECOMP_CTX c) {
    wr32(0xb48bd4u, (uint32_t)(c->r[0]));  /* 009cb6f5 MOV dword ptr [0xb48bd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb6fa RET */
}
__attribute__((noinline)) void fn_009cb700(X86 *RECOMP_CTX c) {
    {   /* 009cb700 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb705u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cb700u; recomp_jump(c, 0x9cb705u); return;
}
__attribute__((noinline)) void fn_009cb705(X86 *RECOMP_CTX c) {
    wr32(0xb48c18u, (uint32_t)(c->r[0]));  /* 009cb705 MOV dword ptr [0xb48c18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb70a RET */
}
__attribute__((noinline)) void fn_009cb710(X86 *RECOMP_CTX c) {
    {   /* 009cb710 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb715u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cb710u; recomp_jump(c, 0x9cb715u); return;
}
__attribute__((noinline)) void fn_009cb715(X86 *RECOMP_CTX c) {
    wr32(0xb48bccu, (uint32_t)(c->r[0]));  /* 009cb715 MOV dword ptr [0xb48bcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb71a RET */
}
__attribute__((noinline)) void fn_009cb720(X86 *RECOMP_CTX c) {
    {   /* 009cb720 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb725u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cb720u; recomp_jump(c, 0x9cb725u); return;
}
__attribute__((noinline)) void fn_009cb725(X86 *RECOMP_CTX c) {
    wr32(0xb48be8u, (uint32_t)(c->r[0]));  /* 009cb725 MOV dword ptr [0xb48be8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb72a RET */
}
__attribute__((noinline)) void fn_009cb730(X86 *RECOMP_CTX c) {
    {   /* 009cb730 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb735u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cb730u; recomp_jump(c, 0x9cb735u); return;
}
__attribute__((noinline)) void fn_009cb735(X86 *RECOMP_CTX c) {
    wr32(0xb48bf8u, (uint32_t)(c->r[0]));  /* 009cb735 MOV dword ptr [0xb48bf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb73a RET */
}
__attribute__((noinline)) void fn_009cb740(X86 *RECOMP_CTX c) {
    {   /* 009cb740 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb745u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cb740u; recomp_jump(c, 0x9cb745u); return;
}
__attribute__((noinline)) void fn_009cb745(X86 *RECOMP_CTX c) {
    wr32(0xb48bf4u, (uint32_t)(c->r[0]));  /* 009cb745 MOV dword ptr [0xb48bf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb74a RET */
}
__attribute__((noinline)) void fn_009cb750(X86 *RECOMP_CTX c) {
    {   /* 009cb750 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb755u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cb750u; recomp_jump(c, 0x9cb755u); return;
}
__attribute__((noinline)) void fn_009cb755(X86 *RECOMP_CTX c) {
    wr32(0xb48c04u, (uint32_t)(c->r[0]));  /* 009cb755 MOV dword ptr [0xb48c04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb75a RET */
}
__attribute__((noinline)) void fn_009cb760(X86 *RECOMP_CTX c) {
    {   /* 009cb760 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb765u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cb760u; recomp_jump(c, 0x9cb765u); return;
}
__attribute__((noinline)) void fn_009cb765(X86 *RECOMP_CTX c) {
    wr32(0xb48bf0u, (uint32_t)(c->r[0]));  /* 009cb765 MOV dword ptr [0xb48bf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb76a RET */
}
__attribute__((noinline)) void fn_009cb770(X86 *RECOMP_CTX c) {
    {   /* 009cb770 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb775u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cb770u; recomp_jump(c, 0x9cb775u); return;
}
__attribute__((noinline)) void fn_009cb775(X86 *RECOMP_CTX c) {
    wr32(0xb48bdcu, (uint32_t)(c->r[0]));  /* 009cb775 MOV dword ptr [0xb48bdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb77a RET */
}
__attribute__((noinline)) void fn_009cb780(X86 *RECOMP_CTX c) {
    {   /* 009cb780 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb785u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cb780u; recomp_jump(c, 0x9cb785u); return;
}
__attribute__((noinline)) void fn_009cb785(X86 *RECOMP_CTX c) {
    wr32(0xb48c0cu, (uint32_t)(c->r[0]));  /* 009cb785 MOV dword ptr [0xb48c0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb78a RET */
}
__attribute__((noinline)) void fn_009cb790(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48c14u;  /* 009cb790 MOV ECX,0xb48c14 */
    c->eip = 0x9cb795u; recomp_jump(c, 0x6f0c20u); return;  /* 009cb795 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cb7a0(X86 *RECOMP_CTX c) {
    {   /* 009cb7a0 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb7a5 PUSH 0xa3dea0 */
        uint32_t v_ = 0xa3dea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48bfcu;  /* 009cb7aa MOV ECX,0xb48bfc */
    {   /* 009cb7af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb7b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb7afu; recomp_jump(c, 0x9cb7b4u); return;
}
__attribute__((noinline)) void fn_009cb7b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb7b4 RET */
}
__attribute__((noinline)) void fn_009cb7c0(X86 *RECOMP_CTX c) {
    {   /* 009cb7c0 PUSH 0xb48d80 */
        uint32_t v_ = 0xb48d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb7c5 PUSH 0xa3df60 */
        uint32_t v_ = 0xa3df60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48c80u;  /* 009cb7ca MOV ECX,0xb48c80 */
    {   /* 009cb7cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb7d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb7cfu; recomp_jump(c, 0x9cb7d4u); return;
}
__attribute__((noinline)) void fn_009cb7d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb7d4 RET */
}
__attribute__((noinline)) void fn_009cb7e0(X86 *RECOMP_CTX c) {
    {   /* 009cb7e0 PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb7e5 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9cb7ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9cb7e5u; recomp_jump(c, 0x9cb7ebu); return;
}
__attribute__((noinline)) void fn_009cb7eb(X86 *RECOMP_CTX c) {
    {   /* 009cb7eb PUSH 0x9e91c0 */
        uint32_t v_ = 0x9e91c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb7f0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb7f5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9cb7f0u; recomp_jump(c, 0x9cb7f5u); return;
}
__attribute__((noinline)) void fn_009cb7f5(X86 *RECOMP_CTX c) {
    {   /* 009cb7f5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb7f6 RET */
}
__attribute__((noinline)) void fn_009cb800(X86 *RECOMP_CTX c) {
    {   /* 009cb800 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb805 PUSH 0xa3dfe4 */
        uint32_t v_ = 0xa3dfe4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48d80u;  /* 009cb80a MOV ECX,0xb48d80 */
    {   /* 009cb80f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb814u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb80fu; recomp_jump(c, 0x9cb814u); return;
}
__attribute__((noinline)) void fn_009cb814(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb814 RET */
}
__attribute__((noinline)) void fn_009cb820(X86 *RECOMP_CTX c) {
    {   /* 009cb820 PUSH 0xb48c80 */
        uint32_t v_ = 0xb48c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb825 PUSH 0xa3e000 */
        uint32_t v_ = 0xa3e000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48d8cu;  /* 009cb82a MOV ECX,0xb48d8c */
    {   /* 009cb82f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb834u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb82fu; recomp_jump(c, 0x9cb834u); return;
}
__attribute__((noinline)) void fn_009cb834(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb834 RET */
}
__attribute__((noinline)) void fn_009cb840(X86 *RECOMP_CTX c) {
    {   /* 009cb840 PUSH 0xb48d8c */
        uint32_t v_ = 0xb48d8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb845 PUSH 0xa3e0b0 */
        uint32_t v_ = 0xa3e0b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48d98u;  /* 009cb84a MOV ECX,0xb48d98 */
    {   /* 009cb84f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb854u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb84fu; recomp_jump(c, 0x9cb854u); return;
}
__attribute__((noinline)) void fn_009cb854(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb854 RET */
}
__attribute__((noinline)) void fn_009cb860(X86 *RECOMP_CTX c) {
    {   /* 009cb860 PUSH 0xb48d98 */
        uint32_t v_ = 0xb48d98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb865 PUSH 0xa3a0cc */
        uint32_t v_ = 0xa3a0ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48da4u;  /* 009cb86a MOV ECX,0xb48da4 */
    {   /* 009cb86f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb874u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb86fu; recomp_jump(c, 0x9cb874u); return;
}
__attribute__((noinline)) void fn_009cb874(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb874 RET */
}
__attribute__((noinline)) void fn_009cb880(X86 *RECOMP_CTX c) {
    {   /* 009cb880 PUSH 0xb493b8 */
        uint32_t v_ = 0xb493b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb885 PUSH 0xa3e19c */
        uint32_t v_ = 0xa3e19cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48dacu;  /* 009cb88a MOV ECX,0xb48dac */
    {   /* 009cb88f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb894u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb88fu; recomp_jump(c, 0x9cb894u); return;
}
__attribute__((noinline)) void fn_009cb894(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb894 RET */
}
__attribute__((noinline)) void fn_009cb8a0(X86 *RECOMP_CTX c) {
    {   /* 009cb8a0 PUSH 0xb493c0 */
        uint32_t v_ = 0xb493c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb8a5 PUSH 0xa3e240 */
        uint32_t v_ = 0xa3e240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48db4u;  /* 009cb8aa MOV ECX,0xb48db4 */
    {   /* 009cb8af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb8b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb8afu; recomp_jump(c, 0x9cb8b4u); return;
}
__attribute__((noinline)) void fn_009cb8b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb8b4 RET */
}
__attribute__((noinline)) void fn_009cb8c0(X86 *RECOMP_CTX c) {
    {   /* 009cb8c0 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb8c5 PUSH 0xa3e42c */
        uint32_t v_ = 0xa3e42cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48dc0u;  /* 009cb8ca MOV ECX,0xb48dc0 */
    {   /* 009cb8cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb8d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb8cfu; recomp_jump(c, 0x9cb8d4u); return;
}
__attribute__((noinline)) void fn_009cb8d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb8d4 RET */
}
__attribute__((noinline)) void fn_009cb8e0(X86 *RECOMP_CTX c) {
    {   /* 009cb8e0 PUSH 0x9e91d0 */
        uint32_t v_ = 0x9e91d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb8e5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb8eau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9cb8e5u; recomp_jump(c, 0x9cb8eau); return;
}
__attribute__((noinline)) void fn_009cb8ea(X86 *RECOMP_CTX c) {
    {   /* 009cb8ea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb8eb RET */
}
__attribute__((noinline)) void fn_009cb8f0(X86 *RECOMP_CTX c) {
    {   /* 009cb8f0 PUSH 0xb48880 */
        uint32_t v_ = 0xb48880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb8f5 PUSH 0xa3a05c */
        uint32_t v_ = 0xa3a05cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48dc8u;  /* 009cb8fa MOV ECX,0xb48dc8 */
    {   /* 009cb8ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb904u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb8ffu; recomp_jump(c, 0x9cb904u); return;
}
__attribute__((noinline)) void fn_009cb904(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb904 RET */
}
__attribute__((noinline)) void fn_009cb910(X86 *RECOMP_CTX c) {
    {   /* 009cb910 PUSH 0xb48880 */
        uint32_t v_ = 0xb48880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb915 PUSH 0xa3a048 */
        uint32_t v_ = 0xa3a048u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48dd0u;  /* 009cb91a MOV ECX,0xb48dd0 */
    {   /* 009cb91f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb924u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb91fu; recomp_jump(c, 0x9cb924u); return;
}
__attribute__((noinline)) void fn_009cb924(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb924 RET */
}
__attribute__((noinline)) void fn_009cb930(X86 *RECOMP_CTX c) {
    {   /* 009cb930 PUSH 0xb48c80 */
        uint32_t v_ = 0xb48c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cb935 PUSH 0xa3ce80 */
        uint32_t v_ = 0xa3ce80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48ddcu;  /* 009cb93a MOV ECX,0xb48ddc */
    {   /* 009cb93f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb944u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cb93fu; recomp_jump(c, 0x9cb944u); return;
}
__attribute__((noinline)) void fn_009cb944(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb944 RET */
}
__attribute__((noinline)) void fn_009cb950(X86 *RECOMP_CTX c) {
    {   /* 009cb950 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb955u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cb950u; recomp_jump(c, 0x9cb955u); return;
}
__attribute__((noinline)) void fn_009cb955(X86 *RECOMP_CTX c) {
    wr32(0xb48e10u, (uint32_t)(c->r[0]));  /* 009cb955 MOV dword ptr [0xb48e10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb95a RET */
}
__attribute__((noinline)) void fn_009cb960(X86 *RECOMP_CTX c) {
    {   /* 009cb960 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb965u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cb960u; recomp_jump(c, 0x9cb965u); return;
}
__attribute__((noinline)) void fn_009cb965(X86 *RECOMP_CTX c) {
    wr32(0xb48df4u, (uint32_t)(c->r[0]));  /* 009cb965 MOV dword ptr [0xb48df4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb96a RET */
}
__attribute__((noinline)) void fn_009cb970(X86 *RECOMP_CTX c) {
    {   /* 009cb970 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb975u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cb970u; recomp_jump(c, 0x9cb975u); return;
}
__attribute__((noinline)) void fn_009cb975(X86 *RECOMP_CTX c) {
    wr32(0xb48e0cu, (uint32_t)(c->r[0]));  /* 009cb975 MOV dword ptr [0xb48e0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb97a RET */
}
__attribute__((noinline)) void fn_009cb980(X86 *RECOMP_CTX c) {
    {   /* 009cb980 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb985u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cb980u; recomp_jump(c, 0x9cb985u); return;
}
__attribute__((noinline)) void fn_009cb985(X86 *RECOMP_CTX c) {
    wr32(0xb48e34u, (uint32_t)(c->r[0]));  /* 009cb985 MOV dword ptr [0xb48e34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb98a RET */
}
__attribute__((noinline)) void fn_009cb990(X86 *RECOMP_CTX c) {
    {   /* 009cb990 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb995u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cb990u; recomp_jump(c, 0x9cb995u); return;
}
__attribute__((noinline)) void fn_009cb995(X86 *RECOMP_CTX c) {
    wr32(0xb48e18u, (uint32_t)(c->r[0]));  /* 009cb995 MOV dword ptr [0xb48e18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb99a RET */
}
__attribute__((noinline)) void fn_009cb9a0(X86 *RECOMP_CTX c) {
    {   /* 009cb9a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb9a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cb9a0u; recomp_jump(c, 0x9cb9a5u); return;
}
__attribute__((noinline)) void fn_009cb9a5(X86 *RECOMP_CTX c) {
    wr32(0xb48df0u, (uint32_t)(c->r[0]));  /* 009cb9a5 MOV dword ptr [0xb48df0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb9aa RET */
}
__attribute__((noinline)) void fn_009cb9b0(X86 *RECOMP_CTX c) {
    {   /* 009cb9b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb9b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cb9b0u; recomp_jump(c, 0x9cb9b5u); return;
}
__attribute__((noinline)) void fn_009cb9b5(X86 *RECOMP_CTX c) {
    wr32(0xb48e40u, (uint32_t)(c->r[0]));  /* 009cb9b5 MOV dword ptr [0xb48e40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb9ba RET */
}
__attribute__((noinline)) void fn_009cb9c0(X86 *RECOMP_CTX c) {
    {   /* 009cb9c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb9c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cb9c0u; recomp_jump(c, 0x9cb9c5u); return;
}
__attribute__((noinline)) void fn_009cb9c5(X86 *RECOMP_CTX c) {
    wr32(0xb48dfcu, (uint32_t)(c->r[0]));  /* 009cb9c5 MOV dword ptr [0xb48dfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb9ca RET */
}
__attribute__((noinline)) void fn_009cb9d0(X86 *RECOMP_CTX c) {
    {   /* 009cb9d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb9d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cb9d0u; recomp_jump(c, 0x9cb9d5u); return;
}
__attribute__((noinline)) void fn_009cb9d5(X86 *RECOMP_CTX c) {
    wr32(0xb48e04u, (uint32_t)(c->r[0]));  /* 009cb9d5 MOV dword ptr [0xb48e04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb9da RET */
}
__attribute__((noinline)) void fn_009cb9e0(X86 *RECOMP_CTX c) {
    {   /* 009cb9e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb9e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cb9e0u; recomp_jump(c, 0x9cb9e5u); return;
}
__attribute__((noinline)) void fn_009cb9e5(X86 *RECOMP_CTX c) {
    wr32(0xb48e44u, (uint32_t)(c->r[0]));  /* 009cb9e5 MOV dword ptr [0xb48e44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb9ea RET */
}
__attribute__((noinline)) void fn_009cb9f0(X86 *RECOMP_CTX c) {
    {   /* 009cb9f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cb9f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cb9f0u; recomp_jump(c, 0x9cb9f5u); return;
}
__attribute__((noinline)) void fn_009cb9f5(X86 *RECOMP_CTX c) {
    wr32(0xb48e2cu, (uint32_t)(c->r[0]));  /* 009cb9f5 MOV dword ptr [0xb48e2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cb9fa RET */
}
__attribute__((noinline)) void fn_009cba00(X86 *RECOMP_CTX c) {
    {   /* 009cba00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cba00u; recomp_jump(c, 0x9cba05u); return;
}
__attribute__((noinline)) void fn_009cba05(X86 *RECOMP_CTX c) {
    wr32(0xb48e00u, (uint32_t)(c->r[0]));  /* 009cba05 MOV dword ptr [0xb48e00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba0a RET */
}
__attribute__((noinline)) void fn_009cba10(X86 *RECOMP_CTX c) {
    {   /* 009cba10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cba10u; recomp_jump(c, 0x9cba15u); return;
}
__attribute__((noinline)) void fn_009cba15(X86 *RECOMP_CTX c) {
    wr32(0xb48e3cu, (uint32_t)(c->r[0]));  /* 009cba15 MOV dword ptr [0xb48e3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba1a RET */
}
__attribute__((noinline)) void fn_009cba20(X86 *RECOMP_CTX c) {
    {   /* 009cba20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cba20u; recomp_jump(c, 0x9cba25u); return;
}
__attribute__((noinline)) void fn_009cba25(X86 *RECOMP_CTX c) {
    wr32(0xb48df8u, (uint32_t)(c->r[0]));  /* 009cba25 MOV dword ptr [0xb48df8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba2a RET */
}
__attribute__((noinline)) void fn_009cba30(X86 *RECOMP_CTX c) {
    {   /* 009cba30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cba30u; recomp_jump(c, 0x9cba35u); return;
}
__attribute__((noinline)) void fn_009cba35(X86 *RECOMP_CTX c) {
    wr32(0xb48e14u, (uint32_t)(c->r[0]));  /* 009cba35 MOV dword ptr [0xb48e14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba3a RET */
}
__attribute__((noinline)) void fn_009cba40(X86 *RECOMP_CTX c) {
    {   /* 009cba40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cba40u; recomp_jump(c, 0x9cba45u); return;
}
__attribute__((noinline)) void fn_009cba45(X86 *RECOMP_CTX c) {
    wr32(0xb48e24u, (uint32_t)(c->r[0]));  /* 009cba45 MOV dword ptr [0xb48e24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba4a RET */
}
__attribute__((noinline)) void fn_009cba50(X86 *RECOMP_CTX c) {
    {   /* 009cba50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cba50u; recomp_jump(c, 0x9cba55u); return;
}
__attribute__((noinline)) void fn_009cba55(X86 *RECOMP_CTX c) {
    wr32(0xb48e20u, (uint32_t)(c->r[0]));  /* 009cba55 MOV dword ptr [0xb48e20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba5a RET */
}
__attribute__((noinline)) void fn_009cba60(X86 *RECOMP_CTX c) {
    {   /* 009cba60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cba60u; recomp_jump(c, 0x9cba65u); return;
}
__attribute__((noinline)) void fn_009cba65(X86 *RECOMP_CTX c) {
    wr32(0xb48e28u, (uint32_t)(c->r[0]));  /* 009cba65 MOV dword ptr [0xb48e28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba6a RET */
}
__attribute__((noinline)) void fn_009cba70(X86 *RECOMP_CTX c) {
    {   /* 009cba70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cba70u; recomp_jump(c, 0x9cba75u); return;
}
__attribute__((noinline)) void fn_009cba75(X86 *RECOMP_CTX c) {
    wr32(0xb48e1cu, (uint32_t)(c->r[0]));  /* 009cba75 MOV dword ptr [0xb48e1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba7a RET */
}
__attribute__((noinline)) void fn_009cba80(X86 *RECOMP_CTX c) {
    {   /* 009cba80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cba80u; recomp_jump(c, 0x9cba85u); return;
}
__attribute__((noinline)) void fn_009cba85(X86 *RECOMP_CTX c) {
    wr32(0xb48e08u, (uint32_t)(c->r[0]));  /* 009cba85 MOV dword ptr [0xb48e08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba8a RET */
}
__attribute__((noinline)) void fn_009cba90(X86 *RECOMP_CTX c) {
    {   /* 009cba90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cba95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cba90u; recomp_jump(c, 0x9cba95u); return;
}
__attribute__((noinline)) void fn_009cba95(X86 *RECOMP_CTX c) {
    wr32(0xb48e30u, (uint32_t)(c->r[0]));  /* 009cba95 MOV dword ptr [0xb48e30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cba9a RET */
}
__attribute__((noinline)) void fn_009cbaa0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48e38u;  /* 009cbaa0 MOV ECX,0xb48e38 */
    c->eip = 0x9cbaa5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cbaa5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cbab0(X86 *RECOMP_CTX c) {
    {   /* 009cbab0 PUSH 0xb48bfc */
        uint32_t v_ = 0xb48bfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbab5 PUSH 0xa3977c */
        uint32_t v_ = 0xa3977cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48de8u;  /* 009cbaba MOV ECX,0xb48de8 */
    {   /* 009cbabf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbac4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbabfu; recomp_jump(c, 0x9cbac4u); return;
}
__attribute__((noinline)) void fn_009cbac4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbac4 RET */
}
__attribute__((noinline)) void fn_009cbad0(X86 *RECOMP_CTX c) {
    {   /* 009cbad0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbad5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cbad0u; recomp_jump(c, 0x9cbad5u); return;
}
__attribute__((noinline)) void fn_009cbad5(X86 *RECOMP_CTX c) {
    wr32(0xb48e74u, (uint32_t)(c->r[0]));  /* 009cbad5 MOV dword ptr [0xb48e74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbada RET */
}
__attribute__((noinline)) void fn_009cbae0(X86 *RECOMP_CTX c) {
    {   /* 009cbae0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbae5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cbae0u; recomp_jump(c, 0x9cbae5u); return;
}
__attribute__((noinline)) void fn_009cbae5(X86 *RECOMP_CTX c) {
    wr32(0xb48e58u, (uint32_t)(c->r[0]));  /* 009cbae5 MOV dword ptr [0xb48e58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbaea RET */
}
__attribute__((noinline)) void fn_009cbaf0(X86 *RECOMP_CTX c) {
    {   /* 009cbaf0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbaf5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cbaf0u; recomp_jump(c, 0x9cbaf5u); return;
}
__attribute__((noinline)) void fn_009cbaf5(X86 *RECOMP_CTX c) {
    wr32(0xb48e70u, (uint32_t)(c->r[0]));  /* 009cbaf5 MOV dword ptr [0xb48e70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbafa RET */
}
__attribute__((noinline)) void fn_009cbb00(X86 *RECOMP_CTX c) {
    {   /* 009cbb00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cbb00u; recomp_jump(c, 0x9cbb05u); return;
}
__attribute__((noinline)) void fn_009cbb05(X86 *RECOMP_CTX c) {
    wr32(0xb48ea0u, (uint32_t)(c->r[0]));  /* 009cbb05 MOV dword ptr [0xb48ea0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb0a RET */
}
__attribute__((noinline)) void fn_009cbb10(X86 *RECOMP_CTX c) {
    {   /* 009cbb10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cbb10u; recomp_jump(c, 0x9cbb15u); return;
}
__attribute__((noinline)) void fn_009cbb15(X86 *RECOMP_CTX c) {
    wr32(0xb48e7cu, (uint32_t)(c->r[0]));  /* 009cbb15 MOV dword ptr [0xb48e7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb1a RET */
}
__attribute__((noinline)) void fn_009cbb20(X86 *RECOMP_CTX c) {
    {   /* 009cbb20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cbb20u; recomp_jump(c, 0x9cbb25u); return;
}
__attribute__((noinline)) void fn_009cbb25(X86 *RECOMP_CTX c) {
    wr32(0xb48e54u, (uint32_t)(c->r[0]));  /* 009cbb25 MOV dword ptr [0xb48e54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb2a RET */
}
__attribute__((noinline)) void fn_009cbb30(X86 *RECOMP_CTX c) {
    {   /* 009cbb30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cbb30u; recomp_jump(c, 0x9cbb35u); return;
}
__attribute__((noinline)) void fn_009cbb35(X86 *RECOMP_CTX c) {
    wr32(0xb48eacu, (uint32_t)(c->r[0]));  /* 009cbb35 MOV dword ptr [0xb48eac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb3a RET */
}
__attribute__((noinline)) void fn_009cbb40(X86 *RECOMP_CTX c) {
    {   /* 009cbb40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cbb40u; recomp_jump(c, 0x9cbb45u); return;
}
__attribute__((noinline)) void fn_009cbb45(X86 *RECOMP_CTX c) {
    wr32(0xb48e60u, (uint32_t)(c->r[0]));  /* 009cbb45 MOV dword ptr [0xb48e60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb4a RET */
}
__attribute__((noinline)) void fn_009cbb50(X86 *RECOMP_CTX c) {
    {   /* 009cbb50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cbb50u; recomp_jump(c, 0x9cbb55u); return;
}
__attribute__((noinline)) void fn_009cbb55(X86 *RECOMP_CTX c) {
    wr32(0xb48e68u, (uint32_t)(c->r[0]));  /* 009cbb55 MOV dword ptr [0xb48e68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb5a RET */
}
__attribute__((noinline)) void fn_009cbb60(X86 *RECOMP_CTX c) {
    {   /* 009cbb60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cbb60u; recomp_jump(c, 0x9cbb65u); return;
}
__attribute__((noinline)) void fn_009cbb65(X86 *RECOMP_CTX c) {
    wr32(0xb48eb0u, (uint32_t)(c->r[0]));  /* 009cbb65 MOV dword ptr [0xb48eb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb6a RET */
}
__attribute__((noinline)) void fn_009cbb70(X86 *RECOMP_CTX c) {
    {   /* 009cbb70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cbb70u; recomp_jump(c, 0x9cbb75u); return;
}
__attribute__((noinline)) void fn_009cbb75(X86 *RECOMP_CTX c) {
    wr32(0xb48e90u, (uint32_t)(c->r[0]));  /* 009cbb75 MOV dword ptr [0xb48e90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb7a RET */
}
__attribute__((noinline)) void fn_009cbb80(X86 *RECOMP_CTX c) {
    {   /* 009cbb80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cbb80u; recomp_jump(c, 0x9cbb85u); return;
}
__attribute__((noinline)) void fn_009cbb85(X86 *RECOMP_CTX c) {
    wr32(0xb48e64u, (uint32_t)(c->r[0]));  /* 009cbb85 MOV dword ptr [0xb48e64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb8a RET */
}
__attribute__((noinline)) void fn_009cbb90(X86 *RECOMP_CTX c) {
    {   /* 009cbb90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbb95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cbb90u; recomp_jump(c, 0x9cbb95u); return;
}
__attribute__((noinline)) void fn_009cbb95(X86 *RECOMP_CTX c) {
    wr32(0xb48ea8u, (uint32_t)(c->r[0]));  /* 009cbb95 MOV dword ptr [0xb48ea8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbb9a RET */
}
__attribute__((noinline)) void fn_009cbba0(X86 *RECOMP_CTX c) {
    {   /* 009cbba0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbba5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cbba0u; recomp_jump(c, 0x9cbba5u); return;
}
__attribute__((noinline)) void fn_009cbba5(X86 *RECOMP_CTX c) {
    wr32(0xb48e5cu, (uint32_t)(c->r[0]));  /* 009cbba5 MOV dword ptr [0xb48e5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbbaa RET */
}
__attribute__((noinline)) void fn_009cbbb0(X86 *RECOMP_CTX c) {
    {   /* 009cbbb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbbb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cbbb0u; recomp_jump(c, 0x9cbbb5u); return;
}
__attribute__((noinline)) void fn_009cbbb5(X86 *RECOMP_CTX c) {
    wr32(0xb48e78u, (uint32_t)(c->r[0]));  /* 009cbbb5 MOV dword ptr [0xb48e78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbbba RET */
}
__attribute__((noinline)) void fn_009cbbc0(X86 *RECOMP_CTX c) {
    {   /* 009cbbc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbbc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cbbc0u; recomp_jump(c, 0x9cbbc5u); return;
}
__attribute__((noinline)) void fn_009cbbc5(X86 *RECOMP_CTX c) {
    wr32(0xb48e88u, (uint32_t)(c->r[0]));  /* 009cbbc5 MOV dword ptr [0xb48e88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbbca RET */
}
__attribute__((noinline)) void fn_009cbbd0(X86 *RECOMP_CTX c) {
    {   /* 009cbbd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbbd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cbbd0u; recomp_jump(c, 0x9cbbd5u); return;
}
__attribute__((noinline)) void fn_009cbbd5(X86 *RECOMP_CTX c) {
    wr32(0xb48e84u, (uint32_t)(c->r[0]));  /* 009cbbd5 MOV dword ptr [0xb48e84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbbda RET */
}
__attribute__((noinline)) void fn_009cbbe0(X86 *RECOMP_CTX c) {
    {   /* 009cbbe0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbbe5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cbbe0u; recomp_jump(c, 0x9cbbe5u); return;
}
__attribute__((noinline)) void fn_009cbbe5(X86 *RECOMP_CTX c) {
    wr32(0xb48e8cu, (uint32_t)(c->r[0]));  /* 009cbbe5 MOV dword ptr [0xb48e8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbbea RET */
}
__attribute__((noinline)) void fn_009cbbf0(X86 *RECOMP_CTX c) {
    {   /* 009cbbf0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbbf5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cbbf0u; recomp_jump(c, 0x9cbbf5u); return;
}
__attribute__((noinline)) void fn_009cbbf5(X86 *RECOMP_CTX c) {
    wr32(0xb48e80u, (uint32_t)(c->r[0]));  /* 009cbbf5 MOV dword ptr [0xb48e80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbbfa RET */
}
__attribute__((noinline)) void fn_009cbc00(X86 *RECOMP_CTX c) {
    {   /* 009cbc00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbc05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cbc00u; recomp_jump(c, 0x9cbc05u); return;
}
__attribute__((noinline)) void fn_009cbc05(X86 *RECOMP_CTX c) {
    wr32(0xb48e6cu, (uint32_t)(c->r[0]));  /* 009cbc05 MOV dword ptr [0xb48e6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbc0a RET */
}
__attribute__((noinline)) void fn_009cbc10(X86 *RECOMP_CTX c) {
    {   /* 009cbc10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbc15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cbc10u; recomp_jump(c, 0x9cbc15u); return;
}
__attribute__((noinline)) void fn_009cbc15(X86 *RECOMP_CTX c) {
    wr32(0xb48e94u, (uint32_t)(c->r[0]));  /* 009cbc15 MOV dword ptr [0xb48e94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbc1a RET */
}
__attribute__((noinline)) void fn_009cbc20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48ea4u;  /* 009cbc20 MOV ECX,0xb48ea4 */
    c->eip = 0x9cbc25u; recomp_jump(c, 0x6f0c20u); return;  /* 009cbc25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cbc30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb48e50u;  /* 009cbc30 MOV ECX,0xb48e50 */
    c->eip = 0x9cbc35u; recomp_jump(c, 0x721d00u); return;  /* 009cbc35 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009cbc40(X86 *RECOMP_CTX c) {
    {   /* 009cbc40 PUSH 0xb49e78 */
        uint32_t v_ = 0xb49e78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbc45 PUSH 0xa3d778 */
        uint32_t v_ = 0xa3d778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48e98u;  /* 009cbc4a MOV ECX,0xb48e98 */
    {   /* 009cbc4f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbc54u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbc4fu; recomp_jump(c, 0x9cbc54u); return;
}
__attribute__((noinline)) void fn_009cbc54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbc54 RET */
}
__attribute__((noinline)) void fn_009cbc60(X86 *RECOMP_CTX c) {
    {   /* 009cbc60 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbc65 PUSH 0xa3e778 */
        uint32_t v_ = 0xa3e778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48eb4u;  /* 009cbc6a MOV ECX,0xb48eb4 */
    {   /* 009cbc6f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbc74u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbc6fu; recomp_jump(c, 0x9cbc74u); return;
}
__attribute__((noinline)) void fn_009cbc74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbc74 RET */
}
__attribute__((noinline)) void fn_009cbc80(X86 *RECOMP_CTX c) {
    {   /* 009cbc80 PUSH 0x9e9200 */
        uint32_t v_ = 0x9e9200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbc85 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbc8au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9cbc85u; recomp_jump(c, 0x9cbc8au); return;
}
__attribute__((noinline)) void fn_009cbc8a(X86 *RECOMP_CTX c) {
    {   /* 009cbc8a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbc8b RET */
}
__attribute__((noinline)) void fn_009cbc90(X86 *RECOMP_CTX c) {
    {   /* 009cbc90 PUSH 0xb49304 */
        uint32_t v_ = 0xb49304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbc95 PUSH 0xa3e818 */
        uint32_t v_ = 0xa3e818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48ec0u;  /* 009cbc9a MOV ECX,0xb48ec0 */
    {   /* 009cbc9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbca4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbc9fu; recomp_jump(c, 0x9cbca4u); return;
}
__attribute__((noinline)) void fn_009cbca4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbca4 RET */
}
__attribute__((noinline)) void fn_009cbcb0(X86 *RECOMP_CTX c) {
    {   /* 009cbcb0 PUSH 0xb493b8 */
        uint32_t v_ = 0xb493b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbcb5 PUSH 0xa3e8cc */
        uint32_t v_ = 0xa3e8ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48ec8u;  /* 009cbcba MOV ECX,0xb48ec8 */
    {   /* 009cbcbf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbcc4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbcbfu; recomp_jump(c, 0x9cbcc4u); return;
}
__attribute__((noinline)) void fn_009cbcc4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbcc4 RET */
}
__attribute__((noinline)) void fn_009cbcd0(X86 *RECOMP_CTX c) {
    {   /* 009cbcd0 PUSH 0xb49cb4 */
        uint32_t v_ = 0xb49cb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbcd5 PUSH 0xa3e970 */
        uint32_t v_ = 0xa3e970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb48ed0u;  /* 009cbcda MOV ECX,0xb48ed0 */
    {   /* 009cbcdf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbce4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbcdfu; recomp_jump(c, 0x9cbce4u); return;
}
__attribute__((noinline)) void fn_009cbce4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbce4 RET */
}
__attribute__((noinline)) void fn_009cbcf0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb49128u;  /* 009cbcf0 MOV EAX,0xb49128 */
    c->r[1] = 0x20u;  /* 009cbcf5 MOV ECX,0x20 */
    {   /* 009cbcfa OR EDX,0xffffffff */
        uint32_t r_ = (c->r[2] | 0xffffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[1];  /* 009cbcfd LEA ECX,dword ptr [ECX] */
    c->eip = 0x9cbcfdu; recomp_jump(c, 0x9cbd00u); return;
}
__attribute__((noinline)) void fn_009cbd00(X86 *RECOMP_CTX c) {
L_009cbd00: ;
    wr8((c->r[0] + 0xfffffff8u), (uint8_t)(0x0u));  /* 009cbd00 MOV byte ptr [EAX + -0x8],0x0 */
    wr32((c->r[0] + 0xfffffffcu), (uint32_t)(c->r[2]));  /* 009cbd04 MOV dword ptr [EAX + -0x4],EDX */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 009cbd07 MOV byte ptr [EAX],0x0 */
    {   /* 009cbd0a ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 009cbd0d DEC ECX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x009cbd00u); }  /* 009cbd0e JNE 0x9cbd00 */
    c->eip = 0x9cbd0eu; recomp_jump(c, 0x9cbd10u); return;
}
__attribute__((noinline)) void fn_009cbd10(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbd10 RET */
}
__attribute__((noinline)) void fn_009cbd20(X86 *RECOMP_CTX c) {
    {   /* 009cbd20 PUSH 0xb492a0 */
        uint32_t v_ = 0xb492a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbd25 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9cbd2bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9cbd25u; recomp_jump(c, 0x9cbd2bu); return;
}
__attribute__((noinline)) void fn_009cbd2b(X86 *RECOMP_CTX c) {
    {   /* 009cbd2b PUSH 0x9e9230 */
        uint32_t v_ = 0x9e9230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbd30 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbd35u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9cbd30u; recomp_jump(c, 0x9cbd35u); return;
}
__attribute__((noinline)) void fn_009cbd35(X86 *RECOMP_CTX c) {
    {   /* 009cbd35 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbd36 RET */
}
__attribute__((noinline)) void fn_009cbd40(X86 *RECOMP_CTX c) {
    {   /* 009cbd40 PUSH 0xb48d8c */
        uint32_t v_ = 0xb48d8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbd45 PUSH 0xa3ea24 */
        uint32_t v_ = 0xa3ea24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb492bcu;  /* 009cbd4a MOV ECX,0xb492bc */
    {   /* 009cbd4f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbd54u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbd4fu; recomp_jump(c, 0x9cbd54u); return;
}
__attribute__((noinline)) void fn_009cbd54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbd54 RET */
}
__attribute__((noinline)) void fn_009cbd60(X86 *RECOMP_CTX c) {
    {   /* 009cbd60 PUSH 0xb48c80 */
        uint32_t v_ = 0xb48c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbd65 PUSH 0xa3eb68 */
        uint32_t v_ = 0xa3eb68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb492c8u;  /* 009cbd6a MOV ECX,0xb492c8 */
    {   /* 009cbd6f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbd74u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbd6fu; recomp_jump(c, 0x9cbd74u); return;
}
__attribute__((noinline)) void fn_009cbd74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbd74 RET */
}
__attribute__((noinline)) void fn_009cbd80(X86 *RECOMP_CTX c) {
    {   /* 009cbd80 PUSH 0xb4bd14 */
        uint32_t v_ = 0xb4bd14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbd85 PUSH 0xa3a1d4 */
        uint32_t v_ = 0xa3a1d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb492d4u;  /* 009cbd8a MOV ECX,0xb492d4 */
    {   /* 009cbd8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbd94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbd8fu; recomp_jump(c, 0x9cbd94u); return;
}
__attribute__((noinline)) void fn_009cbd94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbd94 RET */
}
__attribute__((noinline)) void fn_009cbda0(X86 *RECOMP_CTX c) {
    {   /* 009cbda0 PUSH 0xb492f0 */
        uint32_t v_ = 0xb492f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbda5 PUSH 0xa3a1f4 */
        uint32_t v_ = 0xa3a1f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb492e0u;  /* 009cbdaa MOV ECX,0xb492e0 */
    {   /* 009cbdaf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbdb4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbdafu; recomp_jump(c, 0x9cbdb4u); return;
}
__attribute__((noinline)) void fn_009cbdb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbdb4 RET */
}
__attribute__((noinline)) void fn_009cbdc0(X86 *RECOMP_CTX c) {
    {   /* 009cbdc0 PUSH 0xb48c80 */
        uint32_t v_ = 0xb48c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbdc5 PUSH 0xa3ed2c */
        uint32_t v_ = 0xa3ed2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb492f0u;  /* 009cbdca MOV ECX,0xb492f0 */
    {   /* 009cbdcf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbdd4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbdcfu; recomp_jump(c, 0x9cbdd4u); return;
}
__attribute__((noinline)) void fn_009cbdd4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbdd4 RET */
}
__attribute__((noinline)) void fn_009cbde0(X86 *RECOMP_CTX c) {
    {   /* 009cbde0 PUSH 0xb49800 */
        uint32_t v_ = 0xb49800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbde5 PUSH 0xa39ff4 */
        uint32_t v_ = 0xa39ff4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb492fcu;  /* 009cbdea MOV ECX,0xb492fc */
    {   /* 009cbdef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbdf4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbdefu; recomp_jump(c, 0x9cbdf4u); return;
}
__attribute__((noinline)) void fn_009cbdf4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbdf4 RET */
}
__attribute__((noinline)) void fn_009cbe00(X86 *RECOMP_CTX c) {
    {   /* 009cbe00 PUSH 0xb48388 */
        uint32_t v_ = 0xb48388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbe05 PUSH 0xa3ef44 */
        uint32_t v_ = 0xa3ef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49304u;  /* 009cbe0a MOV ECX,0xb49304 */
    {   /* 009cbe0f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbe14u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbe0fu; recomp_jump(c, 0x9cbe14u); return;
}
__attribute__((noinline)) void fn_009cbe14(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbe14 RET */
}
__attribute__((noinline)) void fn_009cbe20(X86 *RECOMP_CTX c) {
    {   /* 009cbe20 PUSH 0xb4d08c */
        uint32_t v_ = 0xb4d08cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbe25 PUSH 0xa3efb0 */
        uint32_t v_ = 0xa3efb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4930cu;  /* 009cbe2a MOV ECX,0xb4930c */
    {   /* 009cbe2f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbe34u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbe2fu; recomp_jump(c, 0x9cbe34u); return;
}
__attribute__((noinline)) void fn_009cbe34(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbe34 RET */
}
__attribute__((noinline)) void fn_009cbe40(X86 *RECOMP_CTX c) {
    {   /* 009cbe40 PUSH 0x9e9240 */
        uint32_t v_ = 0x9e9240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbe45 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbe4au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9cbe45u; recomp_jump(c, 0x9cbe4au); return;
}
__attribute__((noinline)) void fn_009cbe4a(X86 *RECOMP_CTX c) {
    {   /* 009cbe4a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbe4b RET */
}
__attribute__((noinline)) void fn_009cbe50(X86 *RECOMP_CTX c) {
    {   /* 009cbe50 PUSH 0xb49cb4 */
        uint32_t v_ = 0xb49cb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbe55 PUSH 0xa3f0c4 */
        uint32_t v_ = 0xa3f0c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49324u;  /* 009cbe5a MOV ECX,0xb49324 */
    {   /* 009cbe5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbe64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbe5fu; recomp_jump(c, 0x9cbe64u); return;
}
__attribute__((noinline)) void fn_009cbe64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbe64 RET */
}
__attribute__((noinline)) void fn_009cbe70(X86 *RECOMP_CTX c) {
    {   /* 009cbe70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbe75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cbe70u; recomp_jump(c, 0x9cbe75u); return;
}
__attribute__((noinline)) void fn_009cbe75(X86 *RECOMP_CTX c) {
    wr32(0xb49354u, (uint32_t)(c->r[0]));  /* 009cbe75 MOV dword ptr [0xb49354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbe7a RET */
}
__attribute__((noinline)) void fn_009cbe80(X86 *RECOMP_CTX c) {
    {   /* 009cbe80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbe85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cbe80u; recomp_jump(c, 0x9cbe85u); return;
}
__attribute__((noinline)) void fn_009cbe85(X86 *RECOMP_CTX c) {
    wr32(0xb49338u, (uint32_t)(c->r[0]));  /* 009cbe85 MOV dword ptr [0xb49338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbe8a RET */
}
__attribute__((noinline)) void fn_009cbe90(X86 *RECOMP_CTX c) {
    {   /* 009cbe90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbe95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cbe90u; recomp_jump(c, 0x9cbe95u); return;
}
__attribute__((noinline)) void fn_009cbe95(X86 *RECOMP_CTX c) {
    wr32(0xb49350u, (uint32_t)(c->r[0]));  /* 009cbe95 MOV dword ptr [0xb49350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbe9a RET */
}
__attribute__((noinline)) void fn_009cbea0(X86 *RECOMP_CTX c) {
    {   /* 009cbea0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbea5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cbea0u; recomp_jump(c, 0x9cbea5u); return;
}
__attribute__((noinline)) void fn_009cbea5(X86 *RECOMP_CTX c) {
    wr32(0xb49378u, (uint32_t)(c->r[0]));  /* 009cbea5 MOV dword ptr [0xb49378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbeaa RET */
}
__attribute__((noinline)) void fn_009cbeb0(X86 *RECOMP_CTX c) {
    {   /* 009cbeb0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbeb5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cbeb0u; recomp_jump(c, 0x9cbeb5u); return;
}
__attribute__((noinline)) void fn_009cbeb5(X86 *RECOMP_CTX c) {
    wr32(0xb4935cu, (uint32_t)(c->r[0]));  /* 009cbeb5 MOV dword ptr [0xb4935c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbeba RET */
}
__attribute__((noinline)) void fn_009cbec0(X86 *RECOMP_CTX c) {
    {   /* 009cbec0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbec5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cbec0u; recomp_jump(c, 0x9cbec5u); return;
}
__attribute__((noinline)) void fn_009cbec5(X86 *RECOMP_CTX c) {
    wr32(0xb49334u, (uint32_t)(c->r[0]));  /* 009cbec5 MOV dword ptr [0xb49334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbeca RET */
}
__attribute__((noinline)) void fn_009cbed0(X86 *RECOMP_CTX c) {
    {   /* 009cbed0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbed5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cbed0u; recomp_jump(c, 0x9cbed5u); return;
}
__attribute__((noinline)) void fn_009cbed5(X86 *RECOMP_CTX c) {
    wr32(0xb49384u, (uint32_t)(c->r[0]));  /* 009cbed5 MOV dword ptr [0xb49384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbeda RET */
}
__attribute__((noinline)) void fn_009cbee0(X86 *RECOMP_CTX c) {
    {   /* 009cbee0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbee5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cbee0u; recomp_jump(c, 0x9cbee5u); return;
}
__attribute__((noinline)) void fn_009cbee5(X86 *RECOMP_CTX c) {
    wr32(0xb49340u, (uint32_t)(c->r[0]));  /* 009cbee5 MOV dword ptr [0xb49340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbeea RET */
}
__attribute__((noinline)) void fn_009cbef0(X86 *RECOMP_CTX c) {
    {   /* 009cbef0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbef5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cbef0u; recomp_jump(c, 0x9cbef5u); return;
}
__attribute__((noinline)) void fn_009cbef5(X86 *RECOMP_CTX c) {
    wr32(0xb49348u, (uint32_t)(c->r[0]));  /* 009cbef5 MOV dword ptr [0xb49348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbefa RET */
}
__attribute__((noinline)) void fn_009cbf00(X86 *RECOMP_CTX c) {
    {   /* 009cbf00 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf05u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cbf00u; recomp_jump(c, 0x9cbf05u); return;
}
__attribute__((noinline)) void fn_009cbf05(X86 *RECOMP_CTX c) {
    wr32(0xb49388u, (uint32_t)(c->r[0]));  /* 009cbf05 MOV dword ptr [0xb49388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf0a RET */
}
__attribute__((noinline)) void fn_009cbf10(X86 *RECOMP_CTX c) {
    {   /* 009cbf10 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf15u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cbf10u; recomp_jump(c, 0x9cbf15u); return;
}
__attribute__((noinline)) void fn_009cbf15(X86 *RECOMP_CTX c) {
    wr32(0xb49370u, (uint32_t)(c->r[0]));  /* 009cbf15 MOV dword ptr [0xb49370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf1a RET */
}
__attribute__((noinline)) void fn_009cbf20(X86 *RECOMP_CTX c) {
    {   /* 009cbf20 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf25u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cbf20u; recomp_jump(c, 0x9cbf25u); return;
}
__attribute__((noinline)) void fn_009cbf25(X86 *RECOMP_CTX c) {
    wr32(0xb49344u, (uint32_t)(c->r[0]));  /* 009cbf25 MOV dword ptr [0xb49344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf2a RET */
}
__attribute__((noinline)) void fn_009cbf30(X86 *RECOMP_CTX c) {
    {   /* 009cbf30 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf35u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cbf30u; recomp_jump(c, 0x9cbf35u); return;
}
__attribute__((noinline)) void fn_009cbf35(X86 *RECOMP_CTX c) {
    wr32(0xb49380u, (uint32_t)(c->r[0]));  /* 009cbf35 MOV dword ptr [0xb49380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf3a RET */
}
__attribute__((noinline)) void fn_009cbf40(X86 *RECOMP_CTX c) {
    {   /* 009cbf40 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf45u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cbf40u; recomp_jump(c, 0x9cbf45u); return;
}
__attribute__((noinline)) void fn_009cbf45(X86 *RECOMP_CTX c) {
    wr32(0xb4933cu, (uint32_t)(c->r[0]));  /* 009cbf45 MOV dword ptr [0xb4933c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf4a RET */
}
__attribute__((noinline)) void fn_009cbf50(X86 *RECOMP_CTX c) {
    {   /* 009cbf50 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf55u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cbf50u; recomp_jump(c, 0x9cbf55u); return;
}
__attribute__((noinline)) void fn_009cbf55(X86 *RECOMP_CTX c) {
    wr32(0xb49358u, (uint32_t)(c->r[0]));  /* 009cbf55 MOV dword ptr [0xb49358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf5a RET */
}
__attribute__((noinline)) void fn_009cbf60(X86 *RECOMP_CTX c) {
    {   /* 009cbf60 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf65u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cbf60u; recomp_jump(c, 0x9cbf65u); return;
}
__attribute__((noinline)) void fn_009cbf65(X86 *RECOMP_CTX c) {
    wr32(0xb49368u, (uint32_t)(c->r[0]));  /* 009cbf65 MOV dword ptr [0xb49368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf6a RET */
}
__attribute__((noinline)) void fn_009cbf70(X86 *RECOMP_CTX c) {
    {   /* 009cbf70 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf75u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cbf70u; recomp_jump(c, 0x9cbf75u); return;
}
__attribute__((noinline)) void fn_009cbf75(X86 *RECOMP_CTX c) {
    wr32(0xb49364u, (uint32_t)(c->r[0]));  /* 009cbf75 MOV dword ptr [0xb49364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf7a RET */
}
__attribute__((noinline)) void fn_009cbf80(X86 *RECOMP_CTX c) {
    {   /* 009cbf80 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf85u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cbf80u; recomp_jump(c, 0x9cbf85u); return;
}
__attribute__((noinline)) void fn_009cbf85(X86 *RECOMP_CTX c) {
    wr32(0xb4936cu, (uint32_t)(c->r[0]));  /* 009cbf85 MOV dword ptr [0xb4936c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf8a RET */
}
__attribute__((noinline)) void fn_009cbf90(X86 *RECOMP_CTX c) {
    {   /* 009cbf90 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbf95u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cbf90u; recomp_jump(c, 0x9cbf95u); return;
}
__attribute__((noinline)) void fn_009cbf95(X86 *RECOMP_CTX c) {
    wr32(0xb49360u, (uint32_t)(c->r[0]));  /* 009cbf95 MOV dword ptr [0xb49360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbf9a RET */
}
__attribute__((noinline)) void fn_009cbfa0(X86 *RECOMP_CTX c) {
    {   /* 009cbfa0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbfa5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cbfa0u; recomp_jump(c, 0x9cbfa5u); return;
}
__attribute__((noinline)) void fn_009cbfa5(X86 *RECOMP_CTX c) {
    wr32(0xb4934cu, (uint32_t)(c->r[0]));  /* 009cbfa5 MOV dword ptr [0xb4934c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbfaa RET */
}
__attribute__((noinline)) void fn_009cbfb0(X86 *RECOMP_CTX c) {
    {   /* 009cbfb0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbfb5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cbfb0u; recomp_jump(c, 0x9cbfb5u); return;
}
__attribute__((noinline)) void fn_009cbfb5(X86 *RECOMP_CTX c) {
    wr32(0xb49374u, (uint32_t)(c->r[0]));  /* 009cbfb5 MOV dword ptr [0xb49374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbfba RET */
}
__attribute__((noinline)) void fn_009cbfc0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4937cu;  /* 009cbfc0 MOV ECX,0xb4937c */
    c->eip = 0x9cbfc5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cbfc5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cbfd0(X86 *RECOMP_CTX c) {
    {   /* 009cbfd0 PUSH 0xb4d0bc */
        uint32_t v_ = 0xb4d0bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbfd5 PUSH 0xa39810 */
        uint32_t v_ = 0xa39810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4932cu;  /* 009cbfda MOV ECX,0xb4932c */
    {   /* 009cbfdf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cbfe4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbfdfu; recomp_jump(c, 0x9cbfe4u); return;
}
__attribute__((noinline)) void fn_009cbfe4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cbfe4 RET */
}
__attribute__((noinline)) void fn_009cbff0(X86 *RECOMP_CTX c) {
    {   /* 009cbff0 PUSH 0xae8034 */
        uint32_t v_ = 0xae8034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cbff5 PUSH 0xa3f238 */
        uint32_t v_ = 0xa3f238u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4938cu;  /* 009cbffa MOV ECX,0xb4938c */
    {   /* 009cbfff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc004u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cbfffu; recomp_jump(c, 0x9cc004u); return;
}
__attribute__((noinline)) void fn_009cc004(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc004 RET */
}
__attribute__((noinline)) void fn_009cc010(X86 *RECOMP_CTX c) {
    {   /* 009cc010 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc015 PUSH 0xa3f29c */
        uint32_t v_ = 0xa3f29cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49394u;  /* 009cc01a MOV ECX,0xb49394 */
    {   /* 009cc01f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc024u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc01fu; recomp_jump(c, 0x9cc024u); return;
}
__attribute__((noinline)) void fn_009cc024(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc024 RET */
}
__attribute__((noinline)) void fn_009cc030(X86 *RECOMP_CTX c) {
    {   /* 009cc030 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc035 PUSH 0xa3f2b4 */
        uint32_t v_ = 0xa3f2b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4939cu;  /* 009cc03a MOV ECX,0xb4939c */
    {   /* 009cc03f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc044u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc03fu; recomp_jump(c, 0x9cc044u); return;
}
__attribute__((noinline)) void fn_009cc044(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc044 RET */
}
__attribute__((noinline)) void fn_009cc050(X86 *RECOMP_CTX c) {
    {   /* 009cc050 CALL 0x7400d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc055u);
        recomp_call(c, 0x7400d0u);
    }
    c->eip = 0x9cc050u; recomp_jump(c, 0x9cc055u); return;
}
__attribute__((noinline)) void fn_009cc055(X86 *RECOMP_CTX c) {
    wr32(0xb493a4u, (uint32_t)(0xa3f338u));  /* 009cc055 MOV dword ptr [0xb493a4],0xa3f338 */
    wr32(0xb493a8u, (uint32_t)(0x7400b0u));  /* 009cc05f MOV dword ptr [0xb493a8],0x7400b0 */
    wr32(0xb493acu, (uint32_t)(c->r[0]));  /* 009cc069 MOV dword ptr [0xb493ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc06e RET */
}
__attribute__((noinline)) void fn_009cc070(X86 *RECOMP_CTX c) {
    {   /* 009cc070 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc075 PUSH 0xa3f3e4 */
        uint32_t v_ = 0xa3f3e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb493b0u;  /* 009cc07a MOV ECX,0xb493b0 */
    {   /* 009cc07f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc084u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc07fu; recomp_jump(c, 0x9cc084u); return;
}
__attribute__((noinline)) void fn_009cc084(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc084 RET */
}
__attribute__((noinline)) void fn_009cc090(X86 *RECOMP_CTX c) {
    {   /* 009cc090 PUSH 0xb493c0 */
        uint32_t v_ = 0xb493c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc095 PUSH 0xa3f494 */
        uint32_t v_ = 0xa3f494u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb493b8u;  /* 009cc09a MOV ECX,0xb493b8 */
    {   /* 009cc09f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc0a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc09fu; recomp_jump(c, 0x9cc0a4u); return;
}
__attribute__((noinline)) void fn_009cc0a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc0a4 RET */
}
__attribute__((noinline)) void fn_009cc0b0(X86 *RECOMP_CTX c) {
    {   /* 009cc0b0 PUSH 0xb48380 */
        uint32_t v_ = 0xb48380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc0b5 PUSH 0xa3f564 */
        uint32_t v_ = 0xa3f564u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb493c0u;  /* 009cc0ba MOV ECX,0xb493c0 */
    {   /* 009cc0bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc0c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc0bfu; recomp_jump(c, 0x9cc0c4u); return;
}
__attribute__((noinline)) void fn_009cc0c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc0c4 RET */
}
__attribute__((noinline)) void fn_009cc0d0(X86 *RECOMP_CTX c) {
    {   /* 009cc0d0 PUSH 0xb493d4 */
        uint32_t v_ = 0xb493d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc0d5 PUSH 0xa3f61c */
        uint32_t v_ = 0xa3f61cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb493ccu;  /* 009cc0da MOV ECX,0xb493cc */
    {   /* 009cc0df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc0e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc0dfu; recomp_jump(c, 0x9cc0e4u); return;
}
__attribute__((noinline)) void fn_009cc0e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc0e4 RET */
}
__attribute__((noinline)) void fn_009cc0f0(X86 *RECOMP_CTX c) {
    {   /* 009cc0f0 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc0f5 PUSH 0xa3f6e4 */
        uint32_t v_ = 0xa3f6e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb493d4u;  /* 009cc0fa MOV ECX,0xb493d4 */
    {   /* 009cc0ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc104u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc0ffu; recomp_jump(c, 0x9cc104u); return;
}
__attribute__((noinline)) void fn_009cc104(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc104 RET */
}
__attribute__((noinline)) void fn_009cc110(X86 *RECOMP_CTX c) {
    {   /* 009cc110 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc115u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cc110u; recomp_jump(c, 0x9cc115u); return;
}
__attribute__((noinline)) void fn_009cc115(X86 *RECOMP_CTX c) {
    wr32(0xb493fcu, (uint32_t)(c->r[0]));  /* 009cc115 MOV dword ptr [0xb493fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc11a RET */
}
__attribute__((noinline)) void fn_009cc120(X86 *RECOMP_CTX c) {
    {   /* 009cc120 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc125u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cc120u; recomp_jump(c, 0x9cc125u); return;
}
__attribute__((noinline)) void fn_009cc125(X86 *RECOMP_CTX c) {
    wr32(0xb493e0u, (uint32_t)(c->r[0]));  /* 009cc125 MOV dword ptr [0xb493e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc12a RET */
}
__attribute__((noinline)) void fn_009cc130(X86 *RECOMP_CTX c) {
    {   /* 009cc130 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc135u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cc130u; recomp_jump(c, 0x9cc135u); return;
}
__attribute__((noinline)) void fn_009cc135(X86 *RECOMP_CTX c) {
    wr32(0xb493f8u, (uint32_t)(c->r[0]));  /* 009cc135 MOV dword ptr [0xb493f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc13a RET */
}
__attribute__((noinline)) void fn_009cc140(X86 *RECOMP_CTX c) {
    {   /* 009cc140 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc145u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cc140u; recomp_jump(c, 0x9cc145u); return;
}
__attribute__((noinline)) void fn_009cc145(X86 *RECOMP_CTX c) {
    wr32(0xb49420u, (uint32_t)(c->r[0]));  /* 009cc145 MOV dword ptr [0xb49420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc14a RET */
}
__attribute__((noinline)) void fn_009cc150(X86 *RECOMP_CTX c) {
    {   /* 009cc150 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc155u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cc150u; recomp_jump(c, 0x9cc155u); return;
}
__attribute__((noinline)) void fn_009cc155(X86 *RECOMP_CTX c) {
    wr32(0xb49404u, (uint32_t)(c->r[0]));  /* 009cc155 MOV dword ptr [0xb49404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc15a RET */
}
__attribute__((noinline)) void fn_009cc160(X86 *RECOMP_CTX c) {
    {   /* 009cc160 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc165u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cc160u; recomp_jump(c, 0x9cc165u); return;
}
__attribute__((noinline)) void fn_009cc165(X86 *RECOMP_CTX c) {
    wr32(0xb493dcu, (uint32_t)(c->r[0]));  /* 009cc165 MOV dword ptr [0xb493dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc16a RET */
}
__attribute__((noinline)) void fn_009cc170(X86 *RECOMP_CTX c) {
    {   /* 009cc170 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc175u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cc170u; recomp_jump(c, 0x9cc175u); return;
}
__attribute__((noinline)) void fn_009cc175(X86 *RECOMP_CTX c) {
    wr32(0xb49434u, (uint32_t)(c->r[0]));  /* 009cc175 MOV dword ptr [0xb49434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc17a RET */
}
__attribute__((noinline)) void fn_009cc180(X86 *RECOMP_CTX c) {
    {   /* 009cc180 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc185u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cc180u; recomp_jump(c, 0x9cc185u); return;
}
__attribute__((noinline)) void fn_009cc185(X86 *RECOMP_CTX c) {
    wr32(0xb493e8u, (uint32_t)(c->r[0]));  /* 009cc185 MOV dword ptr [0xb493e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc18a RET */
}
__attribute__((noinline)) void fn_009cc190(X86 *RECOMP_CTX c) {
    {   /* 009cc190 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc195u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cc190u; recomp_jump(c, 0x9cc195u); return;
}
__attribute__((noinline)) void fn_009cc195(X86 *RECOMP_CTX c) {
    wr32(0xb493f0u, (uint32_t)(c->r[0]));  /* 009cc195 MOV dword ptr [0xb493f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc19a RET */
}
__attribute__((noinline)) void fn_009cc1a0(X86 *RECOMP_CTX c) {
    {   /* 009cc1a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc1a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cc1a0u; recomp_jump(c, 0x9cc1a5u); return;
}
__attribute__((noinline)) void fn_009cc1a5(X86 *RECOMP_CTX c) {
    wr32(0xb49438u, (uint32_t)(c->r[0]));  /* 009cc1a5 MOV dword ptr [0xb49438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc1aa RET */
}
__attribute__((noinline)) void fn_009cc1b0(X86 *RECOMP_CTX c) {
    {   /* 009cc1b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc1b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cc1b0u; recomp_jump(c, 0x9cc1b5u); return;
}
__attribute__((noinline)) void fn_009cc1b5(X86 *RECOMP_CTX c) {
    wr32(0xb49418u, (uint32_t)(c->r[0]));  /* 009cc1b5 MOV dword ptr [0xb49418],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc1ba RET */
}
__attribute__((noinline)) void fn_009cc1c0(X86 *RECOMP_CTX c) {
    {   /* 009cc1c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc1c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cc1c0u; recomp_jump(c, 0x9cc1c5u); return;
}
__attribute__((noinline)) void fn_009cc1c5(X86 *RECOMP_CTX c) {
    wr32(0xb493ecu, (uint32_t)(c->r[0]));  /* 009cc1c5 MOV dword ptr [0xb493ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc1ca RET */
}
__attribute__((noinline)) void fn_009cc1d0(X86 *RECOMP_CTX c) {
    {   /* 009cc1d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc1d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cc1d0u; recomp_jump(c, 0x9cc1d5u); return;
}
__attribute__((noinline)) void fn_009cc1d5(X86 *RECOMP_CTX c) {
    wr32(0xb49430u, (uint32_t)(c->r[0]));  /* 009cc1d5 MOV dword ptr [0xb49430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc1da RET */
}
__attribute__((noinline)) void fn_009cc1e0(X86 *RECOMP_CTX c) {
    {   /* 009cc1e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc1e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cc1e0u; recomp_jump(c, 0x9cc1e5u); return;
}
__attribute__((noinline)) void fn_009cc1e5(X86 *RECOMP_CTX c) {
    wr32(0xb493e4u, (uint32_t)(c->r[0]));  /* 009cc1e5 MOV dword ptr [0xb493e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc1ea RET */
}
__attribute__((noinline)) void fn_009cc1f0(X86 *RECOMP_CTX c) {
    {   /* 009cc1f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc1f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cc1f0u; recomp_jump(c, 0x9cc1f5u); return;
}
__attribute__((noinline)) void fn_009cc1f5(X86 *RECOMP_CTX c) {
    wr32(0xb49400u, (uint32_t)(c->r[0]));  /* 009cc1f5 MOV dword ptr [0xb49400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc1fa RET */
}
__attribute__((noinline)) void fn_009cc200(X86 *RECOMP_CTX c) {
    {   /* 009cc200 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc205u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cc200u; recomp_jump(c, 0x9cc205u); return;
}
__attribute__((noinline)) void fn_009cc205(X86 *RECOMP_CTX c) {
    wr32(0xb49410u, (uint32_t)(c->r[0]));  /* 009cc205 MOV dword ptr [0xb49410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc20a RET */
}
__attribute__((noinline)) void fn_009cc210(X86 *RECOMP_CTX c) {
    {   /* 009cc210 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc215u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cc210u; recomp_jump(c, 0x9cc215u); return;
}
__attribute__((noinline)) void fn_009cc215(X86 *RECOMP_CTX c) {
    wr32(0xb4940cu, (uint32_t)(c->r[0]));  /* 009cc215 MOV dword ptr [0xb4940c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc21a RET */
}
__attribute__((noinline)) void fn_009cc220(X86 *RECOMP_CTX c) {
    {   /* 009cc220 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc225u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cc220u; recomp_jump(c, 0x9cc225u); return;
}
__attribute__((noinline)) void fn_009cc225(X86 *RECOMP_CTX c) {
    wr32(0xb49414u, (uint32_t)(c->r[0]));  /* 009cc225 MOV dword ptr [0xb49414],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc22a RET */
}
__attribute__((noinline)) void fn_009cc230(X86 *RECOMP_CTX c) {
    {   /* 009cc230 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc235u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cc230u; recomp_jump(c, 0x9cc235u); return;
}
__attribute__((noinline)) void fn_009cc235(X86 *RECOMP_CTX c) {
    wr32(0xb49408u, (uint32_t)(c->r[0]));  /* 009cc235 MOV dword ptr [0xb49408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc23a RET */
}
__attribute__((noinline)) void fn_009cc240(X86 *RECOMP_CTX c) {
    {   /* 009cc240 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc245u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cc240u; recomp_jump(c, 0x9cc245u); return;
}
__attribute__((noinline)) void fn_009cc245(X86 *RECOMP_CTX c) {
    wr32(0xb493f4u, (uint32_t)(c->r[0]));  /* 009cc245 MOV dword ptr [0xb493f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc24a RET */
}
__attribute__((noinline)) void fn_009cc250(X86 *RECOMP_CTX c) {
    {   /* 009cc250 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc255u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cc250u; recomp_jump(c, 0x9cc255u); return;
}
__attribute__((noinline)) void fn_009cc255(X86 *RECOMP_CTX c) {
    wr32(0xb4941cu, (uint32_t)(c->r[0]));  /* 009cc255 MOV dword ptr [0xb4941c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc25a RET */
}
__attribute__((noinline)) void fn_009cc260(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49424u;  /* 009cc260 MOV ECX,0xb49424 */
    c->eip = 0x9cc265u; recomp_jump(c, 0x6f0c20u); return;  /* 009cc265 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cc270(X86 *RECOMP_CTX c) {
    {   /* 009cc270 PUSH 0xb4d0bc */
        uint32_t v_ = 0xb4d0bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc275 PUSH 0xa39ac8 */
        uint32_t v_ = 0xa39ac8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49428u;  /* 009cc27a MOV ECX,0xb49428 */
    {   /* 009cc27f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc284u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc27fu; recomp_jump(c, 0x9cc284u); return;
}
__attribute__((noinline)) void fn_009cc284(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc284 RET */
}
__attribute__((noinline)) void fn_009cc290(X86 *RECOMP_CTX c) {
    {   /* 009cc290 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc295 PUSH 0xa3b430 */
        uint32_t v_ = 0xa3b430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49450u;  /* 009cc29a MOV ECX,0xb49450 */
    {   /* 009cc29f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc2a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc29fu; recomp_jump(c, 0x9cc2a4u); return;
}
__attribute__((noinline)) void fn_009cc2a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc2a4 RET */
}
__attribute__((noinline)) void fn_009cc2b0(X86 *RECOMP_CTX c) {
    {   /* 009cc2b0 PUSH 0xb49304 */
        uint32_t v_ = 0xb49304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc2b5 PUSH 0xa3f854 */
        uint32_t v_ = 0xa3f854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49458u;  /* 009cc2ba MOV ECX,0xb49458 */
    {   /* 009cc2bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc2c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc2bfu; recomp_jump(c, 0x9cc2c4u); return;
}
__attribute__((noinline)) void fn_009cc2c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc2c4 RET */
}
__attribute__((noinline)) void fn_009cc2d0(X86 *RECOMP_CTX c) {
    {   /* 009cc2d0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc2d5 PUSH 0xa3fcc0 */
        uint32_t v_ = 0xa3fcc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49470u;  /* 009cc2da MOV ECX,0xb49470 */
    {   /* 009cc2df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc2e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc2dfu; recomp_jump(c, 0x9cc2e4u); return;
}
__attribute__((noinline)) void fn_009cc2e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc2e4 RET */
}
__attribute__((noinline)) void fn_009cc2f0(X86 *RECOMP_CTX c) {
    {   /* 009cc2f0 PUSH 0xb49470 */
        uint32_t v_ = 0xb49470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc2f5 PUSH 0xa3fd08 */
        uint32_t v_ = 0xa3fd08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49478u;  /* 009cc2fa MOV ECX,0xb49478 */
    {   /* 009cc2ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc304u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc2ffu; recomp_jump(c, 0x9cc304u); return;
}
__attribute__((noinline)) void fn_009cc304(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc304 RET */
}
__attribute__((noinline)) void fn_009cc310(X86 *RECOMP_CTX c) {
    {   /* 009cc310 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc315 PUSH 0xa3fd34 */
        uint32_t v_ = 0xa3fd34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49480u;  /* 009cc31a MOV ECX,0xb49480 */
    {   /* 009cc31f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc324u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc31fu; recomp_jump(c, 0x9cc324u); return;
}
__attribute__((noinline)) void fn_009cc324(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc324 RET */
}
__attribute__((noinline)) void fn_009cc330(X86 *RECOMP_CTX c) {
    {   /* 009cc330 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc335 PUSH 0xa3fe64 */
        uint32_t v_ = 0xa3fe64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49504u;  /* 009cc33a MOV ECX,0xb49504 */
    {   /* 009cc33f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc344u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc33fu; recomp_jump(c, 0x9cc344u); return;
}
__attribute__((noinline)) void fn_009cc344(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc344 RET */
}
__attribute__((noinline)) void fn_009cc350(X86 *RECOMP_CTX c) {
    {   /* 009cc350 PUSH 0xb49580 */
        uint32_t v_ = 0xb49580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc355 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9cc35bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9cc355u; recomp_jump(c, 0x9cc35bu); return;
}
__attribute__((noinline)) void fn_009cc35b(X86 *RECOMP_CTX c) {
    {   /* 009cc35b PUSH 0x9e9270 */
        uint32_t v_ = 0x9e9270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc360 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc365u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9cc360u; recomp_jump(c, 0x9cc365u); return;
}
__attribute__((noinline)) void fn_009cc365(X86 *RECOMP_CTX c) {
    {   /* 009cc365 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc366 RET */
}
__attribute__((noinline)) void fn_009cc370(X86 *RECOMP_CTX c) {
    {   /* 009cc370 PUSH 0xb480c0 */
        uint32_t v_ = 0xb480c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc375 PUSH 0xa3ff58 */
        uint32_t v_ = 0xa3ff58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49600u;  /* 009cc37a MOV ECX,0xb49600 */
    {   /* 009cc37f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc384u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc37fu; recomp_jump(c, 0x9cc384u); return;
}
__attribute__((noinline)) void fn_009cc384(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc384 RET */
}
__attribute__((noinline)) void fn_009cc390(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009cc390 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad0f84u, (uint32_t)(c->r[0]));  /* 009cc395 MOV dword ptr [0xad0f84],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad0f80u));  /* 009cc39a MOV dword ptr [0xb4d0fc],0xad0f80 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc3a4 RET */
}
__attribute__((noinline)) void fn_009cc3b0(X86 *RECOMP_CTX c) {
    {   /* 009cc3b0 PUSH 0xae7db4 */
        uint32_t v_ = 0xae7db4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc3b5 PUSH 0xa40238 */
        uint32_t v_ = 0xa40238u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49790u;  /* 009cc3ba MOV ECX,0xb49790 */
    {   /* 009cc3bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc3c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc3bfu; recomp_jump(c, 0x9cc3c4u); return;
}
__attribute__((noinline)) void fn_009cc3c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc3c4 RET */
}
__attribute__((noinline)) void fn_009cc3d0(X86 *RECOMP_CTX c) {
    {   /* 009cc3d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009cc3d1 MOV EBP,ESP */
    {   /* 009cc3d3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009cc3d6 SUB ESP,0xc0 */
        uint32_t a_ = c->r[4], b_ = 0xc0u;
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
    c->r[0] = rd32(0xad3404u);  /* 009cc3dc MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 009cc3e1 MOV dword ptr [ESP + 0xbc],EAX */
    c->r[0] = 0xa40690u;  /* 009cc3e8 MOV EAX,0xa40690 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009cc3ed MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009cc3f1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009cc3f5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009cc3f9 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009cc3fd SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009cc400 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009cc403 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 009cc407 MOV ECX,dword ptr [ESP + 0xbc] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009cc40e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009cc412 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad0fa8u, (uint32_t)(c->r[2]));  /* 009cc416 MOV dword ptr [0xad0fa8],EDX */
    {   /* 009cc41c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc421u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9cc41cu; recomp_jump(c, 0x9cc421u); return;
}
__attribute__((noinline)) void fn_009cc421(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009cc421 MOV ESP,EBP */
    {   /* 009cc423 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc424 RET */
}
__attribute__((noinline)) void fn_009cc430(X86 *RECOMP_CTX c) {
    {   /* 009cc430 CALL 0x751bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc435u);
        recomp_call(c, 0x751bb0u);
    }
    c->eip = 0x9cc430u; recomp_jump(c, 0x9cc435u); return;
}
__attribute__((noinline)) void fn_009cc435(X86 *RECOMP_CTX c) {
    wr32(0xb49798u, (uint32_t)(0xa3e0a4u));  /* 009cc435 MOV dword ptr [0xb49798],0xa3e0a4 */
    wr32(0xb4979cu, (uint32_t)(0x751b90u));  /* 009cc43f MOV dword ptr [0xb4979c],0x751b90 */
    wr32(0xb497a0u, (uint32_t)(c->r[0]));  /* 009cc449 MOV dword ptr [0xb497a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc44e RET */
}
__attribute__((noinline)) void fn_009cc450(X86 *RECOMP_CTX c) {
    {   /* 009cc450 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc455 PUSH 0xa3b47c */
        uint32_t v_ = 0xa3b47cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb497a4u;  /* 009cc45a MOV ECX,0xb497a4 */
    {   /* 009cc45f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc464u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc45fu; recomp_jump(c, 0x9cc464u); return;
}
__attribute__((noinline)) void fn_009cc464(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc464 RET */
}
__attribute__((noinline)) void fn_009cc470(X86 *RECOMP_CTX c) {
    {   /* 009cc470 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc475 PUSH 0xa3a004 */
        uint32_t v_ = 0xa3a004u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb497acu;  /* 009cc47a MOV ECX,0xb497ac */
    {   /* 009cc47f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc484u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc47fu; recomp_jump(c, 0x9cc484u); return;
}
__attribute__((noinline)) void fn_009cc484(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc484 RET */
}
__attribute__((noinline)) void fn_009cc490(X86 *RECOMP_CTX c) {
    {   /* 009cc490 PUSH 0xb492f0 */
        uint32_t v_ = 0xb492f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc495 PUSH 0xa40a20 */
        uint32_t v_ = 0xa40a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb497b8u;  /* 009cc49a MOV ECX,0xb497b8 */
    {   /* 009cc49f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc4a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc49fu; recomp_jump(c, 0x9cc4a4u); return;
}
__attribute__((noinline)) void fn_009cc4a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc4a4 RET */
}
__attribute__((noinline)) void fn_009cc4b0(X86 *RECOMP_CTX c) {
    {   /* 009cc4b0 PUSH 0xb497b8 */
        uint32_t v_ = 0xb497b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc4b5 PUSH 0xa40a44 */
        uint32_t v_ = 0xa40a44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb497c4u;  /* 009cc4ba MOV ECX,0xb497c4 */
    {   /* 009cc4bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc4c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc4bfu; recomp_jump(c, 0x9cc4c4u); return;
}
__attribute__((noinline)) void fn_009cc4c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc4c4 RET */
}
__attribute__((noinline)) void fn_009cc4d0(X86 *RECOMP_CTX c) {
    {   /* 009cc4d0 PUSH 0xb48ddc */
        uint32_t v_ = 0xb48ddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc4d5 PUSH 0xa40a60 */
        uint32_t v_ = 0xa40a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb497d0u;  /* 009cc4da MOV ECX,0xb497d0 */
    {   /* 009cc4df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc4e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc4dfu; recomp_jump(c, 0x9cc4e4u); return;
}
__attribute__((noinline)) void fn_009cc4e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc4e4 RET */
}
__attribute__((noinline)) void fn_009cc4f0(X86 *RECOMP_CTX c) {
    {   /* 009cc4f0 PUSH 0xb497d0 */
        uint32_t v_ = 0xb497d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc4f5 PUSH 0xa40a78 */
        uint32_t v_ = 0xa40a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb497dcu;  /* 009cc4fa MOV ECX,0xb497dc */
    {   /* 009cc4ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc504u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc4ffu; recomp_jump(c, 0x9cc504u); return;
}
__attribute__((noinline)) void fn_009cc504(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc504 RET */
}
__attribute__((noinline)) void fn_009cc510(X86 *RECOMP_CTX c) {
    {   /* 009cc510 PUSH 0xb497dc */
        uint32_t v_ = 0xb497dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc515 PUSH 0xa39fcc */
        uint32_t v_ = 0xa39fccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb497e8u;  /* 009cc51a MOV ECX,0xb497e8 */
    {   /* 009cc51f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc524u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc51fu; recomp_jump(c, 0x9cc524u); return;
}
__attribute__((noinline)) void fn_009cc524(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc524 RET */
}
__attribute__((noinline)) void fn_009cc530(X86 *RECOMP_CTX c) {
    {   /* 009cc530 PUSH 0xb497c4 */
        uint32_t v_ = 0xb497c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc535 PUSH 0xa3a230 */
        uint32_t v_ = 0xa3a230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb497f4u;  /* 009cc53a MOV ECX,0xb497f4 */
    {   /* 009cc53f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc544u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc53fu; recomp_jump(c, 0x9cc544u); return;
}
__attribute__((noinline)) void fn_009cc544(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc544 RET */
}
__attribute__((noinline)) void fn_009cc550(X86 *RECOMP_CTX c) {
    {   /* 009cc550 PUSH 0xb48ddc */
        uint32_t v_ = 0xb48ddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc555 PUSH 0xa40ac4 */
        uint32_t v_ = 0xa40ac4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49800u;  /* 009cc55a MOV ECX,0xb49800 */
    {   /* 009cc55f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc564u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc55fu; recomp_jump(c, 0x9cc564u); return;
}
__attribute__((noinline)) void fn_009cc564(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc564 RET */
}
__attribute__((noinline)) void fn_009cc570(X86 *RECOMP_CTX c) {
    {   /* 009cc570 PUSH 0xb492f0 */
        uint32_t v_ = 0xb492f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc575 PUSH 0xa40ad8 */
        uint32_t v_ = 0xa40ad8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4980cu;  /* 009cc57a MOV ECX,0xb4980c */
    {   /* 009cc57f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc584u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc57fu; recomp_jump(c, 0x9cc584u); return;
}
__attribute__((noinline)) void fn_009cc584(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc584 RET */
}
__attribute__((noinline)) void fn_009cc590(X86 *RECOMP_CTX c) {
    {   /* 009cc590 PUSH 0xb4980c */
        uint32_t v_ = 0xb4980cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc595 PUSH 0xa40b30 */
        uint32_t v_ = 0xa40b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49818u;  /* 009cc59a MOV ECX,0xb49818 */
    {   /* 009cc59f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc5a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc59fu; recomp_jump(c, 0x9cc5a4u); return;
}
__attribute__((noinline)) void fn_009cc5a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc5a4 RET */
}
__attribute__((noinline)) void fn_009cc5b0(X86 *RECOMP_CTX c) {
    {   /* 009cc5b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009cc5b1 MOV EBP,ESP */
    {   /* 009cc5b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009cc5b6 SUB ESP,0xb0 */
        uint32_t a_ = c->r[4], b_ = 0xb0u;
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
    c->r[0] = rd32(0xad3404u);  /* 009cc5bc MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[0]));  /* 009cc5c1 MOV dword ptr [ESP + 0xac],EAX */
    c->r[0] = 0xa40bb4u;  /* 009cc5c8 MOV EAX,0xa40bb4 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009cc5cd MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009cc5d1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009cc5d5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009cc5d9 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009cc5dd SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009cc5e0 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009cc5e3 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xacu));  /* 009cc5e7 MOV ECX,dword ptr [ESP + 0xac] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009cc5ee MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009cc5f2 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1328u, (uint32_t)(c->r[2]));  /* 009cc5f6 MOV dword ptr [0xad1328],EDX */
    {   /* 009cc5fc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc601u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9cc5fcu; recomp_jump(c, 0x9cc601u); return;
}
__attribute__((noinline)) void fn_009cc601(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009cc601 MOV ESP,EBP */
    {   /* 009cc603 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc604 RET */
}
__attribute__((noinline)) void fn_009cc610(X86 *RECOMP_CTX c) {
    {   /* 009cc610 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc615 PUSH 0xa3a174 */
        uint32_t v_ = 0xa3a174u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4983cu;  /* 009cc61a MOV ECX,0xb4983c */
    {   /* 009cc61f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc624u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc61fu; recomp_jump(c, 0x9cc624u); return;
}
__attribute__((noinline)) void fn_009cc624(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc624 RET */
}
__attribute__((noinline)) void fn_009cc630(X86 *RECOMP_CTX c) {
    {   /* 009cc630 PUSH 0xb497c4 */
        uint32_t v_ = 0xb497c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc635 PUSH 0xa3a1e4 */
        uint32_t v_ = 0xa3a1e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49848u;  /* 009cc63a MOV ECX,0xb49848 */
    {   /* 009cc63f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc644u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc63fu; recomp_jump(c, 0x9cc644u); return;
}
__attribute__((noinline)) void fn_009cc644(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc644 RET */
}
__attribute__((noinline)) void fn_009cc650(X86 *RECOMP_CTX c) {
    {   /* 009cc650 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc655u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cc650u; recomp_jump(c, 0x9cc655u); return;
}
__attribute__((noinline)) void fn_009cc655(X86 *RECOMP_CTX c) {
    wr32(0xb49870u, (uint32_t)(c->r[0]));  /* 009cc655 MOV dword ptr [0xb49870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc65a RET */
}
__attribute__((noinline)) void fn_009cc660(X86 *RECOMP_CTX c) {
    {   /* 009cc660 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc665u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cc660u; recomp_jump(c, 0x9cc665u); return;
}
__attribute__((noinline)) void fn_009cc665(X86 *RECOMP_CTX c) {
    wr32(0xb49854u, (uint32_t)(c->r[0]));  /* 009cc665 MOV dword ptr [0xb49854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc66a RET */
}
__attribute__((noinline)) void fn_009cc670(X86 *RECOMP_CTX c) {
    {   /* 009cc670 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc675u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cc670u; recomp_jump(c, 0x9cc675u); return;
}
__attribute__((noinline)) void fn_009cc675(X86 *RECOMP_CTX c) {
    wr32(0xb4986cu, (uint32_t)(c->r[0]));  /* 009cc675 MOV dword ptr [0xb4986c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc67a RET */
}
__attribute__((noinline)) void fn_009cc680(X86 *RECOMP_CTX c) {
    {   /* 009cc680 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc685u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cc680u; recomp_jump(c, 0x9cc685u); return;
}
__attribute__((noinline)) void fn_009cc685(X86 *RECOMP_CTX c) {
    wr32(0xb4989cu, (uint32_t)(c->r[0]));  /* 009cc685 MOV dword ptr [0xb4989c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc68a RET */
}
__attribute__((noinline)) void fn_009cc690(X86 *RECOMP_CTX c) {
    {   /* 009cc690 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc695u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cc690u; recomp_jump(c, 0x9cc695u); return;
}
__attribute__((noinline)) void fn_009cc695(X86 *RECOMP_CTX c) {
    wr32(0xb49880u, (uint32_t)(c->r[0]));  /* 009cc695 MOV dword ptr [0xb49880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc69a RET */
}
__attribute__((noinline)) void fn_009cc6a0(X86 *RECOMP_CTX c) {
    {   /* 009cc6a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc6a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cc6a0u; recomp_jump(c, 0x9cc6a5u); return;
}
__attribute__((noinline)) void fn_009cc6a5(X86 *RECOMP_CTX c) {
    wr32(0xb49850u, (uint32_t)(c->r[0]));  /* 009cc6a5 MOV dword ptr [0xb49850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc6aa RET */
}
__attribute__((noinline)) void fn_009cc6b0(X86 *RECOMP_CTX c) {
    {   /* 009cc6b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc6b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cc6b0u; recomp_jump(c, 0x9cc6b5u); return;
}
__attribute__((noinline)) void fn_009cc6b5(X86 *RECOMP_CTX c) {
    wr32(0xb498a8u, (uint32_t)(c->r[0]));  /* 009cc6b5 MOV dword ptr [0xb498a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc6ba RET */
}
__attribute__((noinline)) void fn_009cc6c0(X86 *RECOMP_CTX c) {
    {   /* 009cc6c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc6c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cc6c0u; recomp_jump(c, 0x9cc6c5u); return;
}
__attribute__((noinline)) void fn_009cc6c5(X86 *RECOMP_CTX c) {
    wr32(0xb4985cu, (uint32_t)(c->r[0]));  /* 009cc6c5 MOV dword ptr [0xb4985c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc6ca RET */
}
__attribute__((noinline)) void fn_009cc6d0(X86 *RECOMP_CTX c) {
    {   /* 009cc6d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc6d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cc6d0u; recomp_jump(c, 0x9cc6d5u); return;
}
__attribute__((noinline)) void fn_009cc6d5(X86 *RECOMP_CTX c) {
    wr32(0xb49864u, (uint32_t)(c->r[0]));  /* 009cc6d5 MOV dword ptr [0xb49864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc6da RET */
}
__attribute__((noinline)) void fn_009cc6e0(X86 *RECOMP_CTX c) {
    {   /* 009cc6e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc6e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cc6e0u; recomp_jump(c, 0x9cc6e5u); return;
}
__attribute__((noinline)) void fn_009cc6e5(X86 *RECOMP_CTX c) {
    wr32(0xb498acu, (uint32_t)(c->r[0]));  /* 009cc6e5 MOV dword ptr [0xb498ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc6ea RET */
}
__attribute__((noinline)) void fn_009cc6f0(X86 *RECOMP_CTX c) {
    {   /* 009cc6f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc6f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cc6f0u; recomp_jump(c, 0x9cc6f5u); return;
}
__attribute__((noinline)) void fn_009cc6f5(X86 *RECOMP_CTX c) {
    wr32(0xb49894u, (uint32_t)(c->r[0]));  /* 009cc6f5 MOV dword ptr [0xb49894],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc6fa RET */
}
__attribute__((noinline)) void fn_009cc700(X86 *RECOMP_CTX c) {
    {   /* 009cc700 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc705u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cc700u; recomp_jump(c, 0x9cc705u); return;
}
__attribute__((noinline)) void fn_009cc705(X86 *RECOMP_CTX c) {
    wr32(0xb49860u, (uint32_t)(c->r[0]));  /* 009cc705 MOV dword ptr [0xb49860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc70a RET */
}
__attribute__((noinline)) void fn_009cc710(X86 *RECOMP_CTX c) {
    {   /* 009cc710 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc715u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cc710u; recomp_jump(c, 0x9cc715u); return;
}
__attribute__((noinline)) void fn_009cc715(X86 *RECOMP_CTX c) {
    wr32(0xb498a4u, (uint32_t)(c->r[0]));  /* 009cc715 MOV dword ptr [0xb498a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc71a RET */
}
__attribute__((noinline)) void fn_009cc720(X86 *RECOMP_CTX c) {
    {   /* 009cc720 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc725u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cc720u; recomp_jump(c, 0x9cc725u); return;
}
__attribute__((noinline)) void fn_009cc725(X86 *RECOMP_CTX c) {
    wr32(0xb49858u, (uint32_t)(c->r[0]));  /* 009cc725 MOV dword ptr [0xb49858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc72a RET */
}
__attribute__((noinline)) void fn_009cc730(X86 *RECOMP_CTX c) {
    {   /* 009cc730 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc735u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cc730u; recomp_jump(c, 0x9cc735u); return;
}
__attribute__((noinline)) void fn_009cc735(X86 *RECOMP_CTX c) {
    wr32(0xb4987cu, (uint32_t)(c->r[0]));  /* 009cc735 MOV dword ptr [0xb4987c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc73a RET */
}
__attribute__((noinline)) void fn_009cc740(X86 *RECOMP_CTX c) {
    {   /* 009cc740 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc745u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cc740u; recomp_jump(c, 0x9cc745u); return;
}
__attribute__((noinline)) void fn_009cc745(X86 *RECOMP_CTX c) {
    wr32(0xb4988cu, (uint32_t)(c->r[0]));  /* 009cc745 MOV dword ptr [0xb4988c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc74a RET */
}
__attribute__((noinline)) void fn_009cc750(X86 *RECOMP_CTX c) {
    {   /* 009cc750 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc755u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cc750u; recomp_jump(c, 0x9cc755u); return;
}
__attribute__((noinline)) void fn_009cc755(X86 *RECOMP_CTX c) {
    wr32(0xb49888u, (uint32_t)(c->r[0]));  /* 009cc755 MOV dword ptr [0xb49888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc75a RET */
}
__attribute__((noinline)) void fn_009cc760(X86 *RECOMP_CTX c) {
    {   /* 009cc760 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc765u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cc760u; recomp_jump(c, 0x9cc765u); return;
}
__attribute__((noinline)) void fn_009cc765(X86 *RECOMP_CTX c) {
    wr32(0xb49890u, (uint32_t)(c->r[0]));  /* 009cc765 MOV dword ptr [0xb49890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc76a RET */
}
__attribute__((noinline)) void fn_009cc770(X86 *RECOMP_CTX c) {
    {   /* 009cc770 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc775u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cc770u; recomp_jump(c, 0x9cc775u); return;
}
__attribute__((noinline)) void fn_009cc775(X86 *RECOMP_CTX c) {
    wr32(0xb49884u, (uint32_t)(c->r[0]));  /* 009cc775 MOV dword ptr [0xb49884],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc77a RET */
}
__attribute__((noinline)) void fn_009cc780(X86 *RECOMP_CTX c) {
    {   /* 009cc780 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc785u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cc780u; recomp_jump(c, 0x9cc785u); return;
}
__attribute__((noinline)) void fn_009cc785(X86 *RECOMP_CTX c) {
    wr32(0xb49868u, (uint32_t)(c->r[0]));  /* 009cc785 MOV dword ptr [0xb49868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc78a RET */
}
__attribute__((noinline)) void fn_009cc790(X86 *RECOMP_CTX c) {
    {   /* 009cc790 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc795u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cc790u; recomp_jump(c, 0x9cc795u); return;
}
__attribute__((noinline)) void fn_009cc795(X86 *RECOMP_CTX c) {
    wr32(0xb49898u, (uint32_t)(c->r[0]));  /* 009cc795 MOV dword ptr [0xb49898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc79a RET */
}
__attribute__((noinline)) void fn_009cc7a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb498a0u;  /* 009cc7a0 MOV ECX,0xb498a0 */
    c->eip = 0x9cc7a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cc7a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cc7b0(X86 *RECOMP_CTX c) {
    {   /* 009cc7b0 PUSH 0xb48a6c */
        uint32_t v_ = 0xb48a6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc7b5 PUSH 0xa39a54 */
        uint32_t v_ = 0xa39a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49874u;  /* 009cc7ba MOV ECX,0xb49874 */
    {   /* 009cc7bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc7c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc7bfu; recomp_jump(c, 0x9cc7c4u); return;
}
__attribute__((noinline)) void fn_009cc7c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc7c4 RET */
}
__attribute__((noinline)) void fn_009cc7d0(X86 *RECOMP_CTX c) {
    {   /* 009cc7d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc7d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cc7d0u; recomp_jump(c, 0x9cc7d5u); return;
}
__attribute__((noinline)) void fn_009cc7d5(X86 *RECOMP_CTX c) {
    wr32(0xb498d0u, (uint32_t)(c->r[0]));  /* 009cc7d5 MOV dword ptr [0xb498d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc7da RET */
}
__attribute__((noinline)) void fn_009cc7e0(X86 *RECOMP_CTX c) {
    {   /* 009cc7e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc7e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cc7e0u; recomp_jump(c, 0x9cc7e5u); return;
}
__attribute__((noinline)) void fn_009cc7e5(X86 *RECOMP_CTX c) {
    wr32(0xb498b4u, (uint32_t)(c->r[0]));  /* 009cc7e5 MOV dword ptr [0xb498b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc7ea RET */
}
__attribute__((noinline)) void fn_009cc7f0(X86 *RECOMP_CTX c) {
    {   /* 009cc7f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc7f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cc7f0u; recomp_jump(c, 0x9cc7f5u); return;
}
__attribute__((noinline)) void fn_009cc7f5(X86 *RECOMP_CTX c) {
    wr32(0xb498ccu, (uint32_t)(c->r[0]));  /* 009cc7f5 MOV dword ptr [0xb498cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc7fa RET */
}
__attribute__((noinline)) void fn_009cc800(X86 *RECOMP_CTX c) {
    {   /* 009cc800 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc805u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cc800u; recomp_jump(c, 0x9cc805u); return;
}
__attribute__((noinline)) void fn_009cc805(X86 *RECOMP_CTX c) {
    wr32(0xb498fcu, (uint32_t)(c->r[0]));  /* 009cc805 MOV dword ptr [0xb498fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc80a RET */
}
__attribute__((noinline)) void fn_009cc810(X86 *RECOMP_CTX c) {
    {   /* 009cc810 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc815u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cc810u; recomp_jump(c, 0x9cc815u); return;
}
__attribute__((noinline)) void fn_009cc815(X86 *RECOMP_CTX c) {
    wr32(0xb498d8u, (uint32_t)(c->r[0]));  /* 009cc815 MOV dword ptr [0xb498d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc81a RET */
}
__attribute__((noinline)) void fn_009cc820(X86 *RECOMP_CTX c) {
    {   /* 009cc820 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc825u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cc820u; recomp_jump(c, 0x9cc825u); return;
}
__attribute__((noinline)) void fn_009cc825(X86 *RECOMP_CTX c) {
    wr32(0xb498b0u, (uint32_t)(c->r[0]));  /* 009cc825 MOV dword ptr [0xb498b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc82a RET */
}
__attribute__((noinline)) void fn_009cc830(X86 *RECOMP_CTX c) {
    {   /* 009cc830 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc835u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cc830u; recomp_jump(c, 0x9cc835u); return;
}
__attribute__((noinline)) void fn_009cc835(X86 *RECOMP_CTX c) {
    wr32(0xb49908u, (uint32_t)(c->r[0]));  /* 009cc835 MOV dword ptr [0xb49908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc83a RET */
}
__attribute__((noinline)) void fn_009cc840(X86 *RECOMP_CTX c) {
    {   /* 009cc840 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc845u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cc840u; recomp_jump(c, 0x9cc845u); return;
}
__attribute__((noinline)) void fn_009cc845(X86 *RECOMP_CTX c) {
    wr32(0xb498bcu, (uint32_t)(c->r[0]));  /* 009cc845 MOV dword ptr [0xb498bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc84a RET */
}
__attribute__((noinline)) void fn_009cc850(X86 *RECOMP_CTX c) {
    {   /* 009cc850 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc855u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cc850u; recomp_jump(c, 0x9cc855u); return;
}
__attribute__((noinline)) void fn_009cc855(X86 *RECOMP_CTX c) {
    wr32(0xb498c4u, (uint32_t)(c->r[0]));  /* 009cc855 MOV dword ptr [0xb498c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc85a RET */
}
__attribute__((noinline)) void fn_009cc860(X86 *RECOMP_CTX c) {
    {   /* 009cc860 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc865u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cc860u; recomp_jump(c, 0x9cc865u); return;
}
__attribute__((noinline)) void fn_009cc865(X86 *RECOMP_CTX c) {
    wr32(0xb4990cu, (uint32_t)(c->r[0]));  /* 009cc865 MOV dword ptr [0xb4990c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc86a RET */
}
__attribute__((noinline)) void fn_009cc870(X86 *RECOMP_CTX c) {
    {   /* 009cc870 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc875u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cc870u; recomp_jump(c, 0x9cc875u); return;
}
__attribute__((noinline)) void fn_009cc875(X86 *RECOMP_CTX c) {
    wr32(0xb498f4u, (uint32_t)(c->r[0]));  /* 009cc875 MOV dword ptr [0xb498f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc87a RET */
}
__attribute__((noinline)) void fn_009cc880(X86 *RECOMP_CTX c) {
    {   /* 009cc880 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc885u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cc880u; recomp_jump(c, 0x9cc885u); return;
}
__attribute__((noinline)) void fn_009cc885(X86 *RECOMP_CTX c) {
    wr32(0xb498c0u, (uint32_t)(c->r[0]));  /* 009cc885 MOV dword ptr [0xb498c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc88a RET */
}
__attribute__((noinline)) void fn_009cc890(X86 *RECOMP_CTX c) {
    {   /* 009cc890 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc895u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cc890u; recomp_jump(c, 0x9cc895u); return;
}
__attribute__((noinline)) void fn_009cc895(X86 *RECOMP_CTX c) {
    wr32(0xb49904u, (uint32_t)(c->r[0]));  /* 009cc895 MOV dword ptr [0xb49904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc89a RET */
}
__attribute__((noinline)) void fn_009cc8a0(X86 *RECOMP_CTX c) {
    {   /* 009cc8a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc8a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cc8a0u; recomp_jump(c, 0x9cc8a5u); return;
}
__attribute__((noinline)) void fn_009cc8a5(X86 *RECOMP_CTX c) {
    wr32(0xb498b8u, (uint32_t)(c->r[0]));  /* 009cc8a5 MOV dword ptr [0xb498b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc8aa RET */
}
__attribute__((noinline)) void fn_009cc8b0(X86 *RECOMP_CTX c) {
    {   /* 009cc8b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc8b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cc8b0u; recomp_jump(c, 0x9cc8b5u); return;
}
__attribute__((noinline)) void fn_009cc8b5(X86 *RECOMP_CTX c) {
    wr32(0xb498d4u, (uint32_t)(c->r[0]));  /* 009cc8b5 MOV dword ptr [0xb498d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc8ba RET */
}
__attribute__((noinline)) void fn_009cc8c0(X86 *RECOMP_CTX c) {
    {   /* 009cc8c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc8c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cc8c0u; recomp_jump(c, 0x9cc8c5u); return;
}
__attribute__((noinline)) void fn_009cc8c5(X86 *RECOMP_CTX c) {
    wr32(0xb498e4u, (uint32_t)(c->r[0]));  /* 009cc8c5 MOV dword ptr [0xb498e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc8ca RET */
}
__attribute__((noinline)) void fn_009cc8d0(X86 *RECOMP_CTX c) {
    {   /* 009cc8d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc8d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cc8d0u; recomp_jump(c, 0x9cc8d5u); return;
}
__attribute__((noinline)) void fn_009cc8d5(X86 *RECOMP_CTX c) {
    wr32(0xb498e0u, (uint32_t)(c->r[0]));  /* 009cc8d5 MOV dword ptr [0xb498e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc8da RET */
}
__attribute__((noinline)) void fn_009cc8e0(X86 *RECOMP_CTX c) {
    {   /* 009cc8e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc8e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cc8e0u; recomp_jump(c, 0x9cc8e5u); return;
}
__attribute__((noinline)) void fn_009cc8e5(X86 *RECOMP_CTX c) {
    wr32(0xb498f0u, (uint32_t)(c->r[0]));  /* 009cc8e5 MOV dword ptr [0xb498f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc8ea RET */
}
__attribute__((noinline)) void fn_009cc8f0(X86 *RECOMP_CTX c) {
    {   /* 009cc8f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc8f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cc8f0u; recomp_jump(c, 0x9cc8f5u); return;
}
__attribute__((noinline)) void fn_009cc8f5(X86 *RECOMP_CTX c) {
    wr32(0xb498dcu, (uint32_t)(c->r[0]));  /* 009cc8f5 MOV dword ptr [0xb498dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc8fa RET */
}
__attribute__((noinline)) void fn_009cc900(X86 *RECOMP_CTX c) {
    {   /* 009cc900 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc905u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cc900u; recomp_jump(c, 0x9cc905u); return;
}
__attribute__((noinline)) void fn_009cc905(X86 *RECOMP_CTX c) {
    wr32(0xb498c8u, (uint32_t)(c->r[0]));  /* 009cc905 MOV dword ptr [0xb498c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc90a RET */
}
__attribute__((noinline)) void fn_009cc910(X86 *RECOMP_CTX c) {
    {   /* 009cc910 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc915u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cc910u; recomp_jump(c, 0x9cc915u); return;
}
__attribute__((noinline)) void fn_009cc915(X86 *RECOMP_CTX c) {
    wr32(0xb498f8u, (uint32_t)(c->r[0]));  /* 009cc915 MOV dword ptr [0xb498f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc91a RET */
}
__attribute__((noinline)) void fn_009cc920(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49900u;  /* 009cc920 MOV ECX,0xb49900 */
    c->eip = 0x9cc925u; recomp_jump(c, 0x6f0c20u); return;  /* 009cc925 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cc930(X86 *RECOMP_CTX c) {
    {   /* 009cc930 PUSH 0xb4d140 */
        uint32_t v_ = 0xb4d140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cc935 PUSH 0xa397d4 */
        uint32_t v_ = 0xa397d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb498e8u;  /* 009cc93a MOV ECX,0xb498e8 */
    {   /* 009cc93f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc944u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cc93fu; recomp_jump(c, 0x9cc944u); return;
}
__attribute__((noinline)) void fn_009cc944(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc944 RET */
}
__attribute__((noinline)) void fn_009cc950(X86 *RECOMP_CTX c) {
    {   /* 009cc950 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc955u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cc950u; recomp_jump(c, 0x9cc955u); return;
}
__attribute__((noinline)) void fn_009cc955(X86 *RECOMP_CTX c) {
    wr32(0xb49944u, (uint32_t)(c->r[0]));  /* 009cc955 MOV dword ptr [0xb49944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc95a RET */
}
__attribute__((noinline)) void fn_009cc960(X86 *RECOMP_CTX c) {
    {   /* 009cc960 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc965u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cc960u; recomp_jump(c, 0x9cc965u); return;
}
__attribute__((noinline)) void fn_009cc965(X86 *RECOMP_CTX c) {
    wr32(0xb49928u, (uint32_t)(c->r[0]));  /* 009cc965 MOV dword ptr [0xb49928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc96a RET */
}
__attribute__((noinline)) void fn_009cc970(X86 *RECOMP_CTX c) {
    {   /* 009cc970 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc975u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cc970u; recomp_jump(c, 0x9cc975u); return;
}
__attribute__((noinline)) void fn_009cc975(X86 *RECOMP_CTX c) {
    wr32(0xb49940u, (uint32_t)(c->r[0]));  /* 009cc975 MOV dword ptr [0xb49940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc97a RET */
}
__attribute__((noinline)) void fn_009cc980(X86 *RECOMP_CTX c) {
    {   /* 009cc980 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc985u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cc980u; recomp_jump(c, 0x9cc985u); return;
}
__attribute__((noinline)) void fn_009cc985(X86 *RECOMP_CTX c) {
    wr32(0xb49970u, (uint32_t)(c->r[0]));  /* 009cc985 MOV dword ptr [0xb49970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc98a RET */
}
__attribute__((noinline)) void fn_009cc990(X86 *RECOMP_CTX c) {
    {   /* 009cc990 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc995u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cc990u; recomp_jump(c, 0x9cc995u); return;
}
__attribute__((noinline)) void fn_009cc995(X86 *RECOMP_CTX c) {
    wr32(0xb4994cu, (uint32_t)(c->r[0]));  /* 009cc995 MOV dword ptr [0xb4994c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc99a RET */
}
__attribute__((noinline)) void fn_009cc9a0(X86 *RECOMP_CTX c) {
    {   /* 009cc9a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc9a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cc9a0u; recomp_jump(c, 0x9cc9a5u); return;
}
__attribute__((noinline)) void fn_009cc9a5(X86 *RECOMP_CTX c) {
    wr32(0xb49924u, (uint32_t)(c->r[0]));  /* 009cc9a5 MOV dword ptr [0xb49924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc9aa RET */
}
__attribute__((noinline)) void fn_009cc9b0(X86 *RECOMP_CTX c) {
    {   /* 009cc9b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc9b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cc9b0u; recomp_jump(c, 0x9cc9b5u); return;
}
__attribute__((noinline)) void fn_009cc9b5(X86 *RECOMP_CTX c) {
    wr32(0xb4997cu, (uint32_t)(c->r[0]));  /* 009cc9b5 MOV dword ptr [0xb4997c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc9ba RET */
}
__attribute__((noinline)) void fn_009cc9c0(X86 *RECOMP_CTX c) {
    {   /* 009cc9c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc9c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cc9c0u; recomp_jump(c, 0x9cc9c5u); return;
}
__attribute__((noinline)) void fn_009cc9c5(X86 *RECOMP_CTX c) {
    wr32(0xb49930u, (uint32_t)(c->r[0]));  /* 009cc9c5 MOV dword ptr [0xb49930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc9ca RET */
}
__attribute__((noinline)) void fn_009cc9d0(X86 *RECOMP_CTX c) {
    {   /* 009cc9d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc9d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cc9d0u; recomp_jump(c, 0x9cc9d5u); return;
}
__attribute__((noinline)) void fn_009cc9d5(X86 *RECOMP_CTX c) {
    wr32(0xb49938u, (uint32_t)(c->r[0]));  /* 009cc9d5 MOV dword ptr [0xb49938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc9da RET */
}
__attribute__((noinline)) void fn_009cc9e0(X86 *RECOMP_CTX c) {
    {   /* 009cc9e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc9e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cc9e0u; recomp_jump(c, 0x9cc9e5u); return;
}
__attribute__((noinline)) void fn_009cc9e5(X86 *RECOMP_CTX c) {
    wr32(0xb49980u, (uint32_t)(c->r[0]));  /* 009cc9e5 MOV dword ptr [0xb49980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc9ea RET */
}
__attribute__((noinline)) void fn_009cc9f0(X86 *RECOMP_CTX c) {
    {   /* 009cc9f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cc9f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cc9f0u; recomp_jump(c, 0x9cc9f5u); return;
}
__attribute__((noinline)) void fn_009cc9f5(X86 *RECOMP_CTX c) {
    wr32(0xb49960u, (uint32_t)(c->r[0]));  /* 009cc9f5 MOV dword ptr [0xb49960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cc9fa RET */
}
__attribute__((noinline)) void fn_009cca00(X86 *RECOMP_CTX c) {
    {   /* 009cca00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cca00u; recomp_jump(c, 0x9cca05u); return;
}
__attribute__((noinline)) void fn_009cca05(X86 *RECOMP_CTX c) {
    wr32(0xb49934u, (uint32_t)(c->r[0]));  /* 009cca05 MOV dword ptr [0xb49934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca0a RET */
}
__attribute__((noinline)) void fn_009cca10(X86 *RECOMP_CTX c) {
    {   /* 009cca10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cca10u; recomp_jump(c, 0x9cca15u); return;
}
__attribute__((noinline)) void fn_009cca15(X86 *RECOMP_CTX c) {
    wr32(0xb49978u, (uint32_t)(c->r[0]));  /* 009cca15 MOV dword ptr [0xb49978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca1a RET */
}
__attribute__((noinline)) void fn_009cca20(X86 *RECOMP_CTX c) {
    {   /* 009cca20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cca20u; recomp_jump(c, 0x9cca25u); return;
}
__attribute__((noinline)) void fn_009cca25(X86 *RECOMP_CTX c) {
    wr32(0xb4992cu, (uint32_t)(c->r[0]));  /* 009cca25 MOV dword ptr [0xb4992c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca2a RET */
}
__attribute__((noinline)) void fn_009cca30(X86 *RECOMP_CTX c) {
    {   /* 009cca30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cca30u; recomp_jump(c, 0x9cca35u); return;
}
__attribute__((noinline)) void fn_009cca35(X86 *RECOMP_CTX c) {
    wr32(0xb49948u, (uint32_t)(c->r[0]));  /* 009cca35 MOV dword ptr [0xb49948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca3a RET */
}
__attribute__((noinline)) void fn_009cca40(X86 *RECOMP_CTX c) {
    {   /* 009cca40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cca40u; recomp_jump(c, 0x9cca45u); return;
}
__attribute__((noinline)) void fn_009cca45(X86 *RECOMP_CTX c) {
    wr32(0xb49958u, (uint32_t)(c->r[0]));  /* 009cca45 MOV dword ptr [0xb49958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca4a RET */
}
__attribute__((noinline)) void fn_009cca50(X86 *RECOMP_CTX c) {
    {   /* 009cca50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cca50u; recomp_jump(c, 0x9cca55u); return;
}
__attribute__((noinline)) void fn_009cca55(X86 *RECOMP_CTX c) {
    wr32(0xb49954u, (uint32_t)(c->r[0]));  /* 009cca55 MOV dword ptr [0xb49954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca5a RET */
}
__attribute__((noinline)) void fn_009cca60(X86 *RECOMP_CTX c) {
    {   /* 009cca60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cca60u; recomp_jump(c, 0x9cca65u); return;
}
__attribute__((noinline)) void fn_009cca65(X86 *RECOMP_CTX c) {
    wr32(0xb4995cu, (uint32_t)(c->r[0]));  /* 009cca65 MOV dword ptr [0xb4995c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca6a RET */
}
__attribute__((noinline)) void fn_009cca70(X86 *RECOMP_CTX c) {
    {   /* 009cca70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cca70u; recomp_jump(c, 0x9cca75u); return;
}
__attribute__((noinline)) void fn_009cca75(X86 *RECOMP_CTX c) {
    wr32(0xb49950u, (uint32_t)(c->r[0]));  /* 009cca75 MOV dword ptr [0xb49950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca7a RET */
}
__attribute__((noinline)) void fn_009cca80(X86 *RECOMP_CTX c) {
    {   /* 009cca80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cca80u; recomp_jump(c, 0x9cca85u); return;
}
__attribute__((noinline)) void fn_009cca85(X86 *RECOMP_CTX c) {
    wr32(0xb4993cu, (uint32_t)(c->r[0]));  /* 009cca85 MOV dword ptr [0xb4993c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca8a RET */
}
__attribute__((noinline)) void fn_009cca90(X86 *RECOMP_CTX c) {
    {   /* 009cca90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cca95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cca90u; recomp_jump(c, 0x9cca95u); return;
}
__attribute__((noinline)) void fn_009cca95(X86 *RECOMP_CTX c) {
    wr32(0xb49964u, (uint32_t)(c->r[0]));  /* 009cca95 MOV dword ptr [0xb49964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cca9a RET */
}
__attribute__((noinline)) void fn_009ccaa0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49974u;  /* 009ccaa0 MOV ECX,0xb49974 */
    c->eip = 0x9ccaa5u; recomp_jump(c, 0x6f0c20u); return;  /* 009ccaa5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ccab0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49920u;  /* 009ccab0 MOV ECX,0xb49920 */
    c->eip = 0x9ccab5u; recomp_jump(c, 0x721d00u); return;  /* 009ccab5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009ccac0(X86 *RECOMP_CTX c) {
    {   /* 009ccac0 PUSH 0xb49c34 */
        uint32_t v_ = 0xb49c34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ccac5 PUSH 0xa3d3e0 */
        uint32_t v_ = 0xa3d3e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49968u;  /* 009ccaca MOV ECX,0xb49968 */
    {   /* 009ccacf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccad4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ccacfu; recomp_jump(c, 0x9ccad4u); return;
}
__attribute__((noinline)) void fn_009ccad4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccad4 RET */
}
__attribute__((noinline)) void fn_009ccae0(X86 *RECOMP_CTX c) {
    {   /* 009ccae0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccae5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ccae0u; recomp_jump(c, 0x9ccae5u); return;
}
__attribute__((noinline)) void fn_009ccae5(X86 *RECOMP_CTX c) {
    wr32(0xb499a8u, (uint32_t)(c->r[0]));  /* 009ccae5 MOV dword ptr [0xb499a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccaea RET */
}
__attribute__((noinline)) void fn_009ccaf0(X86 *RECOMP_CTX c) {
    {   /* 009ccaf0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccaf5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ccaf0u; recomp_jump(c, 0x9ccaf5u); return;
}
__attribute__((noinline)) void fn_009ccaf5(X86 *RECOMP_CTX c) {
    wr32(0xb4998cu, (uint32_t)(c->r[0]));  /* 009ccaf5 MOV dword ptr [0xb4998c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccafa RET */
}
__attribute__((noinline)) void fn_009ccb00(X86 *RECOMP_CTX c) {
    {   /* 009ccb00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ccb00u; recomp_jump(c, 0x9ccb05u); return;
}
__attribute__((noinline)) void fn_009ccb05(X86 *RECOMP_CTX c) {
    wr32(0xb499a4u, (uint32_t)(c->r[0]));  /* 009ccb05 MOV dword ptr [0xb499a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb0a RET */
}
__attribute__((noinline)) void fn_009ccb10(X86 *RECOMP_CTX c) {
    {   /* 009ccb10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ccb10u; recomp_jump(c, 0x9ccb15u); return;
}
__attribute__((noinline)) void fn_009ccb15(X86 *RECOMP_CTX c) {
    wr32(0xb499d4u, (uint32_t)(c->r[0]));  /* 009ccb15 MOV dword ptr [0xb499d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb1a RET */
}
__attribute__((noinline)) void fn_009ccb20(X86 *RECOMP_CTX c) {
    {   /* 009ccb20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ccb20u; recomp_jump(c, 0x9ccb25u); return;
}
__attribute__((noinline)) void fn_009ccb25(X86 *RECOMP_CTX c) {
    wr32(0xb499b0u, (uint32_t)(c->r[0]));  /* 009ccb25 MOV dword ptr [0xb499b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb2a RET */
}
__attribute__((noinline)) void fn_009ccb30(X86 *RECOMP_CTX c) {
    {   /* 009ccb30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ccb30u; recomp_jump(c, 0x9ccb35u); return;
}
__attribute__((noinline)) void fn_009ccb35(X86 *RECOMP_CTX c) {
    wr32(0xb49988u, (uint32_t)(c->r[0]));  /* 009ccb35 MOV dword ptr [0xb49988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb3a RET */
}
__attribute__((noinline)) void fn_009ccb40(X86 *RECOMP_CTX c) {
    {   /* 009ccb40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ccb40u; recomp_jump(c, 0x9ccb45u); return;
}
__attribute__((noinline)) void fn_009ccb45(X86 *RECOMP_CTX c) {
    wr32(0xb499e0u, (uint32_t)(c->r[0]));  /* 009ccb45 MOV dword ptr [0xb499e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb4a RET */
}
__attribute__((noinline)) void fn_009ccb50(X86 *RECOMP_CTX c) {
    {   /* 009ccb50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ccb50u; recomp_jump(c, 0x9ccb55u); return;
}
__attribute__((noinline)) void fn_009ccb55(X86 *RECOMP_CTX c) {
    wr32(0xb49994u, (uint32_t)(c->r[0]));  /* 009ccb55 MOV dword ptr [0xb49994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb5a RET */
}
__attribute__((noinline)) void fn_009ccb60(X86 *RECOMP_CTX c) {
    {   /* 009ccb60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ccb60u; recomp_jump(c, 0x9ccb65u); return;
}
__attribute__((noinline)) void fn_009ccb65(X86 *RECOMP_CTX c) {
    wr32(0xb4999cu, (uint32_t)(c->r[0]));  /* 009ccb65 MOV dword ptr [0xb4999c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb6a RET */
}
__attribute__((noinline)) void fn_009ccb70(X86 *RECOMP_CTX c) {
    {   /* 009ccb70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ccb70u; recomp_jump(c, 0x9ccb75u); return;
}
__attribute__((noinline)) void fn_009ccb75(X86 *RECOMP_CTX c) {
    wr32(0xb499e4u, (uint32_t)(c->r[0]));  /* 009ccb75 MOV dword ptr [0xb499e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb7a RET */
}
__attribute__((noinline)) void fn_009ccb80(X86 *RECOMP_CTX c) {
    {   /* 009ccb80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ccb80u; recomp_jump(c, 0x9ccb85u); return;
}
__attribute__((noinline)) void fn_009ccb85(X86 *RECOMP_CTX c) {
    wr32(0xb499c4u, (uint32_t)(c->r[0]));  /* 009ccb85 MOV dword ptr [0xb499c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb8a RET */
}
__attribute__((noinline)) void fn_009ccb90(X86 *RECOMP_CTX c) {
    {   /* 009ccb90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccb95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ccb90u; recomp_jump(c, 0x9ccb95u); return;
}
__attribute__((noinline)) void fn_009ccb95(X86 *RECOMP_CTX c) {
    wr32(0xb49998u, (uint32_t)(c->r[0]));  /* 009ccb95 MOV dword ptr [0xb49998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccb9a RET */
}
__attribute__((noinline)) void fn_009ccba0(X86 *RECOMP_CTX c) {
    {   /* 009ccba0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccba5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ccba0u; recomp_jump(c, 0x9ccba5u); return;
}
__attribute__((noinline)) void fn_009ccba5(X86 *RECOMP_CTX c) {
    wr32(0xb499dcu, (uint32_t)(c->r[0]));  /* 009ccba5 MOV dword ptr [0xb499dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccbaa RET */
}
__attribute__((noinline)) void fn_009ccbb0(X86 *RECOMP_CTX c) {
    {   /* 009ccbb0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccbb5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ccbb0u; recomp_jump(c, 0x9ccbb5u); return;
}
__attribute__((noinline)) void fn_009ccbb5(X86 *RECOMP_CTX c) {
    wr32(0xb49990u, (uint32_t)(c->r[0]));  /* 009ccbb5 MOV dword ptr [0xb49990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccbba RET */
}
__attribute__((noinline)) void fn_009ccbc0(X86 *RECOMP_CTX c) {
    {   /* 009ccbc0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccbc5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ccbc0u; recomp_jump(c, 0x9ccbc5u); return;
}
__attribute__((noinline)) void fn_009ccbc5(X86 *RECOMP_CTX c) {
    wr32(0xb499acu, (uint32_t)(c->r[0]));  /* 009ccbc5 MOV dword ptr [0xb499ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccbca RET */
}
__attribute__((noinline)) void fn_009ccbd0(X86 *RECOMP_CTX c) {
    {   /* 009ccbd0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccbd5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ccbd0u; recomp_jump(c, 0x9ccbd5u); return;
}
__attribute__((noinline)) void fn_009ccbd5(X86 *RECOMP_CTX c) {
    wr32(0xb499bcu, (uint32_t)(c->r[0]));  /* 009ccbd5 MOV dword ptr [0xb499bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccbda RET */
}
__attribute__((noinline)) void fn_009ccbe0(X86 *RECOMP_CTX c) {
    {   /* 009ccbe0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccbe5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ccbe0u; recomp_jump(c, 0x9ccbe5u); return;
}
__attribute__((noinline)) void fn_009ccbe5(X86 *RECOMP_CTX c) {
    wr32(0xb499b8u, (uint32_t)(c->r[0]));  /* 009ccbe5 MOV dword ptr [0xb499b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccbea RET */
}
__attribute__((noinline)) void fn_009ccbf0(X86 *RECOMP_CTX c) {
    {   /* 009ccbf0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccbf5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ccbf0u; recomp_jump(c, 0x9ccbf5u); return;
}
__attribute__((noinline)) void fn_009ccbf5(X86 *RECOMP_CTX c) {
    wr32(0xb499c0u, (uint32_t)(c->r[0]));  /* 009ccbf5 MOV dword ptr [0xb499c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccbfa RET */
}
__attribute__((noinline)) void fn_009ccc00(X86 *RECOMP_CTX c) {
    {   /* 009ccc00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccc05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ccc00u; recomp_jump(c, 0x9ccc05u); return;
}
__attribute__((noinline)) void fn_009ccc05(X86 *RECOMP_CTX c) {
    wr32(0xb499b4u, (uint32_t)(c->r[0]));  /* 009ccc05 MOV dword ptr [0xb499b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccc0a RET */
}
__attribute__((noinline)) void fn_009ccc10(X86 *RECOMP_CTX c) {
    {   /* 009ccc10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccc15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ccc10u; recomp_jump(c, 0x9ccc15u); return;
}
__attribute__((noinline)) void fn_009ccc15(X86 *RECOMP_CTX c) {
    wr32(0xb499a0u, (uint32_t)(c->r[0]));  /* 009ccc15 MOV dword ptr [0xb499a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccc1a RET */
}
__attribute__((noinline)) void fn_009ccc20(X86 *RECOMP_CTX c) {
    {   /* 009ccc20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccc25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ccc20u; recomp_jump(c, 0x9ccc25u); return;
}
__attribute__((noinline)) void fn_009ccc25(X86 *RECOMP_CTX c) {
    wr32(0xb499c8u, (uint32_t)(c->r[0]));  /* 009ccc25 MOV dword ptr [0xb499c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccc2a RET */
}
__attribute__((noinline)) void fn_009ccc30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb499d8u;  /* 009ccc30 MOV ECX,0xb499d8 */
    c->eip = 0x9ccc35u; recomp_jump(c, 0x6f0c20u); return;  /* 009ccc35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ccc40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49984u;  /* 009ccc40 MOV ECX,0xb49984 */
    c->eip = 0x9ccc45u; recomp_jump(c, 0x721d00u); return;  /* 009ccc45 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009ccc50(X86 *RECOMP_CTX c) {
    {   /* 009ccc50 PUSH 0xb4d1cc */
        uint32_t v_ = 0xb4d1ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ccc55 PUSH 0xa3d660 */
        uint32_t v_ = 0xa3d660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb499ccu;  /* 009ccc5a MOV ECX,0xb499cc */
    {   /* 009ccc5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccc64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ccc5fu; recomp_jump(c, 0x9ccc64u); return;
}
__attribute__((noinline)) void fn_009ccc64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccc64 RET */
}
__attribute__((noinline)) void fn_009ccc70(X86 *RECOMP_CTX c) {
    {   /* 009ccc70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccc75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ccc70u; recomp_jump(c, 0x9ccc75u); return;
}
__attribute__((noinline)) void fn_009ccc75(X86 *RECOMP_CTX c) {
    wr32(0xb49a0cu, (uint32_t)(c->r[0]));  /* 009ccc75 MOV dword ptr [0xb49a0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccc7a RET */
}
__attribute__((noinline)) void fn_009ccc80(X86 *RECOMP_CTX c) {
    {   /* 009ccc80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccc85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ccc80u; recomp_jump(c, 0x9ccc85u); return;
}
__attribute__((noinline)) void fn_009ccc85(X86 *RECOMP_CTX c) {
    wr32(0xb499f0u, (uint32_t)(c->r[0]));  /* 009ccc85 MOV dword ptr [0xb499f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccc8a RET */
}
__attribute__((noinline)) void fn_009ccc90(X86 *RECOMP_CTX c) {
    {   /* 009ccc90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccc95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ccc90u; recomp_jump(c, 0x9ccc95u); return;
}
__attribute__((noinline)) void fn_009ccc95(X86 *RECOMP_CTX c) {
    wr32(0xb49a08u, (uint32_t)(c->r[0]));  /* 009ccc95 MOV dword ptr [0xb49a08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccc9a RET */
}
__attribute__((noinline)) void fn_009ccca0(X86 *RECOMP_CTX c) {
    {   /* 009ccca0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccca5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ccca0u; recomp_jump(c, 0x9ccca5u); return;
}
__attribute__((noinline)) void fn_009ccca5(X86 *RECOMP_CTX c) {
    wr32(0xb49a38u, (uint32_t)(c->r[0]));  /* 009ccca5 MOV dword ptr [0xb49a38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cccaa RET */
}
__attribute__((noinline)) void fn_009cccb0(X86 *RECOMP_CTX c) {
    {   /* 009cccb0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cccb5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cccb0u; recomp_jump(c, 0x9cccb5u); return;
}
__attribute__((noinline)) void fn_009cccb5(X86 *RECOMP_CTX c) {
    wr32(0xb49a14u, (uint32_t)(c->r[0]));  /* 009cccb5 MOV dword ptr [0xb49a14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cccba RET */
}
__attribute__((noinline)) void fn_009cccc0(X86 *RECOMP_CTX c) {
    {   /* 009cccc0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cccc5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cccc0u; recomp_jump(c, 0x9cccc5u); return;
}
__attribute__((noinline)) void fn_009cccc5(X86 *RECOMP_CTX c) {
    wr32(0xb499ecu, (uint32_t)(c->r[0]));  /* 009cccc5 MOV dword ptr [0xb499ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cccca RET */
}
__attribute__((noinline)) void fn_009cccd0(X86 *RECOMP_CTX c) {
    {   /* 009cccd0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cccd5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cccd0u; recomp_jump(c, 0x9cccd5u); return;
}
__attribute__((noinline)) void fn_009cccd5(X86 *RECOMP_CTX c) {
    wr32(0xb49a44u, (uint32_t)(c->r[0]));  /* 009cccd5 MOV dword ptr [0xb49a44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cccda RET */
}
__attribute__((noinline)) void fn_009ccce0(X86 *RECOMP_CTX c) {
    {   /* 009ccce0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccce5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ccce0u; recomp_jump(c, 0x9ccce5u); return;
}
__attribute__((noinline)) void fn_009ccce5(X86 *RECOMP_CTX c) {
    wr32(0xb499f8u, (uint32_t)(c->r[0]));  /* 009ccce5 MOV dword ptr [0xb499f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cccea RET */
}
__attribute__((noinline)) void fn_009cccf0(X86 *RECOMP_CTX c) {
    {   /* 009cccf0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cccf5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cccf0u; recomp_jump(c, 0x9cccf5u); return;
}
__attribute__((noinline)) void fn_009cccf5(X86 *RECOMP_CTX c) {
    wr32(0xb49a00u, (uint32_t)(c->r[0]));  /* 009cccf5 MOV dword ptr [0xb49a00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cccfa RET */
}
__attribute__((noinline)) void fn_009ccd00(X86 *RECOMP_CTX c) {
    {   /* 009ccd00 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd05u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ccd00u; recomp_jump(c, 0x9ccd05u); return;
}
__attribute__((noinline)) void fn_009ccd05(X86 *RECOMP_CTX c) {
    wr32(0xb49a48u, (uint32_t)(c->r[0]));  /* 009ccd05 MOV dword ptr [0xb49a48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd0a RET */
}
__attribute__((noinline)) void fn_009ccd10(X86 *RECOMP_CTX c) {
    {   /* 009ccd10 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd15u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ccd10u; recomp_jump(c, 0x9ccd15u); return;
}
__attribute__((noinline)) void fn_009ccd15(X86 *RECOMP_CTX c) {
    wr32(0xb49a28u, (uint32_t)(c->r[0]));  /* 009ccd15 MOV dword ptr [0xb49a28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd1a RET */
}
__attribute__((noinline)) void fn_009ccd20(X86 *RECOMP_CTX c) {
    {   /* 009ccd20 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd25u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ccd20u; recomp_jump(c, 0x9ccd25u); return;
}
__attribute__((noinline)) void fn_009ccd25(X86 *RECOMP_CTX c) {
    wr32(0xb499fcu, (uint32_t)(c->r[0]));  /* 009ccd25 MOV dword ptr [0xb499fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd2a RET */
}
__attribute__((noinline)) void fn_009ccd30(X86 *RECOMP_CTX c) {
    {   /* 009ccd30 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd35u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ccd30u; recomp_jump(c, 0x9ccd35u); return;
}
__attribute__((noinline)) void fn_009ccd35(X86 *RECOMP_CTX c) {
    wr32(0xb49a40u, (uint32_t)(c->r[0]));  /* 009ccd35 MOV dword ptr [0xb49a40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd3a RET */
}
__attribute__((noinline)) void fn_009ccd40(X86 *RECOMP_CTX c) {
    {   /* 009ccd40 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd45u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ccd40u; recomp_jump(c, 0x9ccd45u); return;
}
__attribute__((noinline)) void fn_009ccd45(X86 *RECOMP_CTX c) {
    wr32(0xb499f4u, (uint32_t)(c->r[0]));  /* 009ccd45 MOV dword ptr [0xb499f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd4a RET */
}
__attribute__((noinline)) void fn_009ccd50(X86 *RECOMP_CTX c) {
    {   /* 009ccd50 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd55u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ccd50u; recomp_jump(c, 0x9ccd55u); return;
}
__attribute__((noinline)) void fn_009ccd55(X86 *RECOMP_CTX c) {
    wr32(0xb49a10u, (uint32_t)(c->r[0]));  /* 009ccd55 MOV dword ptr [0xb49a10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd5a RET */
}
__attribute__((noinline)) void fn_009ccd60(X86 *RECOMP_CTX c) {
    {   /* 009ccd60 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd65u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ccd60u; recomp_jump(c, 0x9ccd65u); return;
}
__attribute__((noinline)) void fn_009ccd65(X86 *RECOMP_CTX c) {
    wr32(0xb49a20u, (uint32_t)(c->r[0]));  /* 009ccd65 MOV dword ptr [0xb49a20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd6a RET */
}
__attribute__((noinline)) void fn_009ccd70(X86 *RECOMP_CTX c) {
    {   /* 009ccd70 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd75u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ccd70u; recomp_jump(c, 0x9ccd75u); return;
}
__attribute__((noinline)) void fn_009ccd75(X86 *RECOMP_CTX c) {
    wr32(0xb49a1cu, (uint32_t)(c->r[0]));  /* 009ccd75 MOV dword ptr [0xb49a1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd7a RET */
}
__attribute__((noinline)) void fn_009ccd80(X86 *RECOMP_CTX c) {
    {   /* 009ccd80 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd85u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ccd80u; recomp_jump(c, 0x9ccd85u); return;
}
__attribute__((noinline)) void fn_009ccd85(X86 *RECOMP_CTX c) {
    wr32(0xb49a24u, (uint32_t)(c->r[0]));  /* 009ccd85 MOV dword ptr [0xb49a24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd8a RET */
}
__attribute__((noinline)) void fn_009ccd90(X86 *RECOMP_CTX c) {
    {   /* 009ccd90 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccd95u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ccd90u; recomp_jump(c, 0x9ccd95u); return;
}
__attribute__((noinline)) void fn_009ccd95(X86 *RECOMP_CTX c) {
    wr32(0xb49a18u, (uint32_t)(c->r[0]));  /* 009ccd95 MOV dword ptr [0xb49a18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccd9a RET */
}
__attribute__((noinline)) void fn_009ccda0(X86 *RECOMP_CTX c) {
    {   /* 009ccda0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccda5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ccda0u; recomp_jump(c, 0x9ccda5u); return;
}
__attribute__((noinline)) void fn_009ccda5(X86 *RECOMP_CTX c) {
    wr32(0xb49a04u, (uint32_t)(c->r[0]));  /* 009ccda5 MOV dword ptr [0xb49a04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccdaa RET */
}
__attribute__((noinline)) void fn_009ccdb0(X86 *RECOMP_CTX c) {
    {   /* 009ccdb0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccdb5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ccdb0u; recomp_jump(c, 0x9ccdb5u); return;
}
__attribute__((noinline)) void fn_009ccdb5(X86 *RECOMP_CTX c) {
    wr32(0xb49a2cu, (uint32_t)(c->r[0]));  /* 009ccdb5 MOV dword ptr [0xb49a2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccdba RET */
}
__attribute__((noinline)) void fn_009ccdc0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49a3cu;  /* 009ccdc0 MOV ECX,0xb49a3c */
    c->eip = 0x9ccdc5u; recomp_jump(c, 0x6f0c20u); return;  /* 009ccdc5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ccdd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb499e8u;  /* 009ccdd0 MOV ECX,0xb499e8 */
    c->eip = 0x9ccdd5u; recomp_jump(c, 0x721d00u); return;  /* 009ccdd5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009ccde0(X86 *RECOMP_CTX c) {
    {   /* 009ccde0 PUSH 0xb4d1cc */
        uint32_t v_ = 0xb4d1ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ccde5 PUSH 0xa3d304 */
        uint32_t v_ = 0xa3d304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49a30u;  /* 009ccdea MOV ECX,0xb49a30 */
    {   /* 009ccdef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccdf4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ccdefu; recomp_jump(c, 0x9ccdf4u); return;
}
__attribute__((noinline)) void fn_009ccdf4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccdf4 RET */
}
__attribute__((noinline)) void fn_009cce00(X86 *RECOMP_CTX c) {
    {   /* 009cce00 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce05u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cce00u; recomp_jump(c, 0x9cce05u); return;
}
__attribute__((noinline)) void fn_009cce05(X86 *RECOMP_CTX c) {
    wr32(0xb49a70u, (uint32_t)(c->r[0]));  /* 009cce05 MOV dword ptr [0xb49a70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce0a RET */
}
__attribute__((noinline)) void fn_009cce10(X86 *RECOMP_CTX c) {
    {   /* 009cce10 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce15u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cce10u; recomp_jump(c, 0x9cce15u); return;
}
__attribute__((noinline)) void fn_009cce15(X86 *RECOMP_CTX c) {
    wr32(0xb49a54u, (uint32_t)(c->r[0]));  /* 009cce15 MOV dword ptr [0xb49a54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce1a RET */
}
__attribute__((noinline)) void fn_009cce20(X86 *RECOMP_CTX c) {
    {   /* 009cce20 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce25u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cce20u; recomp_jump(c, 0x9cce25u); return;
}
__attribute__((noinline)) void fn_009cce25(X86 *RECOMP_CTX c) {
    wr32(0xb49a6cu, (uint32_t)(c->r[0]));  /* 009cce25 MOV dword ptr [0xb49a6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce2a RET */
}
__attribute__((noinline)) void fn_009cce30(X86 *RECOMP_CTX c) {
    {   /* 009cce30 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce35u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cce30u; recomp_jump(c, 0x9cce35u); return;
}
__attribute__((noinline)) void fn_009cce35(X86 *RECOMP_CTX c) {
    wr32(0xb49a9cu, (uint32_t)(c->r[0]));  /* 009cce35 MOV dword ptr [0xb49a9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce3a RET */
}
__attribute__((noinline)) void fn_009cce40(X86 *RECOMP_CTX c) {
    {   /* 009cce40 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce45u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cce40u; recomp_jump(c, 0x9cce45u); return;
}
__attribute__((noinline)) void fn_009cce45(X86 *RECOMP_CTX c) {
    wr32(0xb49a78u, (uint32_t)(c->r[0]));  /* 009cce45 MOV dword ptr [0xb49a78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce4a RET */
}
__attribute__((noinline)) void fn_009cce50(X86 *RECOMP_CTX c) {
    {   /* 009cce50 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce55u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cce50u; recomp_jump(c, 0x9cce55u); return;
}
__attribute__((noinline)) void fn_009cce55(X86 *RECOMP_CTX c) {
    wr32(0xb49a50u, (uint32_t)(c->r[0]));  /* 009cce55 MOV dword ptr [0xb49a50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce5a RET */
}
__attribute__((noinline)) void fn_009cce60(X86 *RECOMP_CTX c) {
    {   /* 009cce60 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce65u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cce60u; recomp_jump(c, 0x9cce65u); return;
}
__attribute__((noinline)) void fn_009cce65(X86 *RECOMP_CTX c) {
    wr32(0xb49aa8u, (uint32_t)(c->r[0]));  /* 009cce65 MOV dword ptr [0xb49aa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce6a RET */
}
__attribute__((noinline)) void fn_009cce70(X86 *RECOMP_CTX c) {
    {   /* 009cce70 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce75u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cce70u; recomp_jump(c, 0x9cce75u); return;
}
__attribute__((noinline)) void fn_009cce75(X86 *RECOMP_CTX c) {
    wr32(0xb49a5cu, (uint32_t)(c->r[0]));  /* 009cce75 MOV dword ptr [0xb49a5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce7a RET */
}
__attribute__((noinline)) void fn_009cce80(X86 *RECOMP_CTX c) {
    {   /* 009cce80 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce85u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cce80u; recomp_jump(c, 0x9cce85u); return;
}
__attribute__((noinline)) void fn_009cce85(X86 *RECOMP_CTX c) {
    wr32(0xb49a64u, (uint32_t)(c->r[0]));  /* 009cce85 MOV dword ptr [0xb49a64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce8a RET */
}
__attribute__((noinline)) void fn_009cce90(X86 *RECOMP_CTX c) {
    {   /* 009cce90 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cce95u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cce90u; recomp_jump(c, 0x9cce95u); return;
}
__attribute__((noinline)) void fn_009cce95(X86 *RECOMP_CTX c) {
    wr32(0xb49aacu, (uint32_t)(c->r[0]));  /* 009cce95 MOV dword ptr [0xb49aac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cce9a RET */
}
__attribute__((noinline)) void fn_009ccea0(X86 *RECOMP_CTX c) {
    {   /* 009ccea0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccea5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ccea0u; recomp_jump(c, 0x9ccea5u); return;
}
__attribute__((noinline)) void fn_009ccea5(X86 *RECOMP_CTX c) {
    wr32(0xb49a8cu, (uint32_t)(c->r[0]));  /* 009ccea5 MOV dword ptr [0xb49a8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cceaa RET */
}
__attribute__((noinline)) void fn_009cceb0(X86 *RECOMP_CTX c) {
    {   /* 009cceb0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cceb5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cceb0u; recomp_jump(c, 0x9cceb5u); return;
}
__attribute__((noinline)) void fn_009cceb5(X86 *RECOMP_CTX c) {
    wr32(0xb49a60u, (uint32_t)(c->r[0]));  /* 009cceb5 MOV dword ptr [0xb49a60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cceba RET */
}
__attribute__((noinline)) void fn_009ccec0(X86 *RECOMP_CTX c) {
    {   /* 009ccec0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccec5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ccec0u; recomp_jump(c, 0x9ccec5u); return;
}
__attribute__((noinline)) void fn_009ccec5(X86 *RECOMP_CTX c) {
    wr32(0xb49aa4u, (uint32_t)(c->r[0]));  /* 009ccec5 MOV dword ptr [0xb49aa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cceca RET */
}
__attribute__((noinline)) void fn_009cced0(X86 *RECOMP_CTX c) {
    {   /* 009cced0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cced5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cced0u; recomp_jump(c, 0x9cced5u); return;
}
__attribute__((noinline)) void fn_009cced5(X86 *RECOMP_CTX c) {
    wr32(0xb49a58u, (uint32_t)(c->r[0]));  /* 009cced5 MOV dword ptr [0xb49a58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cceda RET */
}
__attribute__((noinline)) void fn_009ccee0(X86 *RECOMP_CTX c) {
    {   /* 009ccee0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccee5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ccee0u; recomp_jump(c, 0x9ccee5u); return;
}
__attribute__((noinline)) void fn_009ccee5(X86 *RECOMP_CTX c) {
    wr32(0xb49a74u, (uint32_t)(c->r[0]));  /* 009ccee5 MOV dword ptr [0xb49a74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cceea RET */
}
__attribute__((noinline)) void fn_009ccef0(X86 *RECOMP_CTX c) {
    {   /* 009ccef0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccef5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ccef0u; recomp_jump(c, 0x9ccef5u); return;
}
__attribute__((noinline)) void fn_009ccef5(X86 *RECOMP_CTX c) {
    wr32(0xb49a84u, (uint32_t)(c->r[0]));  /* 009ccef5 MOV dword ptr [0xb49a84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccefa RET */
}
__attribute__((noinline)) void fn_009ccf00(X86 *RECOMP_CTX c) {
    {   /* 009ccf00 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccf05u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ccf00u; recomp_jump(c, 0x9ccf05u); return;
}
__attribute__((noinline)) void fn_009ccf05(X86 *RECOMP_CTX c) {
    wr32(0xb49a80u, (uint32_t)(c->r[0]));  /* 009ccf05 MOV dword ptr [0xb49a80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccf0a RET */
}
__attribute__((noinline)) void fn_009ccf10(X86 *RECOMP_CTX c) {
    {   /* 009ccf10 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccf15u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ccf10u; recomp_jump(c, 0x9ccf15u); return;
}
__attribute__((noinline)) void fn_009ccf15(X86 *RECOMP_CTX c) {
    wr32(0xb49a88u, (uint32_t)(c->r[0]));  /* 009ccf15 MOV dword ptr [0xb49a88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccf1a RET */
}
__attribute__((noinline)) void fn_009ccf20(X86 *RECOMP_CTX c) {
    {   /* 009ccf20 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccf25u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ccf20u; recomp_jump(c, 0x9ccf25u); return;
}
__attribute__((noinline)) void fn_009ccf25(X86 *RECOMP_CTX c) {
    wr32(0xb49a7cu, (uint32_t)(c->r[0]));  /* 009ccf25 MOV dword ptr [0xb49a7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccf2a RET */
}
__attribute__((noinline)) void fn_009ccf30(X86 *RECOMP_CTX c) {
    {   /* 009ccf30 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccf35u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ccf30u; recomp_jump(c, 0x9ccf35u); return;
}
__attribute__((noinline)) void fn_009ccf35(X86 *RECOMP_CTX c) {
    wr32(0xb49a68u, (uint32_t)(c->r[0]));  /* 009ccf35 MOV dword ptr [0xb49a68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccf3a RET */
}
__attribute__((noinline)) void fn_009ccf40(X86 *RECOMP_CTX c) {
    {   /* 009ccf40 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccf45u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ccf40u; recomp_jump(c, 0x9ccf45u); return;
}
__attribute__((noinline)) void fn_009ccf45(X86 *RECOMP_CTX c) {
    wr32(0xb49a90u, (uint32_t)(c->r[0]));  /* 009ccf45 MOV dword ptr [0xb49a90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccf4a RET */
}
__attribute__((noinline)) void fn_009ccf50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49aa0u;  /* 009ccf50 MOV ECX,0xb49aa0 */
    c->eip = 0x9ccf55u; recomp_jump(c, 0x6f0c20u); return;  /* 009ccf55 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ccf60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49a4cu;  /* 009ccf60 MOV ECX,0xb49a4c */
    c->eip = 0x9ccf65u; recomp_jump(c, 0x721d00u); return;  /* 009ccf65 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009ccf70(X86 *RECOMP_CTX c) {
    {   /* 009ccf70 PUSH 0xb4d1cc */
        uint32_t v_ = 0xb4d1ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ccf75 PUSH 0xa3d6a4 */
        uint32_t v_ = 0xa3d6a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49a94u;  /* 009ccf7a MOV ECX,0xb49a94 */
    {   /* 009ccf7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccf84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ccf7fu; recomp_jump(c, 0x9ccf84u); return;
}
__attribute__((noinline)) void fn_009ccf84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccf84 RET */
}
__attribute__((noinline)) void fn_009ccf90(X86 *RECOMP_CTX c) {
    {   /* 009ccf90 PUSH 0xb49324 */
        uint32_t v_ = 0xb49324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ccf95 PUSH 0xa411c8 */
        uint32_t v_ = 0xa411c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49ab0u;  /* 009ccf9a MOV ECX,0xb49ab0 */
    {   /* 009ccf9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccfa4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ccf9fu; recomp_jump(c, 0x9ccfa4u); return;
}
__attribute__((noinline)) void fn_009ccfa4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccfa4 RET */
}
__attribute__((noinline)) void fn_009ccfb0(X86 *RECOMP_CTX c) {
    {   /* 009ccfb0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccfb5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ccfb0u; recomp_jump(c, 0x9ccfb5u); return;
}
__attribute__((noinline)) void fn_009ccfb5(X86 *RECOMP_CTX c) {
    wr32(0xb49adcu, (uint32_t)(c->r[0]));  /* 009ccfb5 MOV dword ptr [0xb49adc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccfba RET */
}
__attribute__((noinline)) void fn_009ccfc0(X86 *RECOMP_CTX c) {
    {   /* 009ccfc0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccfc5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ccfc0u; recomp_jump(c, 0x9ccfc5u); return;
}
__attribute__((noinline)) void fn_009ccfc5(X86 *RECOMP_CTX c) {
    wr32(0xb49ac0u, (uint32_t)(c->r[0]));  /* 009ccfc5 MOV dword ptr [0xb49ac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccfca RET */
}
__attribute__((noinline)) void fn_009ccfd0(X86 *RECOMP_CTX c) {
    {   /* 009ccfd0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccfd5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ccfd0u; recomp_jump(c, 0x9ccfd5u); return;
}
__attribute__((noinline)) void fn_009ccfd5(X86 *RECOMP_CTX c) {
    wr32(0xb49ad8u, (uint32_t)(c->r[0]));  /* 009ccfd5 MOV dword ptr [0xb49ad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccfda RET */
}
__attribute__((noinline)) void fn_009ccfe0(X86 *RECOMP_CTX c) {
    {   /* 009ccfe0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccfe5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ccfe0u; recomp_jump(c, 0x9ccfe5u); return;
}
__attribute__((noinline)) void fn_009ccfe5(X86 *RECOMP_CTX c) {
    wr32(0xb49b08u, (uint32_t)(c->r[0]));  /* 009ccfe5 MOV dword ptr [0xb49b08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccfea RET */
}
__attribute__((noinline)) void fn_009ccff0(X86 *RECOMP_CTX c) {
    {   /* 009ccff0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ccff5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ccff0u; recomp_jump(c, 0x9ccff5u); return;
}
__attribute__((noinline)) void fn_009ccff5(X86 *RECOMP_CTX c) {
    wr32(0xb49ae4u, (uint32_t)(c->r[0]));  /* 009ccff5 MOV dword ptr [0xb49ae4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ccffa RET */
}
__attribute__((noinline)) void fn_009cd000(X86 *RECOMP_CTX c) {
    {   /* 009cd000 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd005u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cd000u; recomp_jump(c, 0x9cd005u); return;
}
__attribute__((noinline)) void fn_009cd005(X86 *RECOMP_CTX c) {
    wr32(0xb49abcu, (uint32_t)(c->r[0]));  /* 009cd005 MOV dword ptr [0xb49abc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd00a RET */
}
__attribute__((noinline)) void fn_009cd010(X86 *RECOMP_CTX c) {
    {   /* 009cd010 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd015u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cd010u; recomp_jump(c, 0x9cd015u); return;
}
__attribute__((noinline)) void fn_009cd015(X86 *RECOMP_CTX c) {
    wr32(0xb49b14u, (uint32_t)(c->r[0]));  /* 009cd015 MOV dword ptr [0xb49b14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd01a RET */
}
__attribute__((noinline)) void fn_009cd020(X86 *RECOMP_CTX c) {
    {   /* 009cd020 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd025u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cd020u; recomp_jump(c, 0x9cd025u); return;
}
__attribute__((noinline)) void fn_009cd025(X86 *RECOMP_CTX c) {
    wr32(0xb49ac8u, (uint32_t)(c->r[0]));  /* 009cd025 MOV dword ptr [0xb49ac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd02a RET */
}
__attribute__((noinline)) void fn_009cd030(X86 *RECOMP_CTX c) {
    {   /* 009cd030 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd035u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cd030u; recomp_jump(c, 0x9cd035u); return;
}
__attribute__((noinline)) void fn_009cd035(X86 *RECOMP_CTX c) {
    wr32(0xb49ad0u, (uint32_t)(c->r[0]));  /* 009cd035 MOV dword ptr [0xb49ad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd03a RET */
}
__attribute__((noinline)) void fn_009cd040(X86 *RECOMP_CTX c) {
    {   /* 009cd040 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd045u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cd040u; recomp_jump(c, 0x9cd045u); return;
}
__attribute__((noinline)) void fn_009cd045(X86 *RECOMP_CTX c) {
    wr32(0xb49b18u, (uint32_t)(c->r[0]));  /* 009cd045 MOV dword ptr [0xb49b18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd04a RET */
}
__attribute__((noinline)) void fn_009cd050(X86 *RECOMP_CTX c) {
    {   /* 009cd050 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd055u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cd050u; recomp_jump(c, 0x9cd055u); return;
}
__attribute__((noinline)) void fn_009cd055(X86 *RECOMP_CTX c) {
    wr32(0xb49af8u, (uint32_t)(c->r[0]));  /* 009cd055 MOV dword ptr [0xb49af8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd05a RET */
}
__attribute__((noinline)) void fn_009cd060(X86 *RECOMP_CTX c) {
    {   /* 009cd060 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd065u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cd060u; recomp_jump(c, 0x9cd065u); return;
}
__attribute__((noinline)) void fn_009cd065(X86 *RECOMP_CTX c) {
    wr32(0xb49accu, (uint32_t)(c->r[0]));  /* 009cd065 MOV dword ptr [0xb49acc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd06a RET */
}
__attribute__((noinline)) void fn_009cd070(X86 *RECOMP_CTX c) {
    {   /* 009cd070 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd075u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cd070u; recomp_jump(c, 0x9cd075u); return;
}
__attribute__((noinline)) void fn_009cd075(X86 *RECOMP_CTX c) {
    wr32(0xb49b10u, (uint32_t)(c->r[0]));  /* 009cd075 MOV dword ptr [0xb49b10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd07a RET */
}
__attribute__((noinline)) void fn_009cd080(X86 *RECOMP_CTX c) {
    {   /* 009cd080 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd085u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cd080u; recomp_jump(c, 0x9cd085u); return;
}
__attribute__((noinline)) void fn_009cd085(X86 *RECOMP_CTX c) {
    wr32(0xb49ac4u, (uint32_t)(c->r[0]));  /* 009cd085 MOV dword ptr [0xb49ac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd08a RET */
}
__attribute__((noinline)) void fn_009cd090(X86 *RECOMP_CTX c) {
    {   /* 009cd090 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd095u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cd090u; recomp_jump(c, 0x9cd095u); return;
}
__attribute__((noinline)) void fn_009cd095(X86 *RECOMP_CTX c) {
    wr32(0xb49ae0u, (uint32_t)(c->r[0]));  /* 009cd095 MOV dword ptr [0xb49ae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd09a RET */
}
__attribute__((noinline)) void fn_009cd0a0(X86 *RECOMP_CTX c) {
    {   /* 009cd0a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd0a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cd0a0u; recomp_jump(c, 0x9cd0a5u); return;
}
__attribute__((noinline)) void fn_009cd0a5(X86 *RECOMP_CTX c) {
    wr32(0xb49af0u, (uint32_t)(c->r[0]));  /* 009cd0a5 MOV dword ptr [0xb49af0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd0aa RET */
}
__attribute__((noinline)) void fn_009cd0b0(X86 *RECOMP_CTX c) {
    {   /* 009cd0b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd0b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cd0b0u; recomp_jump(c, 0x9cd0b5u); return;
}
__attribute__((noinline)) void fn_009cd0b5(X86 *RECOMP_CTX c) {
    wr32(0xb49aecu, (uint32_t)(c->r[0]));  /* 009cd0b5 MOV dword ptr [0xb49aec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd0ba RET */
}
__attribute__((noinline)) void fn_009cd0c0(X86 *RECOMP_CTX c) {
    {   /* 009cd0c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd0c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cd0c0u; recomp_jump(c, 0x9cd0c5u); return;
}
__attribute__((noinline)) void fn_009cd0c5(X86 *RECOMP_CTX c) {
    wr32(0xb49af4u, (uint32_t)(c->r[0]));  /* 009cd0c5 MOV dword ptr [0xb49af4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd0ca RET */
}
__attribute__((noinline)) void fn_009cd0d0(X86 *RECOMP_CTX c) {
    {   /* 009cd0d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd0d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cd0d0u; recomp_jump(c, 0x9cd0d5u); return;
}
__attribute__((noinline)) void fn_009cd0d5(X86 *RECOMP_CTX c) {
    wr32(0xb49ae8u, (uint32_t)(c->r[0]));  /* 009cd0d5 MOV dword ptr [0xb49ae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd0da RET */
}
__attribute__((noinline)) void fn_009cd0e0(X86 *RECOMP_CTX c) {
    {   /* 009cd0e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd0e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cd0e0u; recomp_jump(c, 0x9cd0e5u); return;
}
__attribute__((noinline)) void fn_009cd0e5(X86 *RECOMP_CTX c) {
    wr32(0xb49ad4u, (uint32_t)(c->r[0]));  /* 009cd0e5 MOV dword ptr [0xb49ad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd0ea RET */
}
__attribute__((noinline)) void fn_009cd0f0(X86 *RECOMP_CTX c) {
    {   /* 009cd0f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd0f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cd0f0u; recomp_jump(c, 0x9cd0f5u); return;
}
__attribute__((noinline)) void fn_009cd0f5(X86 *RECOMP_CTX c) {
    wr32(0xb49afcu, (uint32_t)(c->r[0]));  /* 009cd0f5 MOV dword ptr [0xb49afc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd0fa RET */
}
__attribute__((noinline)) void fn_009cd100(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49b0cu;  /* 009cd100 MOV ECX,0xb49b0c */
    c->eip = 0x9cd105u; recomp_jump(c, 0x6f0c20u); return;  /* 009cd105 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cd110(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49ab8u;  /* 009cd110 MOV ECX,0xb49ab8 */
    c->eip = 0x9cd115u; recomp_jump(c, 0x721d00u); return;  /* 009cd115 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009cd120(X86 *RECOMP_CTX c) {
    {   /* 009cd120 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd125 PUSH 0xa3d3c4 */
        uint32_t v_ = 0xa3d3c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49b00u;  /* 009cd12a MOV ECX,0xb49b00 */
    {   /* 009cd12f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd134u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd12fu; recomp_jump(c, 0x9cd134u); return;
}
__attribute__((noinline)) void fn_009cd134(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd134 RET */
}
__attribute__((noinline)) void fn_009cd140(X86 *RECOMP_CTX c) {
    {   /* 009cd140 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd145u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cd140u; recomp_jump(c, 0x9cd145u); return;
}
__attribute__((noinline)) void fn_009cd145(X86 *RECOMP_CTX c) {
    wr32(0xb49b48u, (uint32_t)(c->r[0]));  /* 009cd145 MOV dword ptr [0xb49b48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd14a RET */
}
__attribute__((noinline)) void fn_009cd150(X86 *RECOMP_CTX c) {
    {   /* 009cd150 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd155u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cd150u; recomp_jump(c, 0x9cd155u); return;
}
__attribute__((noinline)) void fn_009cd155(X86 *RECOMP_CTX c) {
    wr32(0xb49b2cu, (uint32_t)(c->r[0]));  /* 009cd155 MOV dword ptr [0xb49b2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd15a RET */
}
__attribute__((noinline)) void fn_009cd160(X86 *RECOMP_CTX c) {
    {   /* 009cd160 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd165u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cd160u; recomp_jump(c, 0x9cd165u); return;
}
__attribute__((noinline)) void fn_009cd165(X86 *RECOMP_CTX c) {
    wr32(0xb49b44u, (uint32_t)(c->r[0]));  /* 009cd165 MOV dword ptr [0xb49b44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd16a RET */
}
__attribute__((noinline)) void fn_009cd170(X86 *RECOMP_CTX c) {
    {   /* 009cd170 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd175u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cd170u; recomp_jump(c, 0x9cd175u); return;
}
__attribute__((noinline)) void fn_009cd175(X86 *RECOMP_CTX c) {
    wr32(0xb49b74u, (uint32_t)(c->r[0]));  /* 009cd175 MOV dword ptr [0xb49b74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd17a RET */
}
__attribute__((noinline)) void fn_009cd180(X86 *RECOMP_CTX c) {
    {   /* 009cd180 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd185u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cd180u; recomp_jump(c, 0x9cd185u); return;
}
__attribute__((noinline)) void fn_009cd185(X86 *RECOMP_CTX c) {
    wr32(0xb49b50u, (uint32_t)(c->r[0]));  /* 009cd185 MOV dword ptr [0xb49b50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd18a RET */
}
__attribute__((noinline)) void fn_009cd190(X86 *RECOMP_CTX c) {
    {   /* 009cd190 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd195u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cd190u; recomp_jump(c, 0x9cd195u); return;
}
__attribute__((noinline)) void fn_009cd195(X86 *RECOMP_CTX c) {
    wr32(0xb49b28u, (uint32_t)(c->r[0]));  /* 009cd195 MOV dword ptr [0xb49b28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd19a RET */
}
__attribute__((noinline)) void fn_009cd1a0(X86 *RECOMP_CTX c) {
    {   /* 009cd1a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd1a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cd1a0u; recomp_jump(c, 0x9cd1a5u); return;
}
__attribute__((noinline)) void fn_009cd1a5(X86 *RECOMP_CTX c) {
    wr32(0xb49b80u, (uint32_t)(c->r[0]));  /* 009cd1a5 MOV dword ptr [0xb49b80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd1aa RET */
}
__attribute__((noinline)) void fn_009cd1b0(X86 *RECOMP_CTX c) {
    {   /* 009cd1b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd1b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cd1b0u; recomp_jump(c, 0x9cd1b5u); return;
}
__attribute__((noinline)) void fn_009cd1b5(X86 *RECOMP_CTX c) {
    wr32(0xb49b34u, (uint32_t)(c->r[0]));  /* 009cd1b5 MOV dword ptr [0xb49b34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd1ba RET */
}
__attribute__((noinline)) void fn_009cd1c0(X86 *RECOMP_CTX c) {
    {   /* 009cd1c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd1c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cd1c0u; recomp_jump(c, 0x9cd1c5u); return;
}
__attribute__((noinline)) void fn_009cd1c5(X86 *RECOMP_CTX c) {
    wr32(0xb49b3cu, (uint32_t)(c->r[0]));  /* 009cd1c5 MOV dword ptr [0xb49b3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd1ca RET */
}
__attribute__((noinline)) void fn_009cd1d0(X86 *RECOMP_CTX c) {
    {   /* 009cd1d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd1d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cd1d0u; recomp_jump(c, 0x9cd1d5u); return;
}
__attribute__((noinline)) void fn_009cd1d5(X86 *RECOMP_CTX c) {
    wr32(0xb49b84u, (uint32_t)(c->r[0]));  /* 009cd1d5 MOV dword ptr [0xb49b84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd1da RET */
}
__attribute__((noinline)) void fn_009cd1e0(X86 *RECOMP_CTX c) {
    {   /* 009cd1e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd1e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cd1e0u; recomp_jump(c, 0x9cd1e5u); return;
}
__attribute__((noinline)) void fn_009cd1e5(X86 *RECOMP_CTX c) {
    wr32(0xb49b64u, (uint32_t)(c->r[0]));  /* 009cd1e5 MOV dword ptr [0xb49b64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd1ea RET */
}
__attribute__((noinline)) void fn_009cd1f0(X86 *RECOMP_CTX c) {
    {   /* 009cd1f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd1f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cd1f0u; recomp_jump(c, 0x9cd1f5u); return;
}
__attribute__((noinline)) void fn_009cd1f5(X86 *RECOMP_CTX c) {
    wr32(0xb49b38u, (uint32_t)(c->r[0]));  /* 009cd1f5 MOV dword ptr [0xb49b38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd1fa RET */
}
__attribute__((noinline)) void fn_009cd200(X86 *RECOMP_CTX c) {
    {   /* 009cd200 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd205u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cd200u; recomp_jump(c, 0x9cd205u); return;
}
__attribute__((noinline)) void fn_009cd205(X86 *RECOMP_CTX c) {
    wr32(0xb49b7cu, (uint32_t)(c->r[0]));  /* 009cd205 MOV dword ptr [0xb49b7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd20a RET */
}
__attribute__((noinline)) void fn_009cd210(X86 *RECOMP_CTX c) {
    {   /* 009cd210 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd215u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cd210u; recomp_jump(c, 0x9cd215u); return;
}
__attribute__((noinline)) void fn_009cd215(X86 *RECOMP_CTX c) {
    wr32(0xb49b30u, (uint32_t)(c->r[0]));  /* 009cd215 MOV dword ptr [0xb49b30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd21a RET */
}
__attribute__((noinline)) void fn_009cd220(X86 *RECOMP_CTX c) {
    {   /* 009cd220 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd225u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cd220u; recomp_jump(c, 0x9cd225u); return;
}
__attribute__((noinline)) void fn_009cd225(X86 *RECOMP_CTX c) {
    wr32(0xb49b4cu, (uint32_t)(c->r[0]));  /* 009cd225 MOV dword ptr [0xb49b4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd22a RET */
}
__attribute__((noinline)) void fn_009cd230(X86 *RECOMP_CTX c) {
    {   /* 009cd230 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd235u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cd230u; recomp_jump(c, 0x9cd235u); return;
}
__attribute__((noinline)) void fn_009cd235(X86 *RECOMP_CTX c) {
    wr32(0xb49b5cu, (uint32_t)(c->r[0]));  /* 009cd235 MOV dword ptr [0xb49b5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd23a RET */
}
__attribute__((noinline)) void fn_009cd240(X86 *RECOMP_CTX c) {
    {   /* 009cd240 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd245u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cd240u; recomp_jump(c, 0x9cd245u); return;
}
__attribute__((noinline)) void fn_009cd245(X86 *RECOMP_CTX c) {
    wr32(0xb49b58u, (uint32_t)(c->r[0]));  /* 009cd245 MOV dword ptr [0xb49b58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd24a RET */
}
__attribute__((noinline)) void fn_009cd250(X86 *RECOMP_CTX c) {
    {   /* 009cd250 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd255u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cd250u; recomp_jump(c, 0x9cd255u); return;
}
__attribute__((noinline)) void fn_009cd255(X86 *RECOMP_CTX c) {
    wr32(0xb49b60u, (uint32_t)(c->r[0]));  /* 009cd255 MOV dword ptr [0xb49b60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd25a RET */
}
__attribute__((noinline)) void fn_009cd260(X86 *RECOMP_CTX c) {
    {   /* 009cd260 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd265u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cd260u; recomp_jump(c, 0x9cd265u); return;
}
__attribute__((noinline)) void fn_009cd265(X86 *RECOMP_CTX c) {
    wr32(0xb49b54u, (uint32_t)(c->r[0]));  /* 009cd265 MOV dword ptr [0xb49b54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd26a RET */
}
__attribute__((noinline)) void fn_009cd270(X86 *RECOMP_CTX c) {
    {   /* 009cd270 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd275u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cd270u; recomp_jump(c, 0x9cd275u); return;
}
__attribute__((noinline)) void fn_009cd275(X86 *RECOMP_CTX c) {
    wr32(0xb49b40u, (uint32_t)(c->r[0]));  /* 009cd275 MOV dword ptr [0xb49b40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd27a RET */
}
__attribute__((noinline)) void fn_009cd280(X86 *RECOMP_CTX c) {
    {   /* 009cd280 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd285u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cd280u; recomp_jump(c, 0x9cd285u); return;
}
__attribute__((noinline)) void fn_009cd285(X86 *RECOMP_CTX c) {
    wr32(0xb49b68u, (uint32_t)(c->r[0]));  /* 009cd285 MOV dword ptr [0xb49b68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd28a RET */
}
__attribute__((noinline)) void fn_009cd290(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49b78u;  /* 009cd290 MOV ECX,0xb49b78 */
    c->eip = 0x9cd295u; recomp_jump(c, 0x6f0c20u); return;  /* 009cd295 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cd2a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49b24u;  /* 009cd2a0 MOV ECX,0xb49b24 */
    c->eip = 0x9cd2a5u; recomp_jump(c, 0x721d00u); return;  /* 009cd2a5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009cd2b0(X86 *RECOMP_CTX c) {
    {   /* 009cd2b0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd2b5 PUSH 0xa3d32c */
        uint32_t v_ = 0xa3d32cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49b6cu;  /* 009cd2ba MOV ECX,0xb49b6c */
    {   /* 009cd2bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd2c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd2bfu; recomp_jump(c, 0x9cd2c4u); return;
}
__attribute__((noinline)) void fn_009cd2c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd2c4 RET */
}
__attribute__((noinline)) void fn_009cd2d0(X86 *RECOMP_CTX c) {
    {   /* 009cd2d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd2d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cd2d0u; recomp_jump(c, 0x9cd2d5u); return;
}
__attribute__((noinline)) void fn_009cd2d5(X86 *RECOMP_CTX c) {
    wr32(0xb49bacu, (uint32_t)(c->r[0]));  /* 009cd2d5 MOV dword ptr [0xb49bac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd2da RET */
}
__attribute__((noinline)) void fn_009cd2e0(X86 *RECOMP_CTX c) {
    {   /* 009cd2e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd2e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cd2e0u; recomp_jump(c, 0x9cd2e5u); return;
}
__attribute__((noinline)) void fn_009cd2e5(X86 *RECOMP_CTX c) {
    wr32(0xb49b90u, (uint32_t)(c->r[0]));  /* 009cd2e5 MOV dword ptr [0xb49b90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd2ea RET */
}
__attribute__((noinline)) void fn_009cd2f0(X86 *RECOMP_CTX c) {
    {   /* 009cd2f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd2f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cd2f0u; recomp_jump(c, 0x9cd2f5u); return;
}
__attribute__((noinline)) void fn_009cd2f5(X86 *RECOMP_CTX c) {
    wr32(0xb49ba8u, (uint32_t)(c->r[0]));  /* 009cd2f5 MOV dword ptr [0xb49ba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd2fa RET */
}
__attribute__((noinline)) void fn_009cd300(X86 *RECOMP_CTX c) {
    {   /* 009cd300 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd305u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cd300u; recomp_jump(c, 0x9cd305u); return;
}
__attribute__((noinline)) void fn_009cd305(X86 *RECOMP_CTX c) {
    wr32(0xb49bd8u, (uint32_t)(c->r[0]));  /* 009cd305 MOV dword ptr [0xb49bd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd30a RET */
}
__attribute__((noinline)) void fn_009cd310(X86 *RECOMP_CTX c) {
    {   /* 009cd310 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd315u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cd310u; recomp_jump(c, 0x9cd315u); return;
}
__attribute__((noinline)) void fn_009cd315(X86 *RECOMP_CTX c) {
    wr32(0xb49bb4u, (uint32_t)(c->r[0]));  /* 009cd315 MOV dword ptr [0xb49bb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd31a RET */
}
__attribute__((noinline)) void fn_009cd320(X86 *RECOMP_CTX c) {
    {   /* 009cd320 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd325u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cd320u; recomp_jump(c, 0x9cd325u); return;
}
__attribute__((noinline)) void fn_009cd325(X86 *RECOMP_CTX c) {
    wr32(0xb49b8cu, (uint32_t)(c->r[0]));  /* 009cd325 MOV dword ptr [0xb49b8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd32a RET */
}
__attribute__((noinline)) void fn_009cd330(X86 *RECOMP_CTX c) {
    {   /* 009cd330 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd335u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cd330u; recomp_jump(c, 0x9cd335u); return;
}
__attribute__((noinline)) void fn_009cd335(X86 *RECOMP_CTX c) {
    wr32(0xb49be4u, (uint32_t)(c->r[0]));  /* 009cd335 MOV dword ptr [0xb49be4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd33a RET */
}
__attribute__((noinline)) void fn_009cd340(X86 *RECOMP_CTX c) {
    {   /* 009cd340 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd345u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cd340u; recomp_jump(c, 0x9cd345u); return;
}
__attribute__((noinline)) void fn_009cd345(X86 *RECOMP_CTX c) {
    wr32(0xb49b98u, (uint32_t)(c->r[0]));  /* 009cd345 MOV dword ptr [0xb49b98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd34a RET */
}
__attribute__((noinline)) void fn_009cd350(X86 *RECOMP_CTX c) {
    {   /* 009cd350 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd355u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cd350u; recomp_jump(c, 0x9cd355u); return;
}
__attribute__((noinline)) void fn_009cd355(X86 *RECOMP_CTX c) {
    wr32(0xb49ba0u, (uint32_t)(c->r[0]));  /* 009cd355 MOV dword ptr [0xb49ba0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd35a RET */
}
__attribute__((noinline)) void fn_009cd360(X86 *RECOMP_CTX c) {
    {   /* 009cd360 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd365u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cd360u; recomp_jump(c, 0x9cd365u); return;
}
__attribute__((noinline)) void fn_009cd365(X86 *RECOMP_CTX c) {
    wr32(0xb49be8u, (uint32_t)(c->r[0]));  /* 009cd365 MOV dword ptr [0xb49be8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd36a RET */
}
__attribute__((noinline)) void fn_009cd370(X86 *RECOMP_CTX c) {
    {   /* 009cd370 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd375u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cd370u; recomp_jump(c, 0x9cd375u); return;
}
__attribute__((noinline)) void fn_009cd375(X86 *RECOMP_CTX c) {
    wr32(0xb49bc8u, (uint32_t)(c->r[0]));  /* 009cd375 MOV dword ptr [0xb49bc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd37a RET */
}
__attribute__((noinline)) void fn_009cd380(X86 *RECOMP_CTX c) {
    {   /* 009cd380 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd385u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cd380u; recomp_jump(c, 0x9cd385u); return;
}
__attribute__((noinline)) void fn_009cd385(X86 *RECOMP_CTX c) {
    wr32(0xb49b9cu, (uint32_t)(c->r[0]));  /* 009cd385 MOV dword ptr [0xb49b9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd38a RET */
}
__attribute__((noinline)) void fn_009cd390(X86 *RECOMP_CTX c) {
    {   /* 009cd390 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd395u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cd390u; recomp_jump(c, 0x9cd395u); return;
}
__attribute__((noinline)) void fn_009cd395(X86 *RECOMP_CTX c) {
    wr32(0xb49be0u, (uint32_t)(c->r[0]));  /* 009cd395 MOV dword ptr [0xb49be0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd39a RET */
}
__attribute__((noinline)) void fn_009cd3a0(X86 *RECOMP_CTX c) {
    {   /* 009cd3a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd3a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cd3a0u; recomp_jump(c, 0x9cd3a5u); return;
}
__attribute__((noinline)) void fn_009cd3a5(X86 *RECOMP_CTX c) {
    wr32(0xb49b94u, (uint32_t)(c->r[0]));  /* 009cd3a5 MOV dword ptr [0xb49b94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd3aa RET */
}
__attribute__((noinline)) void fn_009cd3b0(X86 *RECOMP_CTX c) {
    {   /* 009cd3b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd3b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cd3b0u; recomp_jump(c, 0x9cd3b5u); return;
}
__attribute__((noinline)) void fn_009cd3b5(X86 *RECOMP_CTX c) {
    wr32(0xb49bb0u, (uint32_t)(c->r[0]));  /* 009cd3b5 MOV dword ptr [0xb49bb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd3ba RET */
}
__attribute__((noinline)) void fn_009cd3c0(X86 *RECOMP_CTX c) {
    {   /* 009cd3c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd3c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cd3c0u; recomp_jump(c, 0x9cd3c5u); return;
}
__attribute__((noinline)) void fn_009cd3c5(X86 *RECOMP_CTX c) {
    wr32(0xb49bc0u, (uint32_t)(c->r[0]));  /* 009cd3c5 MOV dword ptr [0xb49bc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd3ca RET */
}
__attribute__((noinline)) void fn_009cd3d0(X86 *RECOMP_CTX c) {
    {   /* 009cd3d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd3d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cd3d0u; recomp_jump(c, 0x9cd3d5u); return;
}
bool unit_009c8b05(X86* c, uint32_t va) {
    switch (va) {
    case 0x9c8b05: fn_009c8b05(c); return true;
    case 0x9c8b10: fn_009c8b10(c); return true;
    case 0x9c8b15: fn_009c8b15(c); return true;
    case 0x9c8b20: fn_009c8b20(c); return true;
    case 0x9c8b25: fn_009c8b25(c); return true;
    case 0x9c8b30: fn_009c8b30(c); return true;
    case 0x9c8b35: fn_009c8b35(c); return true;
    case 0x9c8b40: fn_009c8b40(c); return true;
    case 0x9c8b45: fn_009c8b45(c); return true;
    case 0x9c8b50: fn_009c8b50(c); return true;
    case 0x9c8b55: fn_009c8b55(c); return true;
    case 0x9c8b60: fn_009c8b60(c); return true;
    case 0x9c8b65: fn_009c8b65(c); return true;
    case 0x9c8b70: fn_009c8b70(c); return true;
    case 0x9c8b75: fn_009c8b75(c); return true;
    case 0x9c8b80: fn_009c8b80(c); return true;
    case 0x9c8b85: fn_009c8b85(c); return true;
    case 0x9c8b90: fn_009c8b90(c); return true;
    case 0x9c8b95: fn_009c8b95(c); return true;
    case 0x9c8ba0: fn_009c8ba0(c); return true;
    case 0x9c8ba5: fn_009c8ba5(c); return true;
    case 0x9c8bb0: fn_009c8bb0(c); return true;
    case 0x9c8bb5: fn_009c8bb5(c); return true;
    case 0x9c8bc0: fn_009c8bc0(c); return true;
    case 0x9c8bc5: fn_009c8bc5(c); return true;
    case 0x9c8bd0: fn_009c8bd0(c); return true;
    case 0x9c8bd5: fn_009c8bd5(c); return true;
    case 0x9c8be0: fn_009c8be0(c); return true;
    case 0x9c8bf0: fn_009c8bf0(c); return true;
    case 0x9c8bf5: fn_009c8bf5(c); return true;
    case 0x9c8c00: fn_009c8c00(c); return true;
    case 0x9c8c05: fn_009c8c05(c); return true;
    case 0x9c8c10: fn_009c8c10(c); return true;
    case 0x9c8c15: fn_009c8c15(c); return true;
    case 0x9c8c20: fn_009c8c20(c); return true;
    case 0x9c8c25: fn_009c8c25(c); return true;
    case 0x9c8c30: fn_009c8c30(c); return true;
    case 0x9c8c35: fn_009c8c35(c); return true;
    case 0x9c8c40: fn_009c8c40(c); return true;
    case 0x9c8c45: fn_009c8c45(c); return true;
    case 0x9c8c50: fn_009c8c50(c); return true;
    case 0x9c8c55: fn_009c8c55(c); return true;
    case 0x9c8c60: fn_009c8c60(c); return true;
    case 0x9c8c65: fn_009c8c65(c); return true;
    case 0x9c8c70: fn_009c8c70(c); return true;
    case 0x9c8c75: fn_009c8c75(c); return true;
    case 0x9c8c80: fn_009c8c80(c); return true;
    case 0x9c8c85: fn_009c8c85(c); return true;
    case 0x9c8c90: fn_009c8c90(c); return true;
    case 0x9c8c95: fn_009c8c95(c); return true;
    case 0x9c8ca0: fn_009c8ca0(c); return true;
    case 0x9c8ca5: fn_009c8ca5(c); return true;
    case 0x9c8cb0: fn_009c8cb0(c); return true;
    case 0x9c8cb5: fn_009c8cb5(c); return true;
    case 0x9c8cc0: fn_009c8cc0(c); return true;
    case 0x9c8cc5: fn_009c8cc5(c); return true;
    case 0x9c8cd0: fn_009c8cd0(c); return true;
    case 0x9c8cd5: fn_009c8cd5(c); return true;
    case 0x9c8ce0: fn_009c8ce0(c); return true;
    case 0x9c8ce5: fn_009c8ce5(c); return true;
    case 0x9c8cf0: fn_009c8cf0(c); return true;
    case 0x9c8cf5: fn_009c8cf5(c); return true;
    case 0x9c8d00: fn_009c8d00(c); return true;
    case 0x9c8d05: fn_009c8d05(c); return true;
    case 0x9c8d10: fn_009c8d10(c); return true;
    case 0x9c8d15: fn_009c8d15(c); return true;
    case 0x9c8d20: fn_009c8d20(c); return true;
    case 0x9c8d25: fn_009c8d25(c); return true;
    case 0x9c8d30: fn_009c8d30(c); return true;
    case 0x9c8d35: fn_009c8d35(c); return true;
    case 0x9c8d40: fn_009c8d40(c); return true;
    case 0x9c8d50: fn_009c8d50(c); return true;
    case 0x9c8d80: fn_009c8d80(c); return true;
    case 0x9c8d85: fn_009c8d85(c); return true;
    case 0x9c8d90: fn_009c8d90(c); return true;
    case 0x9c8d95: fn_009c8d95(c); return true;
    case 0x9c8da0: fn_009c8da0(c); return true;
    case 0x9c8da5: fn_009c8da5(c); return true;
    case 0x9c8db0: fn_009c8db0(c); return true;
    case 0x9c8db5: fn_009c8db5(c); return true;
    case 0x9c8dc0: fn_009c8dc0(c); return true;
    case 0x9c8dc5: fn_009c8dc5(c); return true;
    case 0x9c8dd0: fn_009c8dd0(c); return true;
    case 0x9c8dd5: fn_009c8dd5(c); return true;
    case 0x9c8de0: fn_009c8de0(c); return true;
    case 0x9c8de5: fn_009c8de5(c); return true;
    case 0x9c8df0: fn_009c8df0(c); return true;
    case 0x9c8df5: fn_009c8df5(c); return true;
    case 0x9c8e00: fn_009c8e00(c); return true;
    case 0x9c8e05: fn_009c8e05(c); return true;
    case 0x9c8e10: fn_009c8e10(c); return true;
    case 0x9c8e15: fn_009c8e15(c); return true;
    case 0x9c8e20: fn_009c8e20(c); return true;
    case 0x9c8e25: fn_009c8e25(c); return true;
    case 0x9c8e30: fn_009c8e30(c); return true;
    case 0x9c8e35: fn_009c8e35(c); return true;
    case 0x9c8e40: fn_009c8e40(c); return true;
    case 0x9c8e45: fn_009c8e45(c); return true;
    case 0x9c8e50: fn_009c8e50(c); return true;
    case 0x9c8e55: fn_009c8e55(c); return true;
    case 0x9c8e60: fn_009c8e60(c); return true;
    case 0x9c8e65: fn_009c8e65(c); return true;
    case 0x9c8e70: fn_009c8e70(c); return true;
    case 0x9c8e75: fn_009c8e75(c); return true;
    case 0x9c8e80: fn_009c8e80(c); return true;
    case 0x9c8e85: fn_009c8e85(c); return true;
    case 0x9c8e90: fn_009c8e90(c); return true;
    case 0x9c8e95: fn_009c8e95(c); return true;
    case 0x9c8ea0: fn_009c8ea0(c); return true;
    case 0x9c8ea5: fn_009c8ea5(c); return true;
    case 0x9c8eb0: fn_009c8eb0(c); return true;
    case 0x9c8eb5: fn_009c8eb5(c); return true;
    case 0x9c8ec0: fn_009c8ec0(c); return true;
    case 0x9c8ec5: fn_009c8ec5(c); return true;
    case 0x9c8ed0: fn_009c8ed0(c); return true;
    case 0x9c8ee0: fn_009c8ee0(c); return true;
    case 0x9c8ee5: fn_009c8ee5(c); return true;
    case 0x9c8ef0: fn_009c8ef0(c); return true;
    case 0x9c8ef5: fn_009c8ef5(c); return true;
    case 0x9c8f00: fn_009c8f00(c); return true;
    case 0x9c8f05: fn_009c8f05(c); return true;
    case 0x9c8f10: fn_009c8f10(c); return true;
    case 0x9c8f15: fn_009c8f15(c); return true;
    case 0x9c8f20: fn_009c8f20(c); return true;
    case 0x9c8f25: fn_009c8f25(c); return true;
    case 0x9c8f30: fn_009c8f30(c); return true;
    case 0x9c8f35: fn_009c8f35(c); return true;
    case 0x9c8f40: fn_009c8f40(c); return true;
    case 0x9c8f45: fn_009c8f45(c); return true;
    case 0x9c8f50: fn_009c8f50(c); return true;
    case 0x9c8f55: fn_009c8f55(c); return true;
    case 0x9c8f60: fn_009c8f60(c); return true;
    case 0x9c8f65: fn_009c8f65(c); return true;
    case 0x9c8f70: fn_009c8f70(c); return true;
    case 0x9c8f75: fn_009c8f75(c); return true;
    case 0x9c8f80: fn_009c8f80(c); return true;
    case 0x9c8f85: fn_009c8f85(c); return true;
    case 0x9c8f90: fn_009c8f90(c); return true;
    case 0x9c8f95: fn_009c8f95(c); return true;
    case 0x9c8fa0: fn_009c8fa0(c); return true;
    case 0x9c8fa5: fn_009c8fa5(c); return true;
    case 0x9c8fb0: fn_009c8fb0(c); return true;
    case 0x9c8fb5: fn_009c8fb5(c); return true;
    case 0x9c8fc0: fn_009c8fc0(c); return true;
    case 0x9c8fc5: fn_009c8fc5(c); return true;
    case 0x9c8fd0: fn_009c8fd0(c); return true;
    case 0x9c8fd5: fn_009c8fd5(c); return true;
    case 0x9c8fe0: fn_009c8fe0(c); return true;
    case 0x9c8fe5: fn_009c8fe5(c); return true;
    case 0x9c8ff0: fn_009c8ff0(c); return true;
    case 0x9c8ff5: fn_009c8ff5(c); return true;
    case 0x9c9000: fn_009c9000(c); return true;
    case 0x9c9005: fn_009c9005(c); return true;
    case 0x9c9010: fn_009c9010(c); return true;
    case 0x9c9015: fn_009c9015(c); return true;
    case 0x9c9020: fn_009c9020(c); return true;
    case 0x9c9025: fn_009c9025(c); return true;
    case 0x9c9030: fn_009c9030(c); return true;
    case 0x9c9040: fn_009c9040(c); return true;
    case 0x9c9045: fn_009c9045(c); return true;
    case 0x9c9050: fn_009c9050(c); return true;
    case 0x9c9055: fn_009c9055(c); return true;
    case 0x9c9060: fn_009c9060(c); return true;
    case 0x9c9065: fn_009c9065(c); return true;
    case 0x9c9070: fn_009c9070(c); return true;
    case 0x9c9075: fn_009c9075(c); return true;
    case 0x9c9080: fn_009c9080(c); return true;
    case 0x9c9085: fn_009c9085(c); return true;
    case 0x9c9090: fn_009c9090(c); return true;
    case 0x9c9095: fn_009c9095(c); return true;
    case 0x9c90a0: fn_009c90a0(c); return true;
    case 0x9c90a5: fn_009c90a5(c); return true;
    case 0x9c90b0: fn_009c90b0(c); return true;
    case 0x9c90b5: fn_009c90b5(c); return true;
    case 0x9c90c0: fn_009c90c0(c); return true;
    case 0x9c90c5: fn_009c90c5(c); return true;
    case 0x9c90d0: fn_009c90d0(c); return true;
    case 0x9c90d5: fn_009c90d5(c); return true;
    case 0x9c90e0: fn_009c90e0(c); return true;
    case 0x9c90e5: fn_009c90e5(c); return true;
    case 0x9c90f0: fn_009c90f0(c); return true;
    case 0x9c90f5: fn_009c90f5(c); return true;
    case 0x9c9100: fn_009c9100(c); return true;
    case 0x9c9105: fn_009c9105(c); return true;
    case 0x9c9110: fn_009c9110(c); return true;
    case 0x9c9115: fn_009c9115(c); return true;
    case 0x9c9120: fn_009c9120(c); return true;
    case 0x9c9125: fn_009c9125(c); return true;
    case 0x9c9130: fn_009c9130(c); return true;
    case 0x9c9135: fn_009c9135(c); return true;
    case 0x9c9140: fn_009c9140(c); return true;
    case 0x9c9145: fn_009c9145(c); return true;
    case 0x9c9150: fn_009c9150(c); return true;
    case 0x9c9155: fn_009c9155(c); return true;
    case 0x9c9160: fn_009c9160(c); return true;
    case 0x9c9165: fn_009c9165(c); return true;
    case 0x9c9170: fn_009c9170(c); return true;
    case 0x9c9175: fn_009c9175(c); return true;
    case 0x9c9180: fn_009c9180(c); return true;
    case 0x9c9185: fn_009c9185(c); return true;
    case 0x9c9190: fn_009c9190(c); return true;
    case 0x9c91a0: fn_009c91a0(c); return true;
    case 0x9c91a5: fn_009c91a5(c); return true;
    case 0x9c91b0: fn_009c91b0(c); return true;
    case 0x9c91b5: fn_009c91b5(c); return true;
    case 0x9c91c0: fn_009c91c0(c); return true;
    case 0x9c91c5: fn_009c91c5(c); return true;
    case 0x9c91d0: fn_009c91d0(c); return true;
    case 0x9c91d5: fn_009c91d5(c); return true;
    case 0x9c91e0: fn_009c91e0(c); return true;
    case 0x9c91e5: fn_009c91e5(c); return true;
    case 0x9c91f0: fn_009c91f0(c); return true;
    case 0x9c91f5: fn_009c91f5(c); return true;
    case 0x9c9200: fn_009c9200(c); return true;
    case 0x9c9205: fn_009c9205(c); return true;
    case 0x9c9210: fn_009c9210(c); return true;
    case 0x9c9215: fn_009c9215(c); return true;
    case 0x9c9220: fn_009c9220(c); return true;
    case 0x9c9225: fn_009c9225(c); return true;
    case 0x9c9230: fn_009c9230(c); return true;
    case 0x9c9235: fn_009c9235(c); return true;
    case 0x9c9240: fn_009c9240(c); return true;
    case 0x9c9245: fn_009c9245(c); return true;
    case 0x9c9250: fn_009c9250(c); return true;
    case 0x9c9255: fn_009c9255(c); return true;
    case 0x9c9260: fn_009c9260(c); return true;
    case 0x9c9265: fn_009c9265(c); return true;
    case 0x9c9270: fn_009c9270(c); return true;
    case 0x9c9275: fn_009c9275(c); return true;
    case 0x9c9280: fn_009c9280(c); return true;
    case 0x9c9285: fn_009c9285(c); return true;
    case 0x9c9290: fn_009c9290(c); return true;
    case 0x9c9295: fn_009c9295(c); return true;
    case 0x9c92a0: fn_009c92a0(c); return true;
    case 0x9c92a5: fn_009c92a5(c); return true;
    case 0x9c92b0: fn_009c92b0(c); return true;
    case 0x9c92b5: fn_009c92b5(c); return true;
    case 0x9c92c0: fn_009c92c0(c); return true;
    case 0x9c92c5: fn_009c92c5(c); return true;
    case 0x9c92d0: fn_009c92d0(c); return true;
    case 0x9c92d5: fn_009c92d5(c); return true;
    case 0x9c92e0: fn_009c92e0(c); return true;
    case 0x9c92e5: fn_009c92e5(c); return true;
    case 0x9c92f0: fn_009c92f0(c); return true;
    case 0x9c9300: fn_009c9300(c); return true;
    case 0x9c9305: fn_009c9305(c); return true;
    case 0x9c9310: fn_009c9310(c); return true;
    case 0x9c9315: fn_009c9315(c); return true;
    case 0x9c9320: fn_009c9320(c); return true;
    case 0x9c9325: fn_009c9325(c); return true;
    case 0x9c9330: fn_009c9330(c); return true;
    case 0x9c9335: fn_009c9335(c); return true;
    case 0x9c9340: fn_009c9340(c); return true;
    case 0x9c9345: fn_009c9345(c); return true;
    case 0x9c9350: fn_009c9350(c); return true;
    case 0x9c9355: fn_009c9355(c); return true;
    case 0x9c9360: fn_009c9360(c); return true;
    case 0x9c9365: fn_009c9365(c); return true;
    case 0x9c9370: fn_009c9370(c); return true;
    case 0x9c9375: fn_009c9375(c); return true;
    case 0x9c9380: fn_009c9380(c); return true;
    case 0x9c9385: fn_009c9385(c); return true;
    case 0x9c9390: fn_009c9390(c); return true;
    case 0x9c9395: fn_009c9395(c); return true;
    case 0x9c93a0: fn_009c93a0(c); return true;
    case 0x9c93a5: fn_009c93a5(c); return true;
    case 0x9c93b0: fn_009c93b0(c); return true;
    case 0x9c93b5: fn_009c93b5(c); return true;
    case 0x9c93c0: fn_009c93c0(c); return true;
    case 0x9c93c5: fn_009c93c5(c); return true;
    case 0x9c93d0: fn_009c93d0(c); return true;
    case 0x9c93d5: fn_009c93d5(c); return true;
    case 0x9c93e0: fn_009c93e0(c); return true;
    case 0x9c93e5: fn_009c93e5(c); return true;
    case 0x9c93f0: fn_009c93f0(c); return true;
    case 0x9c93f5: fn_009c93f5(c); return true;
    case 0x9c9400: fn_009c9400(c); return true;
    case 0x9c9405: fn_009c9405(c); return true;
    case 0x9c9410: fn_009c9410(c); return true;
    case 0x9c9415: fn_009c9415(c); return true;
    case 0x9c9420: fn_009c9420(c); return true;
    case 0x9c9425: fn_009c9425(c); return true;
    case 0x9c9430: fn_009c9430(c); return true;
    case 0x9c9435: fn_009c9435(c); return true;
    case 0x9c9440: fn_009c9440(c); return true;
    case 0x9c9445: fn_009c9445(c); return true;
    case 0x9c9450: fn_009c9450(c); return true;
    case 0x9c9460: fn_009c9460(c); return true;
    case 0x9c9465: fn_009c9465(c); return true;
    case 0x9c9470: fn_009c9470(c); return true;
    case 0x9c9475: fn_009c9475(c); return true;
    case 0x9c9480: fn_009c9480(c); return true;
    case 0x9c9485: fn_009c9485(c); return true;
    case 0x9c9490: fn_009c9490(c); return true;
    case 0x9c9495: fn_009c9495(c); return true;
    case 0x9c94a0: fn_009c94a0(c); return true;
    case 0x9c94a5: fn_009c94a5(c); return true;
    case 0x9c94b0: fn_009c94b0(c); return true;
    case 0x9c94b5: fn_009c94b5(c); return true;
    case 0x9c94c0: fn_009c94c0(c); return true;
    case 0x9c94c5: fn_009c94c5(c); return true;
    case 0x9c94d0: fn_009c94d0(c); return true;
    case 0x9c94d5: fn_009c94d5(c); return true;
    case 0x9c94e0: fn_009c94e0(c); return true;
    case 0x9c94e5: fn_009c94e5(c); return true;
    case 0x9c94f0: fn_009c94f0(c); return true;
    case 0x9c94f5: fn_009c94f5(c); return true;
    case 0x9c9500: fn_009c9500(c); return true;
    case 0x9c9505: fn_009c9505(c); return true;
    case 0x9c9510: fn_009c9510(c); return true;
    case 0x9c9515: fn_009c9515(c); return true;
    case 0x9c9520: fn_009c9520(c); return true;
    case 0x9c9525: fn_009c9525(c); return true;
    case 0x9c9530: fn_009c9530(c); return true;
    case 0x9c9535: fn_009c9535(c); return true;
    case 0x9c9540: fn_009c9540(c); return true;
    case 0x9c9545: fn_009c9545(c); return true;
    case 0x9c9550: fn_009c9550(c); return true;
    case 0x9c9555: fn_009c9555(c); return true;
    case 0x9c9560: fn_009c9560(c); return true;
    case 0x9c9565: fn_009c9565(c); return true;
    case 0x9c9570: fn_009c9570(c); return true;
    case 0x9c9575: fn_009c9575(c); return true;
    case 0x9c9580: fn_009c9580(c); return true;
    case 0x9c9585: fn_009c9585(c); return true;
    case 0x9c9590: fn_009c9590(c); return true;
    case 0x9c9595: fn_009c9595(c); return true;
    case 0x9c95a0: fn_009c95a0(c); return true;
    case 0x9c95a5: fn_009c95a5(c); return true;
    case 0x9c95b0: fn_009c95b0(c); return true;
    case 0x9c95c0: fn_009c95c0(c); return true;
    case 0x9c95c5: fn_009c95c5(c); return true;
    case 0x9c95d0: fn_009c95d0(c); return true;
    case 0x9c95d5: fn_009c95d5(c); return true;
    case 0x9c95e0: fn_009c95e0(c); return true;
    case 0x9c95e5: fn_009c95e5(c); return true;
    case 0x9c95f0: fn_009c95f0(c); return true;
    case 0x9c95f5: fn_009c95f5(c); return true;
    case 0x9c9600: fn_009c9600(c); return true;
    case 0x9c9605: fn_009c9605(c); return true;
    case 0x9c9610: fn_009c9610(c); return true;
    case 0x9c9615: fn_009c9615(c); return true;
    case 0x9c9620: fn_009c9620(c); return true;
    case 0x9c9625: fn_009c9625(c); return true;
    case 0x9c9630: fn_009c9630(c); return true;
    case 0x9c9635: fn_009c9635(c); return true;
    case 0x9c9640: fn_009c9640(c); return true;
    case 0x9c9645: fn_009c9645(c); return true;
    case 0x9c9650: fn_009c9650(c); return true;
    case 0x9c9655: fn_009c9655(c); return true;
    case 0x9c9660: fn_009c9660(c); return true;
    case 0x9c9665: fn_009c9665(c); return true;
    case 0x9c9670: fn_009c9670(c); return true;
    case 0x9c9675: fn_009c9675(c); return true;
    case 0x9c9680: fn_009c9680(c); return true;
    case 0x9c9685: fn_009c9685(c); return true;
    case 0x9c9690: fn_009c9690(c); return true;
    case 0x9c9695: fn_009c9695(c); return true;
    case 0x9c96a0: fn_009c96a0(c); return true;
    case 0x9c96a5: fn_009c96a5(c); return true;
    case 0x9c96b0: fn_009c96b0(c); return true;
    case 0x9c96b5: fn_009c96b5(c); return true;
    case 0x9c96c0: fn_009c96c0(c); return true;
    case 0x9c96c5: fn_009c96c5(c); return true;
    case 0x9c96d0: fn_009c96d0(c); return true;
    case 0x9c96d5: fn_009c96d5(c); return true;
    case 0x9c96e0: fn_009c96e0(c); return true;
    case 0x9c96e5: fn_009c96e5(c); return true;
    case 0x9c96f0: fn_009c96f0(c); return true;
    case 0x9c96f5: fn_009c96f5(c); return true;
    case 0x9c9700: fn_009c9700(c); return true;
    case 0x9c9705: fn_009c9705(c); return true;
    case 0x9c9710: fn_009c9710(c); return true;
    case 0x9c9720: fn_009c9720(c); return true;
    case 0x9c9725: fn_009c9725(c); return true;
    case 0x9c9730: fn_009c9730(c); return true;
    case 0x9c9735: fn_009c9735(c); return true;
    case 0x9c9740: fn_009c9740(c); return true;
    case 0x9c9745: fn_009c9745(c); return true;
    case 0x9c9750: fn_009c9750(c); return true;
    case 0x9c9755: fn_009c9755(c); return true;
    case 0x9c9760: fn_009c9760(c); return true;
    case 0x9c9765: fn_009c9765(c); return true;
    case 0x9c9770: fn_009c9770(c); return true;
    case 0x9c9775: fn_009c9775(c); return true;
    case 0x9c9780: fn_009c9780(c); return true;
    case 0x9c9785: fn_009c9785(c); return true;
    case 0x9c9790: fn_009c9790(c); return true;
    case 0x9c9795: fn_009c9795(c); return true;
    case 0x9c97a0: fn_009c97a0(c); return true;
    case 0x9c97a5: fn_009c97a5(c); return true;
    case 0x9c97b0: fn_009c97b0(c); return true;
    case 0x9c97b5: fn_009c97b5(c); return true;
    case 0x9c97c0: fn_009c97c0(c); return true;
    case 0x9c97c5: fn_009c97c5(c); return true;
    case 0x9c97d0: fn_009c97d0(c); return true;
    case 0x9c97d5: fn_009c97d5(c); return true;
    case 0x9c97e0: fn_009c97e0(c); return true;
    case 0x9c97e5: fn_009c97e5(c); return true;
    case 0x9c97f0: fn_009c97f0(c); return true;
    case 0x9c97f5: fn_009c97f5(c); return true;
    case 0x9c9800: fn_009c9800(c); return true;
    case 0x9c9805: fn_009c9805(c); return true;
    case 0x9c9810: fn_009c9810(c); return true;
    case 0x9c9815: fn_009c9815(c); return true;
    case 0x9c9820: fn_009c9820(c); return true;
    case 0x9c9825: fn_009c9825(c); return true;
    case 0x9c9830: fn_009c9830(c); return true;
    case 0x9c9835: fn_009c9835(c); return true;
    case 0x9c9840: fn_009c9840(c); return true;
    case 0x9c9845: fn_009c9845(c); return true;
    case 0x9c9850: fn_009c9850(c); return true;
    case 0x9c9855: fn_009c9855(c); return true;
    case 0x9c9860: fn_009c9860(c); return true;
    case 0x9c9865: fn_009c9865(c); return true;
    case 0x9c9870: fn_009c9870(c); return true;
    case 0x9c9880: fn_009c9880(c); return true;
    case 0x9c9885: fn_009c9885(c); return true;
    case 0x9c9890: fn_009c9890(c); return true;
    case 0x9c9895: fn_009c9895(c); return true;
    case 0x9c98a0: fn_009c98a0(c); return true;
    case 0x9c98a5: fn_009c98a5(c); return true;
    case 0x9c98b0: fn_009c98b0(c); return true;
    case 0x9c98b5: fn_009c98b5(c); return true;
    case 0x9c98c0: fn_009c98c0(c); return true;
    case 0x9c98c5: fn_009c98c5(c); return true;
    case 0x9c98d0: fn_009c98d0(c); return true;
    case 0x9c98d5: fn_009c98d5(c); return true;
    case 0x9c98e0: fn_009c98e0(c); return true;
    case 0x9c98e5: fn_009c98e5(c); return true;
    case 0x9c98f0: fn_009c98f0(c); return true;
    case 0x9c98f5: fn_009c98f5(c); return true;
    case 0x9c9900: fn_009c9900(c); return true;
    case 0x9c9905: fn_009c9905(c); return true;
    case 0x9c9910: fn_009c9910(c); return true;
    case 0x9c9915: fn_009c9915(c); return true;
    case 0x9c9920: fn_009c9920(c); return true;
    case 0x9c9925: fn_009c9925(c); return true;
    case 0x9c9930: fn_009c9930(c); return true;
    case 0x9c9935: fn_009c9935(c); return true;
    case 0x9c9940: fn_009c9940(c); return true;
    case 0x9c9945: fn_009c9945(c); return true;
    case 0x9c9950: fn_009c9950(c); return true;
    case 0x9c9955: fn_009c9955(c); return true;
    case 0x9c9960: fn_009c9960(c); return true;
    case 0x9c9965: fn_009c9965(c); return true;
    case 0x9c9970: fn_009c9970(c); return true;
    case 0x9c9975: fn_009c9975(c); return true;
    case 0x9c9980: fn_009c9980(c); return true;
    case 0x9c9985: fn_009c9985(c); return true;
    case 0x9c9990: fn_009c9990(c); return true;
    case 0x9c9995: fn_009c9995(c); return true;
    case 0x9c99a0: fn_009c99a0(c); return true;
    case 0x9c99a5: fn_009c99a5(c); return true;
    case 0x9c99b0: fn_009c99b0(c); return true;
    case 0x9c99b5: fn_009c99b5(c); return true;
    case 0x9c99c0: fn_009c99c0(c); return true;
    case 0x9c99c5: fn_009c99c5(c); return true;
    case 0x9c99d0: fn_009c99d0(c); return true;
    case 0x9c99e0: fn_009c99e0(c); return true;
    case 0x9c99e5: fn_009c99e5(c); return true;
    case 0x9c99f0: fn_009c99f0(c); return true;
    case 0x9c99f5: fn_009c99f5(c); return true;
    case 0x9c9a00: fn_009c9a00(c); return true;
    case 0x9c9a05: fn_009c9a05(c); return true;
    case 0x9c9a10: fn_009c9a10(c); return true;
    case 0x9c9a15: fn_009c9a15(c); return true;
    case 0x9c9a20: fn_009c9a20(c); return true;
    case 0x9c9a25: fn_009c9a25(c); return true;
    case 0x9c9a30: fn_009c9a30(c); return true;
    case 0x9c9a35: fn_009c9a35(c); return true;
    case 0x9c9a40: fn_009c9a40(c); return true;
    case 0x9c9a45: fn_009c9a45(c); return true;
    case 0x9c9a50: fn_009c9a50(c); return true;
    case 0x9c9a55: fn_009c9a55(c); return true;
    case 0x9c9a60: fn_009c9a60(c); return true;
    case 0x9c9a65: fn_009c9a65(c); return true;
    case 0x9c9a70: fn_009c9a70(c); return true;
    case 0x9c9a75: fn_009c9a75(c); return true;
    case 0x9c9a80: fn_009c9a80(c); return true;
    case 0x9c9a85: fn_009c9a85(c); return true;
    case 0x9c9a90: fn_009c9a90(c); return true;
    case 0x9c9a95: fn_009c9a95(c); return true;
    case 0x9c9aa0: fn_009c9aa0(c); return true;
    case 0x9c9aa5: fn_009c9aa5(c); return true;
    case 0x9c9ab0: fn_009c9ab0(c); return true;
    case 0x9c9ab5: fn_009c9ab5(c); return true;
    case 0x9c9ac0: fn_009c9ac0(c); return true;
    case 0x9c9ac5: fn_009c9ac5(c); return true;
    case 0x9c9ad0: fn_009c9ad0(c); return true;
    case 0x9c9ad5: fn_009c9ad5(c); return true;
    case 0x9c9ae0: fn_009c9ae0(c); return true;
    case 0x9c9ae5: fn_009c9ae5(c); return true;
    case 0x9c9af0: fn_009c9af0(c); return true;
    case 0x9c9af5: fn_009c9af5(c); return true;
    case 0x9c9b00: fn_009c9b00(c); return true;
    case 0x9c9b05: fn_009c9b05(c); return true;
    case 0x9c9b10: fn_009c9b10(c); return true;
    case 0x9c9b15: fn_009c9b15(c); return true;
    case 0x9c9b20: fn_009c9b20(c); return true;
    case 0x9c9b25: fn_009c9b25(c); return true;
    case 0x9c9b30: fn_009c9b30(c); return true;
    case 0x9c9b40: fn_009c9b40(c); return true;
    case 0x9c9b45: fn_009c9b45(c); return true;
    case 0x9c9b50: fn_009c9b50(c); return true;
    case 0x9c9b55: fn_009c9b55(c); return true;
    case 0x9c9b60: fn_009c9b60(c); return true;
    case 0x9c9b65: fn_009c9b65(c); return true;
    case 0x9c9b70: fn_009c9b70(c); return true;
    case 0x9c9b75: fn_009c9b75(c); return true;
    case 0x9c9b80: fn_009c9b80(c); return true;
    case 0x9c9b85: fn_009c9b85(c); return true;
    case 0x9c9b90: fn_009c9b90(c); return true;
    case 0x9c9b95: fn_009c9b95(c); return true;
    case 0x9c9ba0: fn_009c9ba0(c); return true;
    case 0x9c9ba5: fn_009c9ba5(c); return true;
    case 0x9c9bb0: fn_009c9bb0(c); return true;
    case 0x9c9bb5: fn_009c9bb5(c); return true;
    case 0x9c9bc0: fn_009c9bc0(c); return true;
    case 0x9c9bc5: fn_009c9bc5(c); return true;
    case 0x9c9bd0: fn_009c9bd0(c); return true;
    case 0x9c9bd5: fn_009c9bd5(c); return true;
    case 0x9c9be0: fn_009c9be0(c); return true;
    case 0x9c9be5: fn_009c9be5(c); return true;
    case 0x9c9bf0: fn_009c9bf0(c); return true;
    case 0x9c9bf5: fn_009c9bf5(c); return true;
    case 0x9c9c00: fn_009c9c00(c); return true;
    case 0x9c9c05: fn_009c9c05(c); return true;
    case 0x9c9c10: fn_009c9c10(c); return true;
    case 0x9c9c15: fn_009c9c15(c); return true;
    case 0x9c9c20: fn_009c9c20(c); return true;
    case 0x9c9c25: fn_009c9c25(c); return true;
    case 0x9c9c30: fn_009c9c30(c); return true;
    case 0x9c9c35: fn_009c9c35(c); return true;
    case 0x9c9c40: fn_009c9c40(c); return true;
    case 0x9c9c45: fn_009c9c45(c); return true;
    case 0x9c9c50: fn_009c9c50(c); return true;
    case 0x9c9c55: fn_009c9c55(c); return true;
    case 0x9c9c60: fn_009c9c60(c); return true;
    case 0x9c9c65: fn_009c9c65(c); return true;
    case 0x9c9c70: fn_009c9c70(c); return true;
    case 0x9c9c75: fn_009c9c75(c); return true;
    case 0x9c9c80: fn_009c9c80(c); return true;
    case 0x9c9c85: fn_009c9c85(c); return true;
    case 0x9c9c90: fn_009c9c90(c); return true;
    case 0x9c9ca0: fn_009c9ca0(c); return true;
    case 0x9c9ca5: fn_009c9ca5(c); return true;
    case 0x9c9cb0: fn_009c9cb0(c); return true;
    case 0x9c9cb5: fn_009c9cb5(c); return true;
    case 0x9c9cc0: fn_009c9cc0(c); return true;
    case 0x9c9cc5: fn_009c9cc5(c); return true;
    case 0x9c9cd0: fn_009c9cd0(c); return true;
    case 0x9c9cd5: fn_009c9cd5(c); return true;
    case 0x9c9ce0: fn_009c9ce0(c); return true;
    case 0x9c9ce5: fn_009c9ce5(c); return true;
    case 0x9c9cf0: fn_009c9cf0(c); return true;
    case 0x9c9cf5: fn_009c9cf5(c); return true;
    case 0x9c9d00: fn_009c9d00(c); return true;
    case 0x9c9d05: fn_009c9d05(c); return true;
    case 0x9c9d10: fn_009c9d10(c); return true;
    case 0x9c9d15: fn_009c9d15(c); return true;
    case 0x9c9d20: fn_009c9d20(c); return true;
    case 0x9c9d25: fn_009c9d25(c); return true;
    case 0x9c9d30: fn_009c9d30(c); return true;
    case 0x9c9d35: fn_009c9d35(c); return true;
    case 0x9c9d40: fn_009c9d40(c); return true;
    case 0x9c9d45: fn_009c9d45(c); return true;
    case 0x9c9d50: fn_009c9d50(c); return true;
    case 0x9c9d55: fn_009c9d55(c); return true;
    case 0x9c9d60: fn_009c9d60(c); return true;
    case 0x9c9d65: fn_009c9d65(c); return true;
    case 0x9c9d70: fn_009c9d70(c); return true;
    case 0x9c9d75: fn_009c9d75(c); return true;
    case 0x9c9d80: fn_009c9d80(c); return true;
    case 0x9c9d85: fn_009c9d85(c); return true;
    case 0x9c9d90: fn_009c9d90(c); return true;
    case 0x9c9d95: fn_009c9d95(c); return true;
    case 0x9c9da0: fn_009c9da0(c); return true;
    case 0x9c9da5: fn_009c9da5(c); return true;
    case 0x9c9db0: fn_009c9db0(c); return true;
    case 0x9c9db5: fn_009c9db5(c); return true;
    case 0x9c9dc0: fn_009c9dc0(c); return true;
    case 0x9c9dc5: fn_009c9dc5(c); return true;
    case 0x9c9dd0: fn_009c9dd0(c); return true;
    case 0x9c9dd5: fn_009c9dd5(c); return true;
    case 0x9c9de0: fn_009c9de0(c); return true;
    case 0x9c9de5: fn_009c9de5(c); return true;
    case 0x9c9df0: fn_009c9df0(c); return true;
    case 0x9c9e00: fn_009c9e00(c); return true;
    case 0x9c9e05: fn_009c9e05(c); return true;
    case 0x9c9e10: fn_009c9e10(c); return true;
    case 0x9c9e15: fn_009c9e15(c); return true;
    case 0x9c9e20: fn_009c9e20(c); return true;
    case 0x9c9e25: fn_009c9e25(c); return true;
    case 0x9c9e30: fn_009c9e30(c); return true;
    case 0x9c9e35: fn_009c9e35(c); return true;
    case 0x9c9e40: fn_009c9e40(c); return true;
    case 0x9c9e45: fn_009c9e45(c); return true;
    case 0x9c9e50: fn_009c9e50(c); return true;
    case 0x9c9e55: fn_009c9e55(c); return true;
    case 0x9c9e60: fn_009c9e60(c); return true;
    case 0x9c9e65: fn_009c9e65(c); return true;
    case 0x9c9e70: fn_009c9e70(c); return true;
    case 0x9c9e75: fn_009c9e75(c); return true;
    case 0x9c9e80: fn_009c9e80(c); return true;
    case 0x9c9e85: fn_009c9e85(c); return true;
    case 0x9c9e90: fn_009c9e90(c); return true;
    case 0x9c9e95: fn_009c9e95(c); return true;
    case 0x9c9ea0: fn_009c9ea0(c); return true;
    case 0x9c9ea5: fn_009c9ea5(c); return true;
    case 0x9c9eb0: fn_009c9eb0(c); return true;
    case 0x9c9eb5: fn_009c9eb5(c); return true;
    case 0x9c9ec0: fn_009c9ec0(c); return true;
    case 0x9c9ec5: fn_009c9ec5(c); return true;
    case 0x9c9ed0: fn_009c9ed0(c); return true;
    case 0x9c9ed5: fn_009c9ed5(c); return true;
    case 0x9c9ee0: fn_009c9ee0(c); return true;
    case 0x9c9ee5: fn_009c9ee5(c); return true;
    case 0x9c9ef0: fn_009c9ef0(c); return true;
    case 0x9c9ef5: fn_009c9ef5(c); return true;
    case 0x9c9f00: fn_009c9f00(c); return true;
    case 0x9c9f05: fn_009c9f05(c); return true;
    case 0x9c9f10: fn_009c9f10(c); return true;
    case 0x9c9f15: fn_009c9f15(c); return true;
    case 0x9c9f20: fn_009c9f20(c); return true;
    case 0x9c9f25: fn_009c9f25(c); return true;
    case 0x9c9f30: fn_009c9f30(c); return true;
    case 0x9c9f35: fn_009c9f35(c); return true;
    case 0x9c9f40: fn_009c9f40(c); return true;
    case 0x9c9f45: fn_009c9f45(c); return true;
    case 0x9c9f50: fn_009c9f50(c); return true;
    case 0x9c9f60: fn_009c9f60(c); return true;
    case 0x9c9f65: fn_009c9f65(c); return true;
    case 0x9c9f70: fn_009c9f70(c); return true;
    case 0x9c9f75: fn_009c9f75(c); return true;
    case 0x9c9f80: fn_009c9f80(c); return true;
    case 0x9c9f85: fn_009c9f85(c); return true;
    case 0x9c9f90: fn_009c9f90(c); return true;
    case 0x9c9f95: fn_009c9f95(c); return true;
    case 0x9c9fa0: fn_009c9fa0(c); return true;
    case 0x9c9fa5: fn_009c9fa5(c); return true;
    case 0x9c9fb0: fn_009c9fb0(c); return true;
    case 0x9c9fb5: fn_009c9fb5(c); return true;
    case 0x9c9fc0: fn_009c9fc0(c); return true;
    case 0x9c9fc5: fn_009c9fc5(c); return true;
    case 0x9c9fd0: fn_009c9fd0(c); return true;
    case 0x9c9fd5: fn_009c9fd5(c); return true;
    case 0x9c9fe0: fn_009c9fe0(c); return true;
    case 0x9c9fe5: fn_009c9fe5(c); return true;
    case 0x9c9ff0: fn_009c9ff0(c); return true;
    case 0x9c9ff5: fn_009c9ff5(c); return true;
    case 0x9ca000: fn_009ca000(c); return true;
    case 0x9ca005: fn_009ca005(c); return true;
    case 0x9ca010: fn_009ca010(c); return true;
    case 0x9ca015: fn_009ca015(c); return true;
    case 0x9ca020: fn_009ca020(c); return true;
    case 0x9ca025: fn_009ca025(c); return true;
    case 0x9ca030: fn_009ca030(c); return true;
    case 0x9ca035: fn_009ca035(c); return true;
    case 0x9ca040: fn_009ca040(c); return true;
    case 0x9ca045: fn_009ca045(c); return true;
    case 0x9ca050: fn_009ca050(c); return true;
    case 0x9ca055: fn_009ca055(c); return true;
    case 0x9ca060: fn_009ca060(c); return true;
    case 0x9ca065: fn_009ca065(c); return true;
    case 0x9ca070: fn_009ca070(c); return true;
    case 0x9ca075: fn_009ca075(c); return true;
    case 0x9ca080: fn_009ca080(c); return true;
    case 0x9ca085: fn_009ca085(c); return true;
    case 0x9ca090: fn_009ca090(c); return true;
    case 0x9ca095: fn_009ca095(c); return true;
    case 0x9ca0a0: fn_009ca0a0(c); return true;
    case 0x9ca0a5: fn_009ca0a5(c); return true;
    case 0x9ca0b0: fn_009ca0b0(c); return true;
    case 0x9ca0c1: fn_009ca0c1(c); return true;
    case 0x9ca0d0: fn_009ca0d0(c); return true;
    case 0x9ca0d3: fn_009ca0d3(c); return true;
    case 0x9ca0e0: fn_009ca0e0(c); return true;
    case 0x9ca0f4: fn_009ca0f4(c); return true;
    case 0x9ca100: fn_009ca100(c); return true;
    case 0x9ca110: fn_009ca110(c); return true;
    case 0x9ca121: fn_009ca121(c); return true;
    case 0x9ca130: fn_009ca130(c); return true;
    case 0x9ca144: fn_009ca144(c); return true;
    case 0x9ca150: fn_009ca150(c); return true;
    case 0x9ca164: fn_009ca164(c); return true;
    case 0x9ca170: fn_009ca170(c); return true;
    case 0x9ca17b: fn_009ca17b(c); return true;
    case 0x9ca185: fn_009ca185(c); return true;
    case 0x9ca190: fn_009ca190(c); return true;
    case 0x9ca1a8: fn_009ca1a8(c); return true;
    case 0x9ca1b2: fn_009ca1b2(c); return true;
    case 0x9ca1c0: fn_009ca1c0(c); return true;
    case 0x9ca1d0: fn_009ca1d0(c); return true;
    case 0x9ca1e4: fn_009ca1e4(c); return true;
    case 0x9ca1f0: fn_009ca1f0(c); return true;
    case 0x9ca204: fn_009ca204(c); return true;
    case 0x9ca210: fn_009ca210(c); return true;
    case 0x9ca224: fn_009ca224(c); return true;
    case 0x9ca230: fn_009ca230(c); return true;
    case 0x9ca244: fn_009ca244(c); return true;
    case 0x9ca250: fn_009ca250(c); return true;
    case 0x9ca264: fn_009ca264(c); return true;
    case 0x9ca270: fn_009ca270(c); return true;
    case 0x9ca27b: fn_009ca27b(c); return true;
    case 0x9ca285: fn_009ca285(c); return true;
    case 0x9ca290: fn_009ca290(c); return true;
    case 0x9ca2a4: fn_009ca2a4(c); return true;
    case 0x9ca2b0: fn_009ca2b0(c); return true;
    case 0x9ca2c4: fn_009ca2c4(c); return true;
    case 0x9ca2d0: fn_009ca2d0(c); return true;
    case 0x9ca2da: fn_009ca2da(c); return true;
    case 0x9ca2e0: fn_009ca2e0(c); return true;
    case 0x9ca2f4: fn_009ca2f4(c); return true;
    case 0x9ca300: fn_009ca300(c); return true;
    case 0x9ca30a: fn_009ca30a(c); return true;
    case 0x9ca310: fn_009ca310(c); return true;
    case 0x9ca324: fn_009ca324(c); return true;
    case 0x9ca330: fn_009ca330(c); return true;
    case 0x9ca33a: fn_009ca33a(c); return true;
    case 0x9ca340: fn_009ca340(c); return true;
    case 0x9ca354: fn_009ca354(c); return true;
    case 0x9ca360: fn_009ca360(c); return true;
    case 0x9ca36a: fn_009ca36a(c); return true;
    case 0x9ca370: fn_009ca370(c); return true;
    case 0x9ca390: fn_009ca390(c); return true;
    case 0x9ca3b0: fn_009ca3b0(c); return true;
    case 0x9ca3c0: fn_009ca3c0(c); return true;
    case 0x9ca3d4: fn_009ca3d4(c); return true;
    case 0x9ca3e0: fn_009ca3e0(c); return true;
    case 0x9ca3eb: fn_009ca3eb(c); return true;
    case 0x9ca3f5: fn_009ca3f5(c); return true;
    case 0x9ca400: fn_009ca400(c); return true;
    case 0x9ca414: fn_009ca414(c); return true;
    case 0x9ca420: fn_009ca420(c); return true;
    case 0x9ca425: fn_009ca425(c); return true;
    case 0x9ca430: fn_009ca430(c); return true;
    case 0x9ca435: fn_009ca435(c); return true;
    case 0x9ca440: fn_009ca440(c); return true;
    case 0x9ca445: fn_009ca445(c); return true;
    case 0x9ca450: fn_009ca450(c); return true;
    case 0x9ca455: fn_009ca455(c); return true;
    case 0x9ca460: fn_009ca460(c); return true;
    case 0x9ca465: fn_009ca465(c); return true;
    case 0x9ca470: fn_009ca470(c); return true;
    case 0x9ca475: fn_009ca475(c); return true;
    case 0x9ca480: fn_009ca480(c); return true;
    case 0x9ca485: fn_009ca485(c); return true;
    case 0x9ca490: fn_009ca490(c); return true;
    case 0x9ca495: fn_009ca495(c); return true;
    case 0x9ca4a0: fn_009ca4a0(c); return true;
    case 0x9ca4a5: fn_009ca4a5(c); return true;
    case 0x9ca4b0: fn_009ca4b0(c); return true;
    case 0x9ca4b5: fn_009ca4b5(c); return true;
    case 0x9ca4c0: fn_009ca4c0(c); return true;
    case 0x9ca4c5: fn_009ca4c5(c); return true;
    case 0x9ca4d0: fn_009ca4d0(c); return true;
    case 0x9ca4d5: fn_009ca4d5(c); return true;
    case 0x9ca4e0: fn_009ca4e0(c); return true;
    case 0x9ca4e5: fn_009ca4e5(c); return true;
    case 0x9ca4f0: fn_009ca4f0(c); return true;
    case 0x9ca4f5: fn_009ca4f5(c); return true;
    case 0x9ca500: fn_009ca500(c); return true;
    case 0x9ca505: fn_009ca505(c); return true;
    case 0x9ca510: fn_009ca510(c); return true;
    case 0x9ca515: fn_009ca515(c); return true;
    case 0x9ca520: fn_009ca520(c); return true;
    case 0x9ca525: fn_009ca525(c); return true;
    case 0x9ca530: fn_009ca530(c); return true;
    case 0x9ca535: fn_009ca535(c); return true;
    case 0x9ca540: fn_009ca540(c); return true;
    case 0x9ca545: fn_009ca545(c); return true;
    case 0x9ca550: fn_009ca550(c); return true;
    case 0x9ca555: fn_009ca555(c); return true;
    case 0x9ca560: fn_009ca560(c); return true;
    case 0x9ca565: fn_009ca565(c); return true;
    case 0x9ca570: fn_009ca570(c); return true;
    case 0x9ca580: fn_009ca580(c); return true;
    case 0x9ca594: fn_009ca594(c); return true;
    case 0x9ca5a0: fn_009ca5a0(c); return true;
    case 0x9ca5b4: fn_009ca5b4(c); return true;
    case 0x9ca5c0: fn_009ca5c0(c); return true;
    case 0x9ca5ca: fn_009ca5ca(c); return true;
    case 0x9ca5d0: fn_009ca5d0(c); return true;
    case 0x9ca5e4: fn_009ca5e4(c); return true;
    case 0x9ca5f0: fn_009ca5f0(c); return true;
    case 0x9ca604: fn_009ca604(c); return true;
    case 0x9ca610: fn_009ca610(c); return true;
    case 0x9ca624: fn_009ca624(c); return true;
    case 0x9ca630: fn_009ca630(c); return true;
    case 0x9ca635: fn_009ca635(c); return true;
    case 0x9ca640: fn_009ca640(c); return true;
    case 0x9ca645: fn_009ca645(c); return true;
    case 0x9ca650: fn_009ca650(c); return true;
    case 0x9ca655: fn_009ca655(c); return true;
    case 0x9ca660: fn_009ca660(c); return true;
    case 0x9ca665: fn_009ca665(c); return true;
    case 0x9ca670: fn_009ca670(c); return true;
    case 0x9ca675: fn_009ca675(c); return true;
    case 0x9ca680: fn_009ca680(c); return true;
    case 0x9ca685: fn_009ca685(c); return true;
    case 0x9ca690: fn_009ca690(c); return true;
    case 0x9ca695: fn_009ca695(c); return true;
    case 0x9ca6a0: fn_009ca6a0(c); return true;
    case 0x9ca6a5: fn_009ca6a5(c); return true;
    case 0x9ca6b0: fn_009ca6b0(c); return true;
    case 0x9ca6b5: fn_009ca6b5(c); return true;
    case 0x9ca6c0: fn_009ca6c0(c); return true;
    case 0x9ca6c5: fn_009ca6c5(c); return true;
    case 0x9ca6d0: fn_009ca6d0(c); return true;
    case 0x9ca6d5: fn_009ca6d5(c); return true;
    case 0x9ca6e0: fn_009ca6e0(c); return true;
    case 0x9ca6e5: fn_009ca6e5(c); return true;
    case 0x9ca6f0: fn_009ca6f0(c); return true;
    case 0x9ca6f5: fn_009ca6f5(c); return true;
    case 0x9ca700: fn_009ca700(c); return true;
    case 0x9ca705: fn_009ca705(c); return true;
    case 0x9ca710: fn_009ca710(c); return true;
    case 0x9ca715: fn_009ca715(c); return true;
    case 0x9ca720: fn_009ca720(c); return true;
    case 0x9ca725: fn_009ca725(c); return true;
    case 0x9ca730: fn_009ca730(c); return true;
    case 0x9ca735: fn_009ca735(c); return true;
    case 0x9ca740: fn_009ca740(c); return true;
    case 0x9ca745: fn_009ca745(c); return true;
    case 0x9ca750: fn_009ca750(c); return true;
    case 0x9ca755: fn_009ca755(c); return true;
    case 0x9ca760: fn_009ca760(c); return true;
    case 0x9ca765: fn_009ca765(c); return true;
    case 0x9ca770: fn_009ca770(c); return true;
    case 0x9ca775: fn_009ca775(c); return true;
    case 0x9ca780: fn_009ca780(c); return true;
    case 0x9ca790: fn_009ca790(c); return true;
    case 0x9ca7a4: fn_009ca7a4(c); return true;
    case 0x9ca7b0: fn_009ca7b0(c); return true;
    case 0x9ca7c4: fn_009ca7c4(c); return true;
    case 0x9ca7d0: fn_009ca7d0(c); return true;
    case 0x9ca7e4: fn_009ca7e4(c); return true;
    case 0x9ca7f0: fn_009ca7f0(c); return true;
    case 0x9ca804: fn_009ca804(c); return true;
    case 0x9ca810: fn_009ca810(c); return true;
    case 0x9ca824: fn_009ca824(c); return true;
    case 0x9ca830: fn_009ca830(c); return true;
    case 0x9ca844: fn_009ca844(c); return true;
    case 0x9ca850: fn_009ca850(c); return true;
    case 0x9ca85b: fn_009ca85b(c); return true;
    case 0x9ca865: fn_009ca865(c); return true;
    case 0x9ca870: fn_009ca870(c); return true;
    case 0x9ca87e: fn_009ca87e(c); return true;
    case 0x9ca88d: fn_009ca88d(c); return true;
    case 0x9ca890: fn_009ca890(c); return true;
    case 0x9ca8a4: fn_009ca8a4(c); return true;
    case 0x9ca8b0: fn_009ca8b0(c); return true;
    case 0x9ca8c4: fn_009ca8c4(c); return true;
    case 0x9ca8d0: fn_009ca8d0(c); return true;
    case 0x9ca8d5: fn_009ca8d5(c); return true;
    case 0x9ca8e0: fn_009ca8e0(c); return true;
    case 0x9ca8e5: fn_009ca8e5(c); return true;
    case 0x9ca8f0: fn_009ca8f0(c); return true;
    case 0x9ca8f5: fn_009ca8f5(c); return true;
    case 0x9ca900: fn_009ca900(c); return true;
    case 0x9ca905: fn_009ca905(c); return true;
    case 0x9ca910: fn_009ca910(c); return true;
    case 0x9ca915: fn_009ca915(c); return true;
    case 0x9ca920: fn_009ca920(c); return true;
    case 0x9ca925: fn_009ca925(c); return true;
    case 0x9ca930: fn_009ca930(c); return true;
    case 0x9ca935: fn_009ca935(c); return true;
    case 0x9ca940: fn_009ca940(c); return true;
    case 0x9ca945: fn_009ca945(c); return true;
    case 0x9ca950: fn_009ca950(c); return true;
    case 0x9ca955: fn_009ca955(c); return true;
    case 0x9ca960: fn_009ca960(c); return true;
    case 0x9ca965: fn_009ca965(c); return true;
    case 0x9ca970: fn_009ca970(c); return true;
    case 0x9ca975: fn_009ca975(c); return true;
    case 0x9ca980: fn_009ca980(c); return true;
    case 0x9ca985: fn_009ca985(c); return true;
    case 0x9ca990: fn_009ca990(c); return true;
    case 0x9ca995: fn_009ca995(c); return true;
    case 0x9ca9a0: fn_009ca9a0(c); return true;
    case 0x9ca9a5: fn_009ca9a5(c); return true;
    case 0x9ca9b0: fn_009ca9b0(c); return true;
    case 0x9ca9b5: fn_009ca9b5(c); return true;
    case 0x9ca9c0: fn_009ca9c0(c); return true;
    case 0x9ca9c5: fn_009ca9c5(c); return true;
    case 0x9ca9d0: fn_009ca9d0(c); return true;
    case 0x9ca9d5: fn_009ca9d5(c); return true;
    case 0x9ca9e0: fn_009ca9e0(c); return true;
    case 0x9ca9e5: fn_009ca9e5(c); return true;
    case 0x9ca9f0: fn_009ca9f0(c); return true;
    case 0x9ca9f5: fn_009ca9f5(c); return true;
    case 0x9caa00: fn_009caa00(c); return true;
    case 0x9caa05: fn_009caa05(c); return true;
    case 0x9caa10: fn_009caa10(c); return true;
    case 0x9caa15: fn_009caa15(c); return true;
    case 0x9caa20: fn_009caa20(c); return true;
    case 0x9caa30: fn_009caa30(c); return true;
    case 0x9caa44: fn_009caa44(c); return true;
    case 0x9caa50: fn_009caa50(c); return true;
    case 0x9caa5a: fn_009caa5a(c); return true;
    case 0x9caa60: fn_009caa60(c); return true;
    case 0x9caa74: fn_009caa74(c); return true;
    case 0x9caa80: fn_009caa80(c); return true;
    case 0x9caa90: fn_009caa90(c); return true;
    case 0x9caaa4: fn_009caaa4(c); return true;
    case 0x9caab0: fn_009caab0(c); return true;
    case 0x9caabb: fn_009caabb(c); return true;
    case 0x9caac5: fn_009caac5(c); return true;
    case 0x9caad0: fn_009caad0(c); return true;
    case 0x9caada: fn_009caada(c); return true;
    case 0x9caae0: fn_009caae0(c); return true;
    case 0x9caaf4: fn_009caaf4(c); return true;
    case 0x9cab00: fn_009cab00(c); return true;
    case 0x9cab30: fn_009cab30(c); return true;
    case 0x9cab35: fn_009cab35(c); return true;
    case 0x9cab40: fn_009cab40(c); return true;
    case 0x9cab45: fn_009cab45(c); return true;
    case 0x9cab50: fn_009cab50(c); return true;
    case 0x9cab55: fn_009cab55(c); return true;
    case 0x9cab60: fn_009cab60(c); return true;
    case 0x9cab65: fn_009cab65(c); return true;
    case 0x9cab70: fn_009cab70(c); return true;
    case 0x9cab75: fn_009cab75(c); return true;
    case 0x9cab80: fn_009cab80(c); return true;
    case 0x9cab85: fn_009cab85(c); return true;
    case 0x9cab90: fn_009cab90(c); return true;
    case 0x9cab95: fn_009cab95(c); return true;
    case 0x9caba0: fn_009caba0(c); return true;
    case 0x9caba5: fn_009caba5(c); return true;
    case 0x9cabb0: fn_009cabb0(c); return true;
    case 0x9cabb5: fn_009cabb5(c); return true;
    case 0x9cabc0: fn_009cabc0(c); return true;
    case 0x9cabc5: fn_009cabc5(c); return true;
    case 0x9cabd0: fn_009cabd0(c); return true;
    case 0x9cabd5: fn_009cabd5(c); return true;
    case 0x9cabe0: fn_009cabe0(c); return true;
    case 0x9cabe5: fn_009cabe5(c); return true;
    case 0x9cabf0: fn_009cabf0(c); return true;
    case 0x9cabf5: fn_009cabf5(c); return true;
    case 0x9cac00: fn_009cac00(c); return true;
    case 0x9cac05: fn_009cac05(c); return true;
    case 0x9cac10: fn_009cac10(c); return true;
    case 0x9cac15: fn_009cac15(c); return true;
    case 0x9cac20: fn_009cac20(c); return true;
    case 0x9cac25: fn_009cac25(c); return true;
    case 0x9cac30: fn_009cac30(c); return true;
    case 0x9cac35: fn_009cac35(c); return true;
    case 0x9cac40: fn_009cac40(c); return true;
    case 0x9cac45: fn_009cac45(c); return true;
    case 0x9cac50: fn_009cac50(c); return true;
    case 0x9cac55: fn_009cac55(c); return true;
    case 0x9cac60: fn_009cac60(c); return true;
    case 0x9cac65: fn_009cac65(c); return true;
    case 0x9cac70: fn_009cac70(c); return true;
    case 0x9cac75: fn_009cac75(c); return true;
    case 0x9cac80: fn_009cac80(c); return true;
    case 0x9cac90: fn_009cac90(c); return true;
    case 0x9caca1: fn_009caca1(c); return true;
    case 0x9cacb0: fn_009cacb0(c); return true;
    case 0x9cacb3: fn_009cacb3(c); return true;
    case 0x9cacc0: fn_009cacc0(c); return true;
    case 0x9cacc5: fn_009cacc5(c); return true;
    case 0x9cacd0: fn_009cacd0(c); return true;
    case 0x9cacd5: fn_009cacd5(c); return true;
    case 0x9cace0: fn_009cace0(c); return true;
    case 0x9cace5: fn_009cace5(c); return true;
    case 0x9cacf0: fn_009cacf0(c); return true;
    case 0x9cacf5: fn_009cacf5(c); return true;
    case 0x9cad00: fn_009cad00(c); return true;
    case 0x9cad05: fn_009cad05(c); return true;
    case 0x9cad10: fn_009cad10(c); return true;
    case 0x9cad15: fn_009cad15(c); return true;
    case 0x9cad20: fn_009cad20(c); return true;
    case 0x9cad25: fn_009cad25(c); return true;
    case 0x9cad30: fn_009cad30(c); return true;
    case 0x9cad35: fn_009cad35(c); return true;
    case 0x9cad40: fn_009cad40(c); return true;
    case 0x9cad45: fn_009cad45(c); return true;
    case 0x9cad50: fn_009cad50(c); return true;
    case 0x9cad55: fn_009cad55(c); return true;
    case 0x9cad60: fn_009cad60(c); return true;
    case 0x9cad65: fn_009cad65(c); return true;
    case 0x9cad70: fn_009cad70(c); return true;
    case 0x9cad75: fn_009cad75(c); return true;
    case 0x9cad80: fn_009cad80(c); return true;
    case 0x9cad85: fn_009cad85(c); return true;
    case 0x9cad90: fn_009cad90(c); return true;
    case 0x9cad95: fn_009cad95(c); return true;
    case 0x9cada0: fn_009cada0(c); return true;
    case 0x9cada5: fn_009cada5(c); return true;
    case 0x9cadb0: fn_009cadb0(c); return true;
    case 0x9cadb5: fn_009cadb5(c); return true;
    case 0x9cadc0: fn_009cadc0(c); return true;
    case 0x9cadc5: fn_009cadc5(c); return true;
    case 0x9cadd0: fn_009cadd0(c); return true;
    case 0x9cadd5: fn_009cadd5(c); return true;
    case 0x9cade0: fn_009cade0(c); return true;
    case 0x9cade5: fn_009cade5(c); return true;
    case 0x9cadf0: fn_009cadf0(c); return true;
    case 0x9cadf5: fn_009cadf5(c); return true;
    case 0x9cae00: fn_009cae00(c); return true;
    case 0x9cae05: fn_009cae05(c); return true;
    case 0x9cae10: fn_009cae10(c); return true;
    case 0x9cae20: fn_009cae20(c); return true;
    case 0x9cae3e: fn_009cae3e(c); return true;
    case 0x9cae40: fn_009cae40(c); return true;
    case 0x9cae45: fn_009cae45(c); return true;
    case 0x9cae50: fn_009cae50(c); return true;
    case 0x9cae55: fn_009cae55(c); return true;
    case 0x9cae60: fn_009cae60(c); return true;
    case 0x9cae65: fn_009cae65(c); return true;
    case 0x9cae70: fn_009cae70(c); return true;
    case 0x9cae75: fn_009cae75(c); return true;
    case 0x9cae80: fn_009cae80(c); return true;
    case 0x9cae85: fn_009cae85(c); return true;
    case 0x9cae90: fn_009cae90(c); return true;
    case 0x9cae95: fn_009cae95(c); return true;
    case 0x9caea0: fn_009caea0(c); return true;
    case 0x9caea5: fn_009caea5(c); return true;
    case 0x9caeb0: fn_009caeb0(c); return true;
    case 0x9caeb5: fn_009caeb5(c); return true;
    case 0x9caec0: fn_009caec0(c); return true;
    case 0x9caec5: fn_009caec5(c); return true;
    case 0x9caed0: fn_009caed0(c); return true;
    case 0x9caed5: fn_009caed5(c); return true;
    case 0x9caee0: fn_009caee0(c); return true;
    case 0x9caee5: fn_009caee5(c); return true;
    case 0x9caef0: fn_009caef0(c); return true;
    case 0x9caef5: fn_009caef5(c); return true;
    case 0x9caf00: fn_009caf00(c); return true;
    case 0x9caf05: fn_009caf05(c); return true;
    case 0x9caf10: fn_009caf10(c); return true;
    case 0x9caf15: fn_009caf15(c); return true;
    case 0x9caf20: fn_009caf20(c); return true;
    case 0x9caf25: fn_009caf25(c); return true;
    case 0x9caf30: fn_009caf30(c); return true;
    case 0x9caf35: fn_009caf35(c); return true;
    case 0x9caf40: fn_009caf40(c); return true;
    case 0x9caf45: fn_009caf45(c); return true;
    case 0x9caf50: fn_009caf50(c); return true;
    case 0x9caf55: fn_009caf55(c); return true;
    case 0x9caf60: fn_009caf60(c); return true;
    case 0x9caf65: fn_009caf65(c); return true;
    case 0x9caf70: fn_009caf70(c); return true;
    case 0x9caf75: fn_009caf75(c); return true;
    case 0x9caf80: fn_009caf80(c); return true;
    case 0x9caf85: fn_009caf85(c); return true;
    case 0x9caf90: fn_009caf90(c); return true;
    case 0x9cafa0: fn_009cafa0(c); return true;
    case 0x9cafb4: fn_009cafb4(c); return true;
    case 0x9cafc0: fn_009cafc0(c); return true;
    case 0x9cafd4: fn_009cafd4(c); return true;
    case 0x9cafe0: fn_009cafe0(c); return true;
    case 0x9cafeb: fn_009cafeb(c); return true;
    case 0x9caff5: fn_009caff5(c); return true;
    case 0x9cb000: fn_009cb000(c); return true;
    case 0x9cb005: fn_009cb005(c); return true;
    case 0x9cb010: fn_009cb010(c); return true;
    case 0x9cb015: fn_009cb015(c); return true;
    case 0x9cb020: fn_009cb020(c); return true;
    case 0x9cb025: fn_009cb025(c); return true;
    case 0x9cb030: fn_009cb030(c); return true;
    case 0x9cb035: fn_009cb035(c); return true;
    case 0x9cb040: fn_009cb040(c); return true;
    case 0x9cb045: fn_009cb045(c); return true;
    case 0x9cb050: fn_009cb050(c); return true;
    case 0x9cb055: fn_009cb055(c); return true;
    case 0x9cb060: fn_009cb060(c); return true;
    case 0x9cb065: fn_009cb065(c); return true;
    case 0x9cb070: fn_009cb070(c); return true;
    case 0x9cb075: fn_009cb075(c); return true;
    case 0x9cb080: fn_009cb080(c); return true;
    case 0x9cb085: fn_009cb085(c); return true;
    case 0x9cb090: fn_009cb090(c); return true;
    case 0x9cb095: fn_009cb095(c); return true;
    case 0x9cb0a0: fn_009cb0a0(c); return true;
    case 0x9cb0a5: fn_009cb0a5(c); return true;
    case 0x9cb0b0: fn_009cb0b0(c); return true;
    case 0x9cb0b5: fn_009cb0b5(c); return true;
    case 0x9cb0c0: fn_009cb0c0(c); return true;
    case 0x9cb0c5: fn_009cb0c5(c); return true;
    case 0x9cb0d0: fn_009cb0d0(c); return true;
    case 0x9cb0d5: fn_009cb0d5(c); return true;
    case 0x9cb0e0: fn_009cb0e0(c); return true;
    case 0x9cb0e5: fn_009cb0e5(c); return true;
    case 0x9cb0f0: fn_009cb0f0(c); return true;
    case 0x9cb0f5: fn_009cb0f5(c); return true;
    case 0x9cb100: fn_009cb100(c); return true;
    case 0x9cb105: fn_009cb105(c); return true;
    case 0x9cb110: fn_009cb110(c); return true;
    case 0x9cb115: fn_009cb115(c); return true;
    case 0x9cb120: fn_009cb120(c); return true;
    case 0x9cb125: fn_009cb125(c); return true;
    case 0x9cb130: fn_009cb130(c); return true;
    case 0x9cb135: fn_009cb135(c); return true;
    case 0x9cb140: fn_009cb140(c); return true;
    case 0x9cb145: fn_009cb145(c); return true;
    case 0x9cb150: fn_009cb150(c); return true;
    case 0x9cb160: fn_009cb160(c); return true;
    case 0x9cb174: fn_009cb174(c); return true;
    case 0x9cb180: fn_009cb180(c); return true;
    case 0x9cb185: fn_009cb185(c); return true;
    case 0x9cb190: fn_009cb190(c); return true;
    case 0x9cb195: fn_009cb195(c); return true;
    case 0x9cb1a0: fn_009cb1a0(c); return true;
    case 0x9cb1a5: fn_009cb1a5(c); return true;
    case 0x9cb1b0: fn_009cb1b0(c); return true;
    case 0x9cb1b5: fn_009cb1b5(c); return true;
    case 0x9cb1c0: fn_009cb1c0(c); return true;
    case 0x9cb1c5: fn_009cb1c5(c); return true;
    case 0x9cb1d0: fn_009cb1d0(c); return true;
    case 0x9cb1d5: fn_009cb1d5(c); return true;
    case 0x9cb1e0: fn_009cb1e0(c); return true;
    case 0x9cb1e5: fn_009cb1e5(c); return true;
    case 0x9cb1f0: fn_009cb1f0(c); return true;
    case 0x9cb1f5: fn_009cb1f5(c); return true;
    case 0x9cb200: fn_009cb200(c); return true;
    case 0x9cb205: fn_009cb205(c); return true;
    case 0x9cb210: fn_009cb210(c); return true;
    case 0x9cb215: fn_009cb215(c); return true;
    case 0x9cb220: fn_009cb220(c); return true;
    case 0x9cb225: fn_009cb225(c); return true;
    case 0x9cb230: fn_009cb230(c); return true;
    case 0x9cb235: fn_009cb235(c); return true;
    case 0x9cb240: fn_009cb240(c); return true;
    case 0x9cb245: fn_009cb245(c); return true;
    case 0x9cb250: fn_009cb250(c); return true;
    case 0x9cb255: fn_009cb255(c); return true;
    case 0x9cb260: fn_009cb260(c); return true;
    case 0x9cb265: fn_009cb265(c); return true;
    case 0x9cb270: fn_009cb270(c); return true;
    case 0x9cb275: fn_009cb275(c); return true;
    case 0x9cb280: fn_009cb280(c); return true;
    case 0x9cb285: fn_009cb285(c); return true;
    case 0x9cb290: fn_009cb290(c); return true;
    case 0x9cb295: fn_009cb295(c); return true;
    case 0x9cb2a0: fn_009cb2a0(c); return true;
    case 0x9cb2a5: fn_009cb2a5(c); return true;
    case 0x9cb2b0: fn_009cb2b0(c); return true;
    case 0x9cb2b5: fn_009cb2b5(c); return true;
    case 0x9cb2c0: fn_009cb2c0(c); return true;
    case 0x9cb2c5: fn_009cb2c5(c); return true;
    case 0x9cb2d0: fn_009cb2d0(c); return true;
    case 0x9cb2e0: fn_009cb2e0(c); return true;
    case 0x9cb2f4: fn_009cb2f4(c); return true;
    case 0x9cb300: fn_009cb300(c); return true;
    case 0x9cb305: fn_009cb305(c); return true;
    case 0x9cb310: fn_009cb310(c); return true;
    case 0x9cb315: fn_009cb315(c); return true;
    case 0x9cb320: fn_009cb320(c); return true;
    case 0x9cb325: fn_009cb325(c); return true;
    case 0x9cb330: fn_009cb330(c); return true;
    case 0x9cb335: fn_009cb335(c); return true;
    case 0x9cb340: fn_009cb340(c); return true;
    case 0x9cb345: fn_009cb345(c); return true;
    case 0x9cb350: fn_009cb350(c); return true;
    case 0x9cb355: fn_009cb355(c); return true;
    case 0x9cb360: fn_009cb360(c); return true;
    case 0x9cb365: fn_009cb365(c); return true;
    case 0x9cb370: fn_009cb370(c); return true;
    case 0x9cb375: fn_009cb375(c); return true;
    case 0x9cb380: fn_009cb380(c); return true;
    case 0x9cb385: fn_009cb385(c); return true;
    case 0x9cb390: fn_009cb390(c); return true;
    case 0x9cb395: fn_009cb395(c); return true;
    case 0x9cb3a0: fn_009cb3a0(c); return true;
    case 0x9cb3a5: fn_009cb3a5(c); return true;
    case 0x9cb3b0: fn_009cb3b0(c); return true;
    case 0x9cb3b5: fn_009cb3b5(c); return true;
    case 0x9cb3c0: fn_009cb3c0(c); return true;
    case 0x9cb3c5: fn_009cb3c5(c); return true;
    case 0x9cb3d0: fn_009cb3d0(c); return true;
    case 0x9cb3d5: fn_009cb3d5(c); return true;
    case 0x9cb3e0: fn_009cb3e0(c); return true;
    case 0x9cb3e5: fn_009cb3e5(c); return true;
    case 0x9cb3f0: fn_009cb3f0(c); return true;
    case 0x9cb3f5: fn_009cb3f5(c); return true;
    case 0x9cb400: fn_009cb400(c); return true;
    case 0x9cb405: fn_009cb405(c); return true;
    case 0x9cb410: fn_009cb410(c); return true;
    case 0x9cb415: fn_009cb415(c); return true;
    case 0x9cb420: fn_009cb420(c); return true;
    case 0x9cb425: fn_009cb425(c); return true;
    case 0x9cb430: fn_009cb430(c); return true;
    case 0x9cb435: fn_009cb435(c); return true;
    case 0x9cb440: fn_009cb440(c); return true;
    case 0x9cb445: fn_009cb445(c); return true;
    case 0x9cb450: fn_009cb450(c); return true;
    case 0x9cb460: fn_009cb460(c); return true;
    case 0x9cb474: fn_009cb474(c); return true;
    case 0x9cb480: fn_009cb480(c); return true;
    case 0x9cb494: fn_009cb494(c); return true;
    case 0x9cb4a0: fn_009cb4a0(c); return true;
    case 0x9cb4a5: fn_009cb4a5(c); return true;
    case 0x9cb4b0: fn_009cb4b0(c); return true;
    case 0x9cb4b5: fn_009cb4b5(c); return true;
    case 0x9cb4c0: fn_009cb4c0(c); return true;
    case 0x9cb4c5: fn_009cb4c5(c); return true;
    case 0x9cb4d0: fn_009cb4d0(c); return true;
    case 0x9cb4d5: fn_009cb4d5(c); return true;
    case 0x9cb4e0: fn_009cb4e0(c); return true;
    case 0x9cb4e5: fn_009cb4e5(c); return true;
    case 0x9cb4f0: fn_009cb4f0(c); return true;
    case 0x9cb4f5: fn_009cb4f5(c); return true;
    case 0x9cb500: fn_009cb500(c); return true;
    case 0x9cb505: fn_009cb505(c); return true;
    case 0x9cb510: fn_009cb510(c); return true;
    case 0x9cb515: fn_009cb515(c); return true;
    case 0x9cb520: fn_009cb520(c); return true;
    case 0x9cb525: fn_009cb525(c); return true;
    case 0x9cb530: fn_009cb530(c); return true;
    case 0x9cb535: fn_009cb535(c); return true;
    case 0x9cb540: fn_009cb540(c); return true;
    case 0x9cb545: fn_009cb545(c); return true;
    case 0x9cb550: fn_009cb550(c); return true;
    case 0x9cb555: fn_009cb555(c); return true;
    case 0x9cb560: fn_009cb560(c); return true;
    case 0x9cb565: fn_009cb565(c); return true;
    case 0x9cb570: fn_009cb570(c); return true;
    case 0x9cb575: fn_009cb575(c); return true;
    case 0x9cb580: fn_009cb580(c); return true;
    case 0x9cb585: fn_009cb585(c); return true;
    case 0x9cb590: fn_009cb590(c); return true;
    case 0x9cb595: fn_009cb595(c); return true;
    case 0x9cb5a0: fn_009cb5a0(c); return true;
    case 0x9cb5a5: fn_009cb5a5(c); return true;
    case 0x9cb5b0: fn_009cb5b0(c); return true;
    case 0x9cb5b5: fn_009cb5b5(c); return true;
    case 0x9cb5c0: fn_009cb5c0(c); return true;
    case 0x9cb5c5: fn_009cb5c5(c); return true;
    case 0x9cb5d0: fn_009cb5d0(c); return true;
    case 0x9cb5d5: fn_009cb5d5(c); return true;
    case 0x9cb5e0: fn_009cb5e0(c); return true;
    case 0x9cb5e5: fn_009cb5e5(c); return true;
    case 0x9cb5f0: fn_009cb5f0(c); return true;
    case 0x9cb600: fn_009cb600(c); return true;
    case 0x9cb614: fn_009cb614(c); return true;
    case 0x9cb620: fn_009cb620(c); return true;
    case 0x9cb634: fn_009cb634(c); return true;
    case 0x9cb640: fn_009cb640(c); return true;
    case 0x9cb645: fn_009cb645(c); return true;
    case 0x9cb650: fn_009cb650(c); return true;
    case 0x9cb655: fn_009cb655(c); return true;
    case 0x9cb660: fn_009cb660(c); return true;
    case 0x9cb665: fn_009cb665(c); return true;
    case 0x9cb670: fn_009cb670(c); return true;
    case 0x9cb675: fn_009cb675(c); return true;
    case 0x9cb680: fn_009cb680(c); return true;
    case 0x9cb685: fn_009cb685(c); return true;
    case 0x9cb690: fn_009cb690(c); return true;
    case 0x9cb695: fn_009cb695(c); return true;
    case 0x9cb6a0: fn_009cb6a0(c); return true;
    case 0x9cb6a5: fn_009cb6a5(c); return true;
    case 0x9cb6b0: fn_009cb6b0(c); return true;
    case 0x9cb6b5: fn_009cb6b5(c); return true;
    case 0x9cb6c0: fn_009cb6c0(c); return true;
    case 0x9cb6c5: fn_009cb6c5(c); return true;
    case 0x9cb6d0: fn_009cb6d0(c); return true;
    case 0x9cb6d5: fn_009cb6d5(c); return true;
    case 0x9cb6e0: fn_009cb6e0(c); return true;
    case 0x9cb6e5: fn_009cb6e5(c); return true;
    case 0x9cb6f0: fn_009cb6f0(c); return true;
    case 0x9cb6f5: fn_009cb6f5(c); return true;
    case 0x9cb700: fn_009cb700(c); return true;
    case 0x9cb705: fn_009cb705(c); return true;
    case 0x9cb710: fn_009cb710(c); return true;
    case 0x9cb715: fn_009cb715(c); return true;
    case 0x9cb720: fn_009cb720(c); return true;
    case 0x9cb725: fn_009cb725(c); return true;
    case 0x9cb730: fn_009cb730(c); return true;
    case 0x9cb735: fn_009cb735(c); return true;
    case 0x9cb740: fn_009cb740(c); return true;
    case 0x9cb745: fn_009cb745(c); return true;
    case 0x9cb750: fn_009cb750(c); return true;
    case 0x9cb755: fn_009cb755(c); return true;
    case 0x9cb760: fn_009cb760(c); return true;
    case 0x9cb765: fn_009cb765(c); return true;
    case 0x9cb770: fn_009cb770(c); return true;
    case 0x9cb775: fn_009cb775(c); return true;
    case 0x9cb780: fn_009cb780(c); return true;
    case 0x9cb785: fn_009cb785(c); return true;
    case 0x9cb790: fn_009cb790(c); return true;
    case 0x9cb7a0: fn_009cb7a0(c); return true;
    case 0x9cb7b4: fn_009cb7b4(c); return true;
    case 0x9cb7c0: fn_009cb7c0(c); return true;
    case 0x9cb7d4: fn_009cb7d4(c); return true;
    case 0x9cb7e0: fn_009cb7e0(c); return true;
    case 0x9cb7eb: fn_009cb7eb(c); return true;
    case 0x9cb7f5: fn_009cb7f5(c); return true;
    case 0x9cb800: fn_009cb800(c); return true;
    case 0x9cb814: fn_009cb814(c); return true;
    case 0x9cb820: fn_009cb820(c); return true;
    case 0x9cb834: fn_009cb834(c); return true;
    case 0x9cb840: fn_009cb840(c); return true;
    case 0x9cb854: fn_009cb854(c); return true;
    case 0x9cb860: fn_009cb860(c); return true;
    case 0x9cb874: fn_009cb874(c); return true;
    case 0x9cb880: fn_009cb880(c); return true;
    case 0x9cb894: fn_009cb894(c); return true;
    case 0x9cb8a0: fn_009cb8a0(c); return true;
    case 0x9cb8b4: fn_009cb8b4(c); return true;
    case 0x9cb8c0: fn_009cb8c0(c); return true;
    case 0x9cb8d4: fn_009cb8d4(c); return true;
    case 0x9cb8e0: fn_009cb8e0(c); return true;
    case 0x9cb8ea: fn_009cb8ea(c); return true;
    case 0x9cb8f0: fn_009cb8f0(c); return true;
    case 0x9cb904: fn_009cb904(c); return true;
    case 0x9cb910: fn_009cb910(c); return true;
    case 0x9cb924: fn_009cb924(c); return true;
    case 0x9cb930: fn_009cb930(c); return true;
    case 0x9cb944: fn_009cb944(c); return true;
    case 0x9cb950: fn_009cb950(c); return true;
    case 0x9cb955: fn_009cb955(c); return true;
    case 0x9cb960: fn_009cb960(c); return true;
    case 0x9cb965: fn_009cb965(c); return true;
    case 0x9cb970: fn_009cb970(c); return true;
    case 0x9cb975: fn_009cb975(c); return true;
    case 0x9cb980: fn_009cb980(c); return true;
    case 0x9cb985: fn_009cb985(c); return true;
    case 0x9cb990: fn_009cb990(c); return true;
    case 0x9cb995: fn_009cb995(c); return true;
    case 0x9cb9a0: fn_009cb9a0(c); return true;
    case 0x9cb9a5: fn_009cb9a5(c); return true;
    case 0x9cb9b0: fn_009cb9b0(c); return true;
    case 0x9cb9b5: fn_009cb9b5(c); return true;
    case 0x9cb9c0: fn_009cb9c0(c); return true;
    case 0x9cb9c5: fn_009cb9c5(c); return true;
    case 0x9cb9d0: fn_009cb9d0(c); return true;
    case 0x9cb9d5: fn_009cb9d5(c); return true;
    case 0x9cb9e0: fn_009cb9e0(c); return true;
    case 0x9cb9e5: fn_009cb9e5(c); return true;
    case 0x9cb9f0: fn_009cb9f0(c); return true;
    case 0x9cb9f5: fn_009cb9f5(c); return true;
    case 0x9cba00: fn_009cba00(c); return true;
    case 0x9cba05: fn_009cba05(c); return true;
    case 0x9cba10: fn_009cba10(c); return true;
    case 0x9cba15: fn_009cba15(c); return true;
    case 0x9cba20: fn_009cba20(c); return true;
    case 0x9cba25: fn_009cba25(c); return true;
    case 0x9cba30: fn_009cba30(c); return true;
    case 0x9cba35: fn_009cba35(c); return true;
    case 0x9cba40: fn_009cba40(c); return true;
    case 0x9cba45: fn_009cba45(c); return true;
    case 0x9cba50: fn_009cba50(c); return true;
    case 0x9cba55: fn_009cba55(c); return true;
    case 0x9cba60: fn_009cba60(c); return true;
    case 0x9cba65: fn_009cba65(c); return true;
    case 0x9cba70: fn_009cba70(c); return true;
    case 0x9cba75: fn_009cba75(c); return true;
    case 0x9cba80: fn_009cba80(c); return true;
    case 0x9cba85: fn_009cba85(c); return true;
    case 0x9cba90: fn_009cba90(c); return true;
    case 0x9cba95: fn_009cba95(c); return true;
    case 0x9cbaa0: fn_009cbaa0(c); return true;
    case 0x9cbab0: fn_009cbab0(c); return true;
    case 0x9cbac4: fn_009cbac4(c); return true;
    case 0x9cbad0: fn_009cbad0(c); return true;
    case 0x9cbad5: fn_009cbad5(c); return true;
    case 0x9cbae0: fn_009cbae0(c); return true;
    case 0x9cbae5: fn_009cbae5(c); return true;
    case 0x9cbaf0: fn_009cbaf0(c); return true;
    case 0x9cbaf5: fn_009cbaf5(c); return true;
    case 0x9cbb00: fn_009cbb00(c); return true;
    case 0x9cbb05: fn_009cbb05(c); return true;
    case 0x9cbb10: fn_009cbb10(c); return true;
    case 0x9cbb15: fn_009cbb15(c); return true;
    case 0x9cbb20: fn_009cbb20(c); return true;
    case 0x9cbb25: fn_009cbb25(c); return true;
    case 0x9cbb30: fn_009cbb30(c); return true;
    case 0x9cbb35: fn_009cbb35(c); return true;
    case 0x9cbb40: fn_009cbb40(c); return true;
    case 0x9cbb45: fn_009cbb45(c); return true;
    case 0x9cbb50: fn_009cbb50(c); return true;
    case 0x9cbb55: fn_009cbb55(c); return true;
    case 0x9cbb60: fn_009cbb60(c); return true;
    case 0x9cbb65: fn_009cbb65(c); return true;
    case 0x9cbb70: fn_009cbb70(c); return true;
    case 0x9cbb75: fn_009cbb75(c); return true;
    case 0x9cbb80: fn_009cbb80(c); return true;
    case 0x9cbb85: fn_009cbb85(c); return true;
    case 0x9cbb90: fn_009cbb90(c); return true;
    case 0x9cbb95: fn_009cbb95(c); return true;
    case 0x9cbba0: fn_009cbba0(c); return true;
    case 0x9cbba5: fn_009cbba5(c); return true;
    case 0x9cbbb0: fn_009cbbb0(c); return true;
    case 0x9cbbb5: fn_009cbbb5(c); return true;
    case 0x9cbbc0: fn_009cbbc0(c); return true;
    case 0x9cbbc5: fn_009cbbc5(c); return true;
    case 0x9cbbd0: fn_009cbbd0(c); return true;
    case 0x9cbbd5: fn_009cbbd5(c); return true;
    case 0x9cbbe0: fn_009cbbe0(c); return true;
    case 0x9cbbe5: fn_009cbbe5(c); return true;
    case 0x9cbbf0: fn_009cbbf0(c); return true;
    case 0x9cbbf5: fn_009cbbf5(c); return true;
    case 0x9cbc00: fn_009cbc00(c); return true;
    case 0x9cbc05: fn_009cbc05(c); return true;
    case 0x9cbc10: fn_009cbc10(c); return true;
    case 0x9cbc15: fn_009cbc15(c); return true;
    case 0x9cbc20: fn_009cbc20(c); return true;
    case 0x9cbc30: fn_009cbc30(c); return true;
    case 0x9cbc40: fn_009cbc40(c); return true;
    case 0x9cbc54: fn_009cbc54(c); return true;
    case 0x9cbc60: fn_009cbc60(c); return true;
    case 0x9cbc74: fn_009cbc74(c); return true;
    case 0x9cbc80: fn_009cbc80(c); return true;
    case 0x9cbc8a: fn_009cbc8a(c); return true;
    case 0x9cbc90: fn_009cbc90(c); return true;
    case 0x9cbca4: fn_009cbca4(c); return true;
    case 0x9cbcb0: fn_009cbcb0(c); return true;
    case 0x9cbcc4: fn_009cbcc4(c); return true;
    case 0x9cbcd0: fn_009cbcd0(c); return true;
    case 0x9cbce4: fn_009cbce4(c); return true;
    case 0x9cbcf0: fn_009cbcf0(c); return true;
    case 0x9cbd00: fn_009cbd00(c); return true;
    case 0x9cbd10: fn_009cbd10(c); return true;
    case 0x9cbd20: fn_009cbd20(c); return true;
    case 0x9cbd2b: fn_009cbd2b(c); return true;
    case 0x9cbd35: fn_009cbd35(c); return true;
    case 0x9cbd40: fn_009cbd40(c); return true;
    case 0x9cbd54: fn_009cbd54(c); return true;
    case 0x9cbd60: fn_009cbd60(c); return true;
    case 0x9cbd74: fn_009cbd74(c); return true;
    case 0x9cbd80: fn_009cbd80(c); return true;
    case 0x9cbd94: fn_009cbd94(c); return true;
    case 0x9cbda0: fn_009cbda0(c); return true;
    case 0x9cbdb4: fn_009cbdb4(c); return true;
    case 0x9cbdc0: fn_009cbdc0(c); return true;
    case 0x9cbdd4: fn_009cbdd4(c); return true;
    case 0x9cbde0: fn_009cbde0(c); return true;
    case 0x9cbdf4: fn_009cbdf4(c); return true;
    case 0x9cbe00: fn_009cbe00(c); return true;
    case 0x9cbe14: fn_009cbe14(c); return true;
    case 0x9cbe20: fn_009cbe20(c); return true;
    case 0x9cbe34: fn_009cbe34(c); return true;
    case 0x9cbe40: fn_009cbe40(c); return true;
    case 0x9cbe4a: fn_009cbe4a(c); return true;
    case 0x9cbe50: fn_009cbe50(c); return true;
    case 0x9cbe64: fn_009cbe64(c); return true;
    case 0x9cbe70: fn_009cbe70(c); return true;
    case 0x9cbe75: fn_009cbe75(c); return true;
    case 0x9cbe80: fn_009cbe80(c); return true;
    case 0x9cbe85: fn_009cbe85(c); return true;
    case 0x9cbe90: fn_009cbe90(c); return true;
    case 0x9cbe95: fn_009cbe95(c); return true;
    case 0x9cbea0: fn_009cbea0(c); return true;
    case 0x9cbea5: fn_009cbea5(c); return true;
    case 0x9cbeb0: fn_009cbeb0(c); return true;
    case 0x9cbeb5: fn_009cbeb5(c); return true;
    case 0x9cbec0: fn_009cbec0(c); return true;
    case 0x9cbec5: fn_009cbec5(c); return true;
    case 0x9cbed0: fn_009cbed0(c); return true;
    case 0x9cbed5: fn_009cbed5(c); return true;
    case 0x9cbee0: fn_009cbee0(c); return true;
    case 0x9cbee5: fn_009cbee5(c); return true;
    case 0x9cbef0: fn_009cbef0(c); return true;
    case 0x9cbef5: fn_009cbef5(c); return true;
    case 0x9cbf00: fn_009cbf00(c); return true;
    case 0x9cbf05: fn_009cbf05(c); return true;
    case 0x9cbf10: fn_009cbf10(c); return true;
    case 0x9cbf15: fn_009cbf15(c); return true;
    case 0x9cbf20: fn_009cbf20(c); return true;
    case 0x9cbf25: fn_009cbf25(c); return true;
    case 0x9cbf30: fn_009cbf30(c); return true;
    case 0x9cbf35: fn_009cbf35(c); return true;
    case 0x9cbf40: fn_009cbf40(c); return true;
    case 0x9cbf45: fn_009cbf45(c); return true;
    case 0x9cbf50: fn_009cbf50(c); return true;
    case 0x9cbf55: fn_009cbf55(c); return true;
    case 0x9cbf60: fn_009cbf60(c); return true;
    case 0x9cbf65: fn_009cbf65(c); return true;
    case 0x9cbf70: fn_009cbf70(c); return true;
    case 0x9cbf75: fn_009cbf75(c); return true;
    case 0x9cbf80: fn_009cbf80(c); return true;
    case 0x9cbf85: fn_009cbf85(c); return true;
    case 0x9cbf90: fn_009cbf90(c); return true;
    case 0x9cbf95: fn_009cbf95(c); return true;
    case 0x9cbfa0: fn_009cbfa0(c); return true;
    case 0x9cbfa5: fn_009cbfa5(c); return true;
    case 0x9cbfb0: fn_009cbfb0(c); return true;
    case 0x9cbfb5: fn_009cbfb5(c); return true;
    case 0x9cbfc0: fn_009cbfc0(c); return true;
    case 0x9cbfd0: fn_009cbfd0(c); return true;
    case 0x9cbfe4: fn_009cbfe4(c); return true;
    case 0x9cbff0: fn_009cbff0(c); return true;
    case 0x9cc004: fn_009cc004(c); return true;
    case 0x9cc010: fn_009cc010(c); return true;
    case 0x9cc024: fn_009cc024(c); return true;
    case 0x9cc030: fn_009cc030(c); return true;
    case 0x9cc044: fn_009cc044(c); return true;
    case 0x9cc050: fn_009cc050(c); return true;
    case 0x9cc055: fn_009cc055(c); return true;
    case 0x9cc070: fn_009cc070(c); return true;
    case 0x9cc084: fn_009cc084(c); return true;
    case 0x9cc090: fn_009cc090(c); return true;
    case 0x9cc0a4: fn_009cc0a4(c); return true;
    case 0x9cc0b0: fn_009cc0b0(c); return true;
    case 0x9cc0c4: fn_009cc0c4(c); return true;
    case 0x9cc0d0: fn_009cc0d0(c); return true;
    case 0x9cc0e4: fn_009cc0e4(c); return true;
    case 0x9cc0f0: fn_009cc0f0(c); return true;
    case 0x9cc104: fn_009cc104(c); return true;
    case 0x9cc110: fn_009cc110(c); return true;
    case 0x9cc115: fn_009cc115(c); return true;
    case 0x9cc120: fn_009cc120(c); return true;
    case 0x9cc125: fn_009cc125(c); return true;
    case 0x9cc130: fn_009cc130(c); return true;
    case 0x9cc135: fn_009cc135(c); return true;
    case 0x9cc140: fn_009cc140(c); return true;
    case 0x9cc145: fn_009cc145(c); return true;
    case 0x9cc150: fn_009cc150(c); return true;
    case 0x9cc155: fn_009cc155(c); return true;
    case 0x9cc160: fn_009cc160(c); return true;
    case 0x9cc165: fn_009cc165(c); return true;
    case 0x9cc170: fn_009cc170(c); return true;
    case 0x9cc175: fn_009cc175(c); return true;
    case 0x9cc180: fn_009cc180(c); return true;
    case 0x9cc185: fn_009cc185(c); return true;
    case 0x9cc190: fn_009cc190(c); return true;
    case 0x9cc195: fn_009cc195(c); return true;
    case 0x9cc1a0: fn_009cc1a0(c); return true;
    case 0x9cc1a5: fn_009cc1a5(c); return true;
    case 0x9cc1b0: fn_009cc1b0(c); return true;
    case 0x9cc1b5: fn_009cc1b5(c); return true;
    case 0x9cc1c0: fn_009cc1c0(c); return true;
    case 0x9cc1c5: fn_009cc1c5(c); return true;
    case 0x9cc1d0: fn_009cc1d0(c); return true;
    case 0x9cc1d5: fn_009cc1d5(c); return true;
    case 0x9cc1e0: fn_009cc1e0(c); return true;
    case 0x9cc1e5: fn_009cc1e5(c); return true;
    case 0x9cc1f0: fn_009cc1f0(c); return true;
    case 0x9cc1f5: fn_009cc1f5(c); return true;
    case 0x9cc200: fn_009cc200(c); return true;
    case 0x9cc205: fn_009cc205(c); return true;
    case 0x9cc210: fn_009cc210(c); return true;
    case 0x9cc215: fn_009cc215(c); return true;
    case 0x9cc220: fn_009cc220(c); return true;
    case 0x9cc225: fn_009cc225(c); return true;
    case 0x9cc230: fn_009cc230(c); return true;
    case 0x9cc235: fn_009cc235(c); return true;
    case 0x9cc240: fn_009cc240(c); return true;
    case 0x9cc245: fn_009cc245(c); return true;
    case 0x9cc250: fn_009cc250(c); return true;
    case 0x9cc255: fn_009cc255(c); return true;
    case 0x9cc260: fn_009cc260(c); return true;
    case 0x9cc270: fn_009cc270(c); return true;
    case 0x9cc284: fn_009cc284(c); return true;
    case 0x9cc290: fn_009cc290(c); return true;
    case 0x9cc2a4: fn_009cc2a4(c); return true;
    case 0x9cc2b0: fn_009cc2b0(c); return true;
    case 0x9cc2c4: fn_009cc2c4(c); return true;
    case 0x9cc2d0: fn_009cc2d0(c); return true;
    case 0x9cc2e4: fn_009cc2e4(c); return true;
    case 0x9cc2f0: fn_009cc2f0(c); return true;
    case 0x9cc304: fn_009cc304(c); return true;
    case 0x9cc310: fn_009cc310(c); return true;
    case 0x9cc324: fn_009cc324(c); return true;
    case 0x9cc330: fn_009cc330(c); return true;
    case 0x9cc344: fn_009cc344(c); return true;
    case 0x9cc350: fn_009cc350(c); return true;
    case 0x9cc35b: fn_009cc35b(c); return true;
    case 0x9cc365: fn_009cc365(c); return true;
    case 0x9cc370: fn_009cc370(c); return true;
    case 0x9cc384: fn_009cc384(c); return true;
    case 0x9cc390: fn_009cc390(c); return true;
    case 0x9cc3b0: fn_009cc3b0(c); return true;
    case 0x9cc3c4: fn_009cc3c4(c); return true;
    case 0x9cc3d0: fn_009cc3d0(c); return true;
    case 0x9cc421: fn_009cc421(c); return true;
    case 0x9cc430: fn_009cc430(c); return true;
    case 0x9cc435: fn_009cc435(c); return true;
    case 0x9cc450: fn_009cc450(c); return true;
    case 0x9cc464: fn_009cc464(c); return true;
    case 0x9cc470: fn_009cc470(c); return true;
    case 0x9cc484: fn_009cc484(c); return true;
    case 0x9cc490: fn_009cc490(c); return true;
    case 0x9cc4a4: fn_009cc4a4(c); return true;
    case 0x9cc4b0: fn_009cc4b0(c); return true;
    case 0x9cc4c4: fn_009cc4c4(c); return true;
    case 0x9cc4d0: fn_009cc4d0(c); return true;
    case 0x9cc4e4: fn_009cc4e4(c); return true;
    case 0x9cc4f0: fn_009cc4f0(c); return true;
    case 0x9cc504: fn_009cc504(c); return true;
    case 0x9cc510: fn_009cc510(c); return true;
    case 0x9cc524: fn_009cc524(c); return true;
    case 0x9cc530: fn_009cc530(c); return true;
    case 0x9cc544: fn_009cc544(c); return true;
    case 0x9cc550: fn_009cc550(c); return true;
    case 0x9cc564: fn_009cc564(c); return true;
    case 0x9cc570: fn_009cc570(c); return true;
    case 0x9cc584: fn_009cc584(c); return true;
    case 0x9cc590: fn_009cc590(c); return true;
    case 0x9cc5a4: fn_009cc5a4(c); return true;
    case 0x9cc5b0: fn_009cc5b0(c); return true;
    case 0x9cc601: fn_009cc601(c); return true;
    case 0x9cc610: fn_009cc610(c); return true;
    case 0x9cc624: fn_009cc624(c); return true;
    case 0x9cc630: fn_009cc630(c); return true;
    case 0x9cc644: fn_009cc644(c); return true;
    case 0x9cc650: fn_009cc650(c); return true;
    case 0x9cc655: fn_009cc655(c); return true;
    case 0x9cc660: fn_009cc660(c); return true;
    case 0x9cc665: fn_009cc665(c); return true;
    case 0x9cc670: fn_009cc670(c); return true;
    case 0x9cc675: fn_009cc675(c); return true;
    case 0x9cc680: fn_009cc680(c); return true;
    case 0x9cc685: fn_009cc685(c); return true;
    case 0x9cc690: fn_009cc690(c); return true;
    case 0x9cc695: fn_009cc695(c); return true;
    case 0x9cc6a0: fn_009cc6a0(c); return true;
    case 0x9cc6a5: fn_009cc6a5(c); return true;
    case 0x9cc6b0: fn_009cc6b0(c); return true;
    case 0x9cc6b5: fn_009cc6b5(c); return true;
    case 0x9cc6c0: fn_009cc6c0(c); return true;
    case 0x9cc6c5: fn_009cc6c5(c); return true;
    case 0x9cc6d0: fn_009cc6d0(c); return true;
    case 0x9cc6d5: fn_009cc6d5(c); return true;
    case 0x9cc6e0: fn_009cc6e0(c); return true;
    case 0x9cc6e5: fn_009cc6e5(c); return true;
    case 0x9cc6f0: fn_009cc6f0(c); return true;
    case 0x9cc6f5: fn_009cc6f5(c); return true;
    case 0x9cc700: fn_009cc700(c); return true;
    case 0x9cc705: fn_009cc705(c); return true;
    case 0x9cc710: fn_009cc710(c); return true;
    case 0x9cc715: fn_009cc715(c); return true;
    case 0x9cc720: fn_009cc720(c); return true;
    case 0x9cc725: fn_009cc725(c); return true;
    case 0x9cc730: fn_009cc730(c); return true;
    case 0x9cc735: fn_009cc735(c); return true;
    case 0x9cc740: fn_009cc740(c); return true;
    case 0x9cc745: fn_009cc745(c); return true;
    case 0x9cc750: fn_009cc750(c); return true;
    case 0x9cc755: fn_009cc755(c); return true;
    case 0x9cc760: fn_009cc760(c); return true;
    case 0x9cc765: fn_009cc765(c); return true;
    case 0x9cc770: fn_009cc770(c); return true;
    case 0x9cc775: fn_009cc775(c); return true;
    case 0x9cc780: fn_009cc780(c); return true;
    case 0x9cc785: fn_009cc785(c); return true;
    case 0x9cc790: fn_009cc790(c); return true;
    case 0x9cc795: fn_009cc795(c); return true;
    case 0x9cc7a0: fn_009cc7a0(c); return true;
    case 0x9cc7b0: fn_009cc7b0(c); return true;
    case 0x9cc7c4: fn_009cc7c4(c); return true;
    case 0x9cc7d0: fn_009cc7d0(c); return true;
    case 0x9cc7d5: fn_009cc7d5(c); return true;
    case 0x9cc7e0: fn_009cc7e0(c); return true;
    case 0x9cc7e5: fn_009cc7e5(c); return true;
    case 0x9cc7f0: fn_009cc7f0(c); return true;
    case 0x9cc7f5: fn_009cc7f5(c); return true;
    case 0x9cc800: fn_009cc800(c); return true;
    case 0x9cc805: fn_009cc805(c); return true;
    case 0x9cc810: fn_009cc810(c); return true;
    case 0x9cc815: fn_009cc815(c); return true;
    case 0x9cc820: fn_009cc820(c); return true;
    case 0x9cc825: fn_009cc825(c); return true;
    case 0x9cc830: fn_009cc830(c); return true;
    case 0x9cc835: fn_009cc835(c); return true;
    case 0x9cc840: fn_009cc840(c); return true;
    case 0x9cc845: fn_009cc845(c); return true;
    case 0x9cc850: fn_009cc850(c); return true;
    case 0x9cc855: fn_009cc855(c); return true;
    case 0x9cc860: fn_009cc860(c); return true;
    case 0x9cc865: fn_009cc865(c); return true;
    case 0x9cc870: fn_009cc870(c); return true;
    case 0x9cc875: fn_009cc875(c); return true;
    case 0x9cc880: fn_009cc880(c); return true;
    case 0x9cc885: fn_009cc885(c); return true;
    case 0x9cc890: fn_009cc890(c); return true;
    case 0x9cc895: fn_009cc895(c); return true;
    case 0x9cc8a0: fn_009cc8a0(c); return true;
    case 0x9cc8a5: fn_009cc8a5(c); return true;
    case 0x9cc8b0: fn_009cc8b0(c); return true;
    case 0x9cc8b5: fn_009cc8b5(c); return true;
    case 0x9cc8c0: fn_009cc8c0(c); return true;
    case 0x9cc8c5: fn_009cc8c5(c); return true;
    case 0x9cc8d0: fn_009cc8d0(c); return true;
    case 0x9cc8d5: fn_009cc8d5(c); return true;
    case 0x9cc8e0: fn_009cc8e0(c); return true;
    case 0x9cc8e5: fn_009cc8e5(c); return true;
    case 0x9cc8f0: fn_009cc8f0(c); return true;
    case 0x9cc8f5: fn_009cc8f5(c); return true;
    case 0x9cc900: fn_009cc900(c); return true;
    case 0x9cc905: fn_009cc905(c); return true;
    case 0x9cc910: fn_009cc910(c); return true;
    case 0x9cc915: fn_009cc915(c); return true;
    case 0x9cc920: fn_009cc920(c); return true;
    case 0x9cc930: fn_009cc930(c); return true;
    case 0x9cc944: fn_009cc944(c); return true;
    case 0x9cc950: fn_009cc950(c); return true;
    case 0x9cc955: fn_009cc955(c); return true;
    case 0x9cc960: fn_009cc960(c); return true;
    case 0x9cc965: fn_009cc965(c); return true;
    case 0x9cc970: fn_009cc970(c); return true;
    case 0x9cc975: fn_009cc975(c); return true;
    case 0x9cc980: fn_009cc980(c); return true;
    case 0x9cc985: fn_009cc985(c); return true;
    case 0x9cc990: fn_009cc990(c); return true;
    case 0x9cc995: fn_009cc995(c); return true;
    case 0x9cc9a0: fn_009cc9a0(c); return true;
    case 0x9cc9a5: fn_009cc9a5(c); return true;
    case 0x9cc9b0: fn_009cc9b0(c); return true;
    case 0x9cc9b5: fn_009cc9b5(c); return true;
    case 0x9cc9c0: fn_009cc9c0(c); return true;
    case 0x9cc9c5: fn_009cc9c5(c); return true;
    case 0x9cc9d0: fn_009cc9d0(c); return true;
    case 0x9cc9d5: fn_009cc9d5(c); return true;
    case 0x9cc9e0: fn_009cc9e0(c); return true;
    case 0x9cc9e5: fn_009cc9e5(c); return true;
    case 0x9cc9f0: fn_009cc9f0(c); return true;
    case 0x9cc9f5: fn_009cc9f5(c); return true;
    case 0x9cca00: fn_009cca00(c); return true;
    case 0x9cca05: fn_009cca05(c); return true;
    case 0x9cca10: fn_009cca10(c); return true;
    case 0x9cca15: fn_009cca15(c); return true;
    case 0x9cca20: fn_009cca20(c); return true;
    case 0x9cca25: fn_009cca25(c); return true;
    case 0x9cca30: fn_009cca30(c); return true;
    case 0x9cca35: fn_009cca35(c); return true;
    case 0x9cca40: fn_009cca40(c); return true;
    case 0x9cca45: fn_009cca45(c); return true;
    case 0x9cca50: fn_009cca50(c); return true;
    case 0x9cca55: fn_009cca55(c); return true;
    case 0x9cca60: fn_009cca60(c); return true;
    case 0x9cca65: fn_009cca65(c); return true;
    case 0x9cca70: fn_009cca70(c); return true;
    case 0x9cca75: fn_009cca75(c); return true;
    case 0x9cca80: fn_009cca80(c); return true;
    case 0x9cca85: fn_009cca85(c); return true;
    case 0x9cca90: fn_009cca90(c); return true;
    case 0x9cca95: fn_009cca95(c); return true;
    case 0x9ccaa0: fn_009ccaa0(c); return true;
    case 0x9ccab0: fn_009ccab0(c); return true;
    case 0x9ccac0: fn_009ccac0(c); return true;
    case 0x9ccad4: fn_009ccad4(c); return true;
    case 0x9ccae0: fn_009ccae0(c); return true;
    case 0x9ccae5: fn_009ccae5(c); return true;
    case 0x9ccaf0: fn_009ccaf0(c); return true;
    case 0x9ccaf5: fn_009ccaf5(c); return true;
    case 0x9ccb00: fn_009ccb00(c); return true;
    case 0x9ccb05: fn_009ccb05(c); return true;
    case 0x9ccb10: fn_009ccb10(c); return true;
    case 0x9ccb15: fn_009ccb15(c); return true;
    case 0x9ccb20: fn_009ccb20(c); return true;
    case 0x9ccb25: fn_009ccb25(c); return true;
    case 0x9ccb30: fn_009ccb30(c); return true;
    case 0x9ccb35: fn_009ccb35(c); return true;
    case 0x9ccb40: fn_009ccb40(c); return true;
    case 0x9ccb45: fn_009ccb45(c); return true;
    case 0x9ccb50: fn_009ccb50(c); return true;
    case 0x9ccb55: fn_009ccb55(c); return true;
    case 0x9ccb60: fn_009ccb60(c); return true;
    case 0x9ccb65: fn_009ccb65(c); return true;
    case 0x9ccb70: fn_009ccb70(c); return true;
    case 0x9ccb75: fn_009ccb75(c); return true;
    case 0x9ccb80: fn_009ccb80(c); return true;
    case 0x9ccb85: fn_009ccb85(c); return true;
    case 0x9ccb90: fn_009ccb90(c); return true;
    case 0x9ccb95: fn_009ccb95(c); return true;
    case 0x9ccba0: fn_009ccba0(c); return true;
    case 0x9ccba5: fn_009ccba5(c); return true;
    case 0x9ccbb0: fn_009ccbb0(c); return true;
    case 0x9ccbb5: fn_009ccbb5(c); return true;
    case 0x9ccbc0: fn_009ccbc0(c); return true;
    case 0x9ccbc5: fn_009ccbc5(c); return true;
    case 0x9ccbd0: fn_009ccbd0(c); return true;
    case 0x9ccbd5: fn_009ccbd5(c); return true;
    case 0x9ccbe0: fn_009ccbe0(c); return true;
    case 0x9ccbe5: fn_009ccbe5(c); return true;
    case 0x9ccbf0: fn_009ccbf0(c); return true;
    case 0x9ccbf5: fn_009ccbf5(c); return true;
    case 0x9ccc00: fn_009ccc00(c); return true;
    case 0x9ccc05: fn_009ccc05(c); return true;
    case 0x9ccc10: fn_009ccc10(c); return true;
    case 0x9ccc15: fn_009ccc15(c); return true;
    case 0x9ccc20: fn_009ccc20(c); return true;
    case 0x9ccc25: fn_009ccc25(c); return true;
    case 0x9ccc30: fn_009ccc30(c); return true;
    case 0x9ccc40: fn_009ccc40(c); return true;
    case 0x9ccc50: fn_009ccc50(c); return true;
    case 0x9ccc64: fn_009ccc64(c); return true;
    case 0x9ccc70: fn_009ccc70(c); return true;
    case 0x9ccc75: fn_009ccc75(c); return true;
    case 0x9ccc80: fn_009ccc80(c); return true;
    case 0x9ccc85: fn_009ccc85(c); return true;
    case 0x9ccc90: fn_009ccc90(c); return true;
    case 0x9ccc95: fn_009ccc95(c); return true;
    case 0x9ccca0: fn_009ccca0(c); return true;
    case 0x9ccca5: fn_009ccca5(c); return true;
    case 0x9cccb0: fn_009cccb0(c); return true;
    case 0x9cccb5: fn_009cccb5(c); return true;
    case 0x9cccc0: fn_009cccc0(c); return true;
    case 0x9cccc5: fn_009cccc5(c); return true;
    case 0x9cccd0: fn_009cccd0(c); return true;
    case 0x9cccd5: fn_009cccd5(c); return true;
    case 0x9ccce0: fn_009ccce0(c); return true;
    case 0x9ccce5: fn_009ccce5(c); return true;
    case 0x9cccf0: fn_009cccf0(c); return true;
    case 0x9cccf5: fn_009cccf5(c); return true;
    case 0x9ccd00: fn_009ccd00(c); return true;
    case 0x9ccd05: fn_009ccd05(c); return true;
    case 0x9ccd10: fn_009ccd10(c); return true;
    case 0x9ccd15: fn_009ccd15(c); return true;
    case 0x9ccd20: fn_009ccd20(c); return true;
    case 0x9ccd25: fn_009ccd25(c); return true;
    case 0x9ccd30: fn_009ccd30(c); return true;
    case 0x9ccd35: fn_009ccd35(c); return true;
    case 0x9ccd40: fn_009ccd40(c); return true;
    case 0x9ccd45: fn_009ccd45(c); return true;
    case 0x9ccd50: fn_009ccd50(c); return true;
    case 0x9ccd55: fn_009ccd55(c); return true;
    case 0x9ccd60: fn_009ccd60(c); return true;
    case 0x9ccd65: fn_009ccd65(c); return true;
    case 0x9ccd70: fn_009ccd70(c); return true;
    case 0x9ccd75: fn_009ccd75(c); return true;
    case 0x9ccd80: fn_009ccd80(c); return true;
    case 0x9ccd85: fn_009ccd85(c); return true;
    case 0x9ccd90: fn_009ccd90(c); return true;
    case 0x9ccd95: fn_009ccd95(c); return true;
    case 0x9ccda0: fn_009ccda0(c); return true;
    case 0x9ccda5: fn_009ccda5(c); return true;
    case 0x9ccdb0: fn_009ccdb0(c); return true;
    case 0x9ccdb5: fn_009ccdb5(c); return true;
    case 0x9ccdc0: fn_009ccdc0(c); return true;
    case 0x9ccdd0: fn_009ccdd0(c); return true;
    case 0x9ccde0: fn_009ccde0(c); return true;
    case 0x9ccdf4: fn_009ccdf4(c); return true;
    case 0x9cce00: fn_009cce00(c); return true;
    case 0x9cce05: fn_009cce05(c); return true;
    case 0x9cce10: fn_009cce10(c); return true;
    case 0x9cce15: fn_009cce15(c); return true;
    case 0x9cce20: fn_009cce20(c); return true;
    case 0x9cce25: fn_009cce25(c); return true;
    case 0x9cce30: fn_009cce30(c); return true;
    case 0x9cce35: fn_009cce35(c); return true;
    case 0x9cce40: fn_009cce40(c); return true;
    case 0x9cce45: fn_009cce45(c); return true;
    case 0x9cce50: fn_009cce50(c); return true;
    case 0x9cce55: fn_009cce55(c); return true;
    case 0x9cce60: fn_009cce60(c); return true;
    case 0x9cce65: fn_009cce65(c); return true;
    case 0x9cce70: fn_009cce70(c); return true;
    case 0x9cce75: fn_009cce75(c); return true;
    case 0x9cce80: fn_009cce80(c); return true;
    case 0x9cce85: fn_009cce85(c); return true;
    case 0x9cce90: fn_009cce90(c); return true;
    case 0x9cce95: fn_009cce95(c); return true;
    case 0x9ccea0: fn_009ccea0(c); return true;
    case 0x9ccea5: fn_009ccea5(c); return true;
    case 0x9cceb0: fn_009cceb0(c); return true;
    case 0x9cceb5: fn_009cceb5(c); return true;
    case 0x9ccec0: fn_009ccec0(c); return true;
    case 0x9ccec5: fn_009ccec5(c); return true;
    case 0x9cced0: fn_009cced0(c); return true;
    case 0x9cced5: fn_009cced5(c); return true;
    case 0x9ccee0: fn_009ccee0(c); return true;
    case 0x9ccee5: fn_009ccee5(c); return true;
    case 0x9ccef0: fn_009ccef0(c); return true;
    case 0x9ccef5: fn_009ccef5(c); return true;
    case 0x9ccf00: fn_009ccf00(c); return true;
    case 0x9ccf05: fn_009ccf05(c); return true;
    case 0x9ccf10: fn_009ccf10(c); return true;
    case 0x9ccf15: fn_009ccf15(c); return true;
    case 0x9ccf20: fn_009ccf20(c); return true;
    case 0x9ccf25: fn_009ccf25(c); return true;
    case 0x9ccf30: fn_009ccf30(c); return true;
    case 0x9ccf35: fn_009ccf35(c); return true;
    case 0x9ccf40: fn_009ccf40(c); return true;
    case 0x9ccf45: fn_009ccf45(c); return true;
    case 0x9ccf50: fn_009ccf50(c); return true;
    case 0x9ccf60: fn_009ccf60(c); return true;
    case 0x9ccf70: fn_009ccf70(c); return true;
    case 0x9ccf84: fn_009ccf84(c); return true;
    case 0x9ccf90: fn_009ccf90(c); return true;
    case 0x9ccfa4: fn_009ccfa4(c); return true;
    case 0x9ccfb0: fn_009ccfb0(c); return true;
    case 0x9ccfb5: fn_009ccfb5(c); return true;
    case 0x9ccfc0: fn_009ccfc0(c); return true;
    case 0x9ccfc5: fn_009ccfc5(c); return true;
    case 0x9ccfd0: fn_009ccfd0(c); return true;
    case 0x9ccfd5: fn_009ccfd5(c); return true;
    case 0x9ccfe0: fn_009ccfe0(c); return true;
    case 0x9ccfe5: fn_009ccfe5(c); return true;
    case 0x9ccff0: fn_009ccff0(c); return true;
    case 0x9ccff5: fn_009ccff5(c); return true;
    case 0x9cd000: fn_009cd000(c); return true;
    case 0x9cd005: fn_009cd005(c); return true;
    case 0x9cd010: fn_009cd010(c); return true;
    case 0x9cd015: fn_009cd015(c); return true;
    case 0x9cd020: fn_009cd020(c); return true;
    case 0x9cd025: fn_009cd025(c); return true;
    case 0x9cd030: fn_009cd030(c); return true;
    case 0x9cd035: fn_009cd035(c); return true;
    case 0x9cd040: fn_009cd040(c); return true;
    case 0x9cd045: fn_009cd045(c); return true;
    case 0x9cd050: fn_009cd050(c); return true;
    case 0x9cd055: fn_009cd055(c); return true;
    case 0x9cd060: fn_009cd060(c); return true;
    case 0x9cd065: fn_009cd065(c); return true;
    case 0x9cd070: fn_009cd070(c); return true;
    case 0x9cd075: fn_009cd075(c); return true;
    case 0x9cd080: fn_009cd080(c); return true;
    case 0x9cd085: fn_009cd085(c); return true;
    case 0x9cd090: fn_009cd090(c); return true;
    case 0x9cd095: fn_009cd095(c); return true;
    case 0x9cd0a0: fn_009cd0a0(c); return true;
    case 0x9cd0a5: fn_009cd0a5(c); return true;
    case 0x9cd0b0: fn_009cd0b0(c); return true;
    case 0x9cd0b5: fn_009cd0b5(c); return true;
    case 0x9cd0c0: fn_009cd0c0(c); return true;
    case 0x9cd0c5: fn_009cd0c5(c); return true;
    case 0x9cd0d0: fn_009cd0d0(c); return true;
    case 0x9cd0d5: fn_009cd0d5(c); return true;
    case 0x9cd0e0: fn_009cd0e0(c); return true;
    case 0x9cd0e5: fn_009cd0e5(c); return true;
    case 0x9cd0f0: fn_009cd0f0(c); return true;
    case 0x9cd0f5: fn_009cd0f5(c); return true;
    case 0x9cd100: fn_009cd100(c); return true;
    case 0x9cd110: fn_009cd110(c); return true;
    case 0x9cd120: fn_009cd120(c); return true;
    case 0x9cd134: fn_009cd134(c); return true;
    case 0x9cd140: fn_009cd140(c); return true;
    case 0x9cd145: fn_009cd145(c); return true;
    case 0x9cd150: fn_009cd150(c); return true;
    case 0x9cd155: fn_009cd155(c); return true;
    case 0x9cd160: fn_009cd160(c); return true;
    case 0x9cd165: fn_009cd165(c); return true;
    case 0x9cd170: fn_009cd170(c); return true;
    case 0x9cd175: fn_009cd175(c); return true;
    case 0x9cd180: fn_009cd180(c); return true;
    case 0x9cd185: fn_009cd185(c); return true;
    case 0x9cd190: fn_009cd190(c); return true;
    case 0x9cd195: fn_009cd195(c); return true;
    case 0x9cd1a0: fn_009cd1a0(c); return true;
    case 0x9cd1a5: fn_009cd1a5(c); return true;
    case 0x9cd1b0: fn_009cd1b0(c); return true;
    case 0x9cd1b5: fn_009cd1b5(c); return true;
    case 0x9cd1c0: fn_009cd1c0(c); return true;
    case 0x9cd1c5: fn_009cd1c5(c); return true;
    case 0x9cd1d0: fn_009cd1d0(c); return true;
    case 0x9cd1d5: fn_009cd1d5(c); return true;
    case 0x9cd1e0: fn_009cd1e0(c); return true;
    case 0x9cd1e5: fn_009cd1e5(c); return true;
    case 0x9cd1f0: fn_009cd1f0(c); return true;
    case 0x9cd1f5: fn_009cd1f5(c); return true;
    case 0x9cd200: fn_009cd200(c); return true;
    case 0x9cd205: fn_009cd205(c); return true;
    case 0x9cd210: fn_009cd210(c); return true;
    case 0x9cd215: fn_009cd215(c); return true;
    case 0x9cd220: fn_009cd220(c); return true;
    case 0x9cd225: fn_009cd225(c); return true;
    case 0x9cd230: fn_009cd230(c); return true;
    case 0x9cd235: fn_009cd235(c); return true;
    case 0x9cd240: fn_009cd240(c); return true;
    case 0x9cd245: fn_009cd245(c); return true;
    case 0x9cd250: fn_009cd250(c); return true;
    case 0x9cd255: fn_009cd255(c); return true;
    case 0x9cd260: fn_009cd260(c); return true;
    case 0x9cd265: fn_009cd265(c); return true;
    case 0x9cd270: fn_009cd270(c); return true;
    case 0x9cd275: fn_009cd275(c); return true;
    case 0x9cd280: fn_009cd280(c); return true;
    case 0x9cd285: fn_009cd285(c); return true;
    case 0x9cd290: fn_009cd290(c); return true;
    case 0x9cd2a0: fn_009cd2a0(c); return true;
    case 0x9cd2b0: fn_009cd2b0(c); return true;
    case 0x9cd2c4: fn_009cd2c4(c); return true;
    case 0x9cd2d0: fn_009cd2d0(c); return true;
    case 0x9cd2d5: fn_009cd2d5(c); return true;
    case 0x9cd2e0: fn_009cd2e0(c); return true;
    case 0x9cd2e5: fn_009cd2e5(c); return true;
    case 0x9cd2f0: fn_009cd2f0(c); return true;
    case 0x9cd2f5: fn_009cd2f5(c); return true;
    case 0x9cd300: fn_009cd300(c); return true;
    case 0x9cd305: fn_009cd305(c); return true;
    case 0x9cd310: fn_009cd310(c); return true;
    case 0x9cd315: fn_009cd315(c); return true;
    case 0x9cd320: fn_009cd320(c); return true;
    case 0x9cd325: fn_009cd325(c); return true;
    case 0x9cd330: fn_009cd330(c); return true;
    case 0x9cd335: fn_009cd335(c); return true;
    case 0x9cd340: fn_009cd340(c); return true;
    case 0x9cd345: fn_009cd345(c); return true;
    case 0x9cd350: fn_009cd350(c); return true;
    case 0x9cd355: fn_009cd355(c); return true;
    case 0x9cd360: fn_009cd360(c); return true;
    case 0x9cd365: fn_009cd365(c); return true;
    case 0x9cd370: fn_009cd370(c); return true;
    case 0x9cd375: fn_009cd375(c); return true;
    case 0x9cd380: fn_009cd380(c); return true;
    case 0x9cd385: fn_009cd385(c); return true;
    case 0x9cd390: fn_009cd390(c); return true;
    case 0x9cd395: fn_009cd395(c); return true;
    case 0x9cd3a0: fn_009cd3a0(c); return true;
    case 0x9cd3a5: fn_009cd3a5(c); return true;
    case 0x9cd3b0: fn_009cd3b0(c); return true;
    case 0x9cd3b5: fn_009cd3b5(c); return true;
    case 0x9cd3c0: fn_009cd3c0(c); return true;
    case 0x9cd3c5: fn_009cd3c5(c); return true;
    case 0x9cd3d0: fn_009cd3d0(c); return true;
    default: return false;
    }
}
