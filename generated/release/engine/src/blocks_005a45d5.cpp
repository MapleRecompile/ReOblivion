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
__attribute__((noinline)) void fn_009a45d5(X86 *RECOMP_CTX c) {
    wr32(0xadc0dcu, (uint32_t)(c->r[0]));  /* 009a45d5 MOV dword ptr [0xadc0dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a45da RET */
}
__attribute__((noinline)) void fn_009a45e0(X86 *RECOMP_CTX c) {
    {   /* 009a45e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a45e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a45e0u; recomp_jump(c, 0x9a45e5u); return;
}
__attribute__((noinline)) void fn_009a45e5(X86 *RECOMP_CTX c) {
    wr32(0xadc0c4u, (uint32_t)(c->r[0]));  /* 009a45e5 MOV dword ptr [0xadc0c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a45ea RET */
}
__attribute__((noinline)) void fn_009a45f0(X86 *RECOMP_CTX c) {
    {   /* 009a45f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a45f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a45f0u; recomp_jump(c, 0x9a45f5u); return;
}
__attribute__((noinline)) void fn_009a45f5(X86 *RECOMP_CTX c) {
    wr32(0xadc080u, (uint32_t)(c->r[0]));  /* 009a45f5 MOV dword ptr [0xadc080],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a45fa RET */
}
__attribute__((noinline)) void fn_009a4600(X86 *RECOMP_CTX c) {
    {   /* 009a4600 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4605u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a4600u; recomp_jump(c, 0x9a4605u); return;
}
__attribute__((noinline)) void fn_009a4605(X86 *RECOMP_CTX c) {
    wr32(0xadc0d4u, (uint32_t)(c->r[0]));  /* 009a4605 MOV dword ptr [0xadc0d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a460a RET */
}
__attribute__((noinline)) void fn_009a4610(X86 *RECOMP_CTX c) {
    {   /* 009a4610 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4615u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a4610u; recomp_jump(c, 0x9a4615u); return;
}
__attribute__((noinline)) void fn_009a4615(X86 *RECOMP_CTX c) {
    wr32(0xadc078u, (uint32_t)(c->r[0]));  /* 009a4615 MOV dword ptr [0xadc078],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a461a RET */
}
__attribute__((noinline)) void fn_009a4620(X86 *RECOMP_CTX c) {
    {   /* 009a4620 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4625u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a4620u; recomp_jump(c, 0x9a4625u); return;
}
__attribute__((noinline)) void fn_009a4625(X86 *RECOMP_CTX c) {
    wr32(0xadc094u, (uint32_t)(c->r[0]));  /* 009a4625 MOV dword ptr [0xadc094],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a462a RET */
}
__attribute__((noinline)) void fn_009a4630(X86 *RECOMP_CTX c) {
    {   /* 009a4630 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4635u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a4630u; recomp_jump(c, 0x9a4635u); return;
}
__attribute__((noinline)) void fn_009a4635(X86 *RECOMP_CTX c) {
    wr32(0xadc0b4u, (uint32_t)(c->r[0]));  /* 009a4635 MOV dword ptr [0xadc0b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a463a RET */
}
__attribute__((noinline)) void fn_009a4640(X86 *RECOMP_CTX c) {
    {   /* 009a4640 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4645u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a4640u; recomp_jump(c, 0x9a4645u); return;
}
__attribute__((noinline)) void fn_009a4645(X86 *RECOMP_CTX c) {
    wr32(0xadc0b0u, (uint32_t)(c->r[0]));  /* 009a4645 MOV dword ptr [0xadc0b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a464a RET */
}
__attribute__((noinline)) void fn_009a4650(X86 *RECOMP_CTX c) {
    {   /* 009a4650 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4655u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a4650u; recomp_jump(c, 0x9a4655u); return;
}
__attribute__((noinline)) void fn_009a4655(X86 *RECOMP_CTX c) {
    wr32(0xadc0c0u, (uint32_t)(c->r[0]));  /* 009a4655 MOV dword ptr [0xadc0c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a465a RET */
}
__attribute__((noinline)) void fn_009a4660(X86 *RECOMP_CTX c) {
    {   /* 009a4660 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4665u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a4660u; recomp_jump(c, 0x9a4665u); return;
}
__attribute__((noinline)) void fn_009a4665(X86 *RECOMP_CTX c) {
    wr32(0xadc0acu, (uint32_t)(c->r[0]));  /* 009a4665 MOV dword ptr [0xadc0ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a466a RET */
}
__attribute__((noinline)) void fn_009a4670(X86 *RECOMP_CTX c) {
    {   /* 009a4670 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4675u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a4670u; recomp_jump(c, 0x9a4675u); return;
}
__attribute__((noinline)) void fn_009a4675(X86 *RECOMP_CTX c) {
    wr32(0xadc088u, (uint32_t)(c->r[0]));  /* 009a4675 MOV dword ptr [0xadc088],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a467a RET */
}
__attribute__((noinline)) void fn_009a4680(X86 *RECOMP_CTX c) {
    {   /* 009a4680 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4685u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a4680u; recomp_jump(c, 0x9a4685u); return;
}
__attribute__((noinline)) void fn_009a4685(X86 *RECOMP_CTX c) {
    wr32(0xadc0c8u, (uint32_t)(c->r[0]));  /* 009a4685 MOV dword ptr [0xadc0c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a468a RET */
}
__attribute__((noinline)) void fn_009a4690(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc0d0u;  /* 009a4690 MOV ECX,0xadc0d0 */
    c->eip = 0x9a4695u; recomp_jump(c, 0x6f0c20u); return;  /* 009a4695 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a46a0(X86 *RECOMP_CTX c) {
    {   /* 009a46a0 PUSH 0xa10f04 */
        uint32_t v_ = 0xa10f04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a46a5 PUSH 0xa10ef0 */
        uint32_t v_ = 0xa10ef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc0b8u;  /* 009a46aa MOV ECX,0xadc0b8 */
    {   /* 009a46af CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a46b4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9a46afu; recomp_jump(c, 0x9a46b4u); return;
}
__attribute__((noinline)) void fn_009a46b4(X86 *RECOMP_CTX c) {
    {   /* 009a46b4 PUSH 0x9e0d10 */
        uint32_t v_ = 0x9e0d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a46b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a46beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a46b9u; recomp_jump(c, 0x9a46beu); return;
}
__attribute__((noinline)) void fn_009a46be(X86 *RECOMP_CTX c) {
    {   /* 009a46be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a46bf RET */
}
__attribute__((noinline)) void fn_009a46c0(X86 *RECOMP_CTX c) {
    {   /* 009a46c0 PUSH 0xa10f20 */
        uint32_t v_ = 0xa10f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a46c5 PUSH 0xa10f08 */
        uint32_t v_ = 0xa10f08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc098u;  /* 009a46ca MOV ECX,0xadc098 */
    {   /* 009a46cf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a46d4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9a46cfu; recomp_jump(c, 0x9a46d4u); return;
}
__attribute__((noinline)) void fn_009a46d4(X86 *RECOMP_CTX c) {
    {   /* 009a46d4 PUSH 0x9e0d20 */
        uint32_t v_ = 0x9e0d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a46d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a46deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a46d9u; recomp_jump(c, 0x9a46deu); return;
}
__attribute__((noinline)) void fn_009a46de(X86 *RECOMP_CTX c) {
    {   /* 009a46de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a46df RET */
}
__attribute__((noinline)) void fn_009a46e0(X86 *RECOMP_CTX c) {
    {   /* 009a46e0 PUSH 0xa10f38 */
        uint32_t v_ = 0xa10f38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a46e5 PUSH 0xa10f24 */
        uint32_t v_ = 0xa10f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc0a0u;  /* 009a46ea MOV ECX,0xadc0a0 */
    {   /* 009a46ef CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a46f4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9a46efu; recomp_jump(c, 0x9a46f4u); return;
}
__attribute__((noinline)) void fn_009a46f4(X86 *RECOMP_CTX c) {
    {   /* 009a46f4 PUSH 0x9e0d30 */
        uint32_t v_ = 0x9e0d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a46f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a46feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a46f9u; recomp_jump(c, 0x9a46feu); return;
}
__attribute__((noinline)) void fn_009a46fe(X86 *RECOMP_CTX c) {
    {   /* 009a46fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a46ff RET */
}
__attribute__((noinline)) void fn_009a4700(X86 *RECOMP_CTX c) {
    {   /* 009a4700 PUSH 0xa10f50 */
        uint32_t v_ = 0xa10f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4705 PUSH 0xa10f3c */
        uint32_t v_ = 0xa10f3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc068u;  /* 009a470a MOV ECX,0xadc068 */
    {   /* 009a470f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4714u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9a470fu; recomp_jump(c, 0x9a4714u); return;
}
__attribute__((noinline)) void fn_009a4714(X86 *RECOMP_CTX c) {
    {   /* 009a4714 PUSH 0x9e0d40 */
        uint32_t v_ = 0x9e0d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a471eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4719u; recomp_jump(c, 0x9a471eu); return;
}
__attribute__((noinline)) void fn_009a471e(X86 *RECOMP_CTX c) {
    {   /* 009a471e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a471f RET */
}
__attribute__((noinline)) void fn_009a4720(X86 *RECOMP_CTX c) {
    {   /* 009a4720 PUSH 0xa11088 */
        uint32_t v_ = 0xa11088u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4725 PUSH 0xa11078 */
        uint32_t v_ = 0xa11078u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc0e8u;  /* 009a472a MOV ECX,0xadc0e8 */
    {   /* 009a472f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4734u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a472fu; recomp_jump(c, 0x9a4734u); return;
}
__attribute__((noinline)) void fn_009a4734(X86 *RECOMP_CTX c) {
    {   /* 009a4734 PUSH 0x9e0d50 */
        uint32_t v_ = 0x9e0d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4739 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a473eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4739u; recomp_jump(c, 0x9a473eu); return;
}
__attribute__((noinline)) void fn_009a473e(X86 *RECOMP_CTX c) {
    {   /* 009a473e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a473f RET */
}
__attribute__((noinline)) void fn_009a4740(X86 *RECOMP_CTX c) {
    {   /* 009a4740 PUSH 0x9ff508 */
        uint32_t v_ = 0x9ff508u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4745 PUSH 0xa11090 */
        uint32_t v_ = 0xa11090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc0e0u;  /* 009a474a MOV ECX,0xadc0e0 */
    {   /* 009a474f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4754u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a474fu; recomp_jump(c, 0x9a4754u); return;
}
__attribute__((noinline)) void fn_009a4754(X86 *RECOMP_CTX c) {
    {   /* 009a4754 PUSH 0x9e0d60 */
        uint32_t v_ = 0x9e0d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a475eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4759u; recomp_jump(c, 0x9a475eu); return;
}
__attribute__((noinline)) void fn_009a475e(X86 *RECOMP_CTX c) {
    {   /* 009a475e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a475f RET */
}
__attribute__((noinline)) void fn_009a4760(X86 *RECOMP_CTX c) {
    {   /* 009a4760 PUSH 0xa110b4 */
        uint32_t v_ = 0xa110b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4765 PUSH 0xa110a0 */
        uint32_t v_ = 0xa110a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc0f8u;  /* 009a476a MOV ECX,0xadc0f8 */
    {   /* 009a476f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4774u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a476fu; recomp_jump(c, 0x9a4774u); return;
}
__attribute__((noinline)) void fn_009a4774(X86 *RECOMP_CTX c) {
    {   /* 009a4774 PUSH 0x9e0d70 */
        uint32_t v_ = 0x9e0d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4779 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a477eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4779u; recomp_jump(c, 0x9a477eu); return;
}
__attribute__((noinline)) void fn_009a477e(X86 *RECOMP_CTX c) {
    {   /* 009a477e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a477f RET */
}
__attribute__((noinline)) void fn_009a4780(X86 *RECOMP_CTX c) {
    {   /* 009a4780 PUSH 0xa110d4 */
        uint32_t v_ = 0xa110d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4785 PUSH 0xa110bc */
        uint32_t v_ = 0xa110bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc0f0u;  /* 009a478a MOV ECX,0xadc0f0 */
    {   /* 009a478f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4794u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a478fu; recomp_jump(c, 0x9a4794u); return;
}
__attribute__((noinline)) void fn_009a4794(X86 *RECOMP_CTX c) {
    {   /* 009a4794 PUSH 0x9e0d80 */
        uint32_t v_ = 0x9e0d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a479eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4799u; recomp_jump(c, 0x9a479eu); return;
}
__attribute__((noinline)) void fn_009a479e(X86 *RECOMP_CTX c) {
    {   /* 009a479e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a479f RET */
}
__attribute__((noinline)) void fn_009a47a0(X86 *RECOMP_CTX c) {
    {   /* 009a47a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a47a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a47a0u; recomp_jump(c, 0x9a47a5u); return;
}
__attribute__((noinline)) void fn_009a47a5(X86 *RECOMP_CTX c) {
    wr32(0xadc12cu, (uint32_t)(c->r[0]));  /* 009a47a5 MOV dword ptr [0xadc12c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a47aa RET */
}
__attribute__((noinline)) void fn_009a47b0(X86 *RECOMP_CTX c) {
    {   /* 009a47b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a47b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a47b0u; recomp_jump(c, 0x9a47b5u); return;
}
__attribute__((noinline)) void fn_009a47b5(X86 *RECOMP_CTX c) {
    wr32(0xadc110u, (uint32_t)(c->r[0]));  /* 009a47b5 MOV dword ptr [0xadc110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a47ba RET */
}
__attribute__((noinline)) void fn_009a47c0(X86 *RECOMP_CTX c) {
    {   /* 009a47c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a47c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a47c0u; recomp_jump(c, 0x9a47c5u); return;
}
__attribute__((noinline)) void fn_009a47c5(X86 *RECOMP_CTX c) {
    wr32(0xadc128u, (uint32_t)(c->r[0]));  /* 009a47c5 MOV dword ptr [0xadc128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a47ca RET */
}
__attribute__((noinline)) void fn_009a47d0(X86 *RECOMP_CTX c) {
    {   /* 009a47d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a47d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a47d0u; recomp_jump(c, 0x9a47d5u); return;
}
__attribute__((noinline)) void fn_009a47d5(X86 *RECOMP_CTX c) {
    wr32(0xadc160u, (uint32_t)(c->r[0]));  /* 009a47d5 MOV dword ptr [0xadc160],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a47da RET */
}
__attribute__((noinline)) void fn_009a47e0(X86 *RECOMP_CTX c) {
    {   /* 009a47e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a47e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a47e0u; recomp_jump(c, 0x9a47e5u); return;
}
__attribute__((noinline)) void fn_009a47e5(X86 *RECOMP_CTX c) {
    wr32(0xadc13cu, (uint32_t)(c->r[0]));  /* 009a47e5 MOV dword ptr [0xadc13c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a47ea RET */
}
__attribute__((noinline)) void fn_009a47f0(X86 *RECOMP_CTX c) {
    {   /* 009a47f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a47f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a47f0u; recomp_jump(c, 0x9a47f5u); return;
}
__attribute__((noinline)) void fn_009a47f5(X86 *RECOMP_CTX c) {
    wr32(0xadc10cu, (uint32_t)(c->r[0]));  /* 009a47f5 MOV dword ptr [0xadc10c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a47fa RET */
}
__attribute__((noinline)) void fn_009a4800(X86 *RECOMP_CTX c) {
    {   /* 009a4800 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4805u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a4800u; recomp_jump(c, 0x9a4805u); return;
}
__attribute__((noinline)) void fn_009a4805(X86 *RECOMP_CTX c) {
    wr32(0xadc16cu, (uint32_t)(c->r[0]));  /* 009a4805 MOV dword ptr [0xadc16c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a480a RET */
}
__attribute__((noinline)) void fn_009a4810(X86 *RECOMP_CTX c) {
    {   /* 009a4810 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4815u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a4810u; recomp_jump(c, 0x9a4815u); return;
}
__attribute__((noinline)) void fn_009a4815(X86 *RECOMP_CTX c) {
    wr32(0xadc118u, (uint32_t)(c->r[0]));  /* 009a4815 MOV dword ptr [0xadc118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a481a RET */
}
__attribute__((noinline)) void fn_009a4820(X86 *RECOMP_CTX c) {
    {   /* 009a4820 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4825u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a4820u; recomp_jump(c, 0x9a4825u); return;
}
__attribute__((noinline)) void fn_009a4825(X86 *RECOMP_CTX c) {
    wr32(0xadc120u, (uint32_t)(c->r[0]));  /* 009a4825 MOV dword ptr [0xadc120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a482a RET */
}
__attribute__((noinline)) void fn_009a4830(X86 *RECOMP_CTX c) {
    {   /* 009a4830 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4835u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a4830u; recomp_jump(c, 0x9a4835u); return;
}
__attribute__((noinline)) void fn_009a4835(X86 *RECOMP_CTX c) {
    wr32(0xadc170u, (uint32_t)(c->r[0]));  /* 009a4835 MOV dword ptr [0xadc170],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a483a RET */
}
__attribute__((noinline)) void fn_009a4840(X86 *RECOMP_CTX c) {
    {   /* 009a4840 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4845u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a4840u; recomp_jump(c, 0x9a4845u); return;
}
__attribute__((noinline)) void fn_009a4845(X86 *RECOMP_CTX c) {
    wr32(0xadc158u, (uint32_t)(c->r[0]));  /* 009a4845 MOV dword ptr [0xadc158],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a484a RET */
}
__attribute__((noinline)) void fn_009a4850(X86 *RECOMP_CTX c) {
    {   /* 009a4850 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4855u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a4850u; recomp_jump(c, 0x9a4855u); return;
}
__attribute__((noinline)) void fn_009a4855(X86 *RECOMP_CTX c) {
    wr32(0xadc11cu, (uint32_t)(c->r[0]));  /* 009a4855 MOV dword ptr [0xadc11c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a485a RET */
}
__attribute__((noinline)) void fn_009a4860(X86 *RECOMP_CTX c) {
    {   /* 009a4860 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4865u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a4860u; recomp_jump(c, 0x9a4865u); return;
}
__attribute__((noinline)) void fn_009a4865(X86 *RECOMP_CTX c) {
    wr32(0xadc168u, (uint32_t)(c->r[0]));  /* 009a4865 MOV dword ptr [0xadc168],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a486a RET */
}
__attribute__((noinline)) void fn_009a4870(X86 *RECOMP_CTX c) {
    {   /* 009a4870 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4875u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a4870u; recomp_jump(c, 0x9a4875u); return;
}
__attribute__((noinline)) void fn_009a4875(X86 *RECOMP_CTX c) {
    wr32(0xadc114u, (uint32_t)(c->r[0]));  /* 009a4875 MOV dword ptr [0xadc114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a487a RET */
}
__attribute__((noinline)) void fn_009a4880(X86 *RECOMP_CTX c) {
    {   /* 009a4880 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4885u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a4880u; recomp_jump(c, 0x9a4885u); return;
}
__attribute__((noinline)) void fn_009a4885(X86 *RECOMP_CTX c) {
    wr32(0xadc130u, (uint32_t)(c->r[0]));  /* 009a4885 MOV dword ptr [0xadc130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a488a RET */
}
__attribute__((noinline)) void fn_009a4890(X86 *RECOMP_CTX c) {
    {   /* 009a4890 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4895u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a4890u; recomp_jump(c, 0x9a4895u); return;
}
__attribute__((noinline)) void fn_009a4895(X86 *RECOMP_CTX c) {
    wr32(0xadc148u, (uint32_t)(c->r[0]));  /* 009a4895 MOV dword ptr [0xadc148],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a489a RET */
}
__attribute__((noinline)) void fn_009a48a0(X86 *RECOMP_CTX c) {
    {   /* 009a48a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a48a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a48a0u; recomp_jump(c, 0x9a48a5u); return;
}
__attribute__((noinline)) void fn_009a48a5(X86 *RECOMP_CTX c) {
    wr32(0xadc144u, (uint32_t)(c->r[0]));  /* 009a48a5 MOV dword ptr [0xadc144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a48aa RET */
}
__attribute__((noinline)) void fn_009a48b0(X86 *RECOMP_CTX c) {
    {   /* 009a48b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a48b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a48b0u; recomp_jump(c, 0x9a48b5u); return;
}
__attribute__((noinline)) void fn_009a48b5(X86 *RECOMP_CTX c) {
    wr32(0xadc154u, (uint32_t)(c->r[0]));  /* 009a48b5 MOV dword ptr [0xadc154],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a48ba RET */
}
__attribute__((noinline)) void fn_009a48c0(X86 *RECOMP_CTX c) {
    {   /* 009a48c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a48c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a48c0u; recomp_jump(c, 0x9a48c5u); return;
}
__attribute__((noinline)) void fn_009a48c5(X86 *RECOMP_CTX c) {
    wr32(0xadc140u, (uint32_t)(c->r[0]));  /* 009a48c5 MOV dword ptr [0xadc140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a48ca RET */
}
__attribute__((noinline)) void fn_009a48d0(X86 *RECOMP_CTX c) {
    {   /* 009a48d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a48d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a48d0u; recomp_jump(c, 0x9a48d5u); return;
}
__attribute__((noinline)) void fn_009a48d5(X86 *RECOMP_CTX c) {
    wr32(0xadc124u, (uint32_t)(c->r[0]));  /* 009a48d5 MOV dword ptr [0xadc124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a48da RET */
}
__attribute__((noinline)) void fn_009a48e0(X86 *RECOMP_CTX c) {
    {   /* 009a48e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a48e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a48e0u; recomp_jump(c, 0x9a48e5u); return;
}
__attribute__((noinline)) void fn_009a48e5(X86 *RECOMP_CTX c) {
    wr32(0xadc15cu, (uint32_t)(c->r[0]));  /* 009a48e5 MOV dword ptr [0xadc15c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a48ea RET */
}
__attribute__((noinline)) void fn_009a48f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc164u;  /* 009a48f0 MOV ECX,0xadc164 */
    c->eip = 0x9a48f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a48f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a4900(X86 *RECOMP_CTX c) {
    {   /* 009a4900 PUSH 0x9e0d90 */
        uint32_t v_ = 0x9e0d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4905 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a490au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4905u; recomp_jump(c, 0x9a490au); return;
}
__attribute__((noinline)) void fn_009a490a(X86 *RECOMP_CTX c) {
    {   /* 009a490a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a490b RET */
}
__attribute__((noinline)) void fn_009a4910(X86 *RECOMP_CTX c) {
    {   /* 009a4910 PUSH 0x9e0dc0 */
        uint32_t v_ = 0x9e0dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4915 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a491au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4915u; recomp_jump(c, 0x9a491au); return;
}
__attribute__((noinline)) void fn_009a491a(X86 *RECOMP_CTX c) {
    {   /* 009a491a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a491b RET */
}
__attribute__((noinline)) void fn_009a4920(X86 *RECOMP_CTX c) {
    {   /* 009a4920 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4925u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a4920u; recomp_jump(c, 0x9a4925u); return;
}
__attribute__((noinline)) void fn_009a4925(X86 *RECOMP_CTX c) {
    wr32(0xadc1a8u, (uint32_t)(c->r[0]));  /* 009a4925 MOV dword ptr [0xadc1a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a492a RET */
}
__attribute__((noinline)) void fn_009a4930(X86 *RECOMP_CTX c) {
    {   /* 009a4930 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4935u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a4930u; recomp_jump(c, 0x9a4935u); return;
}
__attribute__((noinline)) void fn_009a4935(X86 *RECOMP_CTX c) {
    wr32(0xadc18cu, (uint32_t)(c->r[0]));  /* 009a4935 MOV dword ptr [0xadc18c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a493a RET */
}
__attribute__((noinline)) void fn_009a4940(X86 *RECOMP_CTX c) {
    {   /* 009a4940 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4945u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a4940u; recomp_jump(c, 0x9a4945u); return;
}
__attribute__((noinline)) void fn_009a4945(X86 *RECOMP_CTX c) {
    wr32(0xadc1a4u, (uint32_t)(c->r[0]));  /* 009a4945 MOV dword ptr [0xadc1a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a494a RET */
}
__attribute__((noinline)) void fn_009a4950(X86 *RECOMP_CTX c) {
    {   /* 009a4950 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4955u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a4950u; recomp_jump(c, 0x9a4955u); return;
}
__attribute__((noinline)) void fn_009a4955(X86 *RECOMP_CTX c) {
    wr32(0xadc21cu, (uint32_t)(c->r[0]));  /* 009a4955 MOV dword ptr [0xadc21c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a495a RET */
}
__attribute__((noinline)) void fn_009a4960(X86 *RECOMP_CTX c) {
    {   /* 009a4960 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4965u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a4960u; recomp_jump(c, 0x9a4965u); return;
}
__attribute__((noinline)) void fn_009a4965(X86 *RECOMP_CTX c) {
    wr32(0xadc1b0u, (uint32_t)(c->r[0]));  /* 009a4965 MOV dword ptr [0xadc1b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a496a RET */
}
__attribute__((noinline)) void fn_009a4970(X86 *RECOMP_CTX c) {
    {   /* 009a4970 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4975u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a4970u; recomp_jump(c, 0x9a4975u); return;
}
__attribute__((noinline)) void fn_009a4975(X86 *RECOMP_CTX c) {
    wr32(0xadc188u, (uint32_t)(c->r[0]));  /* 009a4975 MOV dword ptr [0xadc188],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a497a RET */
}
__attribute__((noinline)) void fn_009a4980(X86 *RECOMP_CTX c) {
    {   /* 009a4980 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4985u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a4980u; recomp_jump(c, 0x9a4985u); return;
}
__attribute__((noinline)) void fn_009a4985(X86 *RECOMP_CTX c) {
    wr32(0xadc228u, (uint32_t)(c->r[0]));  /* 009a4985 MOV dword ptr [0xadc228],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a498a RET */
}
__attribute__((noinline)) void fn_009a4990(X86 *RECOMP_CTX c) {
    {   /* 009a4990 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4995u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a4990u; recomp_jump(c, 0x9a4995u); return;
}
__attribute__((noinline)) void fn_009a4995(X86 *RECOMP_CTX c) {
    wr32(0xadc194u, (uint32_t)(c->r[0]));  /* 009a4995 MOV dword ptr [0xadc194],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a499a RET */
}
__attribute__((noinline)) void fn_009a49a0(X86 *RECOMP_CTX c) {
    {   /* 009a49a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a49a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a49a0u; recomp_jump(c, 0x9a49a5u); return;
}
__attribute__((noinline)) void fn_009a49a5(X86 *RECOMP_CTX c) {
    wr32(0xadc19cu, (uint32_t)(c->r[0]));  /* 009a49a5 MOV dword ptr [0xadc19c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a49aa RET */
}
__attribute__((noinline)) void fn_009a49b0(X86 *RECOMP_CTX c) {
    {   /* 009a49b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a49b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a49b0u; recomp_jump(c, 0x9a49b5u); return;
}
__attribute__((noinline)) void fn_009a49b5(X86 *RECOMP_CTX c) {
    wr32(0xadc22cu, (uint32_t)(c->r[0]));  /* 009a49b5 MOV dword ptr [0xadc22c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a49ba RET */
}
__attribute__((noinline)) void fn_009a49c0(X86 *RECOMP_CTX c) {
    {   /* 009a49c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a49c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a49c0u; recomp_jump(c, 0x9a49c5u); return;
}
__attribute__((noinline)) void fn_009a49c5(X86 *RECOMP_CTX c) {
    wr32(0xadc214u, (uint32_t)(c->r[0]));  /* 009a49c5 MOV dword ptr [0xadc214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a49ca RET */
}
__attribute__((noinline)) void fn_009a49d0(X86 *RECOMP_CTX c) {
    {   /* 009a49d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a49d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a49d0u; recomp_jump(c, 0x9a49d5u); return;
}
__attribute__((noinline)) void fn_009a49d5(X86 *RECOMP_CTX c) {
    wr32(0xadc198u, (uint32_t)(c->r[0]));  /* 009a49d5 MOV dword ptr [0xadc198],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a49da RET */
}
__attribute__((noinline)) void fn_009a49e0(X86 *RECOMP_CTX c) {
    {   /* 009a49e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a49e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a49e0u; recomp_jump(c, 0x9a49e5u); return;
}
__attribute__((noinline)) void fn_009a49e5(X86 *RECOMP_CTX c) {
    wr32(0xadc224u, (uint32_t)(c->r[0]));  /* 009a49e5 MOV dword ptr [0xadc224],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a49ea RET */
}
__attribute__((noinline)) void fn_009a49f0(X86 *RECOMP_CTX c) {
    {   /* 009a49f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a49f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a49f0u; recomp_jump(c, 0x9a49f5u); return;
}
__attribute__((noinline)) void fn_009a49f5(X86 *RECOMP_CTX c) {
    wr32(0xadc190u, (uint32_t)(c->r[0]));  /* 009a49f5 MOV dword ptr [0xadc190],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a49fa RET */
}
__attribute__((noinline)) void fn_009a4a00(X86 *RECOMP_CTX c) {
    {   /* 009a4a00 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a05u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a4a00u; recomp_jump(c, 0x9a4a05u); return;
}
__attribute__((noinline)) void fn_009a4a05(X86 *RECOMP_CTX c) {
    wr32(0xadc1acu, (uint32_t)(c->r[0]));  /* 009a4a05 MOV dword ptr [0xadc1ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4a0a RET */
}
__attribute__((noinline)) void fn_009a4a10(X86 *RECOMP_CTX c) {
    {   /* 009a4a10 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a15u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a4a10u; recomp_jump(c, 0x9a4a15u); return;
}
__attribute__((noinline)) void fn_009a4a15(X86 *RECOMP_CTX c) {
    wr32(0xadc1bcu, (uint32_t)(c->r[0]));  /* 009a4a15 MOV dword ptr [0xadc1bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4a1a RET */
}
__attribute__((noinline)) void fn_009a4a20(X86 *RECOMP_CTX c) {
    {   /* 009a4a20 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a25u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a4a20u; recomp_jump(c, 0x9a4a25u); return;
}
__attribute__((noinline)) void fn_009a4a25(X86 *RECOMP_CTX c) {
    wr32(0xadc1b8u, (uint32_t)(c->r[0]));  /* 009a4a25 MOV dword ptr [0xadc1b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4a2a RET */
}
__attribute__((noinline)) void fn_009a4a30(X86 *RECOMP_CTX c) {
    {   /* 009a4a30 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a35u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a4a30u; recomp_jump(c, 0x9a4a35u); return;
}
__attribute__((noinline)) void fn_009a4a35(X86 *RECOMP_CTX c) {
    wr32(0xadc210u, (uint32_t)(c->r[0]));  /* 009a4a35 MOV dword ptr [0xadc210],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4a3a RET */
}
__attribute__((noinline)) void fn_009a4a40(X86 *RECOMP_CTX c) {
    {   /* 009a4a40 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a45u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a4a40u; recomp_jump(c, 0x9a4a45u); return;
}
__attribute__((noinline)) void fn_009a4a45(X86 *RECOMP_CTX c) {
    wr32(0xadc1b4u, (uint32_t)(c->r[0]));  /* 009a4a45 MOV dword ptr [0xadc1b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4a4a RET */
}
__attribute__((noinline)) void fn_009a4a50(X86 *RECOMP_CTX c) {
    {   /* 009a4a50 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a55u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a4a50u; recomp_jump(c, 0x9a4a55u); return;
}
__attribute__((noinline)) void fn_009a4a55(X86 *RECOMP_CTX c) {
    wr32(0xadc1a0u, (uint32_t)(c->r[0]));  /* 009a4a55 MOV dword ptr [0xadc1a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4a5a RET */
}
__attribute__((noinline)) void fn_009a4a60(X86 *RECOMP_CTX c) {
    {   /* 009a4a60 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a65u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a4a60u; recomp_jump(c, 0x9a4a65u); return;
}
__attribute__((noinline)) void fn_009a4a65(X86 *RECOMP_CTX c) {
    wr32(0xadc218u, (uint32_t)(c->r[0]));  /* 009a4a65 MOV dword ptr [0xadc218],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4a6a RET */
}
__attribute__((noinline)) void fn_009a4a70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc220u;  /* 009a4a70 MOV ECX,0xadc220 */
    c->eip = 0x9a4a75u; recomp_jump(c, 0x6f0c20u); return;  /* 009a4a75 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a4a80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc1c0u;  /* 009a4a80 MOV ECX,0xadc1c0 */
    {   /* 009a4a85 CALL 0x4f0a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a8au);
        recomp_call(c, 0x4f0a60u);
    }
    c->eip = 0x9a4a85u; recomp_jump(c, 0x9a4a8au); return;
}
__attribute__((noinline)) void fn_009a4a8a(X86 *RECOMP_CTX c) {
    {   /* 009a4a8a PUSH 0x9e0df0 */
        uint32_t v_ = 0x9e0df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4a8f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4a94u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4a8fu; recomp_jump(c, 0x9a4a94u); return;
}
__attribute__((noinline)) void fn_009a4a94(X86 *RECOMP_CTX c) {
    {   /* 009a4a94 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4a95 RET */
}
__attribute__((noinline)) void fn_009a4aa0(X86 *RECOMP_CTX c) {
    {   /* 009a4aa0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4aa5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a4aa0u; recomp_jump(c, 0x9a4aa5u); return;
}
__attribute__((noinline)) void fn_009a4aa5(X86 *RECOMP_CTX c) {
    wr32(0xadc250u, (uint32_t)(c->r[0]));  /* 009a4aa5 MOV dword ptr [0xadc250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4aaa RET */
}
__attribute__((noinline)) void fn_009a4ab0(X86 *RECOMP_CTX c) {
    {   /* 009a4ab0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ab5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a4ab0u; recomp_jump(c, 0x9a4ab5u); return;
}
__attribute__((noinline)) void fn_009a4ab5(X86 *RECOMP_CTX c) {
    wr32(0xadc234u, (uint32_t)(c->r[0]));  /* 009a4ab5 MOV dword ptr [0xadc234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4aba RET */
}
__attribute__((noinline)) void fn_009a4ac0(X86 *RECOMP_CTX c) {
    {   /* 009a4ac0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ac5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a4ac0u; recomp_jump(c, 0x9a4ac5u); return;
}
__attribute__((noinline)) void fn_009a4ac5(X86 *RECOMP_CTX c) {
    wr32(0xadc24cu, (uint32_t)(c->r[0]));  /* 009a4ac5 MOV dword ptr [0xadc24c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4aca RET */
}
__attribute__((noinline)) void fn_009a4ad0(X86 *RECOMP_CTX c) {
    {   /* 009a4ad0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ad5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a4ad0u; recomp_jump(c, 0x9a4ad5u); return;
}
__attribute__((noinline)) void fn_009a4ad5(X86 *RECOMP_CTX c) {
    wr32(0xadc274u, (uint32_t)(c->r[0]));  /* 009a4ad5 MOV dword ptr [0xadc274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4ada RET */
}
__attribute__((noinline)) void fn_009a4ae0(X86 *RECOMP_CTX c) {
    {   /* 009a4ae0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ae5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a4ae0u; recomp_jump(c, 0x9a4ae5u); return;
}
__attribute__((noinline)) void fn_009a4ae5(X86 *RECOMP_CTX c) {
    wr32(0xadc258u, (uint32_t)(c->r[0]));  /* 009a4ae5 MOV dword ptr [0xadc258],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4aea RET */
}
__attribute__((noinline)) void fn_009a4af0(X86 *RECOMP_CTX c) {
    {   /* 009a4af0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4af5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a4af0u; recomp_jump(c, 0x9a4af5u); return;
}
__attribute__((noinline)) void fn_009a4af5(X86 *RECOMP_CTX c) {
    wr32(0xadc230u, (uint32_t)(c->r[0]));  /* 009a4af5 MOV dword ptr [0xadc230],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4afa RET */
}
__attribute__((noinline)) void fn_009a4b00(X86 *RECOMP_CTX c) {
    {   /* 009a4b00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a4b00u; recomp_jump(c, 0x9a4b05u); return;
}
__attribute__((noinline)) void fn_009a4b05(X86 *RECOMP_CTX c) {
    wr32(0xadc280u, (uint32_t)(c->r[0]));  /* 009a4b05 MOV dword ptr [0xadc280],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b0a RET */
}
__attribute__((noinline)) void fn_009a4b10(X86 *RECOMP_CTX c) {
    {   /* 009a4b10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a4b10u; recomp_jump(c, 0x9a4b15u); return;
}
__attribute__((noinline)) void fn_009a4b15(X86 *RECOMP_CTX c) {
    wr32(0xadc23cu, (uint32_t)(c->r[0]));  /* 009a4b15 MOV dword ptr [0xadc23c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b1a RET */
}
__attribute__((noinline)) void fn_009a4b20(X86 *RECOMP_CTX c) {
    {   /* 009a4b20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a4b20u; recomp_jump(c, 0x9a4b25u); return;
}
__attribute__((noinline)) void fn_009a4b25(X86 *RECOMP_CTX c) {
    wr32(0xadc244u, (uint32_t)(c->r[0]));  /* 009a4b25 MOV dword ptr [0xadc244],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b2a RET */
}
__attribute__((noinline)) void fn_009a4b30(X86 *RECOMP_CTX c) {
    {   /* 009a4b30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a4b30u; recomp_jump(c, 0x9a4b35u); return;
}
__attribute__((noinline)) void fn_009a4b35(X86 *RECOMP_CTX c) {
    wr32(0xadc284u, (uint32_t)(c->r[0]));  /* 009a4b35 MOV dword ptr [0xadc284],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b3a RET */
}
__attribute__((noinline)) void fn_009a4b40(X86 *RECOMP_CTX c) {
    {   /* 009a4b40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a4b40u; recomp_jump(c, 0x9a4b45u); return;
}
__attribute__((noinline)) void fn_009a4b45(X86 *RECOMP_CTX c) {
    wr32(0xadc26cu, (uint32_t)(c->r[0]));  /* 009a4b45 MOV dword ptr [0xadc26c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b4a RET */
}
__attribute__((noinline)) void fn_009a4b50(X86 *RECOMP_CTX c) {
    {   /* 009a4b50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a4b50u; recomp_jump(c, 0x9a4b55u); return;
}
__attribute__((noinline)) void fn_009a4b55(X86 *RECOMP_CTX c) {
    wr32(0xadc240u, (uint32_t)(c->r[0]));  /* 009a4b55 MOV dword ptr [0xadc240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b5a RET */
}
__attribute__((noinline)) void fn_009a4b60(X86 *RECOMP_CTX c) {
    {   /* 009a4b60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a4b60u; recomp_jump(c, 0x9a4b65u); return;
}
__attribute__((noinline)) void fn_009a4b65(X86 *RECOMP_CTX c) {
    wr32(0xadc27cu, (uint32_t)(c->r[0]));  /* 009a4b65 MOV dword ptr [0xadc27c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b6a RET */
}
__attribute__((noinline)) void fn_009a4b70(X86 *RECOMP_CTX c) {
    {   /* 009a4b70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a4b70u; recomp_jump(c, 0x9a4b75u); return;
}
__attribute__((noinline)) void fn_009a4b75(X86 *RECOMP_CTX c) {
    wr32(0xadc238u, (uint32_t)(c->r[0]));  /* 009a4b75 MOV dword ptr [0xadc238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b7a RET */
}
__attribute__((noinline)) void fn_009a4b80(X86 *RECOMP_CTX c) {
    {   /* 009a4b80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a4b80u; recomp_jump(c, 0x9a4b85u); return;
}
__attribute__((noinline)) void fn_009a4b85(X86 *RECOMP_CTX c) {
    wr32(0xadc254u, (uint32_t)(c->r[0]));  /* 009a4b85 MOV dword ptr [0xadc254],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b8a RET */
}
__attribute__((noinline)) void fn_009a4b90(X86 *RECOMP_CTX c) {
    {   /* 009a4b90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4b95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a4b90u; recomp_jump(c, 0x9a4b95u); return;
}
__attribute__((noinline)) void fn_009a4b95(X86 *RECOMP_CTX c) {
    wr32(0xadc264u, (uint32_t)(c->r[0]));  /* 009a4b95 MOV dword ptr [0xadc264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4b9a RET */
}
__attribute__((noinline)) void fn_009a4ba0(X86 *RECOMP_CTX c) {
    {   /* 009a4ba0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ba5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a4ba0u; recomp_jump(c, 0x9a4ba5u); return;
}
__attribute__((noinline)) void fn_009a4ba5(X86 *RECOMP_CTX c) {
    wr32(0xadc260u, (uint32_t)(c->r[0]));  /* 009a4ba5 MOV dword ptr [0xadc260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4baa RET */
}
__attribute__((noinline)) void fn_009a4bb0(X86 *RECOMP_CTX c) {
    {   /* 009a4bb0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4bb5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a4bb0u; recomp_jump(c, 0x9a4bb5u); return;
}
__attribute__((noinline)) void fn_009a4bb5(X86 *RECOMP_CTX c) {
    wr32(0xadc268u, (uint32_t)(c->r[0]));  /* 009a4bb5 MOV dword ptr [0xadc268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4bba RET */
}
__attribute__((noinline)) void fn_009a4bc0(X86 *RECOMP_CTX c) {
    {   /* 009a4bc0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4bc5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a4bc0u; recomp_jump(c, 0x9a4bc5u); return;
}
__attribute__((noinline)) void fn_009a4bc5(X86 *RECOMP_CTX c) {
    wr32(0xadc25cu, (uint32_t)(c->r[0]));  /* 009a4bc5 MOV dword ptr [0xadc25c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4bca RET */
}
__attribute__((noinline)) void fn_009a4bd0(X86 *RECOMP_CTX c) {
    {   /* 009a4bd0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4bd5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a4bd0u; recomp_jump(c, 0x9a4bd5u); return;
}
__attribute__((noinline)) void fn_009a4bd5(X86 *RECOMP_CTX c) {
    wr32(0xadc248u, (uint32_t)(c->r[0]));  /* 009a4bd5 MOV dword ptr [0xadc248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4bda RET */
}
__attribute__((noinline)) void fn_009a4be0(X86 *RECOMP_CTX c) {
    {   /* 009a4be0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4be5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a4be0u; recomp_jump(c, 0x9a4be5u); return;
}
__attribute__((noinline)) void fn_009a4be5(X86 *RECOMP_CTX c) {
    wr32(0xadc270u, (uint32_t)(c->r[0]));  /* 009a4be5 MOV dword ptr [0xadc270],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4bea RET */
}
__attribute__((noinline)) void fn_009a4bf0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc278u;  /* 009a4bf0 MOV ECX,0xadc278 */
    c->eip = 0x9a4bf5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a4bf5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a4c00(X86 *RECOMP_CTX c) {
    {   /* 009a4c00 PUSH 0x40200000 */
        uint32_t v_ = 0x40200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4c05 PUSH 0xa12210 */
        uint32_t v_ = 0xa12210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc28cu;  /* 009a4c0a MOV ECX,0xadc28c */
    {   /* 009a4c0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a4c0fu; recomp_jump(c, 0x9a4c14u); return;
}
__attribute__((noinline)) void fn_009a4c14(X86 *RECOMP_CTX c) {
    {   /* 009a4c14 PUSH 0x9e0e30 */
        uint32_t v_ = 0x9e0e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4c19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4c19u; recomp_jump(c, 0x9a4c1eu); return;
}
__attribute__((noinline)) void fn_009a4c1e(X86 *RECOMP_CTX c) {
    {   /* 009a4c1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4c1f RET */
}
__attribute__((noinline)) void fn_009a4c20(X86 *RECOMP_CTX c) {
    {   /* 009a4c20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4c22 PUSH 0xa1238c */
        uint32_t v_ = 0xa1238cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc29cu;  /* 009a4c27 MOV ECX,0xadc29c */
    {   /* 009a4c2c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c31u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a4c2cu; recomp_jump(c, 0x9a4c31u); return;
}
__attribute__((noinline)) void fn_009a4c31(X86 *RECOMP_CTX c) {
    {   /* 009a4c31 PUSH 0x9e0e40 */
        uint32_t v_ = 0x9e0e40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4c36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4c36u; recomp_jump(c, 0x9a4c3bu); return;
}
__attribute__((noinline)) void fn_009a4c3b(X86 *RECOMP_CTX c) {
    {   /* 009a4c3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4c3c RET */
}
__attribute__((noinline)) void fn_009a4c40(X86 *RECOMP_CTX c) {
    {   /* 009a4c40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a4c40u; recomp_jump(c, 0x9a4c45u); return;
}
__attribute__((noinline)) void fn_009a4c45(X86 *RECOMP_CTX c) {
    wr32(0xadc2ccu, (uint32_t)(c->r[0]));  /* 009a4c45 MOV dword ptr [0xadc2cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4c4a RET */
}
__attribute__((noinline)) void fn_009a4c50(X86 *RECOMP_CTX c) {
    {   /* 009a4c50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a4c50u; recomp_jump(c, 0x9a4c55u); return;
}
__attribute__((noinline)) void fn_009a4c55(X86 *RECOMP_CTX c) {
    wr32(0xadc2a8u, (uint32_t)(c->r[0]));  /* 009a4c55 MOV dword ptr [0xadc2a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4c5a RET */
}
__attribute__((noinline)) void fn_009a4c60(X86 *RECOMP_CTX c) {
    {   /* 009a4c60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a4c60u; recomp_jump(c, 0x9a4c65u); return;
}
__attribute__((noinline)) void fn_009a4c65(X86 *RECOMP_CTX c) {
    wr32(0xadc2c0u, (uint32_t)(c->r[0]));  /* 009a4c65 MOV dword ptr [0xadc2c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4c6a RET */
}
__attribute__((noinline)) void fn_009a4c70(X86 *RECOMP_CTX c) {
    {   /* 009a4c70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a4c70u; recomp_jump(c, 0x9a4c75u); return;
}
__attribute__((noinline)) void fn_009a4c75(X86 *RECOMP_CTX c) {
    wr32(0xadc2f0u, (uint32_t)(c->r[0]));  /* 009a4c75 MOV dword ptr [0xadc2f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4c7a RET */
}
__attribute__((noinline)) void fn_009a4c80(X86 *RECOMP_CTX c) {
    {   /* 009a4c80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a4c80u; recomp_jump(c, 0x9a4c85u); return;
}
__attribute__((noinline)) void fn_009a4c85(X86 *RECOMP_CTX c) {
    wr32(0xadc2d4u, (uint32_t)(c->r[0]));  /* 009a4c85 MOV dword ptr [0xadc2d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4c8a RET */
}
__attribute__((noinline)) void fn_009a4c90(X86 *RECOMP_CTX c) {
    {   /* 009a4c90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4c95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a4c90u; recomp_jump(c, 0x9a4c95u); return;
}
__attribute__((noinline)) void fn_009a4c95(X86 *RECOMP_CTX c) {
    wr32(0xadc2a4u, (uint32_t)(c->r[0]));  /* 009a4c95 MOV dword ptr [0xadc2a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4c9a RET */
}
__attribute__((noinline)) void fn_009a4ca0(X86 *RECOMP_CTX c) {
    {   /* 009a4ca0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ca5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a4ca0u; recomp_jump(c, 0x9a4ca5u); return;
}
__attribute__((noinline)) void fn_009a4ca5(X86 *RECOMP_CTX c) {
    wr32(0xadc2fcu, (uint32_t)(c->r[0]));  /* 009a4ca5 MOV dword ptr [0xadc2fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4caa RET */
}
__attribute__((noinline)) void fn_009a4cb0(X86 *RECOMP_CTX c) {
    {   /* 009a4cb0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4cb5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a4cb0u; recomp_jump(c, 0x9a4cb5u); return;
}
__attribute__((noinline)) void fn_009a4cb5(X86 *RECOMP_CTX c) {
    wr32(0xadc2b0u, (uint32_t)(c->r[0]));  /* 009a4cb5 MOV dword ptr [0xadc2b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4cba RET */
}
__attribute__((noinline)) void fn_009a4cc0(X86 *RECOMP_CTX c) {
    {   /* 009a4cc0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4cc5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a4cc0u; recomp_jump(c, 0x9a4cc5u); return;
}
__attribute__((noinline)) void fn_009a4cc5(X86 *RECOMP_CTX c) {
    wr32(0xadc2b8u, (uint32_t)(c->r[0]));  /* 009a4cc5 MOV dword ptr [0xadc2b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4cca RET */
}
__attribute__((noinline)) void fn_009a4cd0(X86 *RECOMP_CTX c) {
    {   /* 009a4cd0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4cd5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a4cd0u; recomp_jump(c, 0x9a4cd5u); return;
}
__attribute__((noinline)) void fn_009a4cd5(X86 *RECOMP_CTX c) {
    wr32(0xadc300u, (uint32_t)(c->r[0]));  /* 009a4cd5 MOV dword ptr [0xadc300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4cda RET */
}
__attribute__((noinline)) void fn_009a4ce0(X86 *RECOMP_CTX c) {
    {   /* 009a4ce0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ce5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a4ce0u; recomp_jump(c, 0x9a4ce5u); return;
}
__attribute__((noinline)) void fn_009a4ce5(X86 *RECOMP_CTX c) {
    wr32(0xadc2e8u, (uint32_t)(c->r[0]));  /* 009a4ce5 MOV dword ptr [0xadc2e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4cea RET */
}
__attribute__((noinline)) void fn_009a4cf0(X86 *RECOMP_CTX c) {
    {   /* 009a4cf0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4cf5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a4cf0u; recomp_jump(c, 0x9a4cf5u); return;
}
__attribute__((noinline)) void fn_009a4cf5(X86 *RECOMP_CTX c) {
    wr32(0xadc2b4u, (uint32_t)(c->r[0]));  /* 009a4cf5 MOV dword ptr [0xadc2b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4cfa RET */
}
__attribute__((noinline)) void fn_009a4d00(X86 *RECOMP_CTX c) {
    {   /* 009a4d00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a4d00u; recomp_jump(c, 0x9a4d05u); return;
}
__attribute__((noinline)) void fn_009a4d05(X86 *RECOMP_CTX c) {
    wr32(0xadc2f8u, (uint32_t)(c->r[0]));  /* 009a4d05 MOV dword ptr [0xadc2f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d0a RET */
}
__attribute__((noinline)) void fn_009a4d10(X86 *RECOMP_CTX c) {
    {   /* 009a4d10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a4d10u; recomp_jump(c, 0x9a4d15u); return;
}
__attribute__((noinline)) void fn_009a4d15(X86 *RECOMP_CTX c) {
    wr32(0xadc2acu, (uint32_t)(c->r[0]));  /* 009a4d15 MOV dword ptr [0xadc2ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d1a RET */
}
__attribute__((noinline)) void fn_009a4d20(X86 *RECOMP_CTX c) {
    {   /* 009a4d20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a4d20u; recomp_jump(c, 0x9a4d25u); return;
}
__attribute__((noinline)) void fn_009a4d25(X86 *RECOMP_CTX c) {
    wr32(0xadc2d0u, (uint32_t)(c->r[0]));  /* 009a4d25 MOV dword ptr [0xadc2d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d2a RET */
}
__attribute__((noinline)) void fn_009a4d30(X86 *RECOMP_CTX c) {
    {   /* 009a4d30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a4d30u; recomp_jump(c, 0x9a4d35u); return;
}
__attribute__((noinline)) void fn_009a4d35(X86 *RECOMP_CTX c) {
    wr32(0xadc2e0u, (uint32_t)(c->r[0]));  /* 009a4d35 MOV dword ptr [0xadc2e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d3a RET */
}
__attribute__((noinline)) void fn_009a4d40(X86 *RECOMP_CTX c) {
    {   /* 009a4d40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a4d40u; recomp_jump(c, 0x9a4d45u); return;
}
__attribute__((noinline)) void fn_009a4d45(X86 *RECOMP_CTX c) {
    wr32(0xadc2dcu, (uint32_t)(c->r[0]));  /* 009a4d45 MOV dword ptr [0xadc2dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d4a RET */
}
__attribute__((noinline)) void fn_009a4d50(X86 *RECOMP_CTX c) {
    {   /* 009a4d50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a4d50u; recomp_jump(c, 0x9a4d55u); return;
}
__attribute__((noinline)) void fn_009a4d55(X86 *RECOMP_CTX c) {
    wr32(0xadc2e4u, (uint32_t)(c->r[0]));  /* 009a4d55 MOV dword ptr [0xadc2e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d5a RET */
}
__attribute__((noinline)) void fn_009a4d60(X86 *RECOMP_CTX c) {
    {   /* 009a4d60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a4d60u; recomp_jump(c, 0x9a4d65u); return;
}
__attribute__((noinline)) void fn_009a4d65(X86 *RECOMP_CTX c) {
    wr32(0xadc2d8u, (uint32_t)(c->r[0]));  /* 009a4d65 MOV dword ptr [0xadc2d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d6a RET */
}
__attribute__((noinline)) void fn_009a4d70(X86 *RECOMP_CTX c) {
    {   /* 009a4d70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a4d70u; recomp_jump(c, 0x9a4d75u); return;
}
__attribute__((noinline)) void fn_009a4d75(X86 *RECOMP_CTX c) {
    wr32(0xadc2bcu, (uint32_t)(c->r[0]));  /* 009a4d75 MOV dword ptr [0xadc2bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d7a RET */
}
__attribute__((noinline)) void fn_009a4d80(X86 *RECOMP_CTX c) {
    {   /* 009a4d80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4d85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a4d80u; recomp_jump(c, 0x9a4d85u); return;
}
__attribute__((noinline)) void fn_009a4d85(X86 *RECOMP_CTX c) {
    wr32(0xadc2ecu, (uint32_t)(c->r[0]));  /* 009a4d85 MOV dword ptr [0xadc2ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4d8a RET */
}
__attribute__((noinline)) void fn_009a4d90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc2f4u;  /* 009a4d90 MOV ECX,0xadc2f4 */
    c->eip = 0x9a4d95u; recomp_jump(c, 0x6f0c20u); return;  /* 009a4d95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a4da0(X86 *RECOMP_CTX c) {
    {   /* 009a4da0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4da5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a4da0u; recomp_jump(c, 0x9a4da5u); return;
}
__attribute__((noinline)) void fn_009a4da5(X86 *RECOMP_CTX c) {
    wr32(0xadc324u, (uint32_t)(c->r[0]));  /* 009a4da5 MOV dword ptr [0xadc324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4daa RET */
}
__attribute__((noinline)) void fn_009a4db0(X86 *RECOMP_CTX c) {
    {   /* 009a4db0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4db5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a4db0u; recomp_jump(c, 0x9a4db5u); return;
}
__attribute__((noinline)) void fn_009a4db5(X86 *RECOMP_CTX c) {
    wr32(0xadc308u, (uint32_t)(c->r[0]));  /* 009a4db5 MOV dword ptr [0xadc308],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4dba RET */
}
__attribute__((noinline)) void fn_009a4dc0(X86 *RECOMP_CTX c) {
    {   /* 009a4dc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4dc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a4dc0u; recomp_jump(c, 0x9a4dc5u); return;
}
__attribute__((noinline)) void fn_009a4dc5(X86 *RECOMP_CTX c) {
    wr32(0xadc320u, (uint32_t)(c->r[0]));  /* 009a4dc5 MOV dword ptr [0xadc320],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4dca RET */
}
__attribute__((noinline)) void fn_009a4dd0(X86 *RECOMP_CTX c) {
    {   /* 009a4dd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4dd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a4dd0u; recomp_jump(c, 0x9a4dd5u); return;
}
__attribute__((noinline)) void fn_009a4dd5(X86 *RECOMP_CTX c) {
    wr32(0xadc348u, (uint32_t)(c->r[0]));  /* 009a4dd5 MOV dword ptr [0xadc348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4dda RET */
}
__attribute__((noinline)) void fn_009a4de0(X86 *RECOMP_CTX c) {
    {   /* 009a4de0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4de5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a4de0u; recomp_jump(c, 0x9a4de5u); return;
}
__attribute__((noinline)) void fn_009a4de5(X86 *RECOMP_CTX c) {
    wr32(0xadc32cu, (uint32_t)(c->r[0]));  /* 009a4de5 MOV dword ptr [0xadc32c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4dea RET */
}
__attribute__((noinline)) void fn_009a4df0(X86 *RECOMP_CTX c) {
    {   /* 009a4df0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4df5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a4df0u; recomp_jump(c, 0x9a4df5u); return;
}
__attribute__((noinline)) void fn_009a4df5(X86 *RECOMP_CTX c) {
    wr32(0xadc304u, (uint32_t)(c->r[0]));  /* 009a4df5 MOV dword ptr [0xadc304],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4dfa RET */
}
__attribute__((noinline)) void fn_009a4e00(X86 *RECOMP_CTX c) {
    {   /* 009a4e00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a4e00u; recomp_jump(c, 0x9a4e05u); return;
}
__attribute__((noinline)) void fn_009a4e05(X86 *RECOMP_CTX c) {
    wr32(0xadc354u, (uint32_t)(c->r[0]));  /* 009a4e05 MOV dword ptr [0xadc354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e0a RET */
}
__attribute__((noinline)) void fn_009a4e10(X86 *RECOMP_CTX c) {
    {   /* 009a4e10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a4e10u; recomp_jump(c, 0x9a4e15u); return;
}
__attribute__((noinline)) void fn_009a4e15(X86 *RECOMP_CTX c) {
    wr32(0xadc310u, (uint32_t)(c->r[0]));  /* 009a4e15 MOV dword ptr [0xadc310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e1a RET */
}
__attribute__((noinline)) void fn_009a4e20(X86 *RECOMP_CTX c) {
    {   /* 009a4e20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a4e20u; recomp_jump(c, 0x9a4e25u); return;
}
__attribute__((noinline)) void fn_009a4e25(X86 *RECOMP_CTX c) {
    wr32(0xadc318u, (uint32_t)(c->r[0]));  /* 009a4e25 MOV dword ptr [0xadc318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e2a RET */
}
__attribute__((noinline)) void fn_009a4e30(X86 *RECOMP_CTX c) {
    {   /* 009a4e30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a4e30u; recomp_jump(c, 0x9a4e35u); return;
}
__attribute__((noinline)) void fn_009a4e35(X86 *RECOMP_CTX c) {
    wr32(0xadc358u, (uint32_t)(c->r[0]));  /* 009a4e35 MOV dword ptr [0xadc358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e3a RET */
}
__attribute__((noinline)) void fn_009a4e40(X86 *RECOMP_CTX c) {
    {   /* 009a4e40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a4e40u; recomp_jump(c, 0x9a4e45u); return;
}
__attribute__((noinline)) void fn_009a4e45(X86 *RECOMP_CTX c) {
    wr32(0xadc340u, (uint32_t)(c->r[0]));  /* 009a4e45 MOV dword ptr [0xadc340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e4a RET */
}
__attribute__((noinline)) void fn_009a4e50(X86 *RECOMP_CTX c) {
    {   /* 009a4e50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a4e50u; recomp_jump(c, 0x9a4e55u); return;
}
__attribute__((noinline)) void fn_009a4e55(X86 *RECOMP_CTX c) {
    wr32(0xadc314u, (uint32_t)(c->r[0]));  /* 009a4e55 MOV dword ptr [0xadc314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e5a RET */
}
__attribute__((noinline)) void fn_009a4e60(X86 *RECOMP_CTX c) {
    {   /* 009a4e60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a4e60u; recomp_jump(c, 0x9a4e65u); return;
}
__attribute__((noinline)) void fn_009a4e65(X86 *RECOMP_CTX c) {
    wr32(0xadc350u, (uint32_t)(c->r[0]));  /* 009a4e65 MOV dword ptr [0xadc350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e6a RET */
}
__attribute__((noinline)) void fn_009a4e70(X86 *RECOMP_CTX c) {
    {   /* 009a4e70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a4e70u; recomp_jump(c, 0x9a4e75u); return;
}
__attribute__((noinline)) void fn_009a4e75(X86 *RECOMP_CTX c) {
    wr32(0xadc30cu, (uint32_t)(c->r[0]));  /* 009a4e75 MOV dword ptr [0xadc30c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e7a RET */
}
__attribute__((noinline)) void fn_009a4e80(X86 *RECOMP_CTX c) {
    {   /* 009a4e80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a4e80u; recomp_jump(c, 0x9a4e85u); return;
}
__attribute__((noinline)) void fn_009a4e85(X86 *RECOMP_CTX c) {
    wr32(0xadc328u, (uint32_t)(c->r[0]));  /* 009a4e85 MOV dword ptr [0xadc328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e8a RET */
}
__attribute__((noinline)) void fn_009a4e90(X86 *RECOMP_CTX c) {
    {   /* 009a4e90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4e95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a4e90u; recomp_jump(c, 0x9a4e95u); return;
}
__attribute__((noinline)) void fn_009a4e95(X86 *RECOMP_CTX c) {
    wr32(0xadc338u, (uint32_t)(c->r[0]));  /* 009a4e95 MOV dword ptr [0xadc338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4e9a RET */
}
__attribute__((noinline)) void fn_009a4ea0(X86 *RECOMP_CTX c) {
    {   /* 009a4ea0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ea5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a4ea0u; recomp_jump(c, 0x9a4ea5u); return;
}
__attribute__((noinline)) void fn_009a4ea5(X86 *RECOMP_CTX c) {
    wr32(0xadc334u, (uint32_t)(c->r[0]));  /* 009a4ea5 MOV dword ptr [0xadc334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4eaa RET */
}
__attribute__((noinline)) void fn_009a4eb0(X86 *RECOMP_CTX c) {
    {   /* 009a4eb0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4eb5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a4eb0u; recomp_jump(c, 0x9a4eb5u); return;
}
__attribute__((noinline)) void fn_009a4eb5(X86 *RECOMP_CTX c) {
    wr32(0xadc33cu, (uint32_t)(c->r[0]));  /* 009a4eb5 MOV dword ptr [0xadc33c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4eba RET */
}
__attribute__((noinline)) void fn_009a4ec0(X86 *RECOMP_CTX c) {
    {   /* 009a4ec0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ec5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a4ec0u; recomp_jump(c, 0x9a4ec5u); return;
}
__attribute__((noinline)) void fn_009a4ec5(X86 *RECOMP_CTX c) {
    wr32(0xadc330u, (uint32_t)(c->r[0]));  /* 009a4ec5 MOV dword ptr [0xadc330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4eca RET */
}
__attribute__((noinline)) void fn_009a4ed0(X86 *RECOMP_CTX c) {
    {   /* 009a4ed0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ed5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a4ed0u; recomp_jump(c, 0x9a4ed5u); return;
}
__attribute__((noinline)) void fn_009a4ed5(X86 *RECOMP_CTX c) {
    wr32(0xadc31cu, (uint32_t)(c->r[0]));  /* 009a4ed5 MOV dword ptr [0xadc31c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4eda RET */
}
__attribute__((noinline)) void fn_009a4ee0(X86 *RECOMP_CTX c) {
    {   /* 009a4ee0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ee5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a4ee0u; recomp_jump(c, 0x9a4ee5u); return;
}
__attribute__((noinline)) void fn_009a4ee5(X86 *RECOMP_CTX c) {
    wr32(0xadc344u, (uint32_t)(c->r[0]));  /* 009a4ee5 MOV dword ptr [0xadc344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4eea RET */
}
__attribute__((noinline)) void fn_009a4ef0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc34cu;  /* 009a4ef0 MOV ECX,0xadc34c */
    c->eip = 0x9a4ef5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a4ef5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a4f00(X86 *RECOMP_CTX c) {
    {   /* 009a4f00 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f05u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a4f00u; recomp_jump(c, 0x9a4f05u); return;
}
__attribute__((noinline)) void fn_009a4f05(X86 *RECOMP_CTX c) {
    wr32(0xadc380u, (uint32_t)(c->r[0]));  /* 009a4f05 MOV dword ptr [0xadc380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f0a RET */
}
__attribute__((noinline)) void fn_009a4f10(X86 *RECOMP_CTX c) {
    {   /* 009a4f10 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f15u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a4f10u; recomp_jump(c, 0x9a4f15u); return;
}
__attribute__((noinline)) void fn_009a4f15(X86 *RECOMP_CTX c) {
    wr32(0xadc364u, (uint32_t)(c->r[0]));  /* 009a4f15 MOV dword ptr [0xadc364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f1a RET */
}
__attribute__((noinline)) void fn_009a4f20(X86 *RECOMP_CTX c) {
    {   /* 009a4f20 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f25u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a4f20u; recomp_jump(c, 0x9a4f25u); return;
}
__attribute__((noinline)) void fn_009a4f25(X86 *RECOMP_CTX c) {
    wr32(0xadc37cu, (uint32_t)(c->r[0]));  /* 009a4f25 MOV dword ptr [0xadc37c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f2a RET */
}
__attribute__((noinline)) void fn_009a4f30(X86 *RECOMP_CTX c) {
    {   /* 009a4f30 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f35u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a4f30u; recomp_jump(c, 0x9a4f35u); return;
}
__attribute__((noinline)) void fn_009a4f35(X86 *RECOMP_CTX c) {
    wr32(0xadc3a4u, (uint32_t)(c->r[0]));  /* 009a4f35 MOV dword ptr [0xadc3a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f3a RET */
}
__attribute__((noinline)) void fn_009a4f40(X86 *RECOMP_CTX c) {
    {   /* 009a4f40 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f45u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a4f40u; recomp_jump(c, 0x9a4f45u); return;
}
__attribute__((noinline)) void fn_009a4f45(X86 *RECOMP_CTX c) {
    wr32(0xadc388u, (uint32_t)(c->r[0]));  /* 009a4f45 MOV dword ptr [0xadc388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f4a RET */
}
__attribute__((noinline)) void fn_009a4f50(X86 *RECOMP_CTX c) {
    {   /* 009a4f50 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f55u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a4f50u; recomp_jump(c, 0x9a4f55u); return;
}
__attribute__((noinline)) void fn_009a4f55(X86 *RECOMP_CTX c) {
    wr32(0xadc360u, (uint32_t)(c->r[0]));  /* 009a4f55 MOV dword ptr [0xadc360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f5a RET */
}
__attribute__((noinline)) void fn_009a4f60(X86 *RECOMP_CTX c) {
    {   /* 009a4f60 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f65u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a4f60u; recomp_jump(c, 0x9a4f65u); return;
}
__attribute__((noinline)) void fn_009a4f65(X86 *RECOMP_CTX c) {
    wr32(0xadc3b0u, (uint32_t)(c->r[0]));  /* 009a4f65 MOV dword ptr [0xadc3b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f6a RET */
}
__attribute__((noinline)) void fn_009a4f70(X86 *RECOMP_CTX c) {
    {   /* 009a4f70 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f75u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a4f70u; recomp_jump(c, 0x9a4f75u); return;
}
__attribute__((noinline)) void fn_009a4f75(X86 *RECOMP_CTX c) {
    wr32(0xadc36cu, (uint32_t)(c->r[0]));  /* 009a4f75 MOV dword ptr [0xadc36c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f7a RET */
}
__attribute__((noinline)) void fn_009a4f80(X86 *RECOMP_CTX c) {
    {   /* 009a4f80 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f85u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a4f80u; recomp_jump(c, 0x9a4f85u); return;
}
__attribute__((noinline)) void fn_009a4f85(X86 *RECOMP_CTX c) {
    wr32(0xadc374u, (uint32_t)(c->r[0]));  /* 009a4f85 MOV dword ptr [0xadc374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f8a RET */
}
__attribute__((noinline)) void fn_009a4f90(X86 *RECOMP_CTX c) {
    {   /* 009a4f90 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4f95u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a4f90u; recomp_jump(c, 0x9a4f95u); return;
}
__attribute__((noinline)) void fn_009a4f95(X86 *RECOMP_CTX c) {
    wr32(0xadc3b4u, (uint32_t)(c->r[0]));  /* 009a4f95 MOV dword ptr [0xadc3b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4f9a RET */
}
__attribute__((noinline)) void fn_009a4fa0(X86 *RECOMP_CTX c) {
    {   /* 009a4fa0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4fa5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a4fa0u; recomp_jump(c, 0x9a4fa5u); return;
}
__attribute__((noinline)) void fn_009a4fa5(X86 *RECOMP_CTX c) {
    wr32(0xadc39cu, (uint32_t)(c->r[0]));  /* 009a4fa5 MOV dword ptr [0xadc39c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4faa RET */
}
__attribute__((noinline)) void fn_009a4fb0(X86 *RECOMP_CTX c) {
    {   /* 009a4fb0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4fb5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a4fb0u; recomp_jump(c, 0x9a4fb5u); return;
}
__attribute__((noinline)) void fn_009a4fb5(X86 *RECOMP_CTX c) {
    wr32(0xadc370u, (uint32_t)(c->r[0]));  /* 009a4fb5 MOV dword ptr [0xadc370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4fba RET */
}
__attribute__((noinline)) void fn_009a4fc0(X86 *RECOMP_CTX c) {
    {   /* 009a4fc0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4fc5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a4fc0u; recomp_jump(c, 0x9a4fc5u); return;
}
__attribute__((noinline)) void fn_009a4fc5(X86 *RECOMP_CTX c) {
    wr32(0xadc3acu, (uint32_t)(c->r[0]));  /* 009a4fc5 MOV dword ptr [0xadc3ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4fca RET */
}
__attribute__((noinline)) void fn_009a4fd0(X86 *RECOMP_CTX c) {
    {   /* 009a4fd0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4fd5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a4fd0u; recomp_jump(c, 0x9a4fd5u); return;
}
__attribute__((noinline)) void fn_009a4fd5(X86 *RECOMP_CTX c) {
    wr32(0xadc368u, (uint32_t)(c->r[0]));  /* 009a4fd5 MOV dword ptr [0xadc368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4fda RET */
}
__attribute__((noinline)) void fn_009a4fe0(X86 *RECOMP_CTX c) {
    {   /* 009a4fe0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4fe5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a4fe0u; recomp_jump(c, 0x9a4fe5u); return;
}
__attribute__((noinline)) void fn_009a4fe5(X86 *RECOMP_CTX c) {
    wr32(0xadc384u, (uint32_t)(c->r[0]));  /* 009a4fe5 MOV dword ptr [0xadc384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4fea RET */
}
__attribute__((noinline)) void fn_009a4ff0(X86 *RECOMP_CTX c) {
    {   /* 009a4ff0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4ff5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a4ff0u; recomp_jump(c, 0x9a4ff5u); return;
}
__attribute__((noinline)) void fn_009a4ff5(X86 *RECOMP_CTX c) {
    wr32(0xadc394u, (uint32_t)(c->r[0]));  /* 009a4ff5 MOV dword ptr [0xadc394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4ffa RET */
}
__attribute__((noinline)) void fn_009a5000(X86 *RECOMP_CTX c) {
    {   /* 009a5000 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5005u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a5000u; recomp_jump(c, 0x9a5005u); return;
}
__attribute__((noinline)) void fn_009a5005(X86 *RECOMP_CTX c) {
    wr32(0xadc390u, (uint32_t)(c->r[0]));  /* 009a5005 MOV dword ptr [0xadc390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a500a RET */
}
__attribute__((noinline)) void fn_009a5010(X86 *RECOMP_CTX c) {
    {   /* 009a5010 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5015u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a5010u; recomp_jump(c, 0x9a5015u); return;
}
__attribute__((noinline)) void fn_009a5015(X86 *RECOMP_CTX c) {
    wr32(0xadc398u, (uint32_t)(c->r[0]));  /* 009a5015 MOV dword ptr [0xadc398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a501a RET */
}
__attribute__((noinline)) void fn_009a5020(X86 *RECOMP_CTX c) {
    {   /* 009a5020 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5025u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a5020u; recomp_jump(c, 0x9a5025u); return;
}
__attribute__((noinline)) void fn_009a5025(X86 *RECOMP_CTX c) {
    wr32(0xadc38cu, (uint32_t)(c->r[0]));  /* 009a5025 MOV dword ptr [0xadc38c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a502a RET */
}
__attribute__((noinline)) void fn_009a5030(X86 *RECOMP_CTX c) {
    {   /* 009a5030 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5035u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a5030u; recomp_jump(c, 0x9a5035u); return;
}
__attribute__((noinline)) void fn_009a5035(X86 *RECOMP_CTX c) {
    wr32(0xadc378u, (uint32_t)(c->r[0]));  /* 009a5035 MOV dword ptr [0xadc378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a503a RET */
}
__attribute__((noinline)) void fn_009a5040(X86 *RECOMP_CTX c) {
    {   /* 009a5040 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5045u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a5040u; recomp_jump(c, 0x9a5045u); return;
}
__attribute__((noinline)) void fn_009a5045(X86 *RECOMP_CTX c) {
    wr32(0xadc3a0u, (uint32_t)(c->r[0]));  /* 009a5045 MOV dword ptr [0xadc3a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a504a RET */
}
__attribute__((noinline)) void fn_009a5050(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc3a8u;  /* 009a5050 MOV ECX,0xadc3a8 */
    c->eip = 0x9a5055u; recomp_jump(c, 0x6f0c20u); return;  /* 009a5055 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a5060(X86 *RECOMP_CTX c) {
    {   /* 009a5060 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5065u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a5060u; recomp_jump(c, 0x9a5065u); return;
}
__attribute__((noinline)) void fn_009a5065(X86 *RECOMP_CTX c) {
    wr32(0xadc3e4u, (uint32_t)(c->r[0]));  /* 009a5065 MOV dword ptr [0xadc3e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a506a RET */
}
__attribute__((noinline)) void fn_009a5070(X86 *RECOMP_CTX c) {
    {   /* 009a5070 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5075u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a5070u; recomp_jump(c, 0x9a5075u); return;
}
__attribute__((noinline)) void fn_009a5075(X86 *RECOMP_CTX c) {
    wr32(0xadc3c8u, (uint32_t)(c->r[0]));  /* 009a5075 MOV dword ptr [0xadc3c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a507a RET */
}
__attribute__((noinline)) void fn_009a5080(X86 *RECOMP_CTX c) {
    {   /* 009a5080 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5085u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a5080u; recomp_jump(c, 0x9a5085u); return;
}
__attribute__((noinline)) void fn_009a5085(X86 *RECOMP_CTX c) {
    wr32(0xadc3e0u, (uint32_t)(c->r[0]));  /* 009a5085 MOV dword ptr [0xadc3e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a508a RET */
}
__attribute__((noinline)) void fn_009a5090(X86 *RECOMP_CTX c) {
    {   /* 009a5090 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5095u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a5090u; recomp_jump(c, 0x9a5095u); return;
}
__attribute__((noinline)) void fn_009a5095(X86 *RECOMP_CTX c) {
    wr32(0xadc428u, (uint32_t)(c->r[0]));  /* 009a5095 MOV dword ptr [0xadc428],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a509a RET */
}
__attribute__((noinline)) void fn_009a50a0(X86 *RECOMP_CTX c) {
    {   /* 009a50a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a50a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a50a0u; recomp_jump(c, 0x9a50a5u); return;
}
__attribute__((noinline)) void fn_009a50a5(X86 *RECOMP_CTX c) {
    wr32(0xadc3fcu, (uint32_t)(c->r[0]));  /* 009a50a5 MOV dword ptr [0xadc3fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a50aa RET */
}
__attribute__((noinline)) void fn_009a50b0(X86 *RECOMP_CTX c) {
    {   /* 009a50b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a50b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a50b0u; recomp_jump(c, 0x9a50b5u); return;
}
__attribute__((noinline)) void fn_009a50b5(X86 *RECOMP_CTX c) {
    wr32(0xadc3c4u, (uint32_t)(c->r[0]));  /* 009a50b5 MOV dword ptr [0xadc3c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a50ba RET */
}
__attribute__((noinline)) void fn_009a50c0(X86 *RECOMP_CTX c) {
    {   /* 009a50c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a50c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a50c0u; recomp_jump(c, 0x9a50c5u); return;
}
__attribute__((noinline)) void fn_009a50c5(X86 *RECOMP_CTX c) {
    wr32(0xadc434u, (uint32_t)(c->r[0]));  /* 009a50c5 MOV dword ptr [0xadc434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a50ca RET */
}
__attribute__((noinline)) void fn_009a50d0(X86 *RECOMP_CTX c) {
    {   /* 009a50d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a50d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a50d0u; recomp_jump(c, 0x9a50d5u); return;
}
__attribute__((noinline)) void fn_009a50d5(X86 *RECOMP_CTX c) {
    wr32(0xadc3d0u, (uint32_t)(c->r[0]));  /* 009a50d5 MOV dword ptr [0xadc3d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a50da RET */
}
__attribute__((noinline)) void fn_009a50e0(X86 *RECOMP_CTX c) {
    {   /* 009a50e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a50e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a50e0u; recomp_jump(c, 0x9a50e5u); return;
}
__attribute__((noinline)) void fn_009a50e5(X86 *RECOMP_CTX c) {
    wr32(0xadc3d8u, (uint32_t)(c->r[0]));  /* 009a50e5 MOV dword ptr [0xadc3d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a50ea RET */
}
__attribute__((noinline)) void fn_009a50f0(X86 *RECOMP_CTX c) {
    {   /* 009a50f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a50f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a50f0u; recomp_jump(c, 0x9a50f5u); return;
}
__attribute__((noinline)) void fn_009a50f5(X86 *RECOMP_CTX c) {
    wr32(0xadc438u, (uint32_t)(c->r[0]));  /* 009a50f5 MOV dword ptr [0xadc438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a50fa RET */
}
__attribute__((noinline)) void fn_009a5100(X86 *RECOMP_CTX c) {
    {   /* 009a5100 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5105u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a5100u; recomp_jump(c, 0x9a5105u); return;
}
__attribute__((noinline)) void fn_009a5105(X86 *RECOMP_CTX c) {
    wr32(0xadc420u, (uint32_t)(c->r[0]));  /* 009a5105 MOV dword ptr [0xadc420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a510a RET */
}
__attribute__((noinline)) void fn_009a5110(X86 *RECOMP_CTX c) {
    {   /* 009a5110 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5115u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a5110u; recomp_jump(c, 0x9a5115u); return;
}
__attribute__((noinline)) void fn_009a5115(X86 *RECOMP_CTX c) {
    wr32(0xadc3d4u, (uint32_t)(c->r[0]));  /* 009a5115 MOV dword ptr [0xadc3d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a511a RET */
}
__attribute__((noinline)) void fn_009a5120(X86 *RECOMP_CTX c) {
    {   /* 009a5120 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5125u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a5120u; recomp_jump(c, 0x9a5125u); return;
}
__attribute__((noinline)) void fn_009a5125(X86 *RECOMP_CTX c) {
    wr32(0xadc430u, (uint32_t)(c->r[0]));  /* 009a5125 MOV dword ptr [0xadc430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a512a RET */
}
__attribute__((noinline)) void fn_009a5130(X86 *RECOMP_CTX c) {
    {   /* 009a5130 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5135u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a5130u; recomp_jump(c, 0x9a5135u); return;
}
__attribute__((noinline)) void fn_009a5135(X86 *RECOMP_CTX c) {
    wr32(0xadc3ccu, (uint32_t)(c->r[0]));  /* 009a5135 MOV dword ptr [0xadc3cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a513a RET */
}
__attribute__((noinline)) void fn_009a5140(X86 *RECOMP_CTX c) {
    {   /* 009a5140 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5145u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a5140u; recomp_jump(c, 0x9a5145u); return;
}
__attribute__((noinline)) void fn_009a5145(X86 *RECOMP_CTX c) {
    wr32(0xadc3e8u, (uint32_t)(c->r[0]));  /* 009a5145 MOV dword ptr [0xadc3e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a514a RET */
}
__attribute__((noinline)) void fn_009a5150(X86 *RECOMP_CTX c) {
    {   /* 009a5150 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5155u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a5150u; recomp_jump(c, 0x9a5155u); return;
}
__attribute__((noinline)) void fn_009a5155(X86 *RECOMP_CTX c) {
    wr32(0xadc408u, (uint32_t)(c->r[0]));  /* 009a5155 MOV dword ptr [0xadc408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a515a RET */
}
__attribute__((noinline)) void fn_009a5160(X86 *RECOMP_CTX c) {
    {   /* 009a5160 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5165u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a5160u; recomp_jump(c, 0x9a5165u); return;
}
__attribute__((noinline)) void fn_009a5165(X86 *RECOMP_CTX c) {
    wr32(0xadc404u, (uint32_t)(c->r[0]));  /* 009a5165 MOV dword ptr [0xadc404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a516a RET */
}
__attribute__((noinline)) void fn_009a5170(X86 *RECOMP_CTX c) {
    {   /* 009a5170 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5175u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a5170u; recomp_jump(c, 0x9a5175u); return;
}
__attribute__((noinline)) void fn_009a5175(X86 *RECOMP_CTX c) {
    wr32(0xadc41cu, (uint32_t)(c->r[0]));  /* 009a5175 MOV dword ptr [0xadc41c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a517a RET */
}
__attribute__((noinline)) void fn_009a5180(X86 *RECOMP_CTX c) {
    {   /* 009a5180 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5185u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a5180u; recomp_jump(c, 0x9a5185u); return;
}
__attribute__((noinline)) void fn_009a5185(X86 *RECOMP_CTX c) {
    wr32(0xadc400u, (uint32_t)(c->r[0]));  /* 009a5185 MOV dword ptr [0xadc400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a518a RET */
}
__attribute__((noinline)) void fn_009a5190(X86 *RECOMP_CTX c) {
    {   /* 009a5190 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5195u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a5190u; recomp_jump(c, 0x9a5195u); return;
}
__attribute__((noinline)) void fn_009a5195(X86 *RECOMP_CTX c) {
    wr32(0xadc3dcu, (uint32_t)(c->r[0]));  /* 009a5195 MOV dword ptr [0xadc3dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a519a RET */
}
__attribute__((noinline)) void fn_009a51a0(X86 *RECOMP_CTX c) {
    {   /* 009a51a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a51a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a51a0u; recomp_jump(c, 0x9a51a5u); return;
}
__attribute__((noinline)) void fn_009a51a5(X86 *RECOMP_CTX c) {
    wr32(0xadc424u, (uint32_t)(c->r[0]));  /* 009a51a5 MOV dword ptr [0xadc424],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a51aa RET */
}
__attribute__((noinline)) void fn_009a51b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc42cu;  /* 009a51b0 MOV ECX,0xadc42c */
    c->eip = 0x9a51b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a51b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a51c0(X86 *RECOMP_CTX c) {
    {   /* 009a51c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a51c2 PUSH 0xa12534 */
        uint32_t v_ = 0xa12534u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc40cu;  /* 009a51c7 MOV ECX,0xadc40c */
    {   /* 009a51cc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a51d1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a51ccu; recomp_jump(c, 0x9a51d1u); return;
}
__attribute__((noinline)) void fn_009a51d1(X86 *RECOMP_CTX c) {
    {   /* 009a51d1 PUSH 0x9e0e50 */
        uint32_t v_ = 0x9e0e50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a51d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a51dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a51d6u; recomp_jump(c, 0x9a51dbu); return;
}
__attribute__((noinline)) void fn_009a51db(X86 *RECOMP_CTX c) {
    {   /* 009a51db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a51dc RET */
}
__attribute__((noinline)) void fn_009a51e0(X86 *RECOMP_CTX c) {
    {   /* 009a51e0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a51e2 PUSH 0xa12550 */
        uint32_t v_ = 0xa12550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc414u;  /* 009a51e7 MOV ECX,0xadc414 */
    {   /* 009a51ec CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a51f1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a51ecu; recomp_jump(c, 0x9a51f1u); return;
}
__attribute__((noinline)) void fn_009a51f1(X86 *RECOMP_CTX c) {
    {   /* 009a51f1 PUSH 0x9e0e60 */
        uint32_t v_ = 0x9e0e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a51f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a51fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a51f6u; recomp_jump(c, 0x9a51fbu); return;
}
__attribute__((noinline)) void fn_009a51fb(X86 *RECOMP_CTX c) {
    {   /* 009a51fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a51fc RET */
}
__attribute__((noinline)) void fn_009a5200(X86 *RECOMP_CTX c) {
    {   /* 009a5200 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5202 PUSH 0xa12574 */
        uint32_t v_ = 0xa12574u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc3ecu;  /* 009a5207 MOV ECX,0xadc3ec */
    {   /* 009a520c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5211u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a520cu; recomp_jump(c, 0x9a5211u); return;
}
__attribute__((noinline)) void fn_009a5211(X86 *RECOMP_CTX c) {
    {   /* 009a5211 PUSH 0x9e0e70 */
        uint32_t v_ = 0x9e0e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5216 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a521bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5216u; recomp_jump(c, 0x9a521bu); return;
}
__attribute__((noinline)) void fn_009a521b(X86 *RECOMP_CTX c) {
    {   /* 009a521b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a521c RET */
}
__attribute__((noinline)) void fn_009a5220(X86 *RECOMP_CTX c) {
    {   /* 009a5220 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5222 PUSH 0xa12598 */
        uint32_t v_ = 0xa12598u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc3f4u;  /* 009a5227 MOV ECX,0xadc3f4 */
    {   /* 009a522c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5231u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a522cu; recomp_jump(c, 0x9a5231u); return;
}
__attribute__((noinline)) void fn_009a5231(X86 *RECOMP_CTX c) {
    {   /* 009a5231 PUSH 0x9e0e80 */
        uint32_t v_ = 0x9e0e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5236 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a523bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5236u; recomp_jump(c, 0x9a523bu); return;
}
__attribute__((noinline)) void fn_009a523b(X86 *RECOMP_CTX c) {
    {   /* 009a523b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a523c RET */
}
__attribute__((noinline)) void fn_009a5240(X86 *RECOMP_CTX c) {
    {   /* 009a5240 PUSH 0xb48690 */
        uint32_t v_ = 0xb48690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5245 PUSH 0xa127b8 */
        uint32_t v_ = 0xa127b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc43cu;  /* 009a524a MOV ECX,0xadc43c */
    {   /* 009a524f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5254u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9a524fu; recomp_jump(c, 0x9a5254u); return;
}
__attribute__((noinline)) void fn_009a5254(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5254 RET */
}
__attribute__((noinline)) void fn_009a5260(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc448u;  /* 009a5260 MOV ECX,0xadc448 */
    {   /* 009a5265 CALL 0x52fcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a526au);
        recomp_call(c, 0x52fcc0u);
    }
    c->eip = 0x9a5265u; recomp_jump(c, 0x9a526au); return;
}
__attribute__((noinline)) void fn_009a526a(X86 *RECOMP_CTX c) {
    {   /* 009a526a PUSH 0x9e1270 */
        uint32_t v_ = 0x9e1270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a526f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5274u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a526fu; recomp_jump(c, 0x9a5274u); return;
}
__attribute__((noinline)) void fn_009a5274(X86 *RECOMP_CTX c) {
    {   /* 009a5274 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5275 RET */
}
__attribute__((noinline)) void fn_009a5280(X86 *RECOMP_CTX c) {
    {   /* 009a5280 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5285 PUSH 0xa12828 */
        uint32_t v_ = 0xa12828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc62cu;  /* 009a528a MOV ECX,0xadc62c */
    {   /* 009a528f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5294u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a528fu; recomp_jump(c, 0x9a5294u); return;
}
__attribute__((noinline)) void fn_009a5294(X86 *RECOMP_CTX c) {
    {   /* 009a5294 PUSH 0x9e0e90 */
        uint32_t v_ = 0x9e0e90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5299 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a529eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5299u; recomp_jump(c, 0x9a529eu); return;
}
__attribute__((noinline)) void fn_009a529e(X86 *RECOMP_CTX c) {
    {   /* 009a529e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a529f RET */
}
__attribute__((noinline)) void fn_009a52a0(X86 *RECOMP_CTX c) {
    {   /* 009a52a0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a52a5 PUSH 0xa12838 */
        uint32_t v_ = 0xa12838u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc60cu;  /* 009a52aa MOV ECX,0xadc60c */
    {   /* 009a52af CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a52b4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a52afu; recomp_jump(c, 0x9a52b4u); return;
}
__attribute__((noinline)) void fn_009a52b4(X86 *RECOMP_CTX c) {
    {   /* 009a52b4 PUSH 0x9e0ea0 */
        uint32_t v_ = 0x9e0ea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a52b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a52beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a52b9u; recomp_jump(c, 0x9a52beu); return;
}
__attribute__((noinline)) void fn_009a52be(X86 *RECOMP_CTX c) {
    {   /* 009a52be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a52bf RET */
}
__attribute__((noinline)) void fn_009a52c0(X86 *RECOMP_CTX c) {
    {   /* 009a52c0 PUSH 0x3f733333 */
        uint32_t v_ = 0x3f733333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a52c5 PUSH 0xa1284c */
        uint32_t v_ = 0xa1284cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc584u;  /* 009a52ca MOV ECX,0xadc584 */
    {   /* 009a52cf CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a52d4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a52cfu; recomp_jump(c, 0x9a52d4u); return;
}
__attribute__((noinline)) void fn_009a52d4(X86 *RECOMP_CTX c) {
    {   /* 009a52d4 PUSH 0x9e0eb0 */
        uint32_t v_ = 0x9e0eb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a52d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a52deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a52d9u; recomp_jump(c, 0x9a52deu); return;
}
__attribute__((noinline)) void fn_009a52de(X86 *RECOMP_CTX c) {
    {   /* 009a52de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a52df RET */
}
__attribute__((noinline)) void fn_009a52e0(X86 *RECOMP_CTX c) {
    {   /* 009a52e0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a52e5 PUSH 0xa1285c */
        uint32_t v_ = 0xa1285cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc72cu;  /* 009a52ea MOV ECX,0xadc72c */
    {   /* 009a52ef CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a52f4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a52efu; recomp_jump(c, 0x9a52f4u); return;
}
__attribute__((noinline)) void fn_009a52f4(X86 *RECOMP_CTX c) {
    {   /* 009a52f4 PUSH 0x9e0ec0 */
        uint32_t v_ = 0x9e0ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a52f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a52feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a52f9u; recomp_jump(c, 0x9a52feu); return;
}
__attribute__((noinline)) void fn_009a52fe(X86 *RECOMP_CTX c) {
    {   /* 009a52fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a52ff RET */
}
__attribute__((noinline)) void fn_009a5300(X86 *RECOMP_CTX c) {
    {   /* 009a5300 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5302 PUSH 0xa12870 */
        uint32_t v_ = 0xa12870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc594u;  /* 009a5307 MOV ECX,0xadc594 */
    {   /* 009a530c CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5311u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a530cu; recomp_jump(c, 0x9a5311u); return;
}
__attribute__((noinline)) void fn_009a5311(X86 *RECOMP_CTX c) {
    {   /* 009a5311 PUSH 0x9e0ed0 */
        uint32_t v_ = 0x9e0ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5316 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a531bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5316u; recomp_jump(c, 0x9a531bu); return;
}
__attribute__((noinline)) void fn_009a531b(X86 *RECOMP_CTX c) {
    {   /* 009a531b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a531c RET */
}
__attribute__((noinline)) void fn_009a5320(X86 *RECOMP_CTX c) {
    {   /* 009a5320 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5322 PUSH 0xa1287c */
        uint32_t v_ = 0xa1287cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc67cu;  /* 009a5327 MOV ECX,0xadc67c */
    {   /* 009a532c CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5331u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a532cu; recomp_jump(c, 0x9a5331u); return;
}
__attribute__((noinline)) void fn_009a5331(X86 *RECOMP_CTX c) {
    {   /* 009a5331 PUSH 0x9e0ee0 */
        uint32_t v_ = 0x9e0ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5336 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a533bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5336u; recomp_jump(c, 0x9a533bu); return;
}
__attribute__((noinline)) void fn_009a533b(X86 *RECOMP_CTX c) {
    {   /* 009a533b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a533c RET */
}
__attribute__((noinline)) void fn_009a5340(X86 *RECOMP_CTX c) {
    {   /* 009a5340 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5342 PUSH 0xa12888 */
        uint32_t v_ = 0xa12888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc574u;  /* 009a5347 MOV ECX,0xadc574 */
    {   /* 009a534c CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5351u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a534cu; recomp_jump(c, 0x9a5351u); return;
}
__attribute__((noinline)) void fn_009a5351(X86 *RECOMP_CTX c) {
    {   /* 009a5351 PUSH 0x9e0ef0 */
        uint32_t v_ = 0x9e0ef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5356 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a535bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5356u; recomp_jump(c, 0x9a535bu); return;
}
__attribute__((noinline)) void fn_009a535b(X86 *RECOMP_CTX c) {
    {   /* 009a535b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a535c RET */
}
__attribute__((noinline)) void fn_009a5360(X86 *RECOMP_CTX c) {
    {   /* 009a5360 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5362 PUSH 0xa12894 */
        uint32_t v_ = 0xa12894u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc66cu;  /* 009a5367 MOV ECX,0xadc66c */
    {   /* 009a536c CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5371u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a536cu; recomp_jump(c, 0x9a5371u); return;
}
__attribute__((noinline)) void fn_009a5371(X86 *RECOMP_CTX c) {
    {   /* 009a5371 PUSH 0x9e0f00 */
        uint32_t v_ = 0x9e0f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5376 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a537bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5376u; recomp_jump(c, 0x9a537bu); return;
}
__attribute__((noinline)) void fn_009a537b(X86 *RECOMP_CTX c) {
    {   /* 009a537b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a537c RET */
}
__attribute__((noinline)) void fn_009a5380(X86 *RECOMP_CTX c) {
    {   /* 009a5380 PUSH 0x9f2750 */
        uint32_t v_ = 0x9f2750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5385 PUSH 0xa128a0 */
        uint32_t v_ = 0xa128a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc55cu;  /* 009a538a MOV ECX,0xadc55c */
    {   /* 009a538f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5394u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a538fu; recomp_jump(c, 0x9a5394u); return;
}
__attribute__((noinline)) void fn_009a5394(X86 *RECOMP_CTX c) {
    {   /* 009a5394 PUSH 0x9e0f10 */
        uint32_t v_ = 0x9e0f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a539eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5399u; recomp_jump(c, 0x9a539eu); return;
}
__attribute__((noinline)) void fn_009a539e(X86 *RECOMP_CTX c) {
    {   /* 009a539e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a539f RET */
}
__attribute__((noinline)) void fn_009a53a0(X86 *RECOMP_CTX c) {
    {   /* 009a53a0 PUSH 0x9f2740 */
        uint32_t v_ = 0x9f2740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a53a5 PUSH 0xa128b0 */
        uint32_t v_ = 0xa128b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc57cu;  /* 009a53aa MOV ECX,0xadc57c */
    {   /* 009a53af CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a53b4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a53afu; recomp_jump(c, 0x9a53b4u); return;
}
__attribute__((noinline)) void fn_009a53b4(X86 *RECOMP_CTX c) {
    {   /* 009a53b4 PUSH 0x9e0f20 */
        uint32_t v_ = 0x9e0f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a53b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a53beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a53b9u; recomp_jump(c, 0x9a53beu); return;
}
__attribute__((noinline)) void fn_009a53be(X86 *RECOMP_CTX c) {
    {   /* 009a53be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a53bf RET */
}
__attribute__((noinline)) void fn_009a53c0(X86 *RECOMP_CTX c) {
    {   /* 009a53c0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a53c5 PUSH 0xa128c0 */
        uint32_t v_ = 0xa128c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6bcu;  /* 009a53ca MOV ECX,0xadc6bc */
    {   /* 009a53cf CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a53d4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a53cfu; recomp_jump(c, 0x9a53d4u); return;
}
__attribute__((noinline)) void fn_009a53d4(X86 *RECOMP_CTX c) {
    {   /* 009a53d4 PUSH 0x9e0f30 */
        uint32_t v_ = 0x9e0f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a53d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a53deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a53d9u; recomp_jump(c, 0x9a53deu); return;
}
__attribute__((noinline)) void fn_009a53de(X86 *RECOMP_CTX c) {
    {   /* 009a53de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a53df RET */
}
__attribute__((noinline)) void fn_009a53e0(X86 *RECOMP_CTX c) {
    {   /* 009a53e0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a53e5 PUSH 0xa128d8 */
        uint32_t v_ = 0xa128d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6b4u;  /* 009a53ea MOV ECX,0xadc6b4 */
    {   /* 009a53ef CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a53f4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a53efu; recomp_jump(c, 0x9a53f4u); return;
}
__attribute__((noinline)) void fn_009a53f4(X86 *RECOMP_CTX c) {
    {   /* 009a53f4 PUSH 0x9e0f40 */
        uint32_t v_ = 0x9e0f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a53f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a53feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a53f9u; recomp_jump(c, 0x9a53feu); return;
}
__attribute__((noinline)) void fn_009a53fe(X86 *RECOMP_CTX c) {
    {   /* 009a53fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a53ff RET */
}
__attribute__((noinline)) void fn_009a5400(X86 *RECOMP_CTX c) {
    {   /* 009a5400 PUSH 0xa128f8 */
        uint32_t v_ = 0xa128f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5405 PUSH 0xa128e8 */
        uint32_t v_ = 0xa128e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6ecu;  /* 009a540a MOV ECX,0xadc6ec */
    {   /* 009a540f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5414u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a540fu; recomp_jump(c, 0x9a5414u); return;
}
__attribute__((noinline)) void fn_009a5414(X86 *RECOMP_CTX c) {
    {   /* 009a5414 PUSH 0x9e0f50 */
        uint32_t v_ = 0x9e0f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a541eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5419u; recomp_jump(c, 0x9a541eu); return;
}
__attribute__((noinline)) void fn_009a541e(X86 *RECOMP_CTX c) {
    {   /* 009a541e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a541f RET */
}
__attribute__((noinline)) void fn_009a5420(X86 *RECOMP_CTX c) {
    {   /* 009a5420 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5425 PUSH 0xa12904 */
        uint32_t v_ = 0xa12904u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc684u;  /* 009a542a MOV ECX,0xadc684 */
    {   /* 009a542f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5434u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a542fu; recomp_jump(c, 0x9a5434u); return;
}
__attribute__((noinline)) void fn_009a5434(X86 *RECOMP_CTX c) {
    {   /* 009a5434 PUSH 0x9e0f60 */
        uint32_t v_ = 0x9e0f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a543eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5439u; recomp_jump(c, 0x9a543eu); return;
}
__attribute__((noinline)) void fn_009a543e(X86 *RECOMP_CTX c) {
    {   /* 009a543e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a543f RET */
}
__attribute__((noinline)) void fn_009a5440(X86 *RECOMP_CTX c) {
    {   /* 009a5440 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5445 PUSH 0xa12910 */
        uint32_t v_ = 0xa12910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6e4u;  /* 009a544a MOV ECX,0xadc6e4 */
    {   /* 009a544f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5454u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a544fu; recomp_jump(c, 0x9a5454u); return;
}
__attribute__((noinline)) void fn_009a5454(X86 *RECOMP_CTX c) {
    {   /* 009a5454 PUSH 0x9e0f70 */
        uint32_t v_ = 0x9e0f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a545eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5459u; recomp_jump(c, 0x9a545eu); return;
}
__attribute__((noinline)) void fn_009a545e(X86 *RECOMP_CTX c) {
    {   /* 009a545e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a545f RET */
}
__attribute__((noinline)) void fn_009a5460(X86 *RECOMP_CTX c) {
    {   /* 009a5460 PUSH 0xa128f8 */
        uint32_t v_ = 0xa128f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5465 PUSH 0xa12920 */
        uint32_t v_ = 0xa12920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5ecu;  /* 009a546a MOV ECX,0xadc5ec */
    {   /* 009a546f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5474u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a546fu; recomp_jump(c, 0x9a5474u); return;
}
__attribute__((noinline)) void fn_009a5474(X86 *RECOMP_CTX c) {
    {   /* 009a5474 PUSH 0x9e0f80 */
        uint32_t v_ = 0x9e0f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a547eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5479u; recomp_jump(c, 0x9a547eu); return;
}
__attribute__((noinline)) void fn_009a547e(X86 *RECOMP_CTX c) {
    {   /* 009a547e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a547f RET */
}
__attribute__((noinline)) void fn_009a5480(X86 *RECOMP_CTX c) {
    {   /* 009a5480 PUSH 0xa1293c */
        uint32_t v_ = 0xa1293cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5485 PUSH 0xa12930 */
        uint32_t v_ = 0xa12930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc654u;  /* 009a548a MOV ECX,0xadc654 */
    {   /* 009a548f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5494u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a548fu; recomp_jump(c, 0x9a5494u); return;
}
__attribute__((noinline)) void fn_009a5494(X86 *RECOMP_CTX c) {
    {   /* 009a5494 PUSH 0x9e0f90 */
        uint32_t v_ = 0x9e0f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5499 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a549eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5499u; recomp_jump(c, 0x9a549eu); return;
}
__attribute__((noinline)) void fn_009a549e(X86 *RECOMP_CTX c) {
    {   /* 009a549e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a549f RET */
}
__attribute__((noinline)) void fn_009a54a0(X86 *RECOMP_CTX c) {
    {   /* 009a54a0 PUSH 0xa12954 */
        uint32_t v_ = 0xa12954u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a54a5 PUSH 0xa12948 */
        uint32_t v_ = 0xa12948u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5bcu;  /* 009a54aa MOV ECX,0xadc5bc */
    {   /* 009a54af CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a54b4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a54afu; recomp_jump(c, 0x9a54b4u); return;
}
__attribute__((noinline)) void fn_009a54b4(X86 *RECOMP_CTX c) {
    {   /* 009a54b4 PUSH 0x9e0fa0 */
        uint32_t v_ = 0x9e0fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a54b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a54beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a54b9u; recomp_jump(c, 0x9a54beu); return;
}
__attribute__((noinline)) void fn_009a54be(X86 *RECOMP_CTX c) {
    {   /* 009a54be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a54bf RET */
}
__attribute__((noinline)) void fn_009a54c0(X86 *RECOMP_CTX c) {
    {   /* 009a54c0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a54c5 PUSH 0xa12960 */
        uint32_t v_ = 0xa12960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc694u;  /* 009a54ca MOV ECX,0xadc694 */
    {   /* 009a54cf CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a54d4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a54cfu; recomp_jump(c, 0x9a54d4u); return;
}
__attribute__((noinline)) void fn_009a54d4(X86 *RECOMP_CTX c) {
    {   /* 009a54d4 PUSH 0x9e0fb0 */
        uint32_t v_ = 0x9e0fb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a54d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a54deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a54d9u; recomp_jump(c, 0x9a54deu); return;
}
__attribute__((noinline)) void fn_009a54de(X86 *RECOMP_CTX c) {
    {   /* 009a54de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a54df RET */
}
__attribute__((noinline)) void fn_009a54e0(X86 *RECOMP_CTX c) {
    {   /* 009a54e0 PUSH 0xa12978 */
        uint32_t v_ = 0xa12978u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a54e5 PUSH 0xa1296c */
        uint32_t v_ = 0xa1296cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc704u;  /* 009a54ea MOV ECX,0xadc704 */
    {   /* 009a54ef CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a54f4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a54efu; recomp_jump(c, 0x9a54f4u); return;
}
__attribute__((noinline)) void fn_009a54f4(X86 *RECOMP_CTX c) {
    {   /* 009a54f4 PUSH 0x9e0fc0 */
        uint32_t v_ = 0x9e0fc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a54f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a54feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a54f9u; recomp_jump(c, 0x9a54feu); return;
}
__attribute__((noinline)) void fn_009a54fe(X86 *RECOMP_CTX c) {
    {   /* 009a54fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a54ff RET */
}
__attribute__((noinline)) void fn_009a5500(X86 *RECOMP_CTX c) {
    {   /* 009a5500 PUSH 0x9f86c0 */
        uint32_t v_ = 0x9f86c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5505 PUSH 0xa12984 */
        uint32_t v_ = 0xa12984u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc73cu;  /* 009a550a MOV ECX,0xadc73c */
    {   /* 009a550f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5514u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a550fu; recomp_jump(c, 0x9a5514u); return;
}
__attribute__((noinline)) void fn_009a5514(X86 *RECOMP_CTX c) {
    {   /* 009a5514 PUSH 0x9e0fd0 */
        uint32_t v_ = 0x9e0fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a551eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5519u; recomp_jump(c, 0x9a551eu); return;
}
__attribute__((noinline)) void fn_009a551e(X86 *RECOMP_CTX c) {
    {   /* 009a551e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a551f RET */
}
__attribute__((noinline)) void fn_009a5520(X86 *RECOMP_CTX c) {
    {   /* 009a5520 PUSH 0x9f86c0 */
        uint32_t v_ = 0x9f86c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5525 PUSH 0xa12998 */
        uint32_t v_ = 0xa12998u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6acu;  /* 009a552a MOV ECX,0xadc6ac */
    {   /* 009a552f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5534u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a552fu; recomp_jump(c, 0x9a5534u); return;
}
__attribute__((noinline)) void fn_009a5534(X86 *RECOMP_CTX c) {
    {   /* 009a5534 PUSH 0x9e0fe0 */
        uint32_t v_ = 0x9e0fe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a553eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5539u; recomp_jump(c, 0x9a553eu); return;
}
__attribute__((noinline)) void fn_009a553e(X86 *RECOMP_CTX c) {
    {   /* 009a553e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a553f RET */
}
__attribute__((noinline)) void fn_009a5540(X86 *RECOMP_CTX c) {
    {   /* 009a5540 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5545 PUSH 0xa129ac */
        uint32_t v_ = 0xa129acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc68cu;  /* 009a554a MOV ECX,0xadc68c */
    {   /* 009a554f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5554u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a554fu; recomp_jump(c, 0x9a5554u); return;
}
__attribute__((noinline)) void fn_009a5554(X86 *RECOMP_CTX c) {
    {   /* 009a5554 PUSH 0x9e0ff0 */
        uint32_t v_ = 0x9e0ff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a555eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5559u; recomp_jump(c, 0x9a555eu); return;
}
__attribute__((noinline)) void fn_009a555e(X86 *RECOMP_CTX c) {
    {   /* 009a555e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a555f RET */
}
__attribute__((noinline)) void fn_009a5560(X86 *RECOMP_CTX c) {
    {   /* 009a5560 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5565 PUSH 0xa129bc */
        uint32_t v_ = 0xa129bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5c4u;  /* 009a556a MOV ECX,0xadc5c4 */
    {   /* 009a556f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5574u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a556fu; recomp_jump(c, 0x9a5574u); return;
}
__attribute__((noinline)) void fn_009a5574(X86 *RECOMP_CTX c) {
    {   /* 009a5574 PUSH 0x9e1000 */
        uint32_t v_ = 0x9e1000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a557eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5579u; recomp_jump(c, 0x9a557eu); return;
}
__attribute__((noinline)) void fn_009a557e(X86 *RECOMP_CTX c) {
    {   /* 009a557e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a557f RET */
}
__attribute__((noinline)) void fn_009a5580(X86 *RECOMP_CTX c) {
    {   /* 009a5580 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5585 PUSH 0xa129cc */
        uint32_t v_ = 0xa129ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc624u;  /* 009a558a MOV ECX,0xadc624 */
    {   /* 009a558f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5594u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a558fu; recomp_jump(c, 0x9a5594u); return;
}
__attribute__((noinline)) void fn_009a5594(X86 *RECOMP_CTX c) {
    {   /* 009a5594 PUSH 0x9e1010 */
        uint32_t v_ = 0x9e1010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5599 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a559eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5599u; recomp_jump(c, 0x9a559eu); return;
}
__attribute__((noinline)) void fn_009a559e(X86 *RECOMP_CTX c) {
    {   /* 009a559e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a559f RET */
}
__attribute__((noinline)) void fn_009a55a0(X86 *RECOMP_CTX c) {
    {   /* 009a55a0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a55a5 PUSH 0xa129e0 */
        uint32_t v_ = 0xa129e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5d4u;  /* 009a55aa MOV ECX,0xadc5d4 */
    {   /* 009a55af CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a55b4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a55afu; recomp_jump(c, 0x9a55b4u); return;
}
__attribute__((noinline)) void fn_009a55b4(X86 *RECOMP_CTX c) {
    {   /* 009a55b4 PUSH 0x9e1020 */
        uint32_t v_ = 0x9e1020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a55b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a55beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a55b9u; recomp_jump(c, 0x9a55beu); return;
}
__attribute__((noinline)) void fn_009a55be(X86 *RECOMP_CTX c) {
    {   /* 009a55be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a55bf RET */
}
__attribute__((noinline)) void fn_009a55c0(X86 *RECOMP_CTX c) {
    {   /* 009a55c0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a55c5 PUSH 0xa129f4 */
        uint32_t v_ = 0xa129f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5acu;  /* 009a55ca MOV ECX,0xadc5ac */
    {   /* 009a55cf CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a55d4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a55cfu; recomp_jump(c, 0x9a55d4u); return;
}
__attribute__((noinline)) void fn_009a55d4(X86 *RECOMP_CTX c) {
    {   /* 009a55d4 PUSH 0x9e1030 */
        uint32_t v_ = 0x9e1030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a55d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a55deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a55d9u; recomp_jump(c, 0x9a55deu); return;
}
__attribute__((noinline)) void fn_009a55de(X86 *RECOMP_CTX c) {
    {   /* 009a55de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a55df RET */
}
__attribute__((noinline)) void fn_009a55e0(X86 *RECOMP_CTX c) {
    {   /* 009a55e0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a55e5 PUSH 0xa12a04 */
        uint32_t v_ = 0xa12a04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc724u;  /* 009a55ea MOV ECX,0xadc724 */
    {   /* 009a55ef CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a55f4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a55efu; recomp_jump(c, 0x9a55f4u); return;
}
__attribute__((noinline)) void fn_009a55f4(X86 *RECOMP_CTX c) {
    {   /* 009a55f4 PUSH 0x9e1040 */
        uint32_t v_ = 0x9e1040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a55f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a55feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a55f9u; recomp_jump(c, 0x9a55feu); return;
}
__attribute__((noinline)) void fn_009a55fe(X86 *RECOMP_CTX c) {
    {   /* 009a55fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a55ff RET */
}
__attribute__((noinline)) void fn_009a5600(X86 *RECOMP_CTX c) {
    {   /* 009a5600 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5605 PUSH 0xa12a14 */
        uint32_t v_ = 0xa12a14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc674u;  /* 009a560a MOV ECX,0xadc674 */
    {   /* 009a560f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5614u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a560fu; recomp_jump(c, 0x9a5614u); return;
}
__attribute__((noinline)) void fn_009a5614(X86 *RECOMP_CTX c) {
    {   /* 009a5614 PUSH 0x9e1050 */
        uint32_t v_ = 0x9e1050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5619 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a561eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5619u; recomp_jump(c, 0x9a561eu); return;
}
__attribute__((noinline)) void fn_009a561e(X86 *RECOMP_CTX c) {
    {   /* 009a561e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a561f RET */
}
__attribute__((noinline)) void fn_009a5620(X86 *RECOMP_CTX c) {
    {   /* 009a5620 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5625 PUSH 0xa12a28 */
        uint32_t v_ = 0xa12a28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc604u;  /* 009a562a MOV ECX,0xadc604 */
    {   /* 009a562f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5634u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a562fu; recomp_jump(c, 0x9a5634u); return;
}
__attribute__((noinline)) void fn_009a5634(X86 *RECOMP_CTX c) {
    {   /* 009a5634 PUSH 0x9e1060 */
        uint32_t v_ = 0x9e1060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5639 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a563eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5639u; recomp_jump(c, 0x9a563eu); return;
}
__attribute__((noinline)) void fn_009a563e(X86 *RECOMP_CTX c) {
    {   /* 009a563e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a563f RET */
}
__attribute__((noinline)) void fn_009a5640(X86 *RECOMP_CTX c) {
    {   /* 009a5640 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5645 PUSH 0xa12a3c */
        uint32_t v_ = 0xa12a3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6dcu;  /* 009a564a MOV ECX,0xadc6dc */
    {   /* 009a564f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5654u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a564fu; recomp_jump(c, 0x9a5654u); return;
}
__attribute__((noinline)) void fn_009a5654(X86 *RECOMP_CTX c) {
    {   /* 009a5654 PUSH 0x9e1070 */
        uint32_t v_ = 0x9e1070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a565eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5659u; recomp_jump(c, 0x9a565eu); return;
}
__attribute__((noinline)) void fn_009a565e(X86 *RECOMP_CTX c) {
    {   /* 009a565e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a565f RET */
}
__attribute__((noinline)) void fn_009a5660(X86 *RECOMP_CTX c) {
    {   /* 009a5660 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5665 PUSH 0xa12a4c */
        uint32_t v_ = 0xa12a4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5ccu;  /* 009a566a MOV ECX,0xadc5cc */
    {   /* 009a566f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5674u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a566fu; recomp_jump(c, 0x9a5674u); return;
}
__attribute__((noinline)) void fn_009a5674(X86 *RECOMP_CTX c) {
    {   /* 009a5674 PUSH 0x9e1080 */
        uint32_t v_ = 0x9e1080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a567eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5679u; recomp_jump(c, 0x9a567eu); return;
}
__attribute__((noinline)) void fn_009a567e(X86 *RECOMP_CTX c) {
    {   /* 009a567e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a567f RET */
}
__attribute__((noinline)) void fn_009a5680(X86 *RECOMP_CTX c) {
    {   /* 009a5680 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5685 PUSH 0xa12a5c */
        uint32_t v_ = 0xa12a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc70cu;  /* 009a568a MOV ECX,0xadc70c */
    {   /* 009a568f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5694u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a568fu; recomp_jump(c, 0x9a5694u); return;
}
__attribute__((noinline)) void fn_009a5694(X86 *RECOMP_CTX c) {
    {   /* 009a5694 PUSH 0x9e1090 */
        uint32_t v_ = 0x9e1090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a569eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5699u; recomp_jump(c, 0x9a569eu); return;
}
__attribute__((noinline)) void fn_009a569e(X86 *RECOMP_CTX c) {
    {   /* 009a569e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a569f RET */
}
__attribute__((noinline)) void fn_009a56a0(X86 *RECOMP_CTX c) {
    {   /* 009a56a0 PUSH 0xa12a7c */
        uint32_t v_ = 0xa12a7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a56a5 PUSH 0xa12a6c */
        uint32_t v_ = 0xa12a6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5fcu;  /* 009a56aa MOV ECX,0xadc5fc */
    {   /* 009a56af CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a56b4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a56afu; recomp_jump(c, 0x9a56b4u); return;
}
__attribute__((noinline)) void fn_009a56b4(X86 *RECOMP_CTX c) {
    {   /* 009a56b4 PUSH 0x9e10a0 */
        uint32_t v_ = 0x9e10a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a56b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a56beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a56b9u; recomp_jump(c, 0x9a56beu); return;
}
__attribute__((noinline)) void fn_009a56be(X86 *RECOMP_CTX c) {
    {   /* 009a56be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a56bf RET */
}
__attribute__((noinline)) void fn_009a56c0(X86 *RECOMP_CTX c) {
    {   /* 009a56c0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a56c5 PUSH 0xa12a88 */
        uint32_t v_ = 0xa12a88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5f4u;  /* 009a56ca MOV ECX,0xadc5f4 */
    {   /* 009a56cf CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a56d4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a56cfu; recomp_jump(c, 0x9a56d4u); return;
}
__attribute__((noinline)) void fn_009a56d4(X86 *RECOMP_CTX c) {
    {   /* 009a56d4 PUSH 0x9e10b0 */
        uint32_t v_ = 0x9e10b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a56d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a56deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a56d9u; recomp_jump(c, 0x9a56deu); return;
}
__attribute__((noinline)) void fn_009a56de(X86 *RECOMP_CTX c) {
    {   /* 009a56de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a56df RET */
}
__attribute__((noinline)) void fn_009a56e0(X86 *RECOMP_CTX c) {
    {   /* 009a56e0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a56e5 PUSH 0xa12a98 */
        uint32_t v_ = 0xa12a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc564u;  /* 009a56ea MOV ECX,0xadc564 */
    {   /* 009a56ef CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a56f4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a56efu; recomp_jump(c, 0x9a56f4u); return;
}
__attribute__((noinline)) void fn_009a56f4(X86 *RECOMP_CTX c) {
    {   /* 009a56f4 PUSH 0x9e10c0 */
        uint32_t v_ = 0x9e10c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a56f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a56feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a56f9u; recomp_jump(c, 0x9a56feu); return;
}
__attribute__((noinline)) void fn_009a56fe(X86 *RECOMP_CTX c) {
    {   /* 009a56fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a56ff RET */
}
__attribute__((noinline)) void fn_009a5700(X86 *RECOMP_CTX c) {
    {   /* 009a5700 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5705 PUSH 0xa12aa8 */
        uint32_t v_ = 0xa12aa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc65cu;  /* 009a570a MOV ECX,0xadc65c */
    {   /* 009a570f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5714u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a570fu; recomp_jump(c, 0x9a5714u); return;
}
__attribute__((noinline)) void fn_009a5714(X86 *RECOMP_CTX c) {
    {   /* 009a5714 PUSH 0x9e10d0 */
        uint32_t v_ = 0x9e10d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a571eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5719u; recomp_jump(c, 0x9a571eu); return;
}
__attribute__((noinline)) void fn_009a571e(X86 *RECOMP_CTX c) {
    {   /* 009a571e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a571f RET */
}
__attribute__((noinline)) void fn_009a5720(X86 *RECOMP_CTX c) {
    {   /* 009a5720 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5725 PUSH 0xa12ab8 */
        uint32_t v_ = 0xa12ab8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc714u;  /* 009a572a MOV ECX,0xadc714 */
    {   /* 009a572f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5734u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a572fu; recomp_jump(c, 0x9a5734u); return;
}
__attribute__((noinline)) void fn_009a5734(X86 *RECOMP_CTX c) {
    {   /* 009a5734 PUSH 0x9e10e0 */
        uint32_t v_ = 0x9e10e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5739 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a573eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5739u; recomp_jump(c, 0x9a573eu); return;
}
__attribute__((noinline)) void fn_009a573e(X86 *RECOMP_CTX c) {
    {   /* 009a573e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a573f RET */
}
__attribute__((noinline)) void fn_009a5740(X86 *RECOMP_CTX c) {
    {   /* 009a5740 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5745 PUSH 0xa12ac8 */
        uint32_t v_ = 0xa12ac8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc644u;  /* 009a574a MOV ECX,0xadc644 */
    {   /* 009a574f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5754u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a574fu; recomp_jump(c, 0x9a5754u); return;
}
__attribute__((noinline)) void fn_009a5754(X86 *RECOMP_CTX c) {
    {   /* 009a5754 PUSH 0x9e10f0 */
        uint32_t v_ = 0x9e10f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a575eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5759u; recomp_jump(c, 0x9a575eu); return;
}
__attribute__((noinline)) void fn_009a575e(X86 *RECOMP_CTX c) {
    {   /* 009a575e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a575f RET */
}
__attribute__((noinline)) void fn_009a5760(X86 *RECOMP_CTX c) {
    {   /* 009a5760 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5765 PUSH 0xa12adc */
        uint32_t v_ = 0xa12adcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6d4u;  /* 009a576a MOV ECX,0xadc6d4 */
    {   /* 009a576f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5774u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a576fu; recomp_jump(c, 0x9a5774u); return;
}
__attribute__((noinline)) void fn_009a5774(X86 *RECOMP_CTX c) {
    {   /* 009a5774 PUSH 0x9e1100 */
        uint32_t v_ = 0x9e1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5779 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a577eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5779u; recomp_jump(c, 0x9a577eu); return;
}
__attribute__((noinline)) void fn_009a577e(X86 *RECOMP_CTX c) {
    {   /* 009a577e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a577f RET */
}
__attribute__((noinline)) void fn_009a5780(X86 *RECOMP_CTX c) {
    {   /* 009a5780 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5785 PUSH 0xa12af0 */
        uint32_t v_ = 0xa12af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5a4u;  /* 009a578a MOV ECX,0xadc5a4 */
    {   /* 009a578f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5794u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a578fu; recomp_jump(c, 0x9a5794u); return;
}
__attribute__((noinline)) void fn_009a5794(X86 *RECOMP_CTX c) {
    {   /* 009a5794 PUSH 0x9e1110 */
        uint32_t v_ = 0x9e1110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a579eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5799u; recomp_jump(c, 0x9a579eu); return;
}
__attribute__((noinline)) void fn_009a579e(X86 *RECOMP_CTX c) {
    {   /* 009a579e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a579f RET */
}
__attribute__((noinline)) void fn_009a57a0(X86 *RECOMP_CTX c) {
    {   /* 009a57a0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a57a5 PUSH 0xa12b00 */
        uint32_t v_ = 0xa12b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc734u;  /* 009a57aa MOV ECX,0xadc734 */
    {   /* 009a57af CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a57b4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a57afu; recomp_jump(c, 0x9a57b4u); return;
}
__attribute__((noinline)) void fn_009a57b4(X86 *RECOMP_CTX c) {
    {   /* 009a57b4 PUSH 0x9e1120 */
        uint32_t v_ = 0x9e1120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a57b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a57beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a57b9u; recomp_jump(c, 0x9a57beu); return;
}
__attribute__((noinline)) void fn_009a57be(X86 *RECOMP_CTX c) {
    {   /* 009a57be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a57bf RET */
}
__attribute__((noinline)) void fn_009a57c0(X86 *RECOMP_CTX c) {
    {   /* 009a57c0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a57c5 PUSH 0xa12b10 */
        uint32_t v_ = 0xa12b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc63cu;  /* 009a57ca MOV ECX,0xadc63c */
    {   /* 009a57cf CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a57d4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a57cfu; recomp_jump(c, 0x9a57d4u); return;
}
__attribute__((noinline)) void fn_009a57d4(X86 *RECOMP_CTX c) {
    {   /* 009a57d4 PUSH 0x9e1130 */
        uint32_t v_ = 0x9e1130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a57d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a57deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a57d9u; recomp_jump(c, 0x9a57deu); return;
}
__attribute__((noinline)) void fn_009a57de(X86 *RECOMP_CTX c) {
    {   /* 009a57de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a57df RET */
}
__attribute__((noinline)) void fn_009a57e0(X86 *RECOMP_CTX c) {
    {   /* 009a57e0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a57e5 PUSH 0xa12b20 */
        uint32_t v_ = 0xa12b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc61cu;  /* 009a57ea MOV ECX,0xadc61c */
    {   /* 009a57ef CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a57f4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a57efu; recomp_jump(c, 0x9a57f4u); return;
}
__attribute__((noinline)) void fn_009a57f4(X86 *RECOMP_CTX c) {
    {   /* 009a57f4 PUSH 0x9e1140 */
        uint32_t v_ = 0x9e1140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a57f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a57feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a57f9u; recomp_jump(c, 0x9a57feu); return;
}
__attribute__((noinline)) void fn_009a57fe(X86 *RECOMP_CTX c) {
    {   /* 009a57fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a57ff RET */
}
__attribute__((noinline)) void fn_009a5800(X86 *RECOMP_CTX c) {
    {   /* 009a5800 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5805 PUSH 0xa12b30 */
        uint32_t v_ = 0xa12b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5dcu;  /* 009a580a MOV ECX,0xadc5dc */
    {   /* 009a580f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5814u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a580fu; recomp_jump(c, 0x9a5814u); return;
}
__attribute__((noinline)) void fn_009a5814(X86 *RECOMP_CTX c) {
    {   /* 009a5814 PUSH 0x9e1150 */
        uint32_t v_ = 0x9e1150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5819 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a581eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5819u; recomp_jump(c, 0x9a581eu); return;
}
__attribute__((noinline)) void fn_009a581e(X86 *RECOMP_CTX c) {
    {   /* 009a581e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a581f RET */
}
__attribute__((noinline)) void fn_009a5820(X86 *RECOMP_CTX c) {
    {   /* 009a5820 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5825 PUSH 0xa12b44 */
        uint32_t v_ = 0xa12b44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc71cu;  /* 009a582a MOV ECX,0xadc71c */
    {   /* 009a582f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5834u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a582fu; recomp_jump(c, 0x9a5834u); return;
}
__attribute__((noinline)) void fn_009a5834(X86 *RECOMP_CTX c) {
    {   /* 009a5834 PUSH 0x9e1160 */
        uint32_t v_ = 0x9e1160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5839 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a583eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5839u; recomp_jump(c, 0x9a583eu); return;
}
__attribute__((noinline)) void fn_009a583e(X86 *RECOMP_CTX c) {
    {   /* 009a583e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a583f RET */
}
__attribute__((noinline)) void fn_009a5840(X86 *RECOMP_CTX c) {
    {   /* 009a5840 PUSH 0xa12b68 */
        uint32_t v_ = 0xa12b68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5845 PUSH 0xa12b58 */
        uint32_t v_ = 0xa12b58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6c4u;  /* 009a584a MOV ECX,0xadc6c4 */
    {   /* 009a584f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5854u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a584fu; recomp_jump(c, 0x9a5854u); return;
}
__attribute__((noinline)) void fn_009a5854(X86 *RECOMP_CTX c) {
    {   /* 009a5854 PUSH 0x9e1170 */
        uint32_t v_ = 0x9e1170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5859 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a585eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5859u; recomp_jump(c, 0x9a585eu); return;
}
__attribute__((noinline)) void fn_009a585e(X86 *RECOMP_CTX c) {
    {   /* 009a585e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a585f RET */
}
__attribute__((noinline)) void fn_009a5860(X86 *RECOMP_CTX c) {
    {   /* 009a5860 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5865 PUSH 0xa12b74 */
        uint32_t v_ = 0xa12b74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc664u;  /* 009a586a MOV ECX,0xadc664 */
    {   /* 009a586f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5874u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a586fu; recomp_jump(c, 0x9a5874u); return;
}
__attribute__((noinline)) void fn_009a5874(X86 *RECOMP_CTX c) {
    {   /* 009a5874 PUSH 0x9e1180 */
        uint32_t v_ = 0x9e1180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5879 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a587eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5879u; recomp_jump(c, 0x9a587eu); return;
}
__attribute__((noinline)) void fn_009a587e(X86 *RECOMP_CTX c) {
    {   /* 009a587e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a587f RET */
}
__attribute__((noinline)) void fn_009a5880(X86 *RECOMP_CTX c) {
    {   /* 009a5880 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5885 PUSH 0xa12b84 */
        uint32_t v_ = 0xa12b84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc64cu;  /* 009a588a MOV ECX,0xadc64c */
    {   /* 009a588f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5894u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a588fu; recomp_jump(c, 0x9a5894u); return;
}
__attribute__((noinline)) void fn_009a5894(X86 *RECOMP_CTX c) {
    {   /* 009a5894 PUSH 0x9e1190 */
        uint32_t v_ = 0x9e1190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5899 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a589eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5899u; recomp_jump(c, 0x9a589eu); return;
}
__attribute__((noinline)) void fn_009a589e(X86 *RECOMP_CTX c) {
    {   /* 009a589e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a589f RET */
}
__attribute__((noinline)) void fn_009a58a0(X86 *RECOMP_CTX c) {
    {   /* 009a58a0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a58a5 PUSH 0xa12b94 */
        uint32_t v_ = 0xa12b94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc56cu;  /* 009a58aa MOV ECX,0xadc56c */
    {   /* 009a58af CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a58b4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a58afu; recomp_jump(c, 0x9a58b4u); return;
}
__attribute__((noinline)) void fn_009a58b4(X86 *RECOMP_CTX c) {
    {   /* 009a58b4 PUSH 0x9e11a0 */
        uint32_t v_ = 0x9e11a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a58b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a58beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a58b9u; recomp_jump(c, 0x9a58beu); return;
}
__attribute__((noinline)) void fn_009a58be(X86 *RECOMP_CTX c) {
    {   /* 009a58be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a58bf RET */
}
__attribute__((noinline)) void fn_009a58c0(X86 *RECOMP_CTX c) {
    {   /* 009a58c0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a58c5 PUSH 0xa12ba4 */
        uint32_t v_ = 0xa12ba4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc614u;  /* 009a58ca MOV ECX,0xadc614 */
    {   /* 009a58cf CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a58d4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a58cfu; recomp_jump(c, 0x9a58d4u); return;
}
__attribute__((noinline)) void fn_009a58d4(X86 *RECOMP_CTX c) {
    {   /* 009a58d4 PUSH 0x9e11b0 */
        uint32_t v_ = 0x9e11b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a58d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a58deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a58d9u; recomp_jump(c, 0x9a58deu); return;
}
__attribute__((noinline)) void fn_009a58de(X86 *RECOMP_CTX c) {
    {   /* 009a58de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a58df RET */
}
__attribute__((noinline)) void fn_009a58e0(X86 *RECOMP_CTX c) {
    {   /* 009a58e0 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a58e5 PUSH 0xa12bb4 */
        uint32_t v_ = 0xa12bb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6ccu;  /* 009a58ea MOV ECX,0xadc6cc */
    {   /* 009a58ef CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a58f4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a58efu; recomp_jump(c, 0x9a58f4u); return;
}
__attribute__((noinline)) void fn_009a58f4(X86 *RECOMP_CTX c) {
    {   /* 009a58f4 PUSH 0x9e11c0 */
        uint32_t v_ = 0x9e11c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a58f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a58feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a58f9u; recomp_jump(c, 0x9a58feu); return;
}
__attribute__((noinline)) void fn_009a58fe(X86 *RECOMP_CTX c) {
    {   /* 009a58fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a58ff RET */
}
__attribute__((noinline)) void fn_009a5900(X86 *RECOMP_CTX c) {
    {   /* 009a5900 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5905 PUSH 0xa12bc8 */
        uint32_t v_ = 0xa12bc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5e4u;  /* 009a590a MOV ECX,0xadc5e4 */
    {   /* 009a590f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5914u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a590fu; recomp_jump(c, 0x9a5914u); return;
}
__attribute__((noinline)) void fn_009a5914(X86 *RECOMP_CTX c) {
    {   /* 009a5914 PUSH 0x9e11d0 */
        uint32_t v_ = 0x9e11d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a591eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5919u; recomp_jump(c, 0x9a591eu); return;
}
__attribute__((noinline)) void fn_009a591e(X86 *RECOMP_CTX c) {
    {   /* 009a591e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a591f RET */
}
__attribute__((noinline)) void fn_009a5920(X86 *RECOMP_CTX c) {
    {   /* 009a5920 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5925 PUSH 0xa12bd8 */
        uint32_t v_ = 0xa12bd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc5b4u;  /* 009a592a MOV ECX,0xadc5b4 */
    {   /* 009a592f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5934u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a592fu; recomp_jump(c, 0x9a5934u); return;
}
__attribute__((noinline)) void fn_009a5934(X86 *RECOMP_CTX c) {
    {   /* 009a5934 PUSH 0x9e11e0 */
        uint32_t v_ = 0x9e11e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a593eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5939u; recomp_jump(c, 0x9a593eu); return;
}
__attribute__((noinline)) void fn_009a593e(X86 *RECOMP_CTX c) {
    {   /* 009a593e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a593f RET */
}
__attribute__((noinline)) void fn_009a5940(X86 *RECOMP_CTX c) {
    {   /* 009a5940 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5945 PUSH 0xa12be8 */
        uint32_t v_ = 0xa12be8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc634u;  /* 009a594a MOV ECX,0xadc634 */
    {   /* 009a594f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5954u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a594fu; recomp_jump(c, 0x9a5954u); return;
}
__attribute__((noinline)) void fn_009a5954(X86 *RECOMP_CTX c) {
    {   /* 009a5954 PUSH 0x9e11f0 */
        uint32_t v_ = 0x9e11f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a595eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5959u; recomp_jump(c, 0x9a595eu); return;
}
__attribute__((noinline)) void fn_009a595e(X86 *RECOMP_CTX c) {
    {   /* 009a595e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a595f RET */
}
__attribute__((noinline)) void fn_009a5960(X86 *RECOMP_CTX c) {
    {   /* 009a5960 PUSH 0xa128cc */
        uint32_t v_ = 0xa128ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5965 PUSH 0xa12bfc */
        uint32_t v_ = 0xa12bfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc58cu;  /* 009a596a MOV ECX,0xadc58c */
    {   /* 009a596f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5974u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a596fu; recomp_jump(c, 0x9a5974u); return;
}
__attribute__((noinline)) void fn_009a5974(X86 *RECOMP_CTX c) {
    {   /* 009a5974 PUSH 0x9e1200 */
        uint32_t v_ = 0x9e1200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a597eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5979u; recomp_jump(c, 0x9a597eu); return;
}
__attribute__((noinline)) void fn_009a597e(X86 *RECOMP_CTX c) {
    {   /* 009a597e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a597f RET */
}
__attribute__((noinline)) void fn_009a5980(X86 *RECOMP_CTX c) {
    {   /* 009a5980 PUSH 0x3d8f5c29 */
        uint32_t v_ = 0x3d8f5c29u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5985 PUSH 0xa12c10 */
        uint32_t v_ = 0xa12c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6fcu;  /* 009a598a MOV ECX,0xadc6fc */
    {   /* 009a598f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5994u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a598fu; recomp_jump(c, 0x9a5994u); return;
}
__attribute__((noinline)) void fn_009a5994(X86 *RECOMP_CTX c) {
    {   /* 009a5994 PUSH 0x9e1210 */
        uint32_t v_ = 0x9e1210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a599eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5999u; recomp_jump(c, 0x9a599eu); return;
}
__attribute__((noinline)) void fn_009a599e(X86 *RECOMP_CTX c) {
    {   /* 009a599e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a599f RET */
}
__attribute__((noinline)) void fn_009a59a0(X86 *RECOMP_CTX c) {
    {   /* 009a59a0 PUSH 0x3ba3d70a */
        uint32_t v_ = 0x3ba3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a59a5 PUSH 0xa12c24 */
        uint32_t v_ = 0xa12c24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc69cu;  /* 009a59aa MOV ECX,0xadc69c */
    {   /* 009a59af CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a59b4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a59afu; recomp_jump(c, 0x9a59b4u); return;
}
__attribute__((noinline)) void fn_009a59b4(X86 *RECOMP_CTX c) {
    {   /* 009a59b4 PUSH 0x9e1220 */
        uint32_t v_ = 0x9e1220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a59b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a59beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a59b9u; recomp_jump(c, 0x9a59beu); return;
}
__attribute__((noinline)) void fn_009a59be(X86 *RECOMP_CTX c) {
    {   /* 009a59be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a59bf RET */
}
__attribute__((noinline)) void fn_009a59c0(X86 *RECOMP_CTX c) {
    {   /* 009a59c0 PUSH 0x3f333333 */
        uint32_t v_ = 0x3f333333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a59c5 PUSH 0xa12c38 */
        uint32_t v_ = 0xa12c38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc59cu;  /* 009a59ca MOV ECX,0xadc59c */
    {   /* 009a59cf CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a59d4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a59cfu; recomp_jump(c, 0x9a59d4u); return;
}
__attribute__((noinline)) void fn_009a59d4(X86 *RECOMP_CTX c) {
    {   /* 009a59d4 PUSH 0x9e1230 */
        uint32_t v_ = 0x9e1230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a59d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a59deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a59d9u; recomp_jump(c, 0x9a59deu); return;
}
__attribute__((noinline)) void fn_009a59de(X86 *RECOMP_CTX c) {
    {   /* 009a59de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a59df RET */
}
__attribute__((noinline)) void fn_009a59e0(X86 *RECOMP_CTX c) {
    {   /* 009a59e0 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a59e5 PUSH 0xa12c4c */
        uint32_t v_ = 0xa12c4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6a4u;  /* 009a59ea MOV ECX,0xadc6a4 */
    {   /* 009a59ef CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a59f4u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a59efu; recomp_jump(c, 0x9a59f4u); return;
}
__attribute__((noinline)) void fn_009a59f4(X86 *RECOMP_CTX c) {
    {   /* 009a59f4 PUSH 0x9e1240 */
        uint32_t v_ = 0x9e1240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a59f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a59feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a59f9u; recomp_jump(c, 0x9a59feu); return;
}
__attribute__((noinline)) void fn_009a59fe(X86 *RECOMP_CTX c) {
    {   /* 009a59fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a59ff RET */
}
__attribute__((noinline)) void fn_009a5a00(X86 *RECOMP_CTX c) {
    {   /* 009a5a00 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5a05 PUSH 0xa12c5c */
        uint32_t v_ = 0xa12c5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc6f4u;  /* 009a5a0a MOV ECX,0xadc6f4 */
    {   /* 009a5a0f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a14u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a5a0fu; recomp_jump(c, 0x9a5a14u); return;
}
__attribute__((noinline)) void fn_009a5a14(X86 *RECOMP_CTX c) {
    {   /* 009a5a14 PUSH 0x9e1250 */
        uint32_t v_ = 0x9e1250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5a19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5a19u; recomp_jump(c, 0x9a5a1eu); return;
}
__attribute__((noinline)) void fn_009a5a1e(X86 *RECOMP_CTX c) {
    {   /* 009a5a1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5a1f RET */
}
__attribute__((noinline)) void fn_009a5a20(X86 *RECOMP_CTX c) {
    {   /* 009a5a20 PUSH 0xc1200000 */
        uint32_t v_ = 0xc1200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5a25 PUSH 0xa12c74 */
        uint32_t v_ = 0xa12c74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc744u;  /* 009a5a2a MOV ECX,0xadc744 */
    {   /* 009a5a2f CALL 0x52fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a34u);
        recomp_call(c, 0x52fc30u);
    }
    c->eip = 0x9a5a2fu; recomp_jump(c, 0x9a5a34u); return;
}
__attribute__((noinline)) void fn_009a5a34(X86 *RECOMP_CTX c) {
    {   /* 009a5a34 PUSH 0x9e1260 */
        uint32_t v_ = 0x9e1260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5a39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5a39u; recomp_jump(c, 0x9a5a3eu); return;
}
__attribute__((noinline)) void fn_009a5a3e(X86 *RECOMP_CTX c) {
    {   /* 009a5a3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5a3f RET */
}
__attribute__((noinline)) void fn_009a5a40(X86 *RECOMP_CTX c) {
    {   /* 009a5a40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a5a40u; recomp_jump(c, 0x9a5a45u); return;
}
__attribute__((noinline)) void fn_009a5a45(X86 *RECOMP_CTX c) {
    wr32(0xadc76cu, (uint32_t)(c->r[0]));  /* 009a5a45 MOV dword ptr [0xadc76c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5a4a RET */
}
__attribute__((noinline)) void fn_009a5a50(X86 *RECOMP_CTX c) {
    {   /* 009a5a50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a5a50u; recomp_jump(c, 0x9a5a55u); return;
}
__attribute__((noinline)) void fn_009a5a55(X86 *RECOMP_CTX c) {
    wr32(0xadc750u, (uint32_t)(c->r[0]));  /* 009a5a55 MOV dword ptr [0xadc750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5a5a RET */
}
__attribute__((noinline)) void fn_009a5a60(X86 *RECOMP_CTX c) {
    {   /* 009a5a60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a5a60u; recomp_jump(c, 0x9a5a65u); return;
}
__attribute__((noinline)) void fn_009a5a65(X86 *RECOMP_CTX c) {
    wr32(0xadc768u, (uint32_t)(c->r[0]));  /* 009a5a65 MOV dword ptr [0xadc768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5a6a RET */
}
__attribute__((noinline)) void fn_009a5a70(X86 *RECOMP_CTX c) {
    {   /* 009a5a70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a5a70u; recomp_jump(c, 0x9a5a75u); return;
}
__attribute__((noinline)) void fn_009a5a75(X86 *RECOMP_CTX c) {
    wr32(0xadc790u, (uint32_t)(c->r[0]));  /* 009a5a75 MOV dword ptr [0xadc790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5a7a RET */
}
__attribute__((noinline)) void fn_009a5a80(X86 *RECOMP_CTX c) {
    {   /* 009a5a80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a5a80u; recomp_jump(c, 0x9a5a85u); return;
}
__attribute__((noinline)) void fn_009a5a85(X86 *RECOMP_CTX c) {
    wr32(0xadc774u, (uint32_t)(c->r[0]));  /* 009a5a85 MOV dword ptr [0xadc774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5a8a RET */
}
__attribute__((noinline)) void fn_009a5a90(X86 *RECOMP_CTX c) {
    {   /* 009a5a90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5a95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a5a90u; recomp_jump(c, 0x9a5a95u); return;
}
__attribute__((noinline)) void fn_009a5a95(X86 *RECOMP_CTX c) {
    wr32(0xadc74cu, (uint32_t)(c->r[0]));  /* 009a5a95 MOV dword ptr [0xadc74c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5a9a RET */
}
__attribute__((noinline)) void fn_009a5aa0(X86 *RECOMP_CTX c) {
    {   /* 009a5aa0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5aa5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a5aa0u; recomp_jump(c, 0x9a5aa5u); return;
}
__attribute__((noinline)) void fn_009a5aa5(X86 *RECOMP_CTX c) {
    wr32(0xadc79cu, (uint32_t)(c->r[0]));  /* 009a5aa5 MOV dword ptr [0xadc79c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5aaa RET */
}
__attribute__((noinline)) void fn_009a5ab0(X86 *RECOMP_CTX c) {
    {   /* 009a5ab0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ab5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a5ab0u; recomp_jump(c, 0x9a5ab5u); return;
}
__attribute__((noinline)) void fn_009a5ab5(X86 *RECOMP_CTX c) {
    wr32(0xadc758u, (uint32_t)(c->r[0]));  /* 009a5ab5 MOV dword ptr [0xadc758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5aba RET */
}
__attribute__((noinline)) void fn_009a5ac0(X86 *RECOMP_CTX c) {
    {   /* 009a5ac0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ac5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a5ac0u; recomp_jump(c, 0x9a5ac5u); return;
}
__attribute__((noinline)) void fn_009a5ac5(X86 *RECOMP_CTX c) {
    wr32(0xadc760u, (uint32_t)(c->r[0]));  /* 009a5ac5 MOV dword ptr [0xadc760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5aca RET */
}
__attribute__((noinline)) void fn_009a5ad0(X86 *RECOMP_CTX c) {
    {   /* 009a5ad0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ad5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a5ad0u; recomp_jump(c, 0x9a5ad5u); return;
}
__attribute__((noinline)) void fn_009a5ad5(X86 *RECOMP_CTX c) {
    wr32(0xadc7a0u, (uint32_t)(c->r[0]));  /* 009a5ad5 MOV dword ptr [0xadc7a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5ada RET */
}
__attribute__((noinline)) void fn_009a5ae0(X86 *RECOMP_CTX c) {
    {   /* 009a5ae0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ae5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a5ae0u; recomp_jump(c, 0x9a5ae5u); return;
}
__attribute__((noinline)) void fn_009a5ae5(X86 *RECOMP_CTX c) {
    wr32(0xadc788u, (uint32_t)(c->r[0]));  /* 009a5ae5 MOV dword ptr [0xadc788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5aea RET */
}
__attribute__((noinline)) void fn_009a5af0(X86 *RECOMP_CTX c) {
    {   /* 009a5af0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5af5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a5af0u; recomp_jump(c, 0x9a5af5u); return;
}
__attribute__((noinline)) void fn_009a5af5(X86 *RECOMP_CTX c) {
    wr32(0xadc75cu, (uint32_t)(c->r[0]));  /* 009a5af5 MOV dword ptr [0xadc75c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5afa RET */
}
__attribute__((noinline)) void fn_009a5b00(X86 *RECOMP_CTX c) {
    {   /* 009a5b00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a5b00u; recomp_jump(c, 0x9a5b05u); return;
}
__attribute__((noinline)) void fn_009a5b05(X86 *RECOMP_CTX c) {
    wr32(0xadc798u, (uint32_t)(c->r[0]));  /* 009a5b05 MOV dword ptr [0xadc798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b0a RET */
}
__attribute__((noinline)) void fn_009a5b10(X86 *RECOMP_CTX c) {
    {   /* 009a5b10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a5b10u; recomp_jump(c, 0x9a5b15u); return;
}
__attribute__((noinline)) void fn_009a5b15(X86 *RECOMP_CTX c) {
    wr32(0xadc754u, (uint32_t)(c->r[0]));  /* 009a5b15 MOV dword ptr [0xadc754],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b1a RET */
}
__attribute__((noinline)) void fn_009a5b20(X86 *RECOMP_CTX c) {
    {   /* 009a5b20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a5b20u; recomp_jump(c, 0x9a5b25u); return;
}
__attribute__((noinline)) void fn_009a5b25(X86 *RECOMP_CTX c) {
    wr32(0xadc770u, (uint32_t)(c->r[0]));  /* 009a5b25 MOV dword ptr [0xadc770],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b2a RET */
}
__attribute__((noinline)) void fn_009a5b30(X86 *RECOMP_CTX c) {
    {   /* 009a5b30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a5b30u; recomp_jump(c, 0x9a5b35u); return;
}
__attribute__((noinline)) void fn_009a5b35(X86 *RECOMP_CTX c) {
    wr32(0xadc780u, (uint32_t)(c->r[0]));  /* 009a5b35 MOV dword ptr [0xadc780],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b3a RET */
}
__attribute__((noinline)) void fn_009a5b40(X86 *RECOMP_CTX c) {
    {   /* 009a5b40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a5b40u; recomp_jump(c, 0x9a5b45u); return;
}
__attribute__((noinline)) void fn_009a5b45(X86 *RECOMP_CTX c) {
    wr32(0xadc77cu, (uint32_t)(c->r[0]));  /* 009a5b45 MOV dword ptr [0xadc77c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b4a RET */
}
__attribute__((noinline)) void fn_009a5b50(X86 *RECOMP_CTX c) {
    {   /* 009a5b50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a5b50u; recomp_jump(c, 0x9a5b55u); return;
}
__attribute__((noinline)) void fn_009a5b55(X86 *RECOMP_CTX c) {
    wr32(0xadc784u, (uint32_t)(c->r[0]));  /* 009a5b55 MOV dword ptr [0xadc784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b5a RET */
}
__attribute__((noinline)) void fn_009a5b60(X86 *RECOMP_CTX c) {
    {   /* 009a5b60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a5b60u; recomp_jump(c, 0x9a5b65u); return;
}
__attribute__((noinline)) void fn_009a5b65(X86 *RECOMP_CTX c) {
    wr32(0xadc778u, (uint32_t)(c->r[0]));  /* 009a5b65 MOV dword ptr [0xadc778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b6a RET */
}
__attribute__((noinline)) void fn_009a5b70(X86 *RECOMP_CTX c) {
    {   /* 009a5b70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a5b70u; recomp_jump(c, 0x9a5b75u); return;
}
__attribute__((noinline)) void fn_009a5b75(X86 *RECOMP_CTX c) {
    wr32(0xadc764u, (uint32_t)(c->r[0]));  /* 009a5b75 MOV dword ptr [0xadc764],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b7a RET */
}
__attribute__((noinline)) void fn_009a5b80(X86 *RECOMP_CTX c) {
    {   /* 009a5b80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5b85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a5b80u; recomp_jump(c, 0x9a5b85u); return;
}
__attribute__((noinline)) void fn_009a5b85(X86 *RECOMP_CTX c) {
    wr32(0xadc78cu, (uint32_t)(c->r[0]));  /* 009a5b85 MOV dword ptr [0xadc78c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5b8a RET */
}
__attribute__((noinline)) void fn_009a5b90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc794u;  /* 009a5b90 MOV ECX,0xadc794 */
    c->eip = 0x9a5b95u; recomp_jump(c, 0x6f0c20u); return;  /* 009a5b95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a5ba0(X86 *RECOMP_CTX c) {
    {   /* 009a5ba0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ba5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a5ba0u; recomp_jump(c, 0x9a5ba5u); return;
}
__attribute__((noinline)) void fn_009a5ba5(X86 *RECOMP_CTX c) {
    wr32(0xadc7c4u, (uint32_t)(c->r[0]));  /* 009a5ba5 MOV dword ptr [0xadc7c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5baa RET */
}
__attribute__((noinline)) void fn_009a5bb0(X86 *RECOMP_CTX c) {
    {   /* 009a5bb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5bb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a5bb0u; recomp_jump(c, 0x9a5bb5u); return;
}
__attribute__((noinline)) void fn_009a5bb5(X86 *RECOMP_CTX c) {
    wr32(0xadc7a8u, (uint32_t)(c->r[0]));  /* 009a5bb5 MOV dword ptr [0xadc7a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5bba RET */
}
__attribute__((noinline)) void fn_009a5bc0(X86 *RECOMP_CTX c) {
    {   /* 009a5bc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5bc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a5bc0u; recomp_jump(c, 0x9a5bc5u); return;
}
__attribute__((noinline)) void fn_009a5bc5(X86 *RECOMP_CTX c) {
    wr32(0xadc7c0u, (uint32_t)(c->r[0]));  /* 009a5bc5 MOV dword ptr [0xadc7c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5bca RET */
}
__attribute__((noinline)) void fn_009a5bd0(X86 *RECOMP_CTX c) {
    {   /* 009a5bd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5bd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a5bd0u; recomp_jump(c, 0x9a5bd5u); return;
}
__attribute__((noinline)) void fn_009a5bd5(X86 *RECOMP_CTX c) {
    wr32(0xadc7e8u, (uint32_t)(c->r[0]));  /* 009a5bd5 MOV dword ptr [0xadc7e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5bda RET */
}
__attribute__((noinline)) void fn_009a5be0(X86 *RECOMP_CTX c) {
    {   /* 009a5be0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5be5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a5be0u; recomp_jump(c, 0x9a5be5u); return;
}
__attribute__((noinline)) void fn_009a5be5(X86 *RECOMP_CTX c) {
    wr32(0xadc7ccu, (uint32_t)(c->r[0]));  /* 009a5be5 MOV dword ptr [0xadc7cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5bea RET */
}
__attribute__((noinline)) void fn_009a5bf0(X86 *RECOMP_CTX c) {
    {   /* 009a5bf0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5bf5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a5bf0u; recomp_jump(c, 0x9a5bf5u); return;
}
__attribute__((noinline)) void fn_009a5bf5(X86 *RECOMP_CTX c) {
    wr32(0xadc7a4u, (uint32_t)(c->r[0]));  /* 009a5bf5 MOV dword ptr [0xadc7a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5bfa RET */
}
__attribute__((noinline)) void fn_009a5c00(X86 *RECOMP_CTX c) {
    {   /* 009a5c00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a5c00u; recomp_jump(c, 0x9a5c05u); return;
}
__attribute__((noinline)) void fn_009a5c05(X86 *RECOMP_CTX c) {
    wr32(0xadc7f4u, (uint32_t)(c->r[0]));  /* 009a5c05 MOV dword ptr [0xadc7f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c0a RET */
}
__attribute__((noinline)) void fn_009a5c10(X86 *RECOMP_CTX c) {
    {   /* 009a5c10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a5c10u; recomp_jump(c, 0x9a5c15u); return;
}
__attribute__((noinline)) void fn_009a5c15(X86 *RECOMP_CTX c) {
    wr32(0xadc7b0u, (uint32_t)(c->r[0]));  /* 009a5c15 MOV dword ptr [0xadc7b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c1a RET */
}
__attribute__((noinline)) void fn_009a5c20(X86 *RECOMP_CTX c) {
    {   /* 009a5c20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a5c20u; recomp_jump(c, 0x9a5c25u); return;
}
__attribute__((noinline)) void fn_009a5c25(X86 *RECOMP_CTX c) {
    wr32(0xadc7b8u, (uint32_t)(c->r[0]));  /* 009a5c25 MOV dword ptr [0xadc7b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c2a RET */
}
__attribute__((noinline)) void fn_009a5c30(X86 *RECOMP_CTX c) {
    {   /* 009a5c30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a5c30u; recomp_jump(c, 0x9a5c35u); return;
}
__attribute__((noinline)) void fn_009a5c35(X86 *RECOMP_CTX c) {
    wr32(0xadc800u, (uint32_t)(c->r[0]));  /* 009a5c35 MOV dword ptr [0xadc800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c3a RET */
}
__attribute__((noinline)) void fn_009a5c40(X86 *RECOMP_CTX c) {
    {   /* 009a5c40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a5c40u; recomp_jump(c, 0x9a5c45u); return;
}
__attribute__((noinline)) void fn_009a5c45(X86 *RECOMP_CTX c) {
    wr32(0xadc7e0u, (uint32_t)(c->r[0]));  /* 009a5c45 MOV dword ptr [0xadc7e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c4a RET */
}
__attribute__((noinline)) void fn_009a5c50(X86 *RECOMP_CTX c) {
    {   /* 009a5c50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a5c50u; recomp_jump(c, 0x9a5c55u); return;
}
__attribute__((noinline)) void fn_009a5c55(X86 *RECOMP_CTX c) {
    wr32(0xadc7b4u, (uint32_t)(c->r[0]));  /* 009a5c55 MOV dword ptr [0xadc7b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c5a RET */
}
__attribute__((noinline)) void fn_009a5c60(X86 *RECOMP_CTX c) {
    {   /* 009a5c60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a5c60u; recomp_jump(c, 0x9a5c65u); return;
}
__attribute__((noinline)) void fn_009a5c65(X86 *RECOMP_CTX c) {
    wr32(0xadc7f0u, (uint32_t)(c->r[0]));  /* 009a5c65 MOV dword ptr [0xadc7f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c6a RET */
}
__attribute__((noinline)) void fn_009a5c70(X86 *RECOMP_CTX c) {
    {   /* 009a5c70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a5c70u; recomp_jump(c, 0x9a5c75u); return;
}
__attribute__((noinline)) void fn_009a5c75(X86 *RECOMP_CTX c) {
    wr32(0xadc7acu, (uint32_t)(c->r[0]));  /* 009a5c75 MOV dword ptr [0xadc7ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c7a RET */
}
__attribute__((noinline)) void fn_009a5c80(X86 *RECOMP_CTX c) {
    {   /* 009a5c80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a5c80u; recomp_jump(c, 0x9a5c85u); return;
}
__attribute__((noinline)) void fn_009a5c85(X86 *RECOMP_CTX c) {
    wr32(0xadc7c8u, (uint32_t)(c->r[0]));  /* 009a5c85 MOV dword ptr [0xadc7c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c8a RET */
}
__attribute__((noinline)) void fn_009a5c90(X86 *RECOMP_CTX c) {
    {   /* 009a5c90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5c95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a5c90u; recomp_jump(c, 0x9a5c95u); return;
}
__attribute__((noinline)) void fn_009a5c95(X86 *RECOMP_CTX c) {
    wr32(0xadc7d8u, (uint32_t)(c->r[0]));  /* 009a5c95 MOV dword ptr [0xadc7d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5c9a RET */
}
__attribute__((noinline)) void fn_009a5ca0(X86 *RECOMP_CTX c) {
    {   /* 009a5ca0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ca5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a5ca0u; recomp_jump(c, 0x9a5ca5u); return;
}
__attribute__((noinline)) void fn_009a5ca5(X86 *RECOMP_CTX c) {
    wr32(0xadc7d4u, (uint32_t)(c->r[0]));  /* 009a5ca5 MOV dword ptr [0xadc7d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5caa RET */
}
__attribute__((noinline)) void fn_009a5cb0(X86 *RECOMP_CTX c) {
    {   /* 009a5cb0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5cb5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a5cb0u; recomp_jump(c, 0x9a5cb5u); return;
}
__attribute__((noinline)) void fn_009a5cb5(X86 *RECOMP_CTX c) {
    wr32(0xadc7dcu, (uint32_t)(c->r[0]));  /* 009a5cb5 MOV dword ptr [0xadc7dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5cba RET */
}
__attribute__((noinline)) void fn_009a5cc0(X86 *RECOMP_CTX c) {
    {   /* 009a5cc0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5cc5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a5cc0u; recomp_jump(c, 0x9a5cc5u); return;
}
__attribute__((noinline)) void fn_009a5cc5(X86 *RECOMP_CTX c) {
    wr32(0xadc7d0u, (uint32_t)(c->r[0]));  /* 009a5cc5 MOV dword ptr [0xadc7d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5cca RET */
}
__attribute__((noinline)) void fn_009a5cd0(X86 *RECOMP_CTX c) {
    {   /* 009a5cd0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5cd5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a5cd0u; recomp_jump(c, 0x9a5cd5u); return;
}
__attribute__((noinline)) void fn_009a5cd5(X86 *RECOMP_CTX c) {
    wr32(0xadc7bcu, (uint32_t)(c->r[0]));  /* 009a5cd5 MOV dword ptr [0xadc7bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5cda RET */
}
__attribute__((noinline)) void fn_009a5ce0(X86 *RECOMP_CTX c) {
    {   /* 009a5ce0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ce5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a5ce0u; recomp_jump(c, 0x9a5ce5u); return;
}
__attribute__((noinline)) void fn_009a5ce5(X86 *RECOMP_CTX c) {
    wr32(0xadc7e4u, (uint32_t)(c->r[0]));  /* 009a5ce5 MOV dword ptr [0xadc7e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5cea RET */
}
__attribute__((noinline)) void fn_009a5cf0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc7ecu;  /* 009a5cf0 MOV ECX,0xadc7ec */
    c->eip = 0x9a5cf5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a5cf5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a5d00(X86 *RECOMP_CTX c) {
    {   /* 009a5d00 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5d05 PUSH 0xa12df0 */
        uint32_t v_ = 0xa12df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc7f8u;  /* 009a5d0a MOV ECX,0xadc7f8 */
    {   /* 009a5d0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a5d0fu; recomp_jump(c, 0x9a5d14u); return;
}
__attribute__((noinline)) void fn_009a5d14(X86 *RECOMP_CTX c) {
    {   /* 009a5d14 PUSH 0x9e1280 */
        uint32_t v_ = 0x9e1280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a5d19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a5d19u; recomp_jump(c, 0x9a5d1eu); return;
}
__attribute__((noinline)) void fn_009a5d1e(X86 *RECOMP_CTX c) {
    {   /* 009a5d1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d1f RET */
}
__attribute__((noinline)) void fn_009a5d20(X86 *RECOMP_CTX c) {
    {   /* 009a5d20 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d25u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a5d20u; recomp_jump(c, 0x9a5d25u); return;
}
__attribute__((noinline)) void fn_009a5d25(X86 *RECOMP_CTX c) {
    wr32(0xadc828u, (uint32_t)(c->r[0]));  /* 009a5d25 MOV dword ptr [0xadc828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d2a RET */
}
__attribute__((noinline)) void fn_009a5d30(X86 *RECOMP_CTX c) {
    {   /* 009a5d30 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d35u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a5d30u; recomp_jump(c, 0x9a5d35u); return;
}
__attribute__((noinline)) void fn_009a5d35(X86 *RECOMP_CTX c) {
    wr32(0xadc80cu, (uint32_t)(c->r[0]));  /* 009a5d35 MOV dword ptr [0xadc80c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d3a RET */
}
__attribute__((noinline)) void fn_009a5d40(X86 *RECOMP_CTX c) {
    {   /* 009a5d40 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d45u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a5d40u; recomp_jump(c, 0x9a5d45u); return;
}
__attribute__((noinline)) void fn_009a5d45(X86 *RECOMP_CTX c) {
    wr32(0xadc824u, (uint32_t)(c->r[0]));  /* 009a5d45 MOV dword ptr [0xadc824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d4a RET */
}
__attribute__((noinline)) void fn_009a5d50(X86 *RECOMP_CTX c) {
    {   /* 009a5d50 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d55u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a5d50u; recomp_jump(c, 0x9a5d55u); return;
}
__attribute__((noinline)) void fn_009a5d55(X86 *RECOMP_CTX c) {
    wr32(0xadc84cu, (uint32_t)(c->r[0]));  /* 009a5d55 MOV dword ptr [0xadc84c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d5a RET */
}
__attribute__((noinline)) void fn_009a5d60(X86 *RECOMP_CTX c) {
    {   /* 009a5d60 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d65u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a5d60u; recomp_jump(c, 0x9a5d65u); return;
}
__attribute__((noinline)) void fn_009a5d65(X86 *RECOMP_CTX c) {
    wr32(0xadc830u, (uint32_t)(c->r[0]));  /* 009a5d65 MOV dword ptr [0xadc830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d6a RET */
}
__attribute__((noinline)) void fn_009a5d70(X86 *RECOMP_CTX c) {
    {   /* 009a5d70 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d75u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a5d70u; recomp_jump(c, 0x9a5d75u); return;
}
__attribute__((noinline)) void fn_009a5d75(X86 *RECOMP_CTX c) {
    wr32(0xadc808u, (uint32_t)(c->r[0]));  /* 009a5d75 MOV dword ptr [0xadc808],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d7a RET */
}
__attribute__((noinline)) void fn_009a5d80(X86 *RECOMP_CTX c) {
    {   /* 009a5d80 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d85u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a5d80u; recomp_jump(c, 0x9a5d85u); return;
}
__attribute__((noinline)) void fn_009a5d85(X86 *RECOMP_CTX c) {
    wr32(0xadc858u, (uint32_t)(c->r[0]));  /* 009a5d85 MOV dword ptr [0xadc858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d8a RET */
}
__attribute__((noinline)) void fn_009a5d90(X86 *RECOMP_CTX c) {
    {   /* 009a5d90 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5d95u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a5d90u; recomp_jump(c, 0x9a5d95u); return;
}
__attribute__((noinline)) void fn_009a5d95(X86 *RECOMP_CTX c) {
    wr32(0xadc814u, (uint32_t)(c->r[0]));  /* 009a5d95 MOV dword ptr [0xadc814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5d9a RET */
}
__attribute__((noinline)) void fn_009a5da0(X86 *RECOMP_CTX c) {
    {   /* 009a5da0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5da5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a5da0u; recomp_jump(c, 0x9a5da5u); return;
}
__attribute__((noinline)) void fn_009a5da5(X86 *RECOMP_CTX c) {
    wr32(0xadc81cu, (uint32_t)(c->r[0]));  /* 009a5da5 MOV dword ptr [0xadc81c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5daa RET */
}
__attribute__((noinline)) void fn_009a5db0(X86 *RECOMP_CTX c) {
    {   /* 009a5db0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5db5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a5db0u; recomp_jump(c, 0x9a5db5u); return;
}
__attribute__((noinline)) void fn_009a5db5(X86 *RECOMP_CTX c) {
    wr32(0xadc85cu, (uint32_t)(c->r[0]));  /* 009a5db5 MOV dword ptr [0xadc85c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5dba RET */
}
__attribute__((noinline)) void fn_009a5dc0(X86 *RECOMP_CTX c) {
    {   /* 009a5dc0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5dc5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a5dc0u; recomp_jump(c, 0x9a5dc5u); return;
}
__attribute__((noinline)) void fn_009a5dc5(X86 *RECOMP_CTX c) {
    wr32(0xadc844u, (uint32_t)(c->r[0]));  /* 009a5dc5 MOV dword ptr [0xadc844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5dca RET */
}
__attribute__((noinline)) void fn_009a5dd0(X86 *RECOMP_CTX c) {
    {   /* 009a5dd0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5dd5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a5dd0u; recomp_jump(c, 0x9a5dd5u); return;
}
__attribute__((noinline)) void fn_009a5dd5(X86 *RECOMP_CTX c) {
    wr32(0xadc818u, (uint32_t)(c->r[0]));  /* 009a5dd5 MOV dword ptr [0xadc818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5dda RET */
}
__attribute__((noinline)) void fn_009a5de0(X86 *RECOMP_CTX c) {
    {   /* 009a5de0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5de5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a5de0u; recomp_jump(c, 0x9a5de5u); return;
}
__attribute__((noinline)) void fn_009a5de5(X86 *RECOMP_CTX c) {
    wr32(0xadc854u, (uint32_t)(c->r[0]));  /* 009a5de5 MOV dword ptr [0xadc854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5dea RET */
}
__attribute__((noinline)) void fn_009a5df0(X86 *RECOMP_CTX c) {
    {   /* 009a5df0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5df5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a5df0u; recomp_jump(c, 0x9a5df5u); return;
}
__attribute__((noinline)) void fn_009a5df5(X86 *RECOMP_CTX c) {
    wr32(0xadc810u, (uint32_t)(c->r[0]));  /* 009a5df5 MOV dword ptr [0xadc810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5dfa RET */
}
__attribute__((noinline)) void fn_009a5e00(X86 *RECOMP_CTX c) {
    {   /* 009a5e00 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e05u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a5e00u; recomp_jump(c, 0x9a5e05u); return;
}
__attribute__((noinline)) void fn_009a5e05(X86 *RECOMP_CTX c) {
    wr32(0xadc82cu, (uint32_t)(c->r[0]));  /* 009a5e05 MOV dword ptr [0xadc82c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e0a RET */
}
__attribute__((noinline)) void fn_009a5e10(X86 *RECOMP_CTX c) {
    {   /* 009a5e10 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e15u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a5e10u; recomp_jump(c, 0x9a5e15u); return;
}
__attribute__((noinline)) void fn_009a5e15(X86 *RECOMP_CTX c) {
    wr32(0xadc83cu, (uint32_t)(c->r[0]));  /* 009a5e15 MOV dword ptr [0xadc83c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e1a RET */
}
__attribute__((noinline)) void fn_009a5e20(X86 *RECOMP_CTX c) {
    {   /* 009a5e20 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e25u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a5e20u; recomp_jump(c, 0x9a5e25u); return;
}
__attribute__((noinline)) void fn_009a5e25(X86 *RECOMP_CTX c) {
    wr32(0xadc838u, (uint32_t)(c->r[0]));  /* 009a5e25 MOV dword ptr [0xadc838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e2a RET */
}
__attribute__((noinline)) void fn_009a5e30(X86 *RECOMP_CTX c) {
    {   /* 009a5e30 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e35u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a5e30u; recomp_jump(c, 0x9a5e35u); return;
}
__attribute__((noinline)) void fn_009a5e35(X86 *RECOMP_CTX c) {
    wr32(0xadc840u, (uint32_t)(c->r[0]));  /* 009a5e35 MOV dword ptr [0xadc840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e3a RET */
}
__attribute__((noinline)) void fn_009a5e40(X86 *RECOMP_CTX c) {
    {   /* 009a5e40 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e45u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a5e40u; recomp_jump(c, 0x9a5e45u); return;
}
__attribute__((noinline)) void fn_009a5e45(X86 *RECOMP_CTX c) {
    wr32(0xadc834u, (uint32_t)(c->r[0]));  /* 009a5e45 MOV dword ptr [0xadc834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e4a RET */
}
__attribute__((noinline)) void fn_009a5e50(X86 *RECOMP_CTX c) {
    {   /* 009a5e50 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e55u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a5e50u; recomp_jump(c, 0x9a5e55u); return;
}
__attribute__((noinline)) void fn_009a5e55(X86 *RECOMP_CTX c) {
    wr32(0xadc820u, (uint32_t)(c->r[0]));  /* 009a5e55 MOV dword ptr [0xadc820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e5a RET */
}
__attribute__((noinline)) void fn_009a5e60(X86 *RECOMP_CTX c) {
    {   /* 009a5e60 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e65u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a5e60u; recomp_jump(c, 0x9a5e65u); return;
}
__attribute__((noinline)) void fn_009a5e65(X86 *RECOMP_CTX c) {
    wr32(0xadc848u, (uint32_t)(c->r[0]));  /* 009a5e65 MOV dword ptr [0xadc848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e6a RET */
}
__attribute__((noinline)) void fn_009a5e70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc850u;  /* 009a5e70 MOV ECX,0xadc850 */
    c->eip = 0x9a5e75u; recomp_jump(c, 0x6f0c20u); return;  /* 009a5e75 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a5e80(X86 *RECOMP_CTX c) {
    {   /* 009a5e80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a5e80u; recomp_jump(c, 0x9a5e85u); return;
}
__attribute__((noinline)) void fn_009a5e85(X86 *RECOMP_CTX c) {
    wr32(0xadc880u, (uint32_t)(c->r[0]));  /* 009a5e85 MOV dword ptr [0xadc880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e8a RET */
}
__attribute__((noinline)) void fn_009a5e90(X86 *RECOMP_CTX c) {
    {   /* 009a5e90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5e95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a5e90u; recomp_jump(c, 0x9a5e95u); return;
}
__attribute__((noinline)) void fn_009a5e95(X86 *RECOMP_CTX c) {
    wr32(0xadc860u, (uint32_t)(c->r[0]));  /* 009a5e95 MOV dword ptr [0xadc860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5e9a RET */
}
__attribute__((noinline)) void fn_009a5ea0(X86 *RECOMP_CTX c) {
    {   /* 009a5ea0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ea5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a5ea0u; recomp_jump(c, 0x9a5ea5u); return;
}
__attribute__((noinline)) void fn_009a5ea5(X86 *RECOMP_CTX c) {
    wr32(0xadc864u, (uint32_t)(c->r[0]));  /* 009a5ea5 MOV dword ptr [0xadc864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5eaa RET */
}
__attribute__((noinline)) void fn_009a5eb0(X86 *RECOMP_CTX c) {
    {   /* 009a5eb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5eb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a5eb0u; recomp_jump(c, 0x9a5eb5u); return;
}
__attribute__((noinline)) void fn_009a5eb5(X86 *RECOMP_CTX c) {
    wr32(0xadc87cu, (uint32_t)(c->r[0]));  /* 009a5eb5 MOV dword ptr [0xadc87c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5eba RET */
}
__attribute__((noinline)) void fn_009a5ec0(X86 *RECOMP_CTX c) {
    {   /* 009a5ec0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ec5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a5ec0u; recomp_jump(c, 0x9a5ec5u); return;
}
__attribute__((noinline)) void fn_009a5ec5(X86 *RECOMP_CTX c) {
    wr32(0xadc8a4u, (uint32_t)(c->r[0]));  /* 009a5ec5 MOV dword ptr [0xadc8a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5eca RET */
}
__attribute__((noinline)) void fn_009a5ed0(X86 *RECOMP_CTX c) {
    {   /* 009a5ed0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ed5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a5ed0u; recomp_jump(c, 0x9a5ed5u); return;
}
__attribute__((noinline)) void fn_009a5ed5(X86 *RECOMP_CTX c) {
    wr32(0xadc884u, (uint32_t)(c->r[0]));  /* 009a5ed5 MOV dword ptr [0xadc884],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5eda RET */
}
__attribute__((noinline)) void fn_009a5ee0(X86 *RECOMP_CTX c) {
    {   /* 009a5ee0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ee5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a5ee0u; recomp_jump(c, 0x9a5ee5u); return;
}
__attribute__((noinline)) void fn_009a5ee5(X86 *RECOMP_CTX c) {
    wr32(0xadc8b0u, (uint32_t)(c->r[0]));  /* 009a5ee5 MOV dword ptr [0xadc8b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5eea RET */
}
__attribute__((noinline)) void fn_009a5ef0(X86 *RECOMP_CTX c) {
    {   /* 009a5ef0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ef5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a5ef0u; recomp_jump(c, 0x9a5ef5u); return;
}
__attribute__((noinline)) void fn_009a5ef5(X86 *RECOMP_CTX c) {
    wr32(0xadc86cu, (uint32_t)(c->r[0]));  /* 009a5ef5 MOV dword ptr [0xadc86c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5efa RET */
}
__attribute__((noinline)) void fn_009a5f00(X86 *RECOMP_CTX c) {
    {   /* 009a5f00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a5f00u; recomp_jump(c, 0x9a5f05u); return;
}
__attribute__((noinline)) void fn_009a5f05(X86 *RECOMP_CTX c) {
    wr32(0xadc874u, (uint32_t)(c->r[0]));  /* 009a5f05 MOV dword ptr [0xadc874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f0a RET */
}
__attribute__((noinline)) void fn_009a5f10(X86 *RECOMP_CTX c) {
    {   /* 009a5f10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a5f10u; recomp_jump(c, 0x9a5f15u); return;
}
__attribute__((noinline)) void fn_009a5f15(X86 *RECOMP_CTX c) {
    wr32(0xadc8b4u, (uint32_t)(c->r[0]));  /* 009a5f15 MOV dword ptr [0xadc8b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f1a RET */
}
__attribute__((noinline)) void fn_009a5f20(X86 *RECOMP_CTX c) {
    {   /* 009a5f20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a5f20u; recomp_jump(c, 0x9a5f25u); return;
}
__attribute__((noinline)) void fn_009a5f25(X86 *RECOMP_CTX c) {
    wr32(0xadc89cu, (uint32_t)(c->r[0]));  /* 009a5f25 MOV dword ptr [0xadc89c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f2a RET */
}
__attribute__((noinline)) void fn_009a5f30(X86 *RECOMP_CTX c) {
    {   /* 009a5f30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a5f30u; recomp_jump(c, 0x9a5f35u); return;
}
__attribute__((noinline)) void fn_009a5f35(X86 *RECOMP_CTX c) {
    wr32(0xadc870u, (uint32_t)(c->r[0]));  /* 009a5f35 MOV dword ptr [0xadc870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f3a RET */
}
__attribute__((noinline)) void fn_009a5f40(X86 *RECOMP_CTX c) {
    {   /* 009a5f40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a5f40u; recomp_jump(c, 0x9a5f45u); return;
}
__attribute__((noinline)) void fn_009a5f45(X86 *RECOMP_CTX c) {
    wr32(0xadc8acu, (uint32_t)(c->r[0]));  /* 009a5f45 MOV dword ptr [0xadc8ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f4a RET */
}
__attribute__((noinline)) void fn_009a5f50(X86 *RECOMP_CTX c) {
    {   /* 009a5f50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a5f50u; recomp_jump(c, 0x9a5f55u); return;
}
__attribute__((noinline)) void fn_009a5f55(X86 *RECOMP_CTX c) {
    wr32(0xadc868u, (uint32_t)(c->r[0]));  /* 009a5f55 MOV dword ptr [0xadc868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f5a RET */
}
__attribute__((noinline)) void fn_009a5f60(X86 *RECOMP_CTX c) {
    {   /* 009a5f60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a5f60u; recomp_jump(c, 0x9a5f65u); return;
}
__attribute__((noinline)) void fn_009a5f65(X86 *RECOMP_CTX c) {
    wr32(0xadc888u, (uint32_t)(c->r[0]));  /* 009a5f65 MOV dword ptr [0xadc888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f6a RET */
}
__attribute__((noinline)) void fn_009a5f70(X86 *RECOMP_CTX c) {
    {   /* 009a5f70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a5f70u; recomp_jump(c, 0x9a5f75u); return;
}
__attribute__((noinline)) void fn_009a5f75(X86 *RECOMP_CTX c) {
    wr32(0xadc894u, (uint32_t)(c->r[0]));  /* 009a5f75 MOV dword ptr [0xadc894],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f7a RET */
}
__attribute__((noinline)) void fn_009a5f80(X86 *RECOMP_CTX c) {
    {   /* 009a5f80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a5f80u; recomp_jump(c, 0x9a5f85u); return;
}
__attribute__((noinline)) void fn_009a5f85(X86 *RECOMP_CTX c) {
    wr32(0xadc890u, (uint32_t)(c->r[0]));  /* 009a5f85 MOV dword ptr [0xadc890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f8a RET */
}
__attribute__((noinline)) void fn_009a5f90(X86 *RECOMP_CTX c) {
    {   /* 009a5f90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5f95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a5f90u; recomp_jump(c, 0x9a5f95u); return;
}
__attribute__((noinline)) void fn_009a5f95(X86 *RECOMP_CTX c) {
    wr32(0xadc898u, (uint32_t)(c->r[0]));  /* 009a5f95 MOV dword ptr [0xadc898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5f9a RET */
}
__attribute__((noinline)) void fn_009a5fa0(X86 *RECOMP_CTX c) {
    {   /* 009a5fa0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5fa5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a5fa0u; recomp_jump(c, 0x9a5fa5u); return;
}
__attribute__((noinline)) void fn_009a5fa5(X86 *RECOMP_CTX c) {
    wr32(0xadc88cu, (uint32_t)(c->r[0]));  /* 009a5fa5 MOV dword ptr [0xadc88c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5faa RET */
}
__attribute__((noinline)) void fn_009a5fb0(X86 *RECOMP_CTX c) {
    {   /* 009a5fb0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5fb5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a5fb0u; recomp_jump(c, 0x9a5fb5u); return;
}
__attribute__((noinline)) void fn_009a5fb5(X86 *RECOMP_CTX c) {
    wr32(0xadc878u, (uint32_t)(c->r[0]));  /* 009a5fb5 MOV dword ptr [0xadc878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5fba RET */
}
__attribute__((noinline)) void fn_009a5fc0(X86 *RECOMP_CTX c) {
    {   /* 009a5fc0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5fc5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a5fc0u; recomp_jump(c, 0x9a5fc5u); return;
}
__attribute__((noinline)) void fn_009a5fc5(X86 *RECOMP_CTX c) {
    wr32(0xadc8a0u, (uint32_t)(c->r[0]));  /* 009a5fc5 MOV dword ptr [0xadc8a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5fca RET */
}
__attribute__((noinline)) void fn_009a5fd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc8a8u;  /* 009a5fd0 MOV ECX,0xadc8a8 */
    c->eip = 0x9a5fd5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a5fd5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a5fe0(X86 *RECOMP_CTX c) {
    {   /* 009a5fe0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5fe5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a5fe0u; recomp_jump(c, 0x9a5fe5u); return;
}
__attribute__((noinline)) void fn_009a5fe5(X86 *RECOMP_CTX c) {
    wr32(0xadc910u, (uint32_t)(c->r[0]));  /* 009a5fe5 MOV dword ptr [0xadc910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5fea RET */
}
__attribute__((noinline)) void fn_009a5ff0(X86 *RECOMP_CTX c) {
    {   /* 009a5ff0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a5ff5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a5ff0u; recomp_jump(c, 0x9a5ff5u); return;
}
__attribute__((noinline)) void fn_009a5ff5(X86 *RECOMP_CTX c) {
    wr32(0xadc8e4u, (uint32_t)(c->r[0]));  /* 009a5ff5 MOV dword ptr [0xadc8e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a5ffa RET */
}
__attribute__((noinline)) void fn_009a6000(X86 *RECOMP_CTX c) {
    {   /* 009a6000 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6005u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a6000u; recomp_jump(c, 0x9a6005u); return;
}
__attribute__((noinline)) void fn_009a6005(X86 *RECOMP_CTX c) {
    wr32(0xadc904u, (uint32_t)(c->r[0]));  /* 009a6005 MOV dword ptr [0xadc904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a600a RET */
}
__attribute__((noinline)) void fn_009a6010(X86 *RECOMP_CTX c) {
    {   /* 009a6010 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6015u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a6010u; recomp_jump(c, 0x9a6015u); return;
}
__attribute__((noinline)) void fn_009a6015(X86 *RECOMP_CTX c) {
    wr32(0xadc9a8u, (uint32_t)(c->r[0]));  /* 009a6015 MOV dword ptr [0xadc9a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a601a RET */
}
__attribute__((noinline)) void fn_009a6020(X86 *RECOMP_CTX c) {
    {   /* 009a6020 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6025u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a6020u; recomp_jump(c, 0x9a6025u); return;
}
__attribute__((noinline)) void fn_009a6025(X86 *RECOMP_CTX c) {
    wr32(0xadc950u, (uint32_t)(c->r[0]));  /* 009a6025 MOV dword ptr [0xadc950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a602a RET */
}
__attribute__((noinline)) void fn_009a6030(X86 *RECOMP_CTX c) {
    {   /* 009a6030 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6035u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a6030u; recomp_jump(c, 0x9a6035u); return;
}
__attribute__((noinline)) void fn_009a6035(X86 *RECOMP_CTX c) {
    wr32(0xadc8d8u, (uint32_t)(c->r[0]));  /* 009a6035 MOV dword ptr [0xadc8d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a603a RET */
}
__attribute__((noinline)) void fn_009a6040(X86 *RECOMP_CTX c) {
    {   /* 009a6040 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6045u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a6040u; recomp_jump(c, 0x9a6045u); return;
}
__attribute__((noinline)) void fn_009a6045(X86 *RECOMP_CTX c) {
    wr32(0xadc9bcu, (uint32_t)(c->r[0]));  /* 009a6045 MOV dword ptr [0xadc9bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a604a RET */
}
__attribute__((noinline)) void fn_009a6050(X86 *RECOMP_CTX c) {
    {   /* 009a6050 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6055u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a6050u; recomp_jump(c, 0x9a6055u); return;
}
__attribute__((noinline)) void fn_009a6055(X86 *RECOMP_CTX c) {
    wr32(0xadc8f4u, (uint32_t)(c->r[0]));  /* 009a6055 MOV dword ptr [0xadc8f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a605a RET */
}
__attribute__((noinline)) void fn_009a6060(X86 *RECOMP_CTX c) {
    {   /* 009a6060 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6065u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a6060u; recomp_jump(c, 0x9a6065u); return;
}
__attribute__((noinline)) void fn_009a6065(X86 *RECOMP_CTX c) {
    wr32(0xadc8fcu, (uint32_t)(c->r[0]));  /* 009a6065 MOV dword ptr [0xadc8fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a606a RET */
}
__attribute__((noinline)) void fn_009a6070(X86 *RECOMP_CTX c) {
    {   /* 009a6070 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6075u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a6070u; recomp_jump(c, 0x9a6075u); return;
}
__attribute__((noinline)) void fn_009a6075(X86 *RECOMP_CTX c) {
    wr32(0xadc9c8u, (uint32_t)(c->r[0]));  /* 009a6075 MOV dword ptr [0xadc9c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a607a RET */
}
__attribute__((noinline)) void fn_009a6080(X86 *RECOMP_CTX c) {
    {   /* 009a6080 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6085u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a6080u; recomp_jump(c, 0x9a6085u); return;
}
__attribute__((noinline)) void fn_009a6085(X86 *RECOMP_CTX c) {
    wr32(0xadc9a0u, (uint32_t)(c->r[0]));  /* 009a6085 MOV dword ptr [0xadc9a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a608a RET */
}
__attribute__((noinline)) void fn_009a6090(X86 *RECOMP_CTX c) {
    {   /* 009a6090 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6095u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a6090u; recomp_jump(c, 0x9a6095u); return;
}
__attribute__((noinline)) void fn_009a6095(X86 *RECOMP_CTX c) {
    wr32(0xadc8f8u, (uint32_t)(c->r[0]));  /* 009a6095 MOV dword ptr [0xadc8f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a609a RET */
}
__attribute__((noinline)) void fn_009a60a0(X86 *RECOMP_CTX c) {
    {   /* 009a60a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a60a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a60a0u; recomp_jump(c, 0x9a60a5u); return;
}
__attribute__((noinline)) void fn_009a60a5(X86 *RECOMP_CTX c) {
    wr32(0xadc9b8u, (uint32_t)(c->r[0]));  /* 009a60a5 MOV dword ptr [0xadc9b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a60aa RET */
}
__attribute__((noinline)) void fn_009a60b0(X86 *RECOMP_CTX c) {
    {   /* 009a60b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a60b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a60b0u; recomp_jump(c, 0x9a60b5u); return;
}
__attribute__((noinline)) void fn_009a60b5(X86 *RECOMP_CTX c) {
    wr32(0xadc8e8u, (uint32_t)(c->r[0]));  /* 009a60b5 MOV dword ptr [0xadc8e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a60ba RET */
}
__attribute__((noinline)) void fn_009a60c0(X86 *RECOMP_CTX c) {
    {   /* 009a60c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a60c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a60c0u; recomp_jump(c, 0x9a60c5u); return;
}
__attribute__((noinline)) void fn_009a60c5(X86 *RECOMP_CTX c) {
    wr32(0xadc91cu, (uint32_t)(c->r[0]));  /* 009a60c5 MOV dword ptr [0xadc91c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a60ca RET */
}
__attribute__((noinline)) void fn_009a60d0(X86 *RECOMP_CTX c) {
    {   /* 009a60d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a60d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a60d0u; recomp_jump(c, 0x9a60d5u); return;
}
__attribute__((noinline)) void fn_009a60d5(X86 *RECOMP_CTX c) {
    wr32(0xadc96cu, (uint32_t)(c->r[0]));  /* 009a60d5 MOV dword ptr [0xadc96c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a60da RET */
}
__attribute__((noinline)) void fn_009a60e0(X86 *RECOMP_CTX c) {
    {   /* 009a60e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a60e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a60e0u; recomp_jump(c, 0x9a60e5u); return;
}
__attribute__((noinline)) void fn_009a60e5(X86 *RECOMP_CTX c) {
    wr32(0xadc968u, (uint32_t)(c->r[0]));  /* 009a60e5 MOV dword ptr [0xadc968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a60ea RET */
}
__attribute__((noinline)) void fn_009a60f0(X86 *RECOMP_CTX c) {
    {   /* 009a60f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a60f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a60f0u; recomp_jump(c, 0x9a60f5u); return;
}
__attribute__((noinline)) void fn_009a60f5(X86 *RECOMP_CTX c) {
    wr32(0xadc99cu, (uint32_t)(c->r[0]));  /* 009a60f5 MOV dword ptr [0xadc99c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a60fa RET */
}
__attribute__((noinline)) void fn_009a6100(X86 *RECOMP_CTX c) {
    {   /* 009a6100 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6105u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a6100u; recomp_jump(c, 0x9a6105u); return;
}
__attribute__((noinline)) void fn_009a6105(X86 *RECOMP_CTX c) {
    wr32(0xadc95cu, (uint32_t)(c->r[0]));  /* 009a6105 MOV dword ptr [0xadc95c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a610a RET */
}
__attribute__((noinline)) void fn_009a6110(X86 *RECOMP_CTX c) {
    {   /* 009a6110 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6115u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a6110u; recomp_jump(c, 0x9a6115u); return;
}
__attribute__((noinline)) void fn_009a6115(X86 *RECOMP_CTX c) {
    wr32(0xadc900u, (uint32_t)(c->r[0]));  /* 009a6115 MOV dword ptr [0xadc900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a611a RET */
}
__attribute__((noinline)) void fn_009a6120(X86 *RECOMP_CTX c) {
    {   /* 009a6120 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6125u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a6120u; recomp_jump(c, 0x9a6125u); return;
}
__attribute__((noinline)) void fn_009a6125(X86 *RECOMP_CTX c) {
    wr32(0xadc9a4u, (uint32_t)(c->r[0]));  /* 009a6125 MOV dword ptr [0xadc9a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a612a RET */
}
__attribute__((noinline)) void fn_009a6130(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc9b4u;  /* 009a6130 MOV ECX,0xadc9b4 */
    c->eip = 0x9a6135u; recomp_jump(c, 0x6f0c20u); return;  /* 009a6135 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a6140(X86 *RECOMP_CTX c) {
    {   /* 009a6140 PUSH 0x425c0000 */
        uint32_t v_ = 0x425c0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6145 PUSH 0xa13070 */
        uint32_t v_ = 0xa13070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc970u;  /* 009a614a MOV ECX,0xadc970 */
    {   /* 009a614f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6154u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a614fu; recomp_jump(c, 0x9a6154u); return;
}
__attribute__((noinline)) void fn_009a6154(X86 *RECOMP_CTX c) {
    {   /* 009a6154 PUSH 0x9e1290 */
        uint32_t v_ = 0x9e1290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a615eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6159u; recomp_jump(c, 0x9a615eu); return;
}
__attribute__((noinline)) void fn_009a615e(X86 *RECOMP_CTX c) {
    {   /* 009a615e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a615f RET */
}
__attribute__((noinline)) void fn_009a6160(X86 *RECOMP_CTX c) {
    {   /* 009a6160 PUSH 0x42340000 */
        uint32_t v_ = 0x42340000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6165 PUSH 0xa13088 */
        uint32_t v_ = 0xa13088u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc930u;  /* 009a616a MOV ECX,0xadc930 */
    {   /* 009a616f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6174u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a616fu; recomp_jump(c, 0x9a6174u); return;
}
__attribute__((noinline)) void fn_009a6174(X86 *RECOMP_CTX c) {
    {   /* 009a6174 PUSH 0x9e12a0 */
        uint32_t v_ = 0x9e12a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a617eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6179u; recomp_jump(c, 0x9a617eu); return;
}
__attribute__((noinline)) void fn_009a617e(X86 *RECOMP_CTX c) {
    {   /* 009a617e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a617f RET */
}
__attribute__((noinline)) void fn_009a6180(X86 *RECOMP_CTX c) {
    {   /* 009a6180 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6185 PUSH 0xa1309c */
        uint32_t v_ = 0xa1309cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc928u;  /* 009a618a MOV ECX,0xadc928 */
    {   /* 009a618f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6194u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a618fu; recomp_jump(c, 0x9a6194u); return;
}
__attribute__((noinline)) void fn_009a6194(X86 *RECOMP_CTX c) {
    {   /* 009a6194 PUSH 0x9e12b0 */
        uint32_t v_ = 0x9e12b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a619eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6199u; recomp_jump(c, 0x9a619eu); return;
}
__attribute__((noinline)) void fn_009a619e(X86 *RECOMP_CTX c) {
    {   /* 009a619e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a619f RET */
}
__attribute__((noinline)) void fn_009a61a0(X86 *RECOMP_CTX c) {
    {   /* 009a61a0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a61a5 PUSH 0xa130b8 */
        uint32_t v_ = 0xa130b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc908u;  /* 009a61aa MOV ECX,0xadc908 */
    {   /* 009a61af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a61b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a61afu; recomp_jump(c, 0x9a61b4u); return;
}
__attribute__((noinline)) void fn_009a61b4(X86 *RECOMP_CTX c) {
    {   /* 009a61b4 PUSH 0x9e12c0 */
        uint32_t v_ = 0x9e12c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a61b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a61beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a61b9u; recomp_jump(c, 0x9a61beu); return;
}
__attribute__((noinline)) void fn_009a61be(X86 *RECOMP_CTX c) {
    {   /* 009a61be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a61bf RET */
}
__attribute__((noinline)) void fn_009a61c0(X86 *RECOMP_CTX c) {
    {   /* 009a61c0 PUSH 0x420c0000 */
        uint32_t v_ = 0x420c0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a61c5 PUSH 0xa130c8 */
        uint32_t v_ = 0xa130c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc978u;  /* 009a61ca MOV ECX,0xadc978 */
    {   /* 009a61cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a61d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a61cfu; recomp_jump(c, 0x9a61d4u); return;
}
__attribute__((noinline)) void fn_009a61d4(X86 *RECOMP_CTX c) {
    {   /* 009a61d4 PUSH 0x9e12d0 */
        uint32_t v_ = 0x9e12d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a61d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a61deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a61d9u; recomp_jump(c, 0x9a61deu); return;
}
__attribute__((noinline)) void fn_009a61de(X86 *RECOMP_CTX c) {
    {   /* 009a61de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a61df RET */
}
__attribute__((noinline)) void fn_009a61e0(X86 *RECOMP_CTX c) {
    {   /* 009a61e0 PUSH 0x5e */
        uint32_t v_ = 0x5eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a61e2 PUSH 0xa130d8 */
        uint32_t v_ = 0xa130d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc938u;  /* 009a61e7 MOV ECX,0xadc938 */
    {   /* 009a61ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a61f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a61ecu; recomp_jump(c, 0x9a61f1u); return;
}
__attribute__((noinline)) void fn_009a61f1(X86 *RECOMP_CTX c) {
    {   /* 009a61f1 PUSH 0x9e12e0 */
        uint32_t v_ = 0x9e12e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a61f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a61fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a61f6u; recomp_jump(c, 0x9a61fbu); return;
}
__attribute__((noinline)) void fn_009a61fb(X86 *RECOMP_CTX c) {
    {   /* 009a61fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a61fc RET */
}
__attribute__((noinline)) void fn_009a6200(X86 *RECOMP_CTX c) {
    {   /* 009a6200 PUSH 0x425c0000 */
        uint32_t v_ = 0x425c0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6205 PUSH 0xa130e4 */
        uint32_t v_ = 0xa130e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc8dcu;  /* 009a620a MOV ECX,0xadc8dc */
    {   /* 009a620f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6214u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a620fu; recomp_jump(c, 0x9a6214u); return;
}
__attribute__((noinline)) void fn_009a6214(X86 *RECOMP_CTX c) {
    {   /* 009a6214 PUSH 0x9e12f0 */
        uint32_t v_ = 0x9e12f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a621eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6219u; recomp_jump(c, 0x9a621eu); return;
}
__attribute__((noinline)) void fn_009a621e(X86 *RECOMP_CTX c) {
    {   /* 009a621e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a621f RET */
}
__attribute__((noinline)) void fn_009a6220(X86 *RECOMP_CTX c) {
    {   /* 009a6220 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6225 PUSH 0xa130fc */
        uint32_t v_ = 0xa130fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc960u;  /* 009a622a MOV ECX,0xadc960 */
    {   /* 009a622f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6234u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a622fu; recomp_jump(c, 0x9a6234u); return;
}
__attribute__((noinline)) void fn_009a6234(X86 *RECOMP_CTX c) {
    {   /* 009a6234 PUSH 0x9e1300 */
        uint32_t v_ = 0x9e1300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6239 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a623eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6239u; recomp_jump(c, 0x9a623eu); return;
}
__attribute__((noinline)) void fn_009a623e(X86 *RECOMP_CTX c) {
    {   /* 009a623e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a623f RET */
}
__attribute__((noinline)) void fn_009a6240(X86 *RECOMP_CTX c) {
    {   /* 009a6240 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6245 PUSH 0xa13114 */
        uint32_t v_ = 0xa13114u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc984u;  /* 009a624a MOV ECX,0xadc984 */
    {   /* 009a624f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6254u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a624fu; recomp_jump(c, 0x9a6254u); return;
}
__attribute__((noinline)) void fn_009a6254(X86 *RECOMP_CTX c) {
    {   /* 009a6254 PUSH 0x9e1310 */
        uint32_t v_ = 0x9e1310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a625eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6259u; recomp_jump(c, 0x9a625eu); return;
}
__attribute__((noinline)) void fn_009a625e(X86 *RECOMP_CTX c) {
    {   /* 009a625e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a625f RET */
}
__attribute__((noinline)) void fn_009a6260(X86 *RECOMP_CTX c) {
    {   /* 009a6260 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6265 PUSH 0xa13134 */
        uint32_t v_ = 0xa13134u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc914u;  /* 009a626a MOV ECX,0xadc914 */
    {   /* 009a626f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6274u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a626fu; recomp_jump(c, 0x9a6274u); return;
}
__attribute__((noinline)) void fn_009a6274(X86 *RECOMP_CTX c) {
    {   /* 009a6274 PUSH 0x9e1320 */
        uint32_t v_ = 0x9e1320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6279 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a627eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6279u; recomp_jump(c, 0x9a627eu); return;
}
__attribute__((noinline)) void fn_009a627e(X86 *RECOMP_CTX c) {
    {   /* 009a627e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a627f RET */
}
__attribute__((noinline)) void fn_009a6280(X86 *RECOMP_CTX c) {
    {   /* 009a6280 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6285 PUSH 0xa13144 */
        uint32_t v_ = 0xa13144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc98cu;  /* 009a628a MOV ECX,0xadc98c */
    {   /* 009a628f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6294u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a628fu; recomp_jump(c, 0x9a6294u); return;
}
__attribute__((noinline)) void fn_009a6294(X86 *RECOMP_CTX c) {
    {   /* 009a6294 PUSH 0x9e1330 */
        uint32_t v_ = 0x9e1330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6299 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a629eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6299u; recomp_jump(c, 0x9a629eu); return;
}
__attribute__((noinline)) void fn_009a629e(X86 *RECOMP_CTX c) {
    {   /* 009a629e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a629f RET */
}
__attribute__((noinline)) void fn_009a62a0(X86 *RECOMP_CTX c) {
    {   /* 009a62a0 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a62a2 PUSH 0xa13154 */
        uint32_t v_ = 0xa13154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc9c0u;  /* 009a62a7 MOV ECX,0xadc9c0 */
    {   /* 009a62ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a62b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a62acu; recomp_jump(c, 0x9a62b1u); return;
}
__attribute__((noinline)) void fn_009a62b1(X86 *RECOMP_CTX c) {
    {   /* 009a62b1 PUSH 0x9e1340 */
        uint32_t v_ = 0x9e1340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a62b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a62bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a62b6u; recomp_jump(c, 0x9a62bbu); return;
}
__attribute__((noinline)) void fn_009a62bb(X86 *RECOMP_CTX c) {
    {   /* 009a62bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a62bc RET */
}
__attribute__((noinline)) void fn_009a62c0(X86 *RECOMP_CTX c) {
    {   /* 009a62c0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a62c5 PUSH 0xa13164 */
        uint32_t v_ = 0xa13164u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc8ecu;  /* 009a62ca MOV ECX,0xadc8ec */
    {   /* 009a62cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a62d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a62cfu; recomp_jump(c, 0x9a62d4u); return;
}
__attribute__((noinline)) void fn_009a62d4(X86 *RECOMP_CTX c) {
    {   /* 009a62d4 PUSH 0x9e1350 */
        uint32_t v_ = 0x9e1350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a62d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a62deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a62d9u; recomp_jump(c, 0x9a62deu); return;
}
__attribute__((noinline)) void fn_009a62de(X86 *RECOMP_CTX c) {
    {   /* 009a62de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a62df RET */
}
__attribute__((noinline)) void fn_009a62e0(X86 *RECOMP_CTX c) {
    {   /* 009a62e0 PUSH 0x3c23d70a */
        uint32_t v_ = 0x3c23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a62e5 PUSH 0xa13178 */
        uint32_t v_ = 0xa13178u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc920u;  /* 009a62ea MOV ECX,0xadc920 */
    {   /* 009a62ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a62f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a62efu; recomp_jump(c, 0x9a62f4u); return;
}
__attribute__((noinline)) void fn_009a62f4(X86 *RECOMP_CTX c) {
    {   /* 009a62f4 PUSH 0x9e1360 */
        uint32_t v_ = 0x9e1360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a62f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a62feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a62f9u; recomp_jump(c, 0x9a62feu); return;
}
__attribute__((noinline)) void fn_009a62fe(X86 *RECOMP_CTX c) {
    {   /* 009a62fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a62ff RET */
}
__attribute__((noinline)) void fn_009a6300(X86 *RECOMP_CTX c) {
    {   /* 009a6300 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6305 PUSH 0xa1318c */
        uint32_t v_ = 0xa1318cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc8d0u;  /* 009a630a MOV ECX,0xadc8d0 */
    {   /* 009a630f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6314u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a630fu; recomp_jump(c, 0x9a6314u); return;
}
__attribute__((noinline)) void fn_009a6314(X86 *RECOMP_CTX c) {
    {   /* 009a6314 PUSH 0x9e1370 */
        uint32_t v_ = 0x9e1370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6319 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a631eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6319u; recomp_jump(c, 0x9a631eu); return;
}
__attribute__((noinline)) void fn_009a631e(X86 *RECOMP_CTX c) {
    {   /* 009a631e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a631f RET */
}
__attribute__((noinline)) void fn_009a6320(X86 *RECOMP_CTX c) {
    {   /* 009a6320 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6325 PUSH 0xa131a0 */
        uint32_t v_ = 0xa131a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc994u;  /* 009a632a MOV ECX,0xadc994 */
    {   /* 009a632f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6334u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a632fu; recomp_jump(c, 0x9a6334u); return;
}
__attribute__((noinline)) void fn_009a6334(X86 *RECOMP_CTX c) {
    {   /* 009a6334 PUSH 0x9e1380 */
        uint32_t v_ = 0x9e1380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a633eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6339u; recomp_jump(c, 0x9a633eu); return;
}
__attribute__((noinline)) void fn_009a633e(X86 *RECOMP_CTX c) {
    {   /* 009a633e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a633f RET */
}
__attribute__((noinline)) void fn_009a6340(X86 *RECOMP_CTX c) {
    {   /* 009a6340 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6345 PUSH 0xa131b8 */
        uint32_t v_ = 0xa131b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc8c0u;  /* 009a634a MOV ECX,0xadc8c0 */
    {   /* 009a634f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6354u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a634fu; recomp_jump(c, 0x9a6354u); return;
}
__attribute__((noinline)) void fn_009a6354(X86 *RECOMP_CTX c) {
    {   /* 009a6354 PUSH 0x9e1390 */
        uint32_t v_ = 0x9e1390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a635eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6359u; recomp_jump(c, 0x9a635eu); return;
}
__attribute__((noinline)) void fn_009a635e(X86 *RECOMP_CTX c) {
    {   /* 009a635e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a635f RET */
}
__attribute__((noinline)) void fn_009a6360(X86 *RECOMP_CTX c) {
    {   /* 009a6360 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6365 PUSH 0xa131d4 */
        uint32_t v_ = 0xa131d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc954u;  /* 009a636a MOV ECX,0xadc954 */
    {   /* 009a636f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6374u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a636fu; recomp_jump(c, 0x9a6374u); return;
}
__attribute__((noinline)) void fn_009a6374(X86 *RECOMP_CTX c) {
    {   /* 009a6374 PUSH 0x9e13a0 */
        uint32_t v_ = 0x9e13a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a637eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6379u; recomp_jump(c, 0x9a637eu); return;
}
__attribute__((noinline)) void fn_009a637e(X86 *RECOMP_CTX c) {
    {   /* 009a637e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a637f RET */
}
__attribute__((noinline)) void fn_009a6380(X86 *RECOMP_CTX c) {
    {   /* 009a6380 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6385 PUSH 0xa131ec */
        uint32_t v_ = 0xa131ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc9acu;  /* 009a638a MOV ECX,0xadc9ac */
    {   /* 009a638f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6394u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a638fu; recomp_jump(c, 0x9a6394u); return;
}
__attribute__((noinline)) void fn_009a6394(X86 *RECOMP_CTX c) {
    {   /* 009a6394 PUSH 0x9e13b0 */
        uint32_t v_ = 0x9e13b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a639eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6399u; recomp_jump(c, 0x9a639eu); return;
}
__attribute__((noinline)) void fn_009a639e(X86 *RECOMP_CTX c) {
    {   /* 009a639e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a639f RET */
}
__attribute__((noinline)) void fn_009a63a0(X86 *RECOMP_CTX c) {
    {   /* 009a63a0 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a63a5 PUSH 0xa13208 */
        uint32_t v_ = 0xa13208u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc940u;  /* 009a63aa MOV ECX,0xadc940 */
    {   /* 009a63af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a63b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a63afu; recomp_jump(c, 0x9a63b4u); return;
}
__attribute__((noinline)) void fn_009a63b4(X86 *RECOMP_CTX c) {
    {   /* 009a63b4 PUSH 0x9e13c0 */
        uint32_t v_ = 0x9e13c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a63b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a63beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a63b9u; recomp_jump(c, 0x9a63beu); return;
}
__attribute__((noinline)) void fn_009a63be(X86 *RECOMP_CTX c) {
    {   /* 009a63be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a63bf RET */
}
__attribute__((noinline)) void fn_009a63c0(X86 *RECOMP_CTX c) {
    {   /* 009a63c0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a63c5 PUSH 0xa13220 */
        uint32_t v_ = 0xa13220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc8c8u;  /* 009a63ca MOV ECX,0xadc8c8 */
    {   /* 009a63cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a63d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a63cfu; recomp_jump(c, 0x9a63d4u); return;
}
__attribute__((noinline)) void fn_009a63d4(X86 *RECOMP_CTX c) {
    {   /* 009a63d4 PUSH 0x9e13d0 */
        uint32_t v_ = 0x9e13d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a63d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a63deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a63d9u; recomp_jump(c, 0x9a63deu); return;
}
__attribute__((noinline)) void fn_009a63de(X86 *RECOMP_CTX c) {
    {   /* 009a63de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a63df RET */
}
__attribute__((noinline)) void fn_009a63e0(X86 *RECOMP_CTX c) {
    {   /* 009a63e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a63e2 PUSH 0xa13238 */
        uint32_t v_ = 0xa13238u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc948u;  /* 009a63e7 MOV ECX,0xadc948 */
    {   /* 009a63ec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a63f1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a63ecu; recomp_jump(c, 0x9a63f1u); return;
}
__attribute__((noinline)) void fn_009a63f1(X86 *RECOMP_CTX c) {
    {   /* 009a63f1 PUSH 0x9e13e0 */
        uint32_t v_ = 0x9e13e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a63f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a63fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a63f6u; recomp_jump(c, 0x9a63fbu); return;
}
__attribute__((noinline)) void fn_009a63fb(X86 *RECOMP_CTX c) {
    {   /* 009a63fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a63fc RET */
}
__attribute__((noinline)) void fn_009a6400(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 009a6400 FLD float ptr [0x9eb4e0] */
    {   /* 009a6406 FDIV float ptr [0xadc940] */
        double v_ = (double)rdf32(0xadc940u);
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 009a640c FSTP float ptr [0xadc980] */
        wrf32(0xadc980u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6412 RET */
}
__attribute__((noinline)) void fn_009a6420(X86 *RECOMP_CTX c) {
    {   /* 009a6420 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6425u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a6420u; recomp_jump(c, 0x9a6425u); return;
}
__attribute__((noinline)) void fn_009a6425(X86 *RECOMP_CTX c) {
    wr32(0xadc9f8u, (uint32_t)(c->r[0]));  /* 009a6425 MOV dword ptr [0xadc9f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a642a RET */
}
__attribute__((noinline)) void fn_009a6430(X86 *RECOMP_CTX c) {
    {   /* 009a6430 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6435u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a6430u; recomp_jump(c, 0x9a6435u); return;
}
__attribute__((noinline)) void fn_009a6435(X86 *RECOMP_CTX c) {
    wr32(0xadc9dcu, (uint32_t)(c->r[0]));  /* 009a6435 MOV dword ptr [0xadc9dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a643a RET */
}
__attribute__((noinline)) void fn_009a6440(X86 *RECOMP_CTX c) {
    {   /* 009a6440 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6445u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a6440u; recomp_jump(c, 0x9a6445u); return;
}
__attribute__((noinline)) void fn_009a6445(X86 *RECOMP_CTX c) {
    wr32(0xadc9f4u, (uint32_t)(c->r[0]));  /* 009a6445 MOV dword ptr [0xadc9f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a644a RET */
}
__attribute__((noinline)) void fn_009a6450(X86 *RECOMP_CTX c) {
    {   /* 009a6450 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6455u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a6450u; recomp_jump(c, 0x9a6455u); return;
}
__attribute__((noinline)) void fn_009a6455(X86 *RECOMP_CTX c) {
    wr32(0xadca1cu, (uint32_t)(c->r[0]));  /* 009a6455 MOV dword ptr [0xadca1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a645a RET */
}
__attribute__((noinline)) void fn_009a6460(X86 *RECOMP_CTX c) {
    {   /* 009a6460 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6465u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a6460u; recomp_jump(c, 0x9a6465u); return;
}
__attribute__((noinline)) void fn_009a6465(X86 *RECOMP_CTX c) {
    wr32(0xadca00u, (uint32_t)(c->r[0]));  /* 009a6465 MOV dword ptr [0xadca00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a646a RET */
}
__attribute__((noinline)) void fn_009a6470(X86 *RECOMP_CTX c) {
    {   /* 009a6470 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6475u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a6470u; recomp_jump(c, 0x9a6475u); return;
}
__attribute__((noinline)) void fn_009a6475(X86 *RECOMP_CTX c) {
    wr32(0xadc9d8u, (uint32_t)(c->r[0]));  /* 009a6475 MOV dword ptr [0xadc9d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a647a RET */
}
__attribute__((noinline)) void fn_009a6480(X86 *RECOMP_CTX c) {
    {   /* 009a6480 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6485u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a6480u; recomp_jump(c, 0x9a6485u); return;
}
__attribute__((noinline)) void fn_009a6485(X86 *RECOMP_CTX c) {
    wr32(0xadca28u, (uint32_t)(c->r[0]));  /* 009a6485 MOV dword ptr [0xadca28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a648a RET */
}
__attribute__((noinline)) void fn_009a6490(X86 *RECOMP_CTX c) {
    {   /* 009a6490 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6495u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a6490u; recomp_jump(c, 0x9a6495u); return;
}
__attribute__((noinline)) void fn_009a6495(X86 *RECOMP_CTX c) {
    wr32(0xadc9e4u, (uint32_t)(c->r[0]));  /* 009a6495 MOV dword ptr [0xadc9e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a649a RET */
}
__attribute__((noinline)) void fn_009a64a0(X86 *RECOMP_CTX c) {
    {   /* 009a64a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a64a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a64a0u; recomp_jump(c, 0x9a64a5u); return;
}
__attribute__((noinline)) void fn_009a64a5(X86 *RECOMP_CTX c) {
    wr32(0xadc9ecu, (uint32_t)(c->r[0]));  /* 009a64a5 MOV dword ptr [0xadc9ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a64aa RET */
}
__attribute__((noinline)) void fn_009a64b0(X86 *RECOMP_CTX c) {
    {   /* 009a64b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a64b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a64b0u; recomp_jump(c, 0x9a64b5u); return;
}
__attribute__((noinline)) void fn_009a64b5(X86 *RECOMP_CTX c) {
    wr32(0xadca2cu, (uint32_t)(c->r[0]));  /* 009a64b5 MOV dword ptr [0xadca2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a64ba RET */
}
__attribute__((noinline)) void fn_009a64c0(X86 *RECOMP_CTX c) {
    {   /* 009a64c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a64c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a64c0u; recomp_jump(c, 0x9a64c5u); return;
}
__attribute__((noinline)) void fn_009a64c5(X86 *RECOMP_CTX c) {
    wr32(0xadca14u, (uint32_t)(c->r[0]));  /* 009a64c5 MOV dword ptr [0xadca14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a64ca RET */
}
__attribute__((noinline)) void fn_009a64d0(X86 *RECOMP_CTX c) {
    {   /* 009a64d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a64d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a64d0u; recomp_jump(c, 0x9a64d5u); return;
}
__attribute__((noinline)) void fn_009a64d5(X86 *RECOMP_CTX c) {
    wr32(0xadc9e8u, (uint32_t)(c->r[0]));  /* 009a64d5 MOV dword ptr [0xadc9e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a64da RET */
}
__attribute__((noinline)) void fn_009a64e0(X86 *RECOMP_CTX c) {
    {   /* 009a64e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a64e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a64e0u; recomp_jump(c, 0x9a64e5u); return;
}
__attribute__((noinline)) void fn_009a64e5(X86 *RECOMP_CTX c) {
    wr32(0xadca24u, (uint32_t)(c->r[0]));  /* 009a64e5 MOV dword ptr [0xadca24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a64ea RET */
}
__attribute__((noinline)) void fn_009a64f0(X86 *RECOMP_CTX c) {
    {   /* 009a64f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a64f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a64f0u; recomp_jump(c, 0x9a64f5u); return;
}
__attribute__((noinline)) void fn_009a64f5(X86 *RECOMP_CTX c) {
    wr32(0xadc9e0u, (uint32_t)(c->r[0]));  /* 009a64f5 MOV dword ptr [0xadc9e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a64fa RET */
}
__attribute__((noinline)) void fn_009a6500(X86 *RECOMP_CTX c) {
    {   /* 009a6500 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6505u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a6500u; recomp_jump(c, 0x9a6505u); return;
}
__attribute__((noinline)) void fn_009a6505(X86 *RECOMP_CTX c) {
    wr32(0xadc9fcu, (uint32_t)(c->r[0]));  /* 009a6505 MOV dword ptr [0xadc9fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a650a RET */
}
__attribute__((noinline)) void fn_009a6510(X86 *RECOMP_CTX c) {
    {   /* 009a6510 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6515u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a6510u; recomp_jump(c, 0x9a6515u); return;
}
__attribute__((noinline)) void fn_009a6515(X86 *RECOMP_CTX c) {
    wr32(0xadca0cu, (uint32_t)(c->r[0]));  /* 009a6515 MOV dword ptr [0xadca0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a651a RET */
}
__attribute__((noinline)) void fn_009a6520(X86 *RECOMP_CTX c) {
    {   /* 009a6520 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6525u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a6520u; recomp_jump(c, 0x9a6525u); return;
}
__attribute__((noinline)) void fn_009a6525(X86 *RECOMP_CTX c) {
    wr32(0xadca08u, (uint32_t)(c->r[0]));  /* 009a6525 MOV dword ptr [0xadca08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a652a RET */
}
__attribute__((noinline)) void fn_009a6530(X86 *RECOMP_CTX c) {
    {   /* 009a6530 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6535u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a6530u; recomp_jump(c, 0x9a6535u); return;
}
__attribute__((noinline)) void fn_009a6535(X86 *RECOMP_CTX c) {
    wr32(0xadca10u, (uint32_t)(c->r[0]));  /* 009a6535 MOV dword ptr [0xadca10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a653a RET */
}
__attribute__((noinline)) void fn_009a6540(X86 *RECOMP_CTX c) {
    {   /* 009a6540 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6545u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a6540u; recomp_jump(c, 0x9a6545u); return;
}
__attribute__((noinline)) void fn_009a6545(X86 *RECOMP_CTX c) {
    wr32(0xadca04u, (uint32_t)(c->r[0]));  /* 009a6545 MOV dword ptr [0xadca04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a654a RET */
}
__attribute__((noinline)) void fn_009a6550(X86 *RECOMP_CTX c) {
    {   /* 009a6550 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6555u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a6550u; recomp_jump(c, 0x9a6555u); return;
}
__attribute__((noinline)) void fn_009a6555(X86 *RECOMP_CTX c) {
    wr32(0xadc9f0u, (uint32_t)(c->r[0]));  /* 009a6555 MOV dword ptr [0xadc9f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a655a RET */
}
__attribute__((noinline)) void fn_009a6560(X86 *RECOMP_CTX c) {
    {   /* 009a6560 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6565u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a6560u; recomp_jump(c, 0x9a6565u); return;
}
__attribute__((noinline)) void fn_009a6565(X86 *RECOMP_CTX c) {
    wr32(0xadca18u, (uint32_t)(c->r[0]));  /* 009a6565 MOV dword ptr [0xadca18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a656a RET */
}
__attribute__((noinline)) void fn_009a6570(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadca20u;  /* 009a6570 MOV ECX,0xadca20 */
    c->eip = 0x9a6575u; recomp_jump(c, 0x6f0c20u); return;  /* 009a6575 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a6580(X86 *RECOMP_CTX c) {
    {   /* 009a6580 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6585u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a6580u; recomp_jump(c, 0x9a6585u); return;
}
__attribute__((noinline)) void fn_009a6585(X86 *RECOMP_CTX c) {
    wr32(0xadca60u, (uint32_t)(c->r[0]));  /* 009a6585 MOV dword ptr [0xadca60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a658a RET */
}
__attribute__((noinline)) void fn_009a6590(X86 *RECOMP_CTX c) {
    {   /* 009a6590 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6595u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a6590u; recomp_jump(c, 0x9a6595u); return;
}
__attribute__((noinline)) void fn_009a6595(X86 *RECOMP_CTX c) {
    wr32(0xadca44u, (uint32_t)(c->r[0]));  /* 009a6595 MOV dword ptr [0xadca44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a659a RET */
}
__attribute__((noinline)) void fn_009a65a0(X86 *RECOMP_CTX c) {
    {   /* 009a65a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a65a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a65a0u; recomp_jump(c, 0x9a65a5u); return;
}
__attribute__((noinline)) void fn_009a65a5(X86 *RECOMP_CTX c) {
    wr32(0xadca5cu, (uint32_t)(c->r[0]));  /* 009a65a5 MOV dword ptr [0xadca5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a65aa RET */
}
__attribute__((noinline)) void fn_009a65b0(X86 *RECOMP_CTX c) {
    {   /* 009a65b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a65b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a65b0u; recomp_jump(c, 0x9a65b5u); return;
}
__attribute__((noinline)) void fn_009a65b5(X86 *RECOMP_CTX c) {
    wr32(0xadca9cu, (uint32_t)(c->r[0]));  /* 009a65b5 MOV dword ptr [0xadca9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a65ba RET */
}
__attribute__((noinline)) void fn_009a65c0(X86 *RECOMP_CTX c) {
    {   /* 009a65c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a65c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a65c0u; recomp_jump(c, 0x9a65c5u); return;
}
__attribute__((noinline)) void fn_009a65c5(X86 *RECOMP_CTX c) {
    wr32(0xadca70u, (uint32_t)(c->r[0]));  /* 009a65c5 MOV dword ptr [0xadca70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a65ca RET */
}
__attribute__((noinline)) void fn_009a65d0(X86 *RECOMP_CTX c) {
    {   /* 009a65d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a65d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a65d0u; recomp_jump(c, 0x9a65d5u); return;
}
__attribute__((noinline)) void fn_009a65d5(X86 *RECOMP_CTX c) {
    wr32(0xadca40u, (uint32_t)(c->r[0]));  /* 009a65d5 MOV dword ptr [0xadca40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a65da RET */
}
__attribute__((noinline)) void fn_009a65e0(X86 *RECOMP_CTX c) {
    {   /* 009a65e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a65e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a65e0u; recomp_jump(c, 0x9a65e5u); return;
}
__attribute__((noinline)) void fn_009a65e5(X86 *RECOMP_CTX c) {
    wr32(0xadcab0u, (uint32_t)(c->r[0]));  /* 009a65e5 MOV dword ptr [0xadcab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a65ea RET */
}
__attribute__((noinline)) void fn_009a65f0(X86 *RECOMP_CTX c) {
    {   /* 009a65f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a65f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a65f0u; recomp_jump(c, 0x9a65f5u); return;
}
__attribute__((noinline)) void fn_009a65f5(X86 *RECOMP_CTX c) {
    wr32(0xadca4cu, (uint32_t)(c->r[0]));  /* 009a65f5 MOV dword ptr [0xadca4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a65fa RET */
}
__attribute__((noinline)) void fn_009a6600(X86 *RECOMP_CTX c) {
    {   /* 009a6600 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6605u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a6600u; recomp_jump(c, 0x9a6605u); return;
}
__attribute__((noinline)) void fn_009a6605(X86 *RECOMP_CTX c) {
    wr32(0xadca54u, (uint32_t)(c->r[0]));  /* 009a6605 MOV dword ptr [0xadca54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a660a RET */
}
__attribute__((noinline)) void fn_009a6610(X86 *RECOMP_CTX c) {
    {   /* 009a6610 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6615u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a6610u; recomp_jump(c, 0x9a6615u); return;
}
__attribute__((noinline)) void fn_009a6615(X86 *RECOMP_CTX c) {
    wr32(0xadcab4u, (uint32_t)(c->r[0]));  /* 009a6615 MOV dword ptr [0xadcab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a661a RET */
}
__attribute__((noinline)) void fn_009a6620(X86 *RECOMP_CTX c) {
    {   /* 009a6620 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6625u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a6620u; recomp_jump(c, 0x9a6625u); return;
}
__attribute__((noinline)) void fn_009a6625(X86 *RECOMP_CTX c) {
    wr32(0xadca94u, (uint32_t)(c->r[0]));  /* 009a6625 MOV dword ptr [0xadca94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a662a RET */
}
__attribute__((noinline)) void fn_009a6630(X86 *RECOMP_CTX c) {
    {   /* 009a6630 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6635u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a6630u; recomp_jump(c, 0x9a6635u); return;
}
__attribute__((noinline)) void fn_009a6635(X86 *RECOMP_CTX c) {
    wr32(0xadca50u, (uint32_t)(c->r[0]));  /* 009a6635 MOV dword ptr [0xadca50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a663a RET */
}
__attribute__((noinline)) void fn_009a6640(X86 *RECOMP_CTX c) {
    {   /* 009a6640 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6645u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a6640u; recomp_jump(c, 0x9a6645u); return;
}
__attribute__((noinline)) void fn_009a6645(X86 *RECOMP_CTX c) {
    wr32(0xadcaacu, (uint32_t)(c->r[0]));  /* 009a6645 MOV dword ptr [0xadcaac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a664a RET */
}
__attribute__((noinline)) void fn_009a6650(X86 *RECOMP_CTX c) {
    {   /* 009a6650 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6655u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a6650u; recomp_jump(c, 0x9a6655u); return;
}
__attribute__((noinline)) void fn_009a6655(X86 *RECOMP_CTX c) {
    wr32(0xadca48u, (uint32_t)(c->r[0]));  /* 009a6655 MOV dword ptr [0xadca48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a665a RET */
}
__attribute__((noinline)) void fn_009a6660(X86 *RECOMP_CTX c) {
    {   /* 009a6660 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6665u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a6660u; recomp_jump(c, 0x9a6665u); return;
}
__attribute__((noinline)) void fn_009a6665(X86 *RECOMP_CTX c) {
    wr32(0xadca64u, (uint32_t)(c->r[0]));  /* 009a6665 MOV dword ptr [0xadca64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a666a RET */
}
__attribute__((noinline)) void fn_009a6670(X86 *RECOMP_CTX c) {
    {   /* 009a6670 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6675u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a6670u; recomp_jump(c, 0x9a6675u); return;
}
__attribute__((noinline)) void fn_009a6675(X86 *RECOMP_CTX c) {
    wr32(0xadca7cu, (uint32_t)(c->r[0]));  /* 009a6675 MOV dword ptr [0xadca7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a667a RET */
}
__attribute__((noinline)) void fn_009a6680(X86 *RECOMP_CTX c) {
    {   /* 009a6680 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6685u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a6680u; recomp_jump(c, 0x9a6685u); return;
}
__attribute__((noinline)) void fn_009a6685(X86 *RECOMP_CTX c) {
    wr32(0xadca78u, (uint32_t)(c->r[0]));  /* 009a6685 MOV dword ptr [0xadca78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a668a RET */
}
__attribute__((noinline)) void fn_009a6690(X86 *RECOMP_CTX c) {
    {   /* 009a6690 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6695u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a6690u; recomp_jump(c, 0x9a6695u); return;
}
__attribute__((noinline)) void fn_009a6695(X86 *RECOMP_CTX c) {
    wr32(0xadca90u, (uint32_t)(c->r[0]));  /* 009a6695 MOV dword ptr [0xadca90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a669a RET */
}
__attribute__((noinline)) void fn_009a66a0(X86 *RECOMP_CTX c) {
    {   /* 009a66a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a66a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a66a0u; recomp_jump(c, 0x9a66a5u); return;
}
__attribute__((noinline)) void fn_009a66a5(X86 *RECOMP_CTX c) {
    wr32(0xadca74u, (uint32_t)(c->r[0]));  /* 009a66a5 MOV dword ptr [0xadca74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a66aa RET */
}
__attribute__((noinline)) void fn_009a66b0(X86 *RECOMP_CTX c) {
    {   /* 009a66b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a66b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a66b0u; recomp_jump(c, 0x9a66b5u); return;
}
__attribute__((noinline)) void fn_009a66b5(X86 *RECOMP_CTX c) {
    wr32(0xadca58u, (uint32_t)(c->r[0]));  /* 009a66b5 MOV dword ptr [0xadca58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a66ba RET */
}
__attribute__((noinline)) void fn_009a66c0(X86 *RECOMP_CTX c) {
    {   /* 009a66c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a66c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a66c0u; recomp_jump(c, 0x9a66c5u); return;
}
__attribute__((noinline)) void fn_009a66c5(X86 *RECOMP_CTX c) {
    wr32(0xadca98u, (uint32_t)(c->r[0]));  /* 009a66c5 MOV dword ptr [0xadca98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a66ca RET */
}
__attribute__((noinline)) void fn_009a66d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadcaa0u;  /* 009a66d0 MOV ECX,0xadcaa0 */
    c->eip = 0x9a66d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a66d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a66e0(X86 *RECOMP_CTX c) {
    {   /* 009a66e0 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a66e5 PUSH 0xa13304 */
        uint32_t v_ = 0xa13304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadca80u;  /* 009a66ea MOV ECX,0xadca80 */
    {   /* 009a66ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a66f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a66efu; recomp_jump(c, 0x9a66f4u); return;
}
__attribute__((noinline)) void fn_009a66f4(X86 *RECOMP_CTX c) {
    {   /* 009a66f4 PUSH 0x9e13f0 */
        uint32_t v_ = 0x9e13f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a66f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a66feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a66f9u; recomp_jump(c, 0x9a66feu); return;
}
__attribute__((noinline)) void fn_009a66fe(X86 *RECOMP_CTX c) {
    {   /* 009a66fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a66ff RET */
}
__attribute__((noinline)) void fn_009a6700(X86 *RECOMP_CTX c) {
    {   /* 009a6700 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6702 PUSH 0xa13318 */
        uint32_t v_ = 0xa13318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadca68u;  /* 009a6707 MOV ECX,0xadca68 */
    {   /* 009a670c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6711u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a670cu; recomp_jump(c, 0x9a6711u); return;
}
__attribute__((noinline)) void fn_009a6711(X86 *RECOMP_CTX c) {
    {   /* 009a6711 PUSH 0x9e1400 */
        uint32_t v_ = 0x9e1400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6716 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a671bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6716u; recomp_jump(c, 0x9a671bu); return;
}
__attribute__((noinline)) void fn_009a671b(X86 *RECOMP_CTX c) {
    {   /* 009a671b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a671c RET */
}
__attribute__((noinline)) void fn_009a6720(X86 *RECOMP_CTX c) {
    {   /* 009a6720 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6722 PUSH 0xa1332c */
        uint32_t v_ = 0xa1332cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcaa4u;  /* 009a6727 MOV ECX,0xadcaa4 */
    {   /* 009a672c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6731u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a672cu; recomp_jump(c, 0x9a6731u); return;
}
__attribute__((noinline)) void fn_009a6731(X86 *RECOMP_CTX c) {
    {   /* 009a6731 PUSH 0x9e1410 */
        uint32_t v_ = 0x9e1410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6736 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a673bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6736u; recomp_jump(c, 0x9a673bu); return;
}
__attribute__((noinline)) void fn_009a673b(X86 *RECOMP_CTX c) {
    {   /* 009a673b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a673c RET */
}
__attribute__((noinline)) void fn_009a6740(X86 *RECOMP_CTX c) {
    {   /* 009a6740 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6745 PUSH 0xa13340 */
        uint32_t v_ = 0xa13340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadca88u;  /* 009a674a MOV ECX,0xadca88 */
    {   /* 009a674f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6754u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a674fu; recomp_jump(c, 0x9a6754u); return;
}
__attribute__((noinline)) void fn_009a6754(X86 *RECOMP_CTX c) {
    {   /* 009a6754 PUSH 0x9e1420 */
        uint32_t v_ = 0x9e1420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a675eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6759u; recomp_jump(c, 0x9a675eu); return;
}
__attribute__((noinline)) void fn_009a675e(X86 *RECOMP_CTX c) {
    {   /* 009a675e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a675f RET */
}
__attribute__((noinline)) void fn_009a6760(X86 *RECOMP_CTX c) {
    {   /* 009a6760 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6765u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a6760u; recomp_jump(c, 0x9a6765u); return;
}
__attribute__((noinline)) void fn_009a6765(X86 *RECOMP_CTX c) {
    wr32(0xadcae8u, (uint32_t)(c->r[0]));  /* 009a6765 MOV dword ptr [0xadcae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a676a RET */
}
__attribute__((noinline)) void fn_009a6770(X86 *RECOMP_CTX c) {
    {   /* 009a6770 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6775u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a6770u; recomp_jump(c, 0x9a6775u); return;
}
__attribute__((noinline)) void fn_009a6775(X86 *RECOMP_CTX c) {
    wr32(0xadcac4u, (uint32_t)(c->r[0]));  /* 009a6775 MOV dword ptr [0xadcac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a677a RET */
}
__attribute__((noinline)) void fn_009a6780(X86 *RECOMP_CTX c) {
    {   /* 009a6780 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6785u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a6780u; recomp_jump(c, 0x9a6785u); return;
}
__attribute__((noinline)) void fn_009a6785(X86 *RECOMP_CTX c) {
    wr32(0xadcadcu, (uint32_t)(c->r[0]));  /* 009a6785 MOV dword ptr [0xadcadc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a678a RET */
}
__attribute__((noinline)) void fn_009a6790(X86 *RECOMP_CTX c) {
    {   /* 009a6790 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6795u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a6790u; recomp_jump(c, 0x9a6795u); return;
}
__attribute__((noinline)) void fn_009a6795(X86 *RECOMP_CTX c) {
    wr32(0xadcb34u, (uint32_t)(c->r[0]));  /* 009a6795 MOV dword ptr [0xadcb34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a679a RET */
}
__attribute__((noinline)) void fn_009a67a0(X86 *RECOMP_CTX c) {
    {   /* 009a67a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a67a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a67a0u; recomp_jump(c, 0x9a67a5u); return;
}
__attribute__((noinline)) void fn_009a67a5(X86 *RECOMP_CTX c) {
    wr32(0xadcb00u, (uint32_t)(c->r[0]));  /* 009a67a5 MOV dword ptr [0xadcb00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a67aa RET */
}
__attribute__((noinline)) void fn_009a67b0(X86 *RECOMP_CTX c) {
    {   /* 009a67b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a67b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a67b0u; recomp_jump(c, 0x9a67b5u); return;
}
__attribute__((noinline)) void fn_009a67b5(X86 *RECOMP_CTX c) {
    wr32(0xadcac0u, (uint32_t)(c->r[0]));  /* 009a67b5 MOV dword ptr [0xadcac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a67ba RET */
}
__attribute__((noinline)) void fn_009a67c0(X86 *RECOMP_CTX c) {
    {   /* 009a67c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a67c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a67c0u; recomp_jump(c, 0x9a67c5u); return;
}
__attribute__((noinline)) void fn_009a67c5(X86 *RECOMP_CTX c) {
    wr32(0xadcb48u, (uint32_t)(c->r[0]));  /* 009a67c5 MOV dword ptr [0xadcb48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a67ca RET */
}
__attribute__((noinline)) void fn_009a67d0(X86 *RECOMP_CTX c) {
    {   /* 009a67d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a67d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a67d0u; recomp_jump(c, 0x9a67d5u); return;
}
__attribute__((noinline)) void fn_009a67d5(X86 *RECOMP_CTX c) {
    wr32(0xadcaccu, (uint32_t)(c->r[0]));  /* 009a67d5 MOV dword ptr [0xadcacc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a67da RET */
}
__attribute__((noinline)) void fn_009a67e0(X86 *RECOMP_CTX c) {
    {   /* 009a67e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a67e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a67e0u; recomp_jump(c, 0x9a67e5u); return;
}
__attribute__((noinline)) void fn_009a67e5(X86 *RECOMP_CTX c) {
    wr32(0xadcad4u, (uint32_t)(c->r[0]));  /* 009a67e5 MOV dword ptr [0xadcad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a67ea RET */
}
__attribute__((noinline)) void fn_009a67f0(X86 *RECOMP_CTX c) {
    {   /* 009a67f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a67f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a67f0u; recomp_jump(c, 0x9a67f5u); return;
}
__attribute__((noinline)) void fn_009a67f5(X86 *RECOMP_CTX c) {
    wr32(0xadcb4cu, (uint32_t)(c->r[0]));  /* 009a67f5 MOV dword ptr [0xadcb4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a67fa RET */
}
__attribute__((noinline)) void fn_009a6800(X86 *RECOMP_CTX c) {
    {   /* 009a6800 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6805u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a6800u; recomp_jump(c, 0x9a6805u); return;
}
__attribute__((noinline)) void fn_009a6805(X86 *RECOMP_CTX c) {
    wr32(0xadcb2cu, (uint32_t)(c->r[0]));  /* 009a6805 MOV dword ptr [0xadcb2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a680a RET */
}
__attribute__((noinline)) void fn_009a6810(X86 *RECOMP_CTX c) {
    {   /* 009a6810 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6815u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a6810u; recomp_jump(c, 0x9a6815u); return;
}
__attribute__((noinline)) void fn_009a6815(X86 *RECOMP_CTX c) {
    wr32(0xadcad0u, (uint32_t)(c->r[0]));  /* 009a6815 MOV dword ptr [0xadcad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a681a RET */
}
__attribute__((noinline)) void fn_009a6820(X86 *RECOMP_CTX c) {
    {   /* 009a6820 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6825u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a6820u; recomp_jump(c, 0x9a6825u); return;
}
__attribute__((noinline)) void fn_009a6825(X86 *RECOMP_CTX c) {
    wr32(0xadcb44u, (uint32_t)(c->r[0]));  /* 009a6825 MOV dword ptr [0xadcb44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a682a RET */
}
__attribute__((noinline)) void fn_009a6830(X86 *RECOMP_CTX c) {
    {   /* 009a6830 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6835u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a6830u; recomp_jump(c, 0x9a6835u); return;
}
__attribute__((noinline)) void fn_009a6835(X86 *RECOMP_CTX c) {
    wr32(0xadcac8u, (uint32_t)(c->r[0]));  /* 009a6835 MOV dword ptr [0xadcac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a683a RET */
}
__attribute__((noinline)) void fn_009a6840(X86 *RECOMP_CTX c) {
    {   /* 009a6840 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6845u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a6840u; recomp_jump(c, 0x9a6845u); return;
}
__attribute__((noinline)) void fn_009a6845(X86 *RECOMP_CTX c) {
    wr32(0xadcaecu, (uint32_t)(c->r[0]));  /* 009a6845 MOV dword ptr [0xadcaec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a684a RET */
}
__attribute__((noinline)) void fn_009a6850(X86 *RECOMP_CTX c) {
    {   /* 009a6850 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6855u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a6850u; recomp_jump(c, 0x9a6855u); return;
}
__attribute__((noinline)) void fn_009a6855(X86 *RECOMP_CTX c) {
    wr32(0xadcb14u, (uint32_t)(c->r[0]));  /* 009a6855 MOV dword ptr [0xadcb14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a685a RET */
}
__attribute__((noinline)) void fn_009a6860(X86 *RECOMP_CTX c) {
    {   /* 009a6860 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6865u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a6860u; recomp_jump(c, 0x9a6865u); return;
}
__attribute__((noinline)) void fn_009a6865(X86 *RECOMP_CTX c) {
    wr32(0xadcb10u, (uint32_t)(c->r[0]));  /* 009a6865 MOV dword ptr [0xadcb10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a686a RET */
}
__attribute__((noinline)) void fn_009a6870(X86 *RECOMP_CTX c) {
    {   /* 009a6870 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6875u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a6870u; recomp_jump(c, 0x9a6875u); return;
}
__attribute__((noinline)) void fn_009a6875(X86 *RECOMP_CTX c) {
    wr32(0xadcb28u, (uint32_t)(c->r[0]));  /* 009a6875 MOV dword ptr [0xadcb28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a687a RET */
}
__attribute__((noinline)) void fn_009a6880(X86 *RECOMP_CTX c) {
    {   /* 009a6880 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6885u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a6880u; recomp_jump(c, 0x9a6885u); return;
}
__attribute__((noinline)) void fn_009a6885(X86 *RECOMP_CTX c) {
    wr32(0xadcb04u, (uint32_t)(c->r[0]));  /* 009a6885 MOV dword ptr [0xadcb04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a688a RET */
}
__attribute__((noinline)) void fn_009a6890(X86 *RECOMP_CTX c) {
    {   /* 009a6890 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6895u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a6890u; recomp_jump(c, 0x9a6895u); return;
}
__attribute__((noinline)) void fn_009a6895(X86 *RECOMP_CTX c) {
    wr32(0xadcad8u, (uint32_t)(c->r[0]));  /* 009a6895 MOV dword ptr [0xadcad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a689a RET */
}
__attribute__((noinline)) void fn_009a68a0(X86 *RECOMP_CTX c) {
    {   /* 009a68a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a68a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a68a0u; recomp_jump(c, 0x9a68a5u); return;
}
__attribute__((noinline)) void fn_009a68a5(X86 *RECOMP_CTX c) {
    wr32(0xadcb30u, (uint32_t)(c->r[0]));  /* 009a68a5 MOV dword ptr [0xadcb30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a68aa RET */
}
__attribute__((noinline)) void fn_009a68b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadcb38u;  /* 009a68b0 MOV ECX,0xadcb38 */
    c->eip = 0x9a68b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a68b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a68c0(X86 *RECOMP_CTX c) {
    {   /* 009a68c0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a68c5 PUSH 0xa133f0 */
        uint32_t v_ = 0xa133f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb18u;  /* 009a68ca MOV ECX,0xadcb18 */
    {   /* 009a68cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a68d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a68cfu; recomp_jump(c, 0x9a68d4u); return;
}
__attribute__((noinline)) void fn_009a68d4(X86 *RECOMP_CTX c) {
    {   /* 009a68d4 PUSH 0x9e1430 */
        uint32_t v_ = 0x9e1430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a68d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a68deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a68d9u; recomp_jump(c, 0x9a68deu); return;
}
__attribute__((noinline)) void fn_009a68de(X86 *RECOMP_CTX c) {
    {   /* 009a68de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a68df RET */
}
__attribute__((noinline)) void fn_009a68e0(X86 *RECOMP_CTX c) {
    {   /* 009a68e0 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a68e5 PUSH 0xa13408 */
        uint32_t v_ = 0xa13408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb20u;  /* 009a68ea MOV ECX,0xadcb20 */
    {   /* 009a68ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a68f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a68efu; recomp_jump(c, 0x9a68f4u); return;
}
__attribute__((noinline)) void fn_009a68f4(X86 *RECOMP_CTX c) {
    {   /* 009a68f4 PUSH 0x9e1440 */
        uint32_t v_ = 0x9e1440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a68f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a68feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a68f9u; recomp_jump(c, 0x9a68feu); return;
}
__attribute__((noinline)) void fn_009a68fe(X86 *RECOMP_CTX c) {
    {   /* 009a68fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a68ff RET */
}
__attribute__((noinline)) void fn_009a6900(X86 *RECOMP_CTX c) {
    {   /* 009a6900 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6905 PUSH 0xa13420 */
        uint32_t v_ = 0xa13420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcaf0u;  /* 009a690a MOV ECX,0xadcaf0 */
    {   /* 009a690f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6914u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a690fu; recomp_jump(c, 0x9a6914u); return;
}
__attribute__((noinline)) void fn_009a6914(X86 *RECOMP_CTX c) {
    {   /* 009a6914 PUSH 0x9e1450 */
        uint32_t v_ = 0x9e1450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a691eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6919u; recomp_jump(c, 0x9a691eu); return;
}
__attribute__((noinline)) void fn_009a691e(X86 *RECOMP_CTX c) {
    {   /* 009a691e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a691f RET */
}
__attribute__((noinline)) void fn_009a6920(X86 *RECOMP_CTX c) {
    {   /* 009a6920 PUSH 0xc3c80000 */
        uint32_t v_ = 0xc3c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6925 PUSH 0xa13434 */
        uint32_t v_ = 0xa13434u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcab8u;  /* 009a692a MOV ECX,0xadcab8 */
    {   /* 009a692f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6934u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a692fu; recomp_jump(c, 0x9a6934u); return;
}
__attribute__((noinline)) void fn_009a6934(X86 *RECOMP_CTX c) {
    {   /* 009a6934 PUSH 0x9e1460 */
        uint32_t v_ = 0x9e1460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a693eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6939u; recomp_jump(c, 0x9a693eu); return;
}
__attribute__((noinline)) void fn_009a693e(X86 *RECOMP_CTX c) {
    {   /* 009a693e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a693f RET */
}
__attribute__((noinline)) void fn_009a6940(X86 *RECOMP_CTX c) {
    {   /* 009a6940 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6945 PUSH 0xa13444 */
        uint32_t v_ = 0xa13444u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb3cu;  /* 009a694a MOV ECX,0xadcb3c */
    {   /* 009a694f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a694fu; recomp_jump(c, 0x9a6954u); return;
}
__attribute__((noinline)) void fn_009a6954(X86 *RECOMP_CTX c) {
    {   /* 009a6954 PUSH 0x9e1470 */
        uint32_t v_ = 0x9e1470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a695eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6959u; recomp_jump(c, 0x9a695eu); return;
}
__attribute__((noinline)) void fn_009a695e(X86 *RECOMP_CTX c) {
    {   /* 009a695e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a695f RET */
}
__attribute__((noinline)) void fn_009a6960(X86 *RECOMP_CTX c) {
    {   /* 009a6960 PUSH 0xc2c80000 */
        uint32_t v_ = 0xc2c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6965 PUSH 0xa13454 */
        uint32_t v_ = 0xa13454u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcaf8u;  /* 009a696a MOV ECX,0xadcaf8 */
    {   /* 009a696f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6974u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a696fu; recomp_jump(c, 0x9a6974u); return;
}
__attribute__((noinline)) void fn_009a6974(X86 *RECOMP_CTX c) {
    {   /* 009a6974 PUSH 0x9e1480 */
        uint32_t v_ = 0x9e1480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a697eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6979u; recomp_jump(c, 0x9a697eu); return;
}
__attribute__((noinline)) void fn_009a697e(X86 *RECOMP_CTX c) {
    {   /* 009a697e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a697f RET */
}
__attribute__((noinline)) void fn_009a6980(X86 *RECOMP_CTX c) {
    {   /* 009a6980 PUSH 0x437a0000 */
        uint32_t v_ = 0x437a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6985 PUSH 0xa13464 */
        uint32_t v_ = 0xa13464u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcae0u;  /* 009a698a MOV ECX,0xadcae0 */
    {   /* 009a698f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6994u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a698fu; recomp_jump(c, 0x9a6994u); return;
}
__attribute__((noinline)) void fn_009a6994(X86 *RECOMP_CTX c) {
    {   /* 009a6994 PUSH 0x9e1490 */
        uint32_t v_ = 0x9e1490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a699eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6999u; recomp_jump(c, 0x9a699eu); return;
}
__attribute__((noinline)) void fn_009a699e(X86 *RECOMP_CTX c) {
    {   /* 009a699e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a699f RET */
}
__attribute__((noinline)) void fn_009a69a0(X86 *RECOMP_CTX c) {
    {   /* 009a69a0 PUSH 0x43af0000 */
        uint32_t v_ = 0x43af0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a69a5 PUSH 0xa1347c */
        uint32_t v_ = 0xa1347cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb08u;  /* 009a69aa MOV ECX,0xadcb08 */
    {   /* 009a69af CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a69b4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a69afu; recomp_jump(c, 0x9a69b4u); return;
}
__attribute__((noinline)) void fn_009a69b4(X86 *RECOMP_CTX c) {
    {   /* 009a69b4 PUSH 0x9e14a0 */
        uint32_t v_ = 0x9e14a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a69b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a69beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a69b9u; recomp_jump(c, 0x9a69beu); return;
}
__attribute__((noinline)) void fn_009a69be(X86 *RECOMP_CTX c) {
    {   /* 009a69be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a69bf RET */
}
__attribute__((noinline)) void fn_009a69c0(X86 *RECOMP_CTX c) {
    {   /* 009a69c0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a69c5 PUSH 0xa13498 */
        uint32_t v_ = 0xa13498u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd20u;  /* 009a69ca MOV ECX,0xadcd20 */
    {   /* 009a69cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a69d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a69cfu; recomp_jump(c, 0x9a69d4u); return;
}
__attribute__((noinline)) void fn_009a69d4(X86 *RECOMP_CTX c) {
    {   /* 009a69d4 PUSH 0x9e14b0 */
        uint32_t v_ = 0x9e14b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a69d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a69deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a69d9u; recomp_jump(c, 0x9a69deu); return;
}
__attribute__((noinline)) void fn_009a69de(X86 *RECOMP_CTX c) {
    {   /* 009a69de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a69df RET */
}
__attribute__((noinline)) void fn_009a69e0(X86 *RECOMP_CTX c) {
    {   /* 009a69e0 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a69e5 PUSH 0xa134b0 */
        uint32_t v_ = 0xa134b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc40u;  /* 009a69ea MOV ECX,0xadcc40 */
    {   /* 009a69ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a69f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a69efu; recomp_jump(c, 0x9a69f4u); return;
}
__attribute__((noinline)) void fn_009a69f4(X86 *RECOMP_CTX c) {
    {   /* 009a69f4 PUSH 0x9e14c0 */
        uint32_t v_ = 0x9e14c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a69f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a69feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a69f9u; recomp_jump(c, 0x9a69feu); return;
}
__attribute__((noinline)) void fn_009a69fe(X86 *RECOMP_CTX c) {
    {   /* 009a69fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a69ff RET */
}
__attribute__((noinline)) void fn_009a6a00(X86 *RECOMP_CTX c) {
    {   /* 009a6a00 PUSH 0x40e00000 */
        uint32_t v_ = 0x40e00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a05 PUSH 0xa134cc */
        uint32_t v_ = 0xa134ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce80u;  /* 009a6a0a MOV ECX,0xadce80 */
    {   /* 009a6a0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6a0fu; recomp_jump(c, 0x9a6a14u); return;
}
__attribute__((noinline)) void fn_009a6a14(X86 *RECOMP_CTX c) {
    {   /* 009a6a14 PUSH 0x9e14d0 */
        uint32_t v_ = 0x9e14d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6a19u; recomp_jump(c, 0x9a6a1eu); return;
}
__attribute__((noinline)) void fn_009a6a1e(X86 *RECOMP_CTX c) {
    {   /* 009a6a1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6a1f RET */
}
__attribute__((noinline)) void fn_009a6a20(X86 *RECOMP_CTX c) {
    {   /* 009a6a20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a25 PUSH 0xa134e4 */
        uint32_t v_ = 0xa134e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb70u;  /* 009a6a2a MOV ECX,0xadcb70 */
    {   /* 009a6a2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6a2fu; recomp_jump(c, 0x9a6a34u); return;
}
__attribute__((noinline)) void fn_009a6a34(X86 *RECOMP_CTX c) {
    {   /* 009a6a34 PUSH 0x9e14e0 */
        uint32_t v_ = 0x9e14e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6a39u; recomp_jump(c, 0x9a6a3eu); return;
}
__attribute__((noinline)) void fn_009a6a3e(X86 *RECOMP_CTX c) {
    {   /* 009a6a3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6a3f RET */
}
__attribute__((noinline)) void fn_009a6a40(X86 *RECOMP_CTX c) {
    {   /* 009a6a40 PUSH 0xc1c80000 */
        uint32_t v_ = 0xc1c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a45 PUSH 0xa134fc */
        uint32_t v_ = 0xa134fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadceb0u;  /* 009a6a4a MOV ECX,0xadceb0 */
    {   /* 009a6a4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6a4fu; recomp_jump(c, 0x9a6a54u); return;
}
__attribute__((noinline)) void fn_009a6a54(X86 *RECOMP_CTX c) {
    {   /* 009a6a54 PUSH 0x9e14f0 */
        uint32_t v_ = 0x9e14f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6a59u; recomp_jump(c, 0x9a6a5eu); return;
}
__attribute__((noinline)) void fn_009a6a5e(X86 *RECOMP_CTX c) {
    {   /* 009a6a5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6a5f RET */
}
__attribute__((noinline)) void fn_009a6a60(X86 *RECOMP_CTX c) {
    {   /* 009a6a60 PUSH 0x44bb8000 */
        uint32_t v_ = 0x44bb8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a65 PUSH 0xa1350c */
        uint32_t v_ = 0xa1350cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd68u;  /* 009a6a6a MOV ECX,0xadcd68 */
    {   /* 009a6a6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6a6fu; recomp_jump(c, 0x9a6a74u); return;
}
__attribute__((noinline)) void fn_009a6a74(X86 *RECOMP_CTX c) {
    {   /* 009a6a74 PUSH 0x9e1500 */
        uint32_t v_ = 0x9e1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6a79u; recomp_jump(c, 0x9a6a7eu); return;
}
__attribute__((noinline)) void fn_009a6a7e(X86 *RECOMP_CTX c) {
    {   /* 009a6a7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6a7f RET */
}
__attribute__((noinline)) void fn_009a6a80(X86 *RECOMP_CTX c) {
    {   /* 009a6a80 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a85 PUSH 0xa13520 */
        uint32_t v_ = 0xa13520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfb0u;  /* 009a6a8a MOV ECX,0xadcfb0 */
    {   /* 009a6a8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6a8fu; recomp_jump(c, 0x9a6a94u); return;
}
__attribute__((noinline)) void fn_009a6a94(X86 *RECOMP_CTX c) {
    {   /* 009a6a94 PUSH 0x9e1510 */
        uint32_t v_ = 0x9e1510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6a99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6a9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6a99u; recomp_jump(c, 0x9a6a9eu); return;
}
__attribute__((noinline)) void fn_009a6a9e(X86 *RECOMP_CTX c) {
    {   /* 009a6a9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6a9f RET */
}
__attribute__((noinline)) void fn_009a6aa0(X86 *RECOMP_CTX c) {
    {   /* 009a6aa0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6aa5 PUSH 0xa13530 */
        uint32_t v_ = 0xa13530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcce0u;  /* 009a6aaa MOV ECX,0xadcce0 */
    {   /* 009a6aaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6ab4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6aafu; recomp_jump(c, 0x9a6ab4u); return;
}
__attribute__((noinline)) void fn_009a6ab4(X86 *RECOMP_CTX c) {
    {   /* 009a6ab4 PUSH 0x9e1520 */
        uint32_t v_ = 0x9e1520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ab9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6abeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6ab9u; recomp_jump(c, 0x9a6abeu); return;
}
__attribute__((noinline)) void fn_009a6abe(X86 *RECOMP_CTX c) {
    {   /* 009a6abe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6abf RET */
}
__attribute__((noinline)) void fn_009a6ac0(X86 *RECOMP_CTX c) {
    {   /* 009a6ac0 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ac5 PUSH 0xa13544 */
        uint32_t v_ = 0xa13544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf98u;  /* 009a6aca MOV ECX,0xadcf98 */
    {   /* 009a6acf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6ad4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6acfu; recomp_jump(c, 0x9a6ad4u); return;
}
__attribute__((noinline)) void fn_009a6ad4(X86 *RECOMP_CTX c) {
    {   /* 009a6ad4 PUSH 0x9e1530 */
        uint32_t v_ = 0x9e1530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ad9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6adeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6ad9u; recomp_jump(c, 0x9a6adeu); return;
}
__attribute__((noinline)) void fn_009a6ade(X86 *RECOMP_CTX c) {
    {   /* 009a6ade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6adf RET */
}
__attribute__((noinline)) void fn_009a6ae0(X86 *RECOMP_CTX c) {
    {   /* 009a6ae0 PUSH 0xc1c80000 */
        uint32_t v_ = 0xc1c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ae5 PUSH 0xa13558 */
        uint32_t v_ = 0xa13558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbd0u;  /* 009a6aea MOV ECX,0xadcbd0 */
    {   /* 009a6aef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6af4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6aefu; recomp_jump(c, 0x9a6af4u); return;
}
__attribute__((noinline)) void fn_009a6af4(X86 *RECOMP_CTX c) {
    {   /* 009a6af4 PUSH 0x9e1540 */
        uint32_t v_ = 0x9e1540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6af9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6afeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6af9u; recomp_jump(c, 0x9a6afeu); return;
}
__attribute__((noinline)) void fn_009a6afe(X86 *RECOMP_CTX c) {
    {   /* 009a6afe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6aff RET */
}
__attribute__((noinline)) void fn_009a6b00(X86 *RECOMP_CTX c) {
    {   /* 009a6b00 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b05 PUSH 0xa1356c */
        uint32_t v_ = 0xa1356cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf68u;  /* 009a6b0a MOV ECX,0xadcf68 */
    {   /* 009a6b0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6b0fu; recomp_jump(c, 0x9a6b14u); return;
}
__attribute__((noinline)) void fn_009a6b14(X86 *RECOMP_CTX c) {
    {   /* 009a6b14 PUSH 0x9e1550 */
        uint32_t v_ = 0x9e1550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6b19u; recomp_jump(c, 0x9a6b1eu); return;
}
__attribute__((noinline)) void fn_009a6b1e(X86 *RECOMP_CTX c) {
    {   /* 009a6b1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6b1f RET */
}
__attribute__((noinline)) void fn_009a6b20(X86 *RECOMP_CTX c) {
    {   /* 009a6b20 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b25 PUSH 0xa13584 */
        uint32_t v_ = 0xa13584u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd030u;  /* 009a6b2a MOV ECX,0xadd030 */
    {   /* 009a6b2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6b2fu; recomp_jump(c, 0x9a6b34u); return;
}
__attribute__((noinline)) void fn_009a6b34(X86 *RECOMP_CTX c) {
    {   /* 009a6b34 PUSH 0x9e1560 */
        uint32_t v_ = 0x9e1560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6b39u; recomp_jump(c, 0x9a6b3eu); return;
}
__attribute__((noinline)) void fn_009a6b3e(X86 *RECOMP_CTX c) {
    {   /* 009a6b3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6b3f RET */
}
__attribute__((noinline)) void fn_009a6b40(X86 *RECOMP_CTX c) {
    {   /* 009a6b40 PUSH 0x3fcccccd */
        uint32_t v_ = 0x3fcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b45 PUSH 0xa13594 */
        uint32_t v_ = 0xa13594u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd158u;  /* 009a6b4a MOV ECX,0xadd158 */
    {   /* 009a6b4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6b4fu; recomp_jump(c, 0x9a6b54u); return;
}
__attribute__((noinline)) void fn_009a6b54(X86 *RECOMP_CTX c) {
    {   /* 009a6b54 PUSH 0x9e1570 */
        uint32_t v_ = 0x9e1570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6b59u; recomp_jump(c, 0x9a6b5eu); return;
}
__attribute__((noinline)) void fn_009a6b5e(X86 *RECOMP_CTX c) {
    {   /* 009a6b5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6b5f RET */
}
__attribute__((noinline)) void fn_009a6b60(X86 *RECOMP_CTX c) {
    {   /* 009a6b60 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b65 PUSH 0xa135a8 */
        uint32_t v_ = 0xa135a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd060u;  /* 009a6b6a MOV ECX,0xadd060 */
    {   /* 009a6b6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6b6fu; recomp_jump(c, 0x9a6b74u); return;
}
__attribute__((noinline)) void fn_009a6b74(X86 *RECOMP_CTX c) {
    {   /* 009a6b74 PUSH 0x9e1580 */
        uint32_t v_ = 0x9e1580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6b79u; recomp_jump(c, 0x9a6b7eu); return;
}
__attribute__((noinline)) void fn_009a6b7e(X86 *RECOMP_CTX c) {
    {   /* 009a6b7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6b7f RET */
}
__attribute__((noinline)) void fn_009a6b80(X86 *RECOMP_CTX c) {
    {   /* 009a6b80 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b85 PUSH 0xa135c4 */
        uint32_t v_ = 0xa135c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfe0u;  /* 009a6b8a MOV ECX,0xadcfe0 */
    {   /* 009a6b8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6b8fu; recomp_jump(c, 0x9a6b94u); return;
}
__attribute__((noinline)) void fn_009a6b94(X86 *RECOMP_CTX c) {
    {   /* 009a6b94 PUSH 0x9e1590 */
        uint32_t v_ = 0x9e1590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6b99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6b9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6b99u; recomp_jump(c, 0x9a6b9eu); return;
}
__attribute__((noinline)) void fn_009a6b9e(X86 *RECOMP_CTX c) {
    {   /* 009a6b9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6b9f RET */
}
__attribute__((noinline)) void fn_009a6ba0(X86 *RECOMP_CTX c) {
    {   /* 009a6ba0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ba5 PUSH 0xa135d8 */
        uint32_t v_ = 0xa135d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd078u;  /* 009a6baa MOV ECX,0xadd078 */
    {   /* 009a6baf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6bb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6bafu; recomp_jump(c, 0x9a6bb4u); return;
}
__attribute__((noinline)) void fn_009a6bb4(X86 *RECOMP_CTX c) {
    {   /* 009a6bb4 PUSH 0x9e15a0 */
        uint32_t v_ = 0x9e15a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6bb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6bbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6bb9u; recomp_jump(c, 0x9a6bbeu); return;
}
__attribute__((noinline)) void fn_009a6bbe(X86 *RECOMP_CTX c) {
    {   /* 009a6bbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6bbf RET */
}
__attribute__((noinline)) void fn_009a6bc0(X86 *RECOMP_CTX c) {
    {   /* 009a6bc0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6bc5 PUSH 0xa135e8 */
        uint32_t v_ = 0xa135e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf00u;  /* 009a6bca MOV ECX,0xadcf00 */
    {   /* 009a6bcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6bd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6bcfu; recomp_jump(c, 0x9a6bd4u); return;
}
__attribute__((noinline)) void fn_009a6bd4(X86 *RECOMP_CTX c) {
    {   /* 009a6bd4 PUSH 0x9e15b0 */
        uint32_t v_ = 0x9e15b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6bd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6bdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6bd9u; recomp_jump(c, 0x9a6bdeu); return;
}
__attribute__((noinline)) void fn_009a6bde(X86 *RECOMP_CTX c) {
    {   /* 009a6bde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6bdf RET */
}
__attribute__((noinline)) void fn_009a6be0(X86 *RECOMP_CTX c) {
    {   /* 009a6be0 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6be2 PUSH 0xa135f8 */
        uint32_t v_ = 0xa135f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf30u;  /* 009a6be7 MOV ECX,0xadcf30 */
    {   /* 009a6bec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6bf1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a6becu; recomp_jump(c, 0x9a6bf1u); return;
}
__attribute__((noinline)) void fn_009a6bf1(X86 *RECOMP_CTX c) {
    {   /* 009a6bf1 PUSH 0x9e15c0 */
        uint32_t v_ = 0x9e15c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6bf6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6bfbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6bf6u; recomp_jump(c, 0x9a6bfbu); return;
}
__attribute__((noinline)) void fn_009a6bfb(X86 *RECOMP_CTX c) {
    {   /* 009a6bfb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6bfc RET */
}
__attribute__((noinline)) void fn_009a6c00(X86 *RECOMP_CTX c) {
    {   /* 009a6c00 PUSH 0xc1a00000 */
        uint32_t v_ = 0xc1a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c05 PUSH 0xa1360c */
        uint32_t v_ = 0xa1360cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd78u;  /* 009a6c0a MOV ECX,0xadcd78 */
    {   /* 009a6c0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6c0fu; recomp_jump(c, 0x9a6c14u); return;
}
__attribute__((noinline)) void fn_009a6c14(X86 *RECOMP_CTX c) {
    {   /* 009a6c14 PUSH 0x9e15d0 */
        uint32_t v_ = 0x9e15d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6c19u; recomp_jump(c, 0x9a6c1eu); return;
}
__attribute__((noinline)) void fn_009a6c1e(X86 *RECOMP_CTX c) {
    {   /* 009a6c1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6c1f RET */
}
__attribute__((noinline)) void fn_009a6c20(X86 *RECOMP_CTX c) {
    {   /* 009a6c20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c22 PUSH 0xa13620 */
        uint32_t v_ = 0xa13620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd118u;  /* 009a6c27 MOV ECX,0xadd118 */
    {   /* 009a6c2c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c31u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6c2cu; recomp_jump(c, 0x9a6c31u); return;
}
__attribute__((noinline)) void fn_009a6c31(X86 *RECOMP_CTX c) {
    {   /* 009a6c31 PUSH 0x9e15e0 */
        uint32_t v_ = 0x9e15e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6c36u; recomp_jump(c, 0x9a6c3bu); return;
}
__attribute__((noinline)) void fn_009a6c3b(X86 *RECOMP_CTX c) {
    {   /* 009a6c3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6c3c RET */
}
__attribute__((noinline)) void fn_009a6c40(X86 *RECOMP_CTX c) {
    {   /* 009a6c40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c42 PUSH 0xa13630 */
        uint32_t v_ = 0xa13630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0f0u;  /* 009a6c47 MOV ECX,0xadd0f0 */
    {   /* 009a6c4c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c51u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6c4cu; recomp_jump(c, 0x9a6c51u); return;
}
__attribute__((noinline)) void fn_009a6c51(X86 *RECOMP_CTX c) {
    {   /* 009a6c51 PUSH 0x9e15f0 */
        uint32_t v_ = 0x9e15f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6c56u; recomp_jump(c, 0x9a6c5bu); return;
}
__attribute__((noinline)) void fn_009a6c5b(X86 *RECOMP_CTX c) {
    {   /* 009a6c5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6c5c RET */
}
__attribute__((noinline)) void fn_009a6c60(X86 *RECOMP_CTX c) {
    {   /* 009a6c60 PUSH 0xc1a00000 */
        uint32_t v_ = 0xc1a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c65 PUSH 0xa13640 */
        uint32_t v_ = 0xa13640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfa0u;  /* 009a6c6a MOV ECX,0xadcfa0 */
    {   /* 009a6c6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6c6fu; recomp_jump(c, 0x9a6c74u); return;
}
__attribute__((noinline)) void fn_009a6c74(X86 *RECOMP_CTX c) {
    {   /* 009a6c74 PUSH 0x9e1600 */
        uint32_t v_ = 0x9e1600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6c79u; recomp_jump(c, 0x9a6c7eu); return;
}
__attribute__((noinline)) void fn_009a6c7e(X86 *RECOMP_CTX c) {
    {   /* 009a6c7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6c7f RET */
}
__attribute__((noinline)) void fn_009a6c80(X86 *RECOMP_CTX c) {
    {   /* 009a6c80 PUSH 0x3e8 */
        uint32_t v_ = 0x3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c85 PUSH 0xa13650 */
        uint32_t v_ = 0xa13650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce18u;  /* 009a6c8a MOV ECX,0xadce18 */
    {   /* 009a6c8f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c94u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a6c8fu; recomp_jump(c, 0x9a6c94u); return;
}
__attribute__((noinline)) void fn_009a6c94(X86 *RECOMP_CTX c) {
    {   /* 009a6c94 PUSH 0x9e1610 */
        uint32_t v_ = 0x9e1610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6c99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6c9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6c99u; recomp_jump(c, 0x9a6c9eu); return;
}
__attribute__((noinline)) void fn_009a6c9e(X86 *RECOMP_CTX c) {
    {   /* 009a6c9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6c9f RET */
}
__attribute__((noinline)) void fn_009a6ca0(X86 *RECOMP_CTX c) {
    {   /* 009a6ca0 PUSH 0x2ee */
        uint32_t v_ = 0x2eeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ca5 PUSH 0xa13668 */
        uint32_t v_ = 0xa13668u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbc0u;  /* 009a6caa MOV ECX,0xadcbc0 */
    {   /* 009a6caf CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6cb4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a6cafu; recomp_jump(c, 0x9a6cb4u); return;
}
__attribute__((noinline)) void fn_009a6cb4(X86 *RECOMP_CTX c) {
    {   /* 009a6cb4 PUSH 0x9e1620 */
        uint32_t v_ = 0x9e1620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6cb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6cbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6cb9u; recomp_jump(c, 0x9a6cbeu); return;
}
__attribute__((noinline)) void fn_009a6cbe(X86 *RECOMP_CTX c) {
    {   /* 009a6cbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6cbf RET */
}
__attribute__((noinline)) void fn_009a6cc0(X86 *RECOMP_CTX c) {
    {   /* 009a6cc0 PUSH 0x3e8 */
        uint32_t v_ = 0x3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6cc5 PUSH 0xa13680 */
        uint32_t v_ = 0xa13680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd28u;  /* 009a6cca MOV ECX,0xadcd28 */
    {   /* 009a6ccf CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6cd4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a6ccfu; recomp_jump(c, 0x9a6cd4u); return;
}
__attribute__((noinline)) void fn_009a6cd4(X86 *RECOMP_CTX c) {
    {   /* 009a6cd4 PUSH 0x9e1630 */
        uint32_t v_ = 0x9e1630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6cd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6cdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6cd9u; recomp_jump(c, 0x9a6cdeu); return;
}
__attribute__((noinline)) void fn_009a6cde(X86 *RECOMP_CTX c) {
    {   /* 009a6cde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6cdf RET */
}
__attribute__((noinline)) void fn_009a6ce0(X86 *RECOMP_CTX c) {
    {   /* 009a6ce0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ce5 PUSH 0xa13694 */
        uint32_t v_ = 0xa13694u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcea0u;  /* 009a6cea MOV ECX,0xadcea0 */
    {   /* 009a6cef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6cf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6cefu; recomp_jump(c, 0x9a6cf4u); return;
}
__attribute__((noinline)) void fn_009a6cf4(X86 *RECOMP_CTX c) {
    {   /* 009a6cf4 PUSH 0x9e1640 */
        uint32_t v_ = 0x9e1640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6cf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6cfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6cf9u; recomp_jump(c, 0x9a6cfeu); return;
}
__attribute__((noinline)) void fn_009a6cfe(X86 *RECOMP_CTX c) {
    {   /* 009a6cfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6cff RET */
}
__attribute__((noinline)) void fn_009a6d00(X86 *RECOMP_CTX c) {
    {   /* 009a6d00 PUSH 0x3a83126f */
        uint32_t v_ = 0x3a83126fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d05 PUSH 0xa136b0 */
        uint32_t v_ = 0xa136b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcdb8u;  /* 009a6d0a MOV ECX,0xadcdb8 */
    {   /* 009a6d0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6d0fu; recomp_jump(c, 0x9a6d14u); return;
}
__attribute__((noinline)) void fn_009a6d14(X86 *RECOMP_CTX c) {
    {   /* 009a6d14 PUSH 0x9e1650 */
        uint32_t v_ = 0x9e1650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6d19u; recomp_jump(c, 0x9a6d1eu); return;
}
__attribute__((noinline)) void fn_009a6d1e(X86 *RECOMP_CTX c) {
    {   /* 009a6d1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6d1f RET */
}
__attribute__((noinline)) void fn_009a6d20(X86 *RECOMP_CTX c) {
    {   /* 009a6d20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d22 PUSH 0xa136cc */
        uint32_t v_ = 0xa136ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbe0u;  /* 009a6d27 MOV ECX,0xadcbe0 */
    {   /* 009a6d2c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d31u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6d2cu; recomp_jump(c, 0x9a6d31u); return;
}
__attribute__((noinline)) void fn_009a6d31(X86 *RECOMP_CTX c) {
    {   /* 009a6d31 PUSH 0x9e1660 */
        uint32_t v_ = 0x9e1660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6d36u; recomp_jump(c, 0x9a6d3bu); return;
}
__attribute__((noinline)) void fn_009a6d3b(X86 *RECOMP_CTX c) {
    {   /* 009a6d3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6d3c RET */
}
__attribute__((noinline)) void fn_009a6d40(X86 *RECOMP_CTX c) {
    {   /* 009a6d40 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d45 PUSH 0xa136e0 */
        uint32_t v_ = 0xa136e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce58u;  /* 009a6d4a MOV ECX,0xadce58 */
    {   /* 009a6d4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6d4fu; recomp_jump(c, 0x9a6d54u); return;
}
__attribute__((noinline)) void fn_009a6d54(X86 *RECOMP_CTX c) {
    {   /* 009a6d54 PUSH 0x9e1670 */
        uint32_t v_ = 0x9e1670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6d59u; recomp_jump(c, 0x9a6d5eu); return;
}
__attribute__((noinline)) void fn_009a6d5e(X86 *RECOMP_CTX c) {
    {   /* 009a6d5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6d5f RET */
}
__attribute__((noinline)) void fn_009a6d60(X86 *RECOMP_CTX c) {
    {   /* 009a6d60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d62 PUSH 0xa136f4 */
        uint32_t v_ = 0xa136f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb90u;  /* 009a6d67 MOV ECX,0xadcb90 */
    {   /* 009a6d6c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d71u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6d6cu; recomp_jump(c, 0x9a6d71u); return;
}
__attribute__((noinline)) void fn_009a6d71(X86 *RECOMP_CTX c) {
    {   /* 009a6d71 PUSH 0x9e1680 */
        uint32_t v_ = 0x9e1680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6d76u; recomp_jump(c, 0x9a6d7bu); return;
}
__attribute__((noinline)) void fn_009a6d7b(X86 *RECOMP_CTX c) {
    {   /* 009a6d7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6d7c RET */
}
__attribute__((noinline)) void fn_009a6d80(X86 *RECOMP_CTX c) {
    {   /* 009a6d80 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d85 PUSH 0xa13708 */
        uint32_t v_ = 0xa13708u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce50u;  /* 009a6d8a MOV ECX,0xadce50 */
    {   /* 009a6d8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6d8fu; recomp_jump(c, 0x9a6d94u); return;
}
__attribute__((noinline)) void fn_009a6d94(X86 *RECOMP_CTX c) {
    {   /* 009a6d94 PUSH 0x9e1690 */
        uint32_t v_ = 0x9e1690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6d99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6d9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6d99u; recomp_jump(c, 0x9a6d9eu); return;
}
__attribute__((noinline)) void fn_009a6d9e(X86 *RECOMP_CTX c) {
    {   /* 009a6d9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6d9f RET */
}
__attribute__((noinline)) void fn_009a6da0(X86 *RECOMP_CTX c) {
    {   /* 009a6da0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6da5 PUSH 0xa1371c */
        uint32_t v_ = 0xa1371cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb78u;  /* 009a6daa MOV ECX,0xadcb78 */
    {   /* 009a6daf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6db4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6dafu; recomp_jump(c, 0x9a6db4u); return;
}
__attribute__((noinline)) void fn_009a6db4(X86 *RECOMP_CTX c) {
    {   /* 009a6db4 PUSH 0x9e16a0 */
        uint32_t v_ = 0x9e16a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6db9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6dbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6db9u; recomp_jump(c, 0x9a6dbeu); return;
}
__attribute__((noinline)) void fn_009a6dbe(X86 *RECOMP_CTX c) {
    {   /* 009a6dbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6dbf RET */
}
__attribute__((noinline)) void fn_009a6dc0(X86 *RECOMP_CTX c) {
    {   /* 009a6dc0 PUSH 0xbe99999a */
        uint32_t v_ = 0xbe99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6dc5 PUSH 0xa13730 */
        uint32_t v_ = 0xa13730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfd8u;  /* 009a6dca MOV ECX,0xadcfd8 */
    {   /* 009a6dcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6dd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6dcfu; recomp_jump(c, 0x9a6dd4u); return;
}
__attribute__((noinline)) void fn_009a6dd4(X86 *RECOMP_CTX c) {
    {   /* 009a6dd4 PUSH 0x9e16b0 */
        uint32_t v_ = 0x9e16b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6dd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6ddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6dd9u; recomp_jump(c, 0x9a6ddeu); return;
}
__attribute__((noinline)) void fn_009a6dde(X86 *RECOMP_CTX c) {
    {   /* 009a6dde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6ddf RET */
}
__attribute__((noinline)) void fn_009a6de0(X86 *RECOMP_CTX c) {
    {   /* 009a6de0 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6de5 PUSH 0xa13748 */
        uint32_t v_ = 0xa13748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce98u;  /* 009a6dea MOV ECX,0xadce98 */
    {   /* 009a6def CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6df4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6defu; recomp_jump(c, 0x9a6df4u); return;
}
__attribute__((noinline)) void fn_009a6df4(X86 *RECOMP_CTX c) {
    {   /* 009a6df4 PUSH 0x9e16c0 */
        uint32_t v_ = 0x9e16c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6df9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6dfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6df9u; recomp_jump(c, 0x9a6dfeu); return;
}
__attribute__((noinline)) void fn_009a6dfe(X86 *RECOMP_CTX c) {
    {   /* 009a6dfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6dff RET */
}
__attribute__((noinline)) void fn_009a6e00(X86 *RECOMP_CTX c) {
    {   /* 009a6e00 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e05 PUSH 0xa13760 */
        uint32_t v_ = 0xa13760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce20u;  /* 009a6e0a MOV ECX,0xadce20 */
    {   /* 009a6e0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6e0fu; recomp_jump(c, 0x9a6e14u); return;
}
__attribute__((noinline)) void fn_009a6e14(X86 *RECOMP_CTX c) {
    {   /* 009a6e14 PUSH 0x9e16d0 */
        uint32_t v_ = 0x9e16d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6e19u; recomp_jump(c, 0x9a6e1eu); return;
}
__attribute__((noinline)) void fn_009a6e1e(X86 *RECOMP_CTX c) {
    {   /* 009a6e1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6e1f RET */
}
__attribute__((noinline)) void fn_009a6e20(X86 *RECOMP_CTX c) {
    {   /* 009a6e20 PUSH 0xbb449ba6 */
        uint32_t v_ = 0xbb449ba6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e25 PUSH 0xa13778 */
        uint32_t v_ = 0xa13778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd38u;  /* 009a6e2a MOV ECX,0xadcd38 */
    {   /* 009a6e2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6e2fu; recomp_jump(c, 0x9a6e34u); return;
}
__attribute__((noinline)) void fn_009a6e34(X86 *RECOMP_CTX c) {
    {   /* 009a6e34 PUSH 0x9e16e0 */
        uint32_t v_ = 0x9e16e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6e39u; recomp_jump(c, 0x9a6e3eu); return;
}
__attribute__((noinline)) void fn_009a6e3e(X86 *RECOMP_CTX c) {
    {   /* 009a6e3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6e3f RET */
}
__attribute__((noinline)) void fn_009a6e40(X86 *RECOMP_CTX c) {
    {   /* 009a6e40 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e45 PUSH 0xa13790 */
        uint32_t v_ = 0xa13790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce30u;  /* 009a6e4a MOV ECX,0xadce30 */
    {   /* 009a6e4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6e4fu; recomp_jump(c, 0x9a6e54u); return;
}
__attribute__((noinline)) void fn_009a6e54(X86 *RECOMP_CTX c) {
    {   /* 009a6e54 PUSH 0x9e16f0 */
        uint32_t v_ = 0x9e16f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6e59u; recomp_jump(c, 0x9a6e5eu); return;
}
__attribute__((noinline)) void fn_009a6e5e(X86 *RECOMP_CTX c) {
    {   /* 009a6e5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6e5f RET */
}
__attribute__((noinline)) void fn_009a6e60(X86 *RECOMP_CTX c) {
    {   /* 009a6e60 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e65 PUSH 0xa137a8 */
        uint32_t v_ = 0xa137a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbf8u;  /* 009a6e6a MOV ECX,0xadcbf8 */
    {   /* 009a6e6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6e6fu; recomp_jump(c, 0x9a6e74u); return;
}
__attribute__((noinline)) void fn_009a6e74(X86 *RECOMP_CTX c) {
    {   /* 009a6e74 PUSH 0x9e1700 */
        uint32_t v_ = 0x9e1700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6e79u; recomp_jump(c, 0x9a6e7eu); return;
}
__attribute__((noinline)) void fn_009a6e7e(X86 *RECOMP_CTX c) {
    {   /* 009a6e7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6e7f RET */
}
__attribute__((noinline)) void fn_009a6e80(X86 *RECOMP_CTX c) {
    {   /* 009a6e80 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e85 PUSH 0xa137c0 */
        uint32_t v_ = 0xa137c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0d0u;  /* 009a6e8a MOV ECX,0xadd0d0 */
    {   /* 009a6e8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6e8fu; recomp_jump(c, 0x9a6e94u); return;
}
__attribute__((noinline)) void fn_009a6e94(X86 *RECOMP_CTX c) {
    {   /* 009a6e94 PUSH 0x9e1710 */
        uint32_t v_ = 0x9e1710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6e99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6e9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6e99u; recomp_jump(c, 0x9a6e9eu); return;
}
__attribute__((noinline)) void fn_009a6e9e(X86 *RECOMP_CTX c) {
    {   /* 009a6e9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6e9f RET */
}
__attribute__((noinline)) void fn_009a6ea0(X86 *RECOMP_CTX c) {
    {   /* 009a6ea0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ea5 PUSH 0xa137d4 */
        uint32_t v_ = 0xa137d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0c0u;  /* 009a6eaa MOV ECX,0xadd0c0 */
    {   /* 009a6eaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6eb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6eafu; recomp_jump(c, 0x9a6eb4u); return;
}
__attribute__((noinline)) void fn_009a6eb4(X86 *RECOMP_CTX c) {
    {   /* 009a6eb4 PUSH 0x9e1720 */
        uint32_t v_ = 0x9e1720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6eb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6ebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6eb9u; recomp_jump(c, 0x9a6ebeu); return;
}
__attribute__((noinline)) void fn_009a6ebe(X86 *RECOMP_CTX c) {
    {   /* 009a6ebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6ebf RET */
}
__attribute__((noinline)) void fn_009a6ec0(X86 *RECOMP_CTX c) {
    {   /* 009a6ec0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ec5 PUSH 0xa137ec */
        uint32_t v_ = 0xa137ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbc8u;  /* 009a6eca MOV ECX,0xadcbc8 */
    {   /* 009a6ecf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6ed4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6ecfu; recomp_jump(c, 0x9a6ed4u); return;
}
__attribute__((noinline)) void fn_009a6ed4(X86 *RECOMP_CTX c) {
    {   /* 009a6ed4 PUSH 0x9e1730 */
        uint32_t v_ = 0x9e1730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ed9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6edeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6ed9u; recomp_jump(c, 0x9a6edeu); return;
}
__attribute__((noinline)) void fn_009a6ede(X86 *RECOMP_CTX c) {
    {   /* 009a6ede POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6edf RET */
}
__attribute__((noinline)) void fn_009a6ee0(X86 *RECOMP_CTX c) {
    {   /* 009a6ee0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ee5 PUSH 0xa13808 */
        uint32_t v_ = 0xa13808u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc60u;  /* 009a6eea MOV ECX,0xadcc60 */
    {   /* 009a6eef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6ef4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6eefu; recomp_jump(c, 0x9a6ef4u); return;
}
__attribute__((noinline)) void fn_009a6ef4(X86 *RECOMP_CTX c) {
    {   /* 009a6ef4 PUSH 0x9e1740 */
        uint32_t v_ = 0x9e1740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6efeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6ef9u; recomp_jump(c, 0x9a6efeu); return;
}
__attribute__((noinline)) void fn_009a6efe(X86 *RECOMP_CTX c) {
    {   /* 009a6efe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6eff RET */
}
__attribute__((noinline)) void fn_009a6f00(X86 *RECOMP_CTX c) {
    {   /* 009a6f00 PUSH 0xc1200000 */
        uint32_t v_ = 0xc1200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f05 PUSH 0xa13824 */
        uint32_t v_ = 0xa13824u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0f8u;  /* 009a6f0a MOV ECX,0xadd0f8 */
    {   /* 009a6f0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6f0fu; recomp_jump(c, 0x9a6f14u); return;
}
__attribute__((noinline)) void fn_009a6f14(X86 *RECOMP_CTX c) {
    {   /* 009a6f14 PUSH 0x9e1750 */
        uint32_t v_ = 0x9e1750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6f19u; recomp_jump(c, 0x9a6f1eu); return;
}
__attribute__((noinline)) void fn_009a6f1e(X86 *RECOMP_CTX c) {
    {   /* 009a6f1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6f1f RET */
}
__attribute__((noinline)) void fn_009a6f20(X86 *RECOMP_CTX c) {
    {   /* 009a6f20 PUSH 0xc1200000 */
        uint32_t v_ = 0xc1200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f25 PUSH 0xa1383c */
        uint32_t v_ = 0xa1383cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcef8u;  /* 009a6f2a MOV ECX,0xadcef8 */
    {   /* 009a6f2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6f2fu; recomp_jump(c, 0x9a6f34u); return;
}
__attribute__((noinline)) void fn_009a6f34(X86 *RECOMP_CTX c) {
    {   /* 009a6f34 PUSH 0x9e1760 */
        uint32_t v_ = 0x9e1760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6f39u; recomp_jump(c, 0x9a6f3eu); return;
}
__attribute__((noinline)) void fn_009a6f3e(X86 *RECOMP_CTX c) {
    {   /* 009a6f3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6f3f RET */
}
__attribute__((noinline)) void fn_009a6f40(X86 *RECOMP_CTX c) {
    {   /* 009a6f40 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f45 PUSH 0xa13854 */
        uint32_t v_ = 0xa13854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc48u;  /* 009a6f4a MOV ECX,0xadcc48 */
    {   /* 009a6f4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6f4fu; recomp_jump(c, 0x9a6f54u); return;
}
__attribute__((noinline)) void fn_009a6f54(X86 *RECOMP_CTX c) {
    {   /* 009a6f54 PUSH 0x9e1770 */
        uint32_t v_ = 0x9e1770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6f59u; recomp_jump(c, 0x9a6f5eu); return;
}
__attribute__((noinline)) void fn_009a6f5e(X86 *RECOMP_CTX c) {
    {   /* 009a6f5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6f5f RET */
}
__attribute__((noinline)) void fn_009a6f60(X86 *RECOMP_CTX c) {
    {   /* 009a6f60 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f65 PUSH 0xa13864 */
        uint32_t v_ = 0xa13864u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcde0u;  /* 009a6f6a MOV ECX,0xadcde0 */
    {   /* 009a6f6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6f6fu; recomp_jump(c, 0x9a6f74u); return;
}
__attribute__((noinline)) void fn_009a6f74(X86 *RECOMP_CTX c) {
    {   /* 009a6f74 PUSH 0x9e1780 */
        uint32_t v_ = 0x9e1780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6f79u; recomp_jump(c, 0x9a6f7eu); return;
}
__attribute__((noinline)) void fn_009a6f7e(X86 *RECOMP_CTX c) {
    {   /* 009a6f7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6f7f RET */
}
__attribute__((noinline)) void fn_009a6f80(X86 *RECOMP_CTX c) {
    {   /* 009a6f80 PUSH 0xc2a00000 */
        uint32_t v_ = 0xc2a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f85 PUSH 0xa13874 */
        uint32_t v_ = 0xa13874u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcee0u;  /* 009a6f8a MOV ECX,0xadcee0 */
    {   /* 009a6f8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6f8fu; recomp_jump(c, 0x9a6f94u); return;
}
__attribute__((noinline)) void fn_009a6f94(X86 *RECOMP_CTX c) {
    {   /* 009a6f94 PUSH 0x9e1790 */
        uint32_t v_ = 0x9e1790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6f99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6f9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6f99u; recomp_jump(c, 0x9a6f9eu); return;
}
__attribute__((noinline)) void fn_009a6f9e(X86 *RECOMP_CTX c) {
    {   /* 009a6f9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6f9f RET */
}
__attribute__((noinline)) void fn_009a6fa0(X86 *RECOMP_CTX c) {
    {   /* 009a6fa0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6fa5 PUSH 0xa13884 */
        uint32_t v_ = 0xa13884u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd050u;  /* 009a6faa MOV ECX,0xadd050 */
    {   /* 009a6faf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6fb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6fafu; recomp_jump(c, 0x9a6fb4u); return;
}
__attribute__((noinline)) void fn_009a6fb4(X86 *RECOMP_CTX c) {
    {   /* 009a6fb4 PUSH 0x9e17a0 */
        uint32_t v_ = 0x9e17a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6fb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6fbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6fb9u; recomp_jump(c, 0x9a6fbeu); return;
}
__attribute__((noinline)) void fn_009a6fbe(X86 *RECOMP_CTX c) {
    {   /* 009a6fbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6fbf RET */
}
__attribute__((noinline)) void fn_009a6fc0(X86 *RECOMP_CTX c) {
    {   /* 009a6fc0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6fc5 PUSH 0xa13894 */
        uint32_t v_ = 0xa13894u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd50u;  /* 009a6fca MOV ECX,0xadcd50 */
    {   /* 009a6fcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6fd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6fcfu; recomp_jump(c, 0x9a6fd4u); return;
}
__attribute__((noinline)) void fn_009a6fd4(X86 *RECOMP_CTX c) {
    {   /* 009a6fd4 PUSH 0x9e17b0 */
        uint32_t v_ = 0x9e17b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6fd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6fdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6fd9u; recomp_jump(c, 0x9a6fdeu); return;
}
__attribute__((noinline)) void fn_009a6fde(X86 *RECOMP_CTX c) {
    {   /* 009a6fde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6fdf RET */
}
__attribute__((noinline)) void fn_009a6fe0(X86 *RECOMP_CTX c) {
    {   /* 009a6fe0 PUSH 0xbba3d70a */
        uint32_t v_ = 0xbba3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6fe5 PUSH 0xa138a8 */
        uint32_t v_ = 0xa138a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcce8u;  /* 009a6fea MOV ECX,0xadcce8 */
    {   /* 009a6fef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6ff4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a6fefu; recomp_jump(c, 0x9a6ff4u); return;
}
__attribute__((noinline)) void fn_009a6ff4(X86 *RECOMP_CTX c) {
    {   /* 009a6ff4 PUSH 0x9e17c0 */
        uint32_t v_ = 0x9e17c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a6ff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a6ffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a6ff9u; recomp_jump(c, 0x9a6ffeu); return;
}
__attribute__((noinline)) void fn_009a6ffe(X86 *RECOMP_CTX c) {
    {   /* 009a6ffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a6fff RET */
}
__attribute__((noinline)) void fn_009a7000(X86 *RECOMP_CTX c) {
    {   /* 009a7000 PUSH 0xc2480000 */
        uint32_t v_ = 0xc2480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7005 PUSH 0xa138bc */
        uint32_t v_ = 0xa138bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc10u;  /* 009a700a MOV ECX,0xadcc10 */
    {   /* 009a700f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7014u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a700fu; recomp_jump(c, 0x9a7014u); return;
}
__attribute__((noinline)) void fn_009a7014(X86 *RECOMP_CTX c) {
    {   /* 009a7014 PUSH 0x9e17d0 */
        uint32_t v_ = 0x9e17d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a701eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7019u; recomp_jump(c, 0x9a701eu); return;
}
__attribute__((noinline)) void fn_009a701e(X86 *RECOMP_CTX c) {
    {   /* 009a701e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a701f RET */
}
__attribute__((noinline)) void fn_009a7020(X86 *RECOMP_CTX c) {
    {   /* 009a7020 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7025 PUSH 0xa138d4 */
        uint32_t v_ = 0xa138d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf50u;  /* 009a702a MOV ECX,0xadcf50 */
    {   /* 009a702f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7034u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a702fu; recomp_jump(c, 0x9a7034u); return;
}
__attribute__((noinline)) void fn_009a7034(X86 *RECOMP_CTX c) {
    {   /* 009a7034 PUSH 0x9e17e0 */
        uint32_t v_ = 0x9e17e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a703eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7039u; recomp_jump(c, 0x9a703eu); return;
}
__attribute__((noinline)) void fn_009a703e(X86 *RECOMP_CTX c) {
    {   /* 009a703e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a703f RET */
}
__attribute__((noinline)) void fn_009a7040(X86 *RECOMP_CTX c) {
    {   /* 009a7040 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7045 PUSH 0xa138ec */
        uint32_t v_ = 0xa138ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd080u;  /* 009a704a MOV ECX,0xadd080 */
    {   /* 009a704f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7054u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a704fu; recomp_jump(c, 0x9a7054u); return;
}
__attribute__((noinline)) void fn_009a7054(X86 *RECOMP_CTX c) {
    {   /* 009a7054 PUSH 0x9e17f0 */
        uint32_t v_ = 0x9e17f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a705eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7059u; recomp_jump(c, 0x9a705eu); return;
}
__attribute__((noinline)) void fn_009a705e(X86 *RECOMP_CTX c) {
    {   /* 009a705e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a705f RET */
}
__attribute__((noinline)) void fn_009a7060(X86 *RECOMP_CTX c) {
    {   /* 009a7060 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7062 PUSH 0xa13904 */
        uint32_t v_ = 0xa13904u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcdf8u;  /* 009a7067 MOV ECX,0xadcdf8 */
    {   /* 009a706c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7071u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a706cu; recomp_jump(c, 0x9a7071u); return;
}
__attribute__((noinline)) void fn_009a7071(X86 *RECOMP_CTX c) {
    {   /* 009a7071 PUSH 0x9e1800 */
        uint32_t v_ = 0x9e1800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7076 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a707bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7076u; recomp_jump(c, 0x9a707bu); return;
}
__attribute__((noinline)) void fn_009a707b(X86 *RECOMP_CTX c) {
    {   /* 009a707b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a707c RET */
}
__attribute__((noinline)) void fn_009a7080(X86 *RECOMP_CTX c) {
    {   /* 009a7080 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7085 PUSH 0xa13924 */
        uint32_t v_ = 0xa13924u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc68u;  /* 009a708a MOV ECX,0xadcc68 */
    {   /* 009a708f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7094u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a708fu; recomp_jump(c, 0x9a7094u); return;
}
__attribute__((noinline)) void fn_009a7094(X86 *RECOMP_CTX c) {
    {   /* 009a7094 PUSH 0x9e1810 */
        uint32_t v_ = 0x9e1810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a709eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7099u; recomp_jump(c, 0x9a709eu); return;
}
__attribute__((noinline)) void fn_009a709e(X86 *RECOMP_CTX c) {
    {   /* 009a709e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a709f RET */
}
__attribute__((noinline)) void fn_009a70a0(X86 *RECOMP_CTX c) {
    {   /* 009a70a0 PUSH 0x43af0000 */
        uint32_t v_ = 0x43af0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a70a5 PUSH 0xa13938 */
        uint32_t v_ = 0xa13938u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcee8u;  /* 009a70aa MOV ECX,0xadcee8 */
    {   /* 009a70af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a70b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a70afu; recomp_jump(c, 0x9a70b4u); return;
}
__attribute__((noinline)) void fn_009a70b4(X86 *RECOMP_CTX c) {
    {   /* 009a70b4 PUSH 0x9e1820 */
        uint32_t v_ = 0x9e1820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a70b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a70beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a70b9u; recomp_jump(c, 0x9a70beu); return;
}
__attribute__((noinline)) void fn_009a70be(X86 *RECOMP_CTX c) {
    {   /* 009a70be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a70bf RET */
}
__attribute__((noinline)) void fn_009a70c0(X86 *RECOMP_CTX c) {
    {   /* 009a70c0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a70c5 PUSH 0xa13958 */
        uint32_t v_ = 0xa13958u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbb0u;  /* 009a70ca MOV ECX,0xadcbb0 */
    {   /* 009a70cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a70d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a70cfu; recomp_jump(c, 0x9a70d4u); return;
}
__attribute__((noinline)) void fn_009a70d4(X86 *RECOMP_CTX c) {
    {   /* 009a70d4 PUSH 0x9e1830 */
        uint32_t v_ = 0x9e1830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a70d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a70deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a70d9u; recomp_jump(c, 0x9a70deu); return;
}
__attribute__((noinline)) void fn_009a70de(X86 *RECOMP_CTX c) {
    {   /* 009a70de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a70df RET */
}
__attribute__((noinline)) void fn_009a70e0(X86 *RECOMP_CTX c) {
    {   /* 009a70e0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a70e2 PUSH 0xa13968 */
        uint32_t v_ = 0xa13968u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbf0u;  /* 009a70e7 MOV ECX,0xadcbf0 */
    {   /* 009a70ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a70f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a70ecu; recomp_jump(c, 0x9a70f1u); return;
}
__attribute__((noinline)) void fn_009a70f1(X86 *RECOMP_CTX c) {
    {   /* 009a70f1 PUSH 0x9e1840 */
        uint32_t v_ = 0x9e1840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a70f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a70fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a70f6u; recomp_jump(c, 0x9a70fbu); return;
}
__attribute__((noinline)) void fn_009a70fb(X86 *RECOMP_CTX c) {
    {   /* 009a70fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a70fc RET */
}
__attribute__((noinline)) void fn_009a7100(X86 *RECOMP_CTX c) {
    {   /* 009a7100 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7102 PUSH 0xa1397c */
        uint32_t v_ = 0xa1397cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd108u;  /* 009a7107 MOV ECX,0xadd108 */
    {   /* 009a710c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7111u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a710cu; recomp_jump(c, 0x9a7111u); return;
}
__attribute__((noinline)) void fn_009a7111(X86 *RECOMP_CTX c) {
    {   /* 009a7111 PUSH 0x9e1850 */
        uint32_t v_ = 0x9e1850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7116 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a711bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7116u; recomp_jump(c, 0x9a711bu); return;
}
__attribute__((noinline)) void fn_009a711b(X86 *RECOMP_CTX c) {
    {   /* 009a711b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a711c RET */
}
__attribute__((noinline)) void fn_009a7120(X86 *RECOMP_CTX c) {
    {   /* 009a7120 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7125 PUSH 0xa13990 */
        uint32_t v_ = 0xa13990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcde8u;  /* 009a712a MOV ECX,0xadcde8 */
    {   /* 009a712f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7134u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a712fu; recomp_jump(c, 0x9a7134u); return;
}
__attribute__((noinline)) void fn_009a7134(X86 *RECOMP_CTX c) {
    {   /* 009a7134 PUSH 0x9e1860 */
        uint32_t v_ = 0x9e1860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a713eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7139u; recomp_jump(c, 0x9a713eu); return;
}
__attribute__((noinline)) void fn_009a713e(X86 *RECOMP_CTX c) {
    {   /* 009a713e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a713f RET */
}
__attribute__((noinline)) void fn_009a7140(X86 *RECOMP_CTX c) {
    {   /* 009a7140 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7142 PUSH 0xa139a4 */
        uint32_t v_ = 0xa139a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd020u;  /* 009a7147 MOV ECX,0xadd020 */
    {   /* 009a714c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7151u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a714cu; recomp_jump(c, 0x9a7151u); return;
}
__attribute__((noinline)) void fn_009a7151(X86 *RECOMP_CTX c) {
    {   /* 009a7151 PUSH 0x9e1870 */
        uint32_t v_ = 0x9e1870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7156 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a715bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7156u; recomp_jump(c, 0x9a715bu); return;
}
__attribute__((noinline)) void fn_009a715b(X86 *RECOMP_CTX c) {
    {   /* 009a715b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a715c RET */
}
__attribute__((noinline)) void fn_009a7160(X86 *RECOMP_CTX c) {
    {   /* 009a7160 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7165 PUSH 0xa139b8 */
        uint32_t v_ = 0xa139b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd08u;  /* 009a716a MOV ECX,0xadcd08 */
    {   /* 009a716f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7174u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a716fu; recomp_jump(c, 0x9a7174u); return;
}
__attribute__((noinline)) void fn_009a7174(X86 *RECOMP_CTX c) {
    {   /* 009a7174 PUSH 0x9e1880 */
        uint32_t v_ = 0x9e1880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a717eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7179u; recomp_jump(c, 0x9a717eu); return;
}
__attribute__((noinline)) void fn_009a717e(X86 *RECOMP_CTX c) {
    {   /* 009a717e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a717f RET */
}
__attribute__((noinline)) void fn_009a7180(X86 *RECOMP_CTX c) {
    {   /* 009a7180 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7185 PUSH 0xa139cc */
        uint32_t v_ = 0xa139ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce88u;  /* 009a718a MOV ECX,0xadce88 */
    {   /* 009a718f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7194u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a718fu; recomp_jump(c, 0x9a7194u); return;
}
__attribute__((noinline)) void fn_009a7194(X86 *RECOMP_CTX c) {
    {   /* 009a7194 PUSH 0x9e1890 */
        uint32_t v_ = 0x9e1890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a719eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7199u; recomp_jump(c, 0x9a719eu); return;
}
__attribute__((noinline)) void fn_009a719e(X86 *RECOMP_CTX c) {
    {   /* 009a719e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a719f RET */
}
__attribute__((noinline)) void fn_009a71a0(X86 *RECOMP_CTX c) {
    {   /* 009a71a0 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a71a5 PUSH 0xa139e0 */
        uint32_t v_ = 0xa139e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd30u;  /* 009a71aa MOV ECX,0xadcd30 */
    {   /* 009a71af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a71b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a71afu; recomp_jump(c, 0x9a71b4u); return;
}
__attribute__((noinline)) void fn_009a71b4(X86 *RECOMP_CTX c) {
    {   /* 009a71b4 PUSH 0x9e18a0 */
        uint32_t v_ = 0x9e18a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a71b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a71beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a71b9u; recomp_jump(c, 0x9a71beu); return;
}
__attribute__((noinline)) void fn_009a71be(X86 *RECOMP_CTX c) {
    {   /* 009a71be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a71bf RET */
}
__attribute__((noinline)) void fn_009a71c0(X86 *RECOMP_CTX c) {
    {   /* 009a71c0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a71c2 PUSH 0xa139f4 */
        uint32_t v_ = 0xa139f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf78u;  /* 009a71c7 MOV ECX,0xadcf78 */
    {   /* 009a71cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a71d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a71ccu; recomp_jump(c, 0x9a71d1u); return;
}
__attribute__((noinline)) void fn_009a71d1(X86 *RECOMP_CTX c) {
    {   /* 009a71d1 PUSH 0x9e18b0 */
        uint32_t v_ = 0x9e18b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a71d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a71dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a71d6u; recomp_jump(c, 0x9a71dbu); return;
}
__attribute__((noinline)) void fn_009a71db(X86 *RECOMP_CTX c) {
    {   /* 009a71db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a71dc RET */
}
__attribute__((noinline)) void fn_009a71e0(X86 *RECOMP_CTX c) {
    {   /* 009a71e0 PUSH 0x457a0000 */
        uint32_t v_ = 0x457a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a71e5 PUSH 0xa13a04 */
        uint32_t v_ = 0xa13a04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc18u;  /* 009a71ea MOV ECX,0xadcc18 */
    {   /* 009a71ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a71f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a71efu; recomp_jump(c, 0x9a71f4u); return;
}
__attribute__((noinline)) void fn_009a71f4(X86 *RECOMP_CTX c) {
    {   /* 009a71f4 PUSH 0x9e18c0 */
        uint32_t v_ = 0x9e18c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a71f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a71feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a71f9u; recomp_jump(c, 0x9a71feu); return;
}
__attribute__((noinline)) void fn_009a71fe(X86 *RECOMP_CTX c) {
    {   /* 009a71fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a71ff RET */
}
__attribute__((noinline)) void fn_009a7200(X86 *RECOMP_CTX c) {
    {   /* 009a7200 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7205 PUSH 0xa13a20 */
        uint32_t v_ = 0xa13a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf10u;  /* 009a720a MOV ECX,0xadcf10 */
    {   /* 009a720f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7214u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a720fu; recomp_jump(c, 0x9a7214u); return;
}
__attribute__((noinline)) void fn_009a7214(X86 *RECOMP_CTX c) {
    {   /* 009a7214 PUSH 0x9e18d0 */
        uint32_t v_ = 0x9e18d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a721eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7219u; recomp_jump(c, 0x9a721eu); return;
}
__attribute__((noinline)) void fn_009a721e(X86 *RECOMP_CTX c) {
    {   /* 009a721e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a721f RET */
}
__attribute__((noinline)) void fn_009a7220(X86 *RECOMP_CTX c) {
    {   /* 009a7220 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7225 PUSH 0xa13a48 */
        uint32_t v_ = 0xa13a48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce78u;  /* 009a722a MOV ECX,0xadce78 */
    {   /* 009a722f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7234u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a722fu; recomp_jump(c, 0x9a7234u); return;
}
__attribute__((noinline)) void fn_009a7234(X86 *RECOMP_CTX c) {
    {   /* 009a7234 PUSH 0x9e18e0 */
        uint32_t v_ = 0x9e18e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7239 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a723eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7239u; recomp_jump(c, 0x9a723eu); return;
}
__attribute__((noinline)) void fn_009a723e(X86 *RECOMP_CTX c) {
    {   /* 009a723e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a723f RET */
}
__attribute__((noinline)) void fn_009a7240(X86 *RECOMP_CTX c) {
    {   /* 009a7240 PUSH 0x42700000 */
        uint32_t v_ = 0x42700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7245 PUSH 0xa13a78 */
        uint32_t v_ = 0xa13a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadced8u;  /* 009a724a MOV ECX,0xadced8 */
    {   /* 009a724f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7254u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a724fu; recomp_jump(c, 0x9a7254u); return;
}
__attribute__((noinline)) void fn_009a7254(X86 *RECOMP_CTX c) {
    {   /* 009a7254 PUSH 0x9e18f0 */
        uint32_t v_ = 0x9e18f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a725eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7259u; recomp_jump(c, 0x9a725eu); return;
}
__attribute__((noinline)) void fn_009a725e(X86 *RECOMP_CTX c) {
    {   /* 009a725e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a725f RET */
}
__attribute__((noinline)) void fn_009a7260(X86 *RECOMP_CTX c) {
    {   /* 009a7260 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7265 PUSH 0xa13a98 */
        uint32_t v_ = 0xa13a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadccd0u;  /* 009a726a MOV ECX,0xadccd0 */
    {   /* 009a726f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7274u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a726fu; recomp_jump(c, 0x9a7274u); return;
}
__attribute__((noinline)) void fn_009a7274(X86 *RECOMP_CTX c) {
    {   /* 009a7274 PUSH 0x9e1900 */
        uint32_t v_ = 0x9e1900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7279 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a727eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7279u; recomp_jump(c, 0x9a727eu); return;
}
__attribute__((noinline)) void fn_009a727e(X86 *RECOMP_CTX c) {
    {   /* 009a727e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a727f RET */
}
__attribute__((noinline)) void fn_009a7280(X86 *RECOMP_CTX c) {
    {   /* 009a7280 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7285 PUSH 0xa13ac0 */
        uint32_t v_ = 0xa13ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce00u;  /* 009a728a MOV ECX,0xadce00 */
    {   /* 009a728f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7294u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a728fu; recomp_jump(c, 0x9a7294u); return;
}
__attribute__((noinline)) void fn_009a7294(X86 *RECOMP_CTX c) {
    {   /* 009a7294 PUSH 0x9e1910 */
        uint32_t v_ = 0x9e1910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7299 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a729eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7299u; recomp_jump(c, 0x9a729eu); return;
}
__attribute__((noinline)) void fn_009a729e(X86 *RECOMP_CTX c) {
    {   /* 009a729e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a729f RET */
}
__attribute__((noinline)) void fn_009a72a0(X86 *RECOMP_CTX c) {
    {   /* 009a72a0 PUSH 0x44480000 */
        uint32_t v_ = 0x44480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a72a5 PUSH 0xa13ae0 */
        uint32_t v_ = 0xa13ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbb8u;  /* 009a72aa MOV ECX,0xadcbb8 */
    {   /* 009a72af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a72b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a72afu; recomp_jump(c, 0x9a72b4u); return;
}
__attribute__((noinline)) void fn_009a72b4(X86 *RECOMP_CTX c) {
    {   /* 009a72b4 PUSH 0x9e1920 */
        uint32_t v_ = 0x9e1920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a72b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a72beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a72b9u; recomp_jump(c, 0x9a72beu); return;
}
__attribute__((noinline)) void fn_009a72be(X86 *RECOMP_CTX c) {
    {   /* 009a72be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a72bf RET */
}
__attribute__((noinline)) void fn_009a72c0(X86 *RECOMP_CTX c) {
    {   /* 009a72c0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a72c5 PUSH 0xa13b00 */
        uint32_t v_ = 0xa13b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc20u;  /* 009a72ca MOV ECX,0xadcc20 */
    {   /* 009a72cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a72d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a72cfu; recomp_jump(c, 0x9a72d4u); return;
}
__attribute__((noinline)) void fn_009a72d4(X86 *RECOMP_CTX c) {
    {   /* 009a72d4 PUSH 0x9e1930 */
        uint32_t v_ = 0x9e1930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a72d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a72deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a72d9u; recomp_jump(c, 0x9a72deu); return;
}
__attribute__((noinline)) void fn_009a72de(X86 *RECOMP_CTX c) {
    {   /* 009a72de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a72df RET */
}
__attribute__((noinline)) void fn_009a72e0(X86 *RECOMP_CTX c) {
    {   /* 009a72e0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a72e5 PUSH 0xa13b1c */
        uint32_t v_ = 0xa13b1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbe8u;  /* 009a72ea MOV ECX,0xadcbe8 */
    {   /* 009a72ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a72f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a72efu; recomp_jump(c, 0x9a72f4u); return;
}
__attribute__((noinline)) void fn_009a72f4(X86 *RECOMP_CTX c) {
    {   /* 009a72f4 PUSH 0x9e1940 */
        uint32_t v_ = 0x9e1940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a72f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a72feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a72f9u; recomp_jump(c, 0x9a72feu); return;
}
__attribute__((noinline)) void fn_009a72fe(X86 *RECOMP_CTX c) {
    {   /* 009a72fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a72ff RET */
}
__attribute__((noinline)) void fn_009a7300(X86 *RECOMP_CTX c) {
    {   /* 009a7300 PUSH 0x453b8000 */
        uint32_t v_ = 0x453b8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7305 PUSH 0xa13b34 */
        uint32_t v_ = 0xa13b34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0e0u;  /* 009a730a MOV ECX,0xadd0e0 */
    {   /* 009a730f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7314u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a730fu; recomp_jump(c, 0x9a7314u); return;
}
__attribute__((noinline)) void fn_009a7314(X86 *RECOMP_CTX c) {
    {   /* 009a7314 PUSH 0x9e1950 */
        uint32_t v_ = 0x9e1950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7319 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a731eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7319u; recomp_jump(c, 0x9a731eu); return;
}
__attribute__((noinline)) void fn_009a731e(X86 *RECOMP_CTX c) {
    {   /* 009a731e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a731f RET */
}
__attribute__((noinline)) void fn_009a7320(X86 *RECOMP_CTX c) {
    {   /* 009a7320 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7325 PUSH 0xa13b58 */
        uint32_t v_ = 0xa13b58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce68u;  /* 009a732a MOV ECX,0xadce68 */
    {   /* 009a732f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7334u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a732fu; recomp_jump(c, 0x9a7334u); return;
}
__attribute__((noinline)) void fn_009a7334(X86 *RECOMP_CTX c) {
    {   /* 009a7334 PUSH 0x9e1960 */
        uint32_t v_ = 0x9e1960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a733eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7339u; recomp_jump(c, 0x9a733eu); return;
}
__attribute__((noinline)) void fn_009a733e(X86 *RECOMP_CTX c) {
    {   /* 009a733e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a733f RET */
}
__attribute__((noinline)) void fn_009a7340(X86 *RECOMP_CTX c) {
    {   /* 009a7340 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7345 PUSH 0xa13b74 */
        uint32_t v_ = 0xa13b74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcba0u;  /* 009a734a MOV ECX,0xadcba0 */
    {   /* 009a734f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7354u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a734fu; recomp_jump(c, 0x9a7354u); return;
}
__attribute__((noinline)) void fn_009a7354(X86 *RECOMP_CTX c) {
    {   /* 009a7354 PUSH 0x9e1970 */
        uint32_t v_ = 0x9e1970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a735eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7359u; recomp_jump(c, 0x9a735eu); return;
}
__attribute__((noinline)) void fn_009a735e(X86 *RECOMP_CTX c) {
    {   /* 009a735e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a735f RET */
}
__attribute__((noinline)) void fn_009a7360(X86 *RECOMP_CTX c) {
    {   /* 009a7360 PUSH 0x43c80000 */
        uint32_t v_ = 0x43c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7365 PUSH 0xa13b90 */
        uint32_t v_ = 0xa13b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce90u;  /* 009a736a MOV ECX,0xadce90 */
    {   /* 009a736f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7374u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a736fu; recomp_jump(c, 0x9a7374u); return;
}
__attribute__((noinline)) void fn_009a7374(X86 *RECOMP_CTX c) {
    {   /* 009a7374 PUSH 0x9e1980 */
        uint32_t v_ = 0x9e1980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a737eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7379u; recomp_jump(c, 0x9a737eu); return;
}
__attribute__((noinline)) void fn_009a737e(X86 *RECOMP_CTX c) {
    {   /* 009a737e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a737f RET */
}
__attribute__((noinline)) void fn_009a7380(X86 *RECOMP_CTX c) {
    {   /* 009a7380 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7382 PUSH 0xa13bb8 */
        uint32_t v_ = 0xa13bb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcdf0u;  /* 009a7387 MOV ECX,0xadcdf0 */
    {   /* 009a738c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7391u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a738cu; recomp_jump(c, 0x9a7391u); return;
}
__attribute__((noinline)) void fn_009a7391(X86 *RECOMP_CTX c) {
    {   /* 009a7391 PUSH 0x9e1990 */
        uint32_t v_ = 0x9e1990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7396 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a739bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7396u; recomp_jump(c, 0x9a739bu); return;
}
__attribute__((noinline)) void fn_009a739b(X86 *RECOMP_CTX c) {
    {   /* 009a739b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a739c RET */
}
__attribute__((noinline)) void fn_009a73a0(X86 *RECOMP_CTX c) {
    {   /* 009a73a0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a73a5 PUSH 0xa13bd4 */
        uint32_t v_ = 0xa13bd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcec8u;  /* 009a73aa MOV ECX,0xadcec8 */
    {   /* 009a73af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a73b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a73afu; recomp_jump(c, 0x9a73b4u); return;
}
__attribute__((noinline)) void fn_009a73b4(X86 *RECOMP_CTX c) {
    {   /* 009a73b4 PUSH 0x9e19a0 */
        uint32_t v_ = 0x9e19a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a73b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a73beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a73b9u; recomp_jump(c, 0x9a73beu); return;
}
__attribute__((noinline)) void fn_009a73be(X86 *RECOMP_CTX c) {
    {   /* 009a73be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a73bf RET */
}
__attribute__((noinline)) void fn_009a73c0(X86 *RECOMP_CTX c) {
    {   /* 009a73c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a73c2 PUSH 0xa13bf0 */
        uint32_t v_ = 0xa13bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd038u;  /* 009a73c7 MOV ECX,0xadd038 */
    {   /* 009a73cc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a73d1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a73ccu; recomp_jump(c, 0x9a73d1u); return;
}
__attribute__((noinline)) void fn_009a73d1(X86 *RECOMP_CTX c) {
    {   /* 009a73d1 PUSH 0x9e19b0 */
        uint32_t v_ = 0x9e19b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a73d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a73dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a73d6u; recomp_jump(c, 0x9a73dbu); return;
}
__attribute__((noinline)) void fn_009a73db(X86 *RECOMP_CTX c) {
    {   /* 009a73db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a73dc RET */
}
__attribute__((noinline)) void fn_009a73e0(X86 *RECOMP_CTX c) {
    {   /* 009a73e0 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a73e5 PUSH 0xa13c0c */
        uint32_t v_ = 0xa13c0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd100u;  /* 009a73ea MOV ECX,0xadd100 */
    {   /* 009a73ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a73f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a73efu; recomp_jump(c, 0x9a73f4u); return;
}
__attribute__((noinline)) void fn_009a73f4(X86 *RECOMP_CTX c) {
    {   /* 009a73f4 PUSH 0x9e19c0 */
        uint32_t v_ = 0x9e19c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a73f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a73feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a73f9u; recomp_jump(c, 0x9a73feu); return;
}
__attribute__((noinline)) void fn_009a73fe(X86 *RECOMP_CTX c) {
    {   /* 009a73fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a73ff RET */
}
__attribute__((noinline)) void fn_009a7400(X86 *RECOMP_CTX c) {
    {   /* 009a7400 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7402 PUSH 0xa13c28 */
        uint32_t v_ = 0xa13c28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd00u;  /* 009a7407 MOV ECX,0xadcd00 */
    {   /* 009a740c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7411u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a740cu; recomp_jump(c, 0x9a7411u); return;
}
__attribute__((noinline)) void fn_009a7411(X86 *RECOMP_CTX c) {
    {   /* 009a7411 PUSH 0x9e19d0 */
        uint32_t v_ = 0x9e19d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7416 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a741bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7416u; recomp_jump(c, 0x9a741bu); return;
}
__attribute__((noinline)) void fn_009a741b(X86 *RECOMP_CTX c) {
    {   /* 009a741b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a741c RET */
}
__attribute__((noinline)) void fn_009a7420(X86 *RECOMP_CTX c) {
    {   /* 009a7420 PUSH 0xc0400000 */
        uint32_t v_ = 0xc0400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7425 PUSH 0xa13c40 */
        uint32_t v_ = 0xa13c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd148u;  /* 009a742a MOV ECX,0xadd148 */
    {   /* 009a742f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7434u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a742fu; recomp_jump(c, 0x9a7434u); return;
}
__attribute__((noinline)) void fn_009a7434(X86 *RECOMP_CTX c) {
    {   /* 009a7434 PUSH 0x9e19e0 */
        uint32_t v_ = 0x9e19e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a743eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7439u; recomp_jump(c, 0x9a743eu); return;
}
__attribute__((noinline)) void fn_009a743e(X86 *RECOMP_CTX c) {
    {   /* 009a743e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a743f RET */
}
__attribute__((noinline)) void fn_009a7440(X86 *RECOMP_CTX c) {
    {   /* 009a7440 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7442 PUSH 0xa13c58 */
        uint32_t v_ = 0xa13c58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc78u;  /* 009a7447 MOV ECX,0xadcc78 */
    {   /* 009a744c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7451u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a744cu; recomp_jump(c, 0x9a7451u); return;
}
__attribute__((noinline)) void fn_009a7451(X86 *RECOMP_CTX c) {
    {   /* 009a7451 PUSH 0x9e19f0 */
        uint32_t v_ = 0x9e19f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7456 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a745bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7456u; recomp_jump(c, 0x9a745bu); return;
}
__attribute__((noinline)) void fn_009a745b(X86 *RECOMP_CTX c) {
    {   /* 009a745b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a745c RET */
}
__attribute__((noinline)) void fn_009a7460(X86 *RECOMP_CTX c) {
    {   /* 009a7460 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7465 PUSH 0xa13c6c */
        uint32_t v_ = 0xa13c6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcef0u;  /* 009a746a MOV ECX,0xadcef0 */
    {   /* 009a746f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7474u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a746fu; recomp_jump(c, 0x9a7474u); return;
}
__attribute__((noinline)) void fn_009a7474(X86 *RECOMP_CTX c) {
    {   /* 009a7474 PUSH 0x9e1a00 */
        uint32_t v_ = 0x9e1a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a747eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7479u; recomp_jump(c, 0x9a747eu); return;
}
__attribute__((noinline)) void fn_009a747e(X86 *RECOMP_CTX c) {
    {   /* 009a747e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a747f RET */
}
__attribute__((noinline)) void fn_009a7480(X86 *RECOMP_CTX c) {
    {   /* 009a7480 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7485 PUSH 0xa13c80 */
        uint32_t v_ = 0xa13c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcff8u;  /* 009a748a MOV ECX,0xadcff8 */
    {   /* 009a748f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7494u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a748fu; recomp_jump(c, 0x9a7494u); return;
}
__attribute__((noinline)) void fn_009a7494(X86 *RECOMP_CTX c) {
    {   /* 009a7494 PUSH 0x9e1a10 */
        uint32_t v_ = 0x9e1a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7499 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a749eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7499u; recomp_jump(c, 0x9a749eu); return;
}
__attribute__((noinline)) void fn_009a749e(X86 *RECOMP_CTX c) {
    {   /* 009a749e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a749f RET */
}
__attribute__((noinline)) void fn_009a74a0(X86 *RECOMP_CTX c) {
    {   /* 009a74a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a74a2 PUSH 0xa13c94 */
        uint32_t v_ = 0xa13c94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd028u;  /* 009a74a7 MOV ECX,0xadd028 */
    {   /* 009a74ac CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a74b1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a74acu; recomp_jump(c, 0x9a74b1u); return;
}
__attribute__((noinline)) void fn_009a74b1(X86 *RECOMP_CTX c) {
    {   /* 009a74b1 PUSH 0x9e1a20 */
        uint32_t v_ = 0x9e1a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a74b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a74bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a74b6u; recomp_jump(c, 0x9a74bbu); return;
}
__attribute__((noinline)) void fn_009a74bb(X86 *RECOMP_CTX c) {
    {   /* 009a74bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a74bc RET */
}
__attribute__((noinline)) void fn_009a74c0(X86 *RECOMP_CTX c) {
    {   /* 009a74c0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a74c5 PUSH 0xa13ca4 */
        uint32_t v_ = 0xa13ca4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd18u;  /* 009a74ca MOV ECX,0xadcd18 */
    {   /* 009a74cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a74d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a74cfu; recomp_jump(c, 0x9a74d4u); return;
}
__attribute__((noinline)) void fn_009a74d4(X86 *RECOMP_CTX c) {
    {   /* 009a74d4 PUSH 0x9e1a30 */
        uint32_t v_ = 0x9e1a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a74d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a74deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a74d9u; recomp_jump(c, 0x9a74deu); return;
}
__attribute__((noinline)) void fn_009a74de(X86 *RECOMP_CTX c) {
    {   /* 009a74de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a74df RET */
}
__attribute__((noinline)) void fn_009a74e0(X86 *RECOMP_CTX c) {
    {   /* 009a74e0 PUSH 0x42960000 */
        uint32_t v_ = 0x42960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a74e5 PUSH 0xa13cbc */
        uint32_t v_ = 0xa13cbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf90u;  /* 009a74ea MOV ECX,0xadcf90 */
    {   /* 009a74ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a74f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a74efu; recomp_jump(c, 0x9a74f4u); return;
}
__attribute__((noinline)) void fn_009a74f4(X86 *RECOMP_CTX c) {
    {   /* 009a74f4 PUSH 0x9e1a40 */
        uint32_t v_ = 0x9e1a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a74f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a74feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a74f9u; recomp_jump(c, 0x9a74feu); return;
}
__attribute__((noinline)) void fn_009a74fe(X86 *RECOMP_CTX c) {
    {   /* 009a74fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a74ff RET */
}
__attribute__((noinline)) void fn_009a7500(X86 *RECOMP_CTX c) {
    {   /* 009a7500 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7505 PUSH 0xa13cd4 */
        uint32_t v_ = 0xa13cd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd008u;  /* 009a750a MOV ECX,0xadd008 */
    {   /* 009a750f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7514u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a750fu; recomp_jump(c, 0x9a7514u); return;
}
__attribute__((noinline)) void fn_009a7514(X86 *RECOMP_CTX c) {
    {   /* 009a7514 PUSH 0x9e1a50 */
        uint32_t v_ = 0x9e1a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a751eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7519u; recomp_jump(c, 0x9a751eu); return;
}
__attribute__((noinline)) void fn_009a751e(X86 *RECOMP_CTX c) {
    {   /* 009a751e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a751f RET */
}
__attribute__((noinline)) void fn_009a7520(X86 *RECOMP_CTX c) {
    {   /* 009a7520 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7525 PUSH 0xa13ce4 */
        uint32_t v_ = 0xa13ce4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfd0u;  /* 009a752a MOV ECX,0xadcfd0 */
    {   /* 009a752f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7534u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a752fu; recomp_jump(c, 0x9a7534u); return;
}
__attribute__((noinline)) void fn_009a7534(X86 *RECOMP_CTX c) {
    {   /* 009a7534 PUSH 0x9e1a60 */
        uint32_t v_ = 0x9e1a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a753eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7539u; recomp_jump(c, 0x9a753eu); return;
}
__attribute__((noinline)) void fn_009a753e(X86 *RECOMP_CTX c) {
    {   /* 009a753e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a753f RET */
}
__attribute__((noinline)) void fn_009a7540(X86 *RECOMP_CTX c) {
    {   /* 009a7540 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7545 PUSH 0xa13cf4 */
        uint32_t v_ = 0xa13cf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd140u;  /* 009a754a MOV ECX,0xadd140 */
    {   /* 009a754f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7554u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a754fu; recomp_jump(c, 0x9a7554u); return;
}
__attribute__((noinline)) void fn_009a7554(X86 *RECOMP_CTX c) {
    {   /* 009a7554 PUSH 0x9e1a70 */
        uint32_t v_ = 0x9e1a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a755eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7559u; recomp_jump(c, 0x9a755eu); return;
}
__attribute__((noinline)) void fn_009a755e(X86 *RECOMP_CTX c) {
    {   /* 009a755e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a755f RET */
}
__attribute__((noinline)) void fn_009a7560(X86 *RECOMP_CTX c) {
    {   /* 009a7560 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7565 PUSH 0xa13d04 */
        uint32_t v_ = 0xa13d04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd058u;  /* 009a756a MOV ECX,0xadd058 */
    {   /* 009a756f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7574u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a756fu; recomp_jump(c, 0x9a7574u); return;
}
__attribute__((noinline)) void fn_009a7574(X86 *RECOMP_CTX c) {
    {   /* 009a7574 PUSH 0x9e1a80 */
        uint32_t v_ = 0x9e1a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a757eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7579u; recomp_jump(c, 0x9a757eu); return;
}
__attribute__((noinline)) void fn_009a757e(X86 *RECOMP_CTX c) {
    {   /* 009a757e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a757f RET */
}
__attribute__((noinline)) void fn_009a7580(X86 *RECOMP_CTX c) {
    {   /* 009a7580 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7585 PUSH 0xa13d14 */
        uint32_t v_ = 0xa13d14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadccb0u;  /* 009a758a MOV ECX,0xadccb0 */
    {   /* 009a758f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7594u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a758fu; recomp_jump(c, 0x9a7594u); return;
}
__attribute__((noinline)) void fn_009a7594(X86 *RECOMP_CTX c) {
    {   /* 009a7594 PUSH 0x9e1a90 */
        uint32_t v_ = 0x9e1a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7599 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a759eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7599u; recomp_jump(c, 0x9a759eu); return;
}
__attribute__((noinline)) void fn_009a759e(X86 *RECOMP_CTX c) {
    {   /* 009a759e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a759f RET */
}
__attribute__((noinline)) void fn_009a75a0(X86 *RECOMP_CTX c) {
    {   /* 009a75a0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a75a5 PUSH 0xa13d24 */
        uint32_t v_ = 0xa13d24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb98u;  /* 009a75aa MOV ECX,0xadcb98 */
    {   /* 009a75af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a75b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a75afu; recomp_jump(c, 0x9a75b4u); return;
}
__attribute__((noinline)) void fn_009a75b4(X86 *RECOMP_CTX c) {
    {   /* 009a75b4 PUSH 0x9e1aa0 */
        uint32_t v_ = 0x9e1aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a75b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a75beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a75b9u; recomp_jump(c, 0x9a75beu); return;
}
__attribute__((noinline)) void fn_009a75be(X86 *RECOMP_CTX c) {
    {   /* 009a75be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a75bf RET */
}
__attribute__((noinline)) void fn_009a75c0(X86 *RECOMP_CTX c) {
    {   /* 009a75c0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a75c5 PUSH 0xa13d34 */
        uint32_t v_ = 0xa13d34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcea8u;  /* 009a75ca MOV ECX,0xadcea8 */
    {   /* 009a75cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a75d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a75cfu; recomp_jump(c, 0x9a75d4u); return;
}
__attribute__((noinline)) void fn_009a75d4(X86 *RECOMP_CTX c) {
    {   /* 009a75d4 PUSH 0x9e1ab0 */
        uint32_t v_ = 0x9e1ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a75d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a75deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a75d9u; recomp_jump(c, 0x9a75deu); return;
}
__attribute__((noinline)) void fn_009a75de(X86 *RECOMP_CTX c) {
    {   /* 009a75de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a75df RET */
}
__attribute__((noinline)) void fn_009a75e0(X86 *RECOMP_CTX c) {
    {   /* 009a75e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a75e2 PUSH 0xa13d44 */
        uint32_t v_ = 0xa13d44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf60u;  /* 009a75e7 MOV ECX,0xadcf60 */
    {   /* 009a75ec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a75f1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a75ecu; recomp_jump(c, 0x9a75f1u); return;
}
__attribute__((noinline)) void fn_009a75f1(X86 *RECOMP_CTX c) {
    {   /* 009a75f1 PUSH 0x9e1ac0 */
        uint32_t v_ = 0x9e1ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a75f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a75fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a75f6u; recomp_jump(c, 0x9a75fbu); return;
}
__attribute__((noinline)) void fn_009a75fb(X86 *RECOMP_CTX c) {
    {   /* 009a75fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a75fc RET */
}
__attribute__((noinline)) void fn_009a7600(X86 *RECOMP_CTX c) {
    {   /* 009a7600 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7602 PUSH 0xa13d54 */
        uint32_t v_ = 0xa13d54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce40u;  /* 009a7607 MOV ECX,0xadce40 */
    {   /* 009a760c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7611u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a760cu; recomp_jump(c, 0x9a7611u); return;
}
__attribute__((noinline)) void fn_009a7611(X86 *RECOMP_CTX c) {
    {   /* 009a7611 PUSH 0x9e1ad0 */
        uint32_t v_ = 0x9e1ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7616 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a761bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7616u; recomp_jump(c, 0x9a761bu); return;
}
__attribute__((noinline)) void fn_009a761b(X86 *RECOMP_CTX c) {
    {   /* 009a761b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a761c RET */
}
__attribute__((noinline)) void fn_009a7620(X86 *RECOMP_CTX c) {
    {   /* 009a7620 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7622 PUSH 0xa13d64 */
        uint32_t v_ = 0xa13d64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadccf8u;  /* 009a7627 MOV ECX,0xadccf8 */
    {   /* 009a762c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7631u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a762cu; recomp_jump(c, 0x9a7631u); return;
}
__attribute__((noinline)) void fn_009a7631(X86 *RECOMP_CTX c) {
    {   /* 009a7631 PUSH 0x9e1ae0 */
        uint32_t v_ = 0x9e1ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7636 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a763bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7636u; recomp_jump(c, 0x9a763bu); return;
}
__attribute__((noinline)) void fn_009a763b(X86 *RECOMP_CTX c) {
    {   /* 009a763b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a763c RET */
}
__attribute__((noinline)) void fn_009a7640(X86 *RECOMP_CTX c) {
    {   /* 009a7640 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7645 PUSH 0xa13d74 */
        uint32_t v_ = 0xa13d74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcca0u;  /* 009a764a MOV ECX,0xadcca0 */
    {   /* 009a764f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7654u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a764fu; recomp_jump(c, 0x9a7654u); return;
}
__attribute__((noinline)) void fn_009a7654(X86 *RECOMP_CTX c) {
    {   /* 009a7654 PUSH 0x9e1af0 */
        uint32_t v_ = 0x9e1af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a765eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7659u; recomp_jump(c, 0x9a765eu); return;
}
__attribute__((noinline)) void fn_009a765e(X86 *RECOMP_CTX c) {
    {   /* 009a765e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a765f RET */
}
__attribute__((noinline)) void fn_009a7660(X86 *RECOMP_CTX c) {
    {   /* 009a7660 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7662 PUSH 0xa13d84 */
        uint32_t v_ = 0xa13d84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd120u;  /* 009a7667 MOV ECX,0xadd120 */
    {   /* 009a766c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7671u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a766cu; recomp_jump(c, 0x9a7671u); return;
}
__attribute__((noinline)) void fn_009a7671(X86 *RECOMP_CTX c) {
    {   /* 009a7671 PUSH 0x9e1b00 */
        uint32_t v_ = 0x9e1b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7676 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a767bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7676u; recomp_jump(c, 0x9a767bu); return;
}
__attribute__((noinline)) void fn_009a767b(X86 *RECOMP_CTX c) {
    {   /* 009a767b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a767c RET */
}
__attribute__((noinline)) void fn_009a7680(X86 *RECOMP_CTX c) {
    {   /* 009a7680 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7685 PUSH 0xa13d94 */
        uint32_t v_ = 0xa13d94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd110u;  /* 009a768a MOV ECX,0xadd110 */
    {   /* 009a768f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7694u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a768fu; recomp_jump(c, 0x9a7694u); return;
}
__attribute__((noinline)) void fn_009a7694(X86 *RECOMP_CTX c) {
    {   /* 009a7694 PUSH 0x9e1b10 */
        uint32_t v_ = 0x9e1b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a769eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7699u; recomp_jump(c, 0x9a769eu); return;
}
__attribute__((noinline)) void fn_009a769e(X86 *RECOMP_CTX c) {
    {   /* 009a769e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a769f RET */
}
__attribute__((noinline)) void fn_009a76a0(X86 *RECOMP_CTX c) {
    {   /* 009a76a0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a76a5 PUSH 0xa13da4 */
        uint32_t v_ = 0xa13da4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc38u;  /* 009a76aa MOV ECX,0xadcc38 */
    {   /* 009a76af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a76b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a76afu; recomp_jump(c, 0x9a76b4u); return;
}
__attribute__((noinline)) void fn_009a76b4(X86 *RECOMP_CTX c) {
    {   /* 009a76b4 PUSH 0x9e1b20 */
        uint32_t v_ = 0x9e1b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a76b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a76beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a76b9u; recomp_jump(c, 0x9a76beu); return;
}
__attribute__((noinline)) void fn_009a76be(X86 *RECOMP_CTX c) {
    {   /* 009a76be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a76bf RET */
}
__attribute__((noinline)) void fn_009a76c0(X86 *RECOMP_CTX c) {
    {   /* 009a76c0 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a76c5 PUSH 0xa13dbc */
        uint32_t v_ = 0xa13dbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf70u;  /* 009a76ca MOV ECX,0xadcf70 */
    {   /* 009a76cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a76d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a76cfu; recomp_jump(c, 0x9a76d4u); return;
}
__attribute__((noinline)) void fn_009a76d4(X86 *RECOMP_CTX c) {
    {   /* 009a76d4 PUSH 0x9e1b30 */
        uint32_t v_ = 0x9e1b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a76d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a76deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a76d9u; recomp_jump(c, 0x9a76deu); return;
}
__attribute__((noinline)) void fn_009a76de(X86 *RECOMP_CTX c) {
    {   /* 009a76de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a76df RET */
}
__attribute__((noinline)) void fn_009a76e0(X86 *RECOMP_CTX c) {
    {   /* 009a76e0 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a76e5 PUSH 0xa13dd4 */
        uint32_t v_ = 0xa13dd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc58u;  /* 009a76ea MOV ECX,0xadcc58 */
    {   /* 009a76ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a76f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a76efu; recomp_jump(c, 0x9a76f4u); return;
}
__attribute__((noinline)) void fn_009a76f4(X86 *RECOMP_CTX c) {
    {   /* 009a76f4 PUSH 0x9e1b40 */
        uint32_t v_ = 0x9e1b40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a76f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a76feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a76f9u; recomp_jump(c, 0x9a76feu); return;
}
__attribute__((noinline)) void fn_009a76fe(X86 *RECOMP_CTX c) {
    {   /* 009a76fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a76ff RET */
}
__attribute__((noinline)) void fn_009a7700(X86 *RECOMP_CTX c) {
    {   /* 009a7700 PUSH 0xba83126f */
        uint32_t v_ = 0xba83126fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7705 PUSH 0xa13de8 */
        uint32_t v_ = 0xa13de8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadccc0u;  /* 009a770a MOV ECX,0xadccc0 */
    {   /* 009a770f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7714u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a770fu; recomp_jump(c, 0x9a7714u); return;
}
__attribute__((noinline)) void fn_009a7714(X86 *RECOMP_CTX c) {
    {   /* 009a7714 PUSH 0x9e1b50 */
        uint32_t v_ = 0x9e1b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a771eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7719u; recomp_jump(c, 0x9a771eu); return;
}
__attribute__((noinline)) void fn_009a771e(X86 *RECOMP_CTX c) {
    {   /* 009a771e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a771f RET */
}
__attribute__((noinline)) void fn_009a7720(X86 *RECOMP_CTX c) {
    {   /* 009a7720 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7725 PUSH 0xa13dfc */
        uint32_t v_ = 0xa13dfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcda0u;  /* 009a772a MOV ECX,0xadcda0 */
    {   /* 009a772f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7734u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a772fu; recomp_jump(c, 0x9a7734u); return;
}
__attribute__((noinline)) void fn_009a7734(X86 *RECOMP_CTX c) {
    {   /* 009a7734 PUSH 0x9e1b60 */
        uint32_t v_ = 0x9e1b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7739 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a773eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7739u; recomp_jump(c, 0x9a773eu); return;
}
__attribute__((noinline)) void fn_009a773e(X86 *RECOMP_CTX c) {
    {   /* 009a773e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a773f RET */
}
__attribute__((noinline)) void fn_009a7740(X86 *RECOMP_CTX c) {
    {   /* 009a7740 PUSH 0xbb03126f */
        uint32_t v_ = 0xbb03126fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7745 PUSH 0xa13e10 */
        uint32_t v_ = 0xa13e10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce70u;  /* 009a774a MOV ECX,0xadce70 */
    {   /* 009a774f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7754u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a774fu; recomp_jump(c, 0x9a7754u); return;
}
__attribute__((noinline)) void fn_009a7754(X86 *RECOMP_CTX c) {
    {   /* 009a7754 PUSH 0x9e1b70 */
        uint32_t v_ = 0x9e1b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a775eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7759u; recomp_jump(c, 0x9a775eu); return;
}
__attribute__((noinline)) void fn_009a775e(X86 *RECOMP_CTX c) {
    {   /* 009a775e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a775f RET */
}
__attribute__((noinline)) void fn_009a7760(X86 *RECOMP_CTX c) {
    {   /* 009a7760 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7762 PUSH 0xa13e24 */
        uint32_t v_ = 0xa13e24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf38u;  /* 009a7767 MOV ECX,0xadcf38 */
    {   /* 009a776c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7771u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a776cu; recomp_jump(c, 0x9a7771u); return;
}
__attribute__((noinline)) void fn_009a7771(X86 *RECOMP_CTX c) {
    {   /* 009a7771 PUSH 0x9e1b80 */
        uint32_t v_ = 0x9e1b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7776 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a777bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7776u; recomp_jump(c, 0x9a777bu); return;
}
__attribute__((noinline)) void fn_009a777b(X86 *RECOMP_CTX c) {
    {   /* 009a777b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a777c RET */
}
__attribute__((noinline)) void fn_009a7780(X86 *RECOMP_CTX c) {
    {   /* 009a7780 PUSH 0x2710 */
        uint32_t v_ = 0x2710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7785 PUSH 0xa13e38 */
        uint32_t v_ = 0xa13e38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadccb8u;  /* 009a778a MOV ECX,0xadccb8 */
    {   /* 009a778f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7794u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a778fu; recomp_jump(c, 0x9a7794u); return;
}
__attribute__((noinline)) void fn_009a7794(X86 *RECOMP_CTX c) {
    {   /* 009a7794 PUSH 0x9e1b90 */
        uint32_t v_ = 0x9e1b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a779eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7799u; recomp_jump(c, 0x9a779eu); return;
}
__attribute__((noinline)) void fn_009a779e(X86 *RECOMP_CTX c) {
    {   /* 009a779e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a779f RET */
}
__attribute__((noinline)) void fn_009a77a0(X86 *RECOMP_CTX c) {
    {   /* 009a77a0 PUSH 0x3fd9999a */
        uint32_t v_ = 0x3fd9999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a77a5 PUSH 0xa13e50 */
        uint32_t v_ = 0xa13e50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd048u;  /* 009a77aa MOV ECX,0xadd048 */
    {   /* 009a77af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a77b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a77afu; recomp_jump(c, 0x9a77b4u); return;
}
__attribute__((noinline)) void fn_009a77b4(X86 *RECOMP_CTX c) {
    {   /* 009a77b4 PUSH 0x9e1ba0 */
        uint32_t v_ = 0x9e1ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a77b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a77beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a77b9u; recomp_jump(c, 0x9a77beu); return;
}
__attribute__((noinline)) void fn_009a77be(X86 *RECOMP_CTX c) {
    {   /* 009a77be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a77bf RET */
}
__attribute__((noinline)) void fn_009a77c0(X86 *RECOMP_CTX c) {
    {   /* 009a77c0 PUSH 0x3e8 */
        uint32_t v_ = 0x3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a77c5 PUSH 0xa13e64 */
        uint32_t v_ = 0xa13e64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce28u;  /* 009a77ca MOV ECX,0xadce28 */
    {   /* 009a77cf CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a77d4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a77cfu; recomp_jump(c, 0x9a77d4u); return;
}
__attribute__((noinline)) void fn_009a77d4(X86 *RECOMP_CTX c) {
    {   /* 009a77d4 PUSH 0x9e1bb0 */
        uint32_t v_ = 0x9e1bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a77d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a77deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a77d9u; recomp_jump(c, 0x9a77deu); return;
}
__attribute__((noinline)) void fn_009a77de(X86 *RECOMP_CTX c) {
    {   /* 009a77de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a77df RET */
}
__attribute__((noinline)) void fn_009a77e0(X86 *RECOMP_CTX c) {
    {   /* 009a77e0 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a77e5 PUSH 0xa13e78 */
        uint32_t v_ = 0xa13e78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfb8u;  /* 009a77ea MOV ECX,0xadcfb8 */
    {   /* 009a77ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a77f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a77efu; recomp_jump(c, 0x9a77f4u); return;
}
__attribute__((noinline)) void fn_009a77f4(X86 *RECOMP_CTX c) {
    {   /* 009a77f4 PUSH 0x9e1bc0 */
        uint32_t v_ = 0x9e1bc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a77f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a77feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a77f9u; recomp_jump(c, 0x9a77feu); return;
}
__attribute__((noinline)) void fn_009a77fe(X86 *RECOMP_CTX c) {
    {   /* 009a77fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a77ff RET */
}
__attribute__((noinline)) void fn_009a7800(X86 *RECOMP_CTX c) {
    {   /* 009a7800 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7802 PUSH 0xa13e8c */
        uint32_t v_ = 0xa13e8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc30u;  /* 009a7807 MOV ECX,0xadcc30 */
    {   /* 009a780c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7811u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a780cu; recomp_jump(c, 0x9a7811u); return;
}
__attribute__((noinline)) void fn_009a7811(X86 *RECOMP_CTX c) {
    {   /* 009a7811 PUSH 0x9e1bd0 */
        uint32_t v_ = 0x9e1bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7816 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a781bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7816u; recomp_jump(c, 0x9a781bu); return;
}
__attribute__((noinline)) void fn_009a781b(X86 *RECOMP_CTX c) {
    {   /* 009a781b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a781c RET */
}
__attribute__((noinline)) void fn_009a7820(X86 *RECOMP_CTX c) {
    {   /* 009a7820 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7822 PUSH 0xa13ea8 */
        uint32_t v_ = 0xa13ea8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfc0u;  /* 009a7827 MOV ECX,0xadcfc0 */
    {   /* 009a782c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7831u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a782cu; recomp_jump(c, 0x9a7831u); return;
}
__attribute__((noinline)) void fn_009a7831(X86 *RECOMP_CTX c) {
    {   /* 009a7831 PUSH 0x9e1be0 */
        uint32_t v_ = 0x9e1be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7836 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a783bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7836u; recomp_jump(c, 0x9a783bu); return;
}
__attribute__((noinline)) void fn_009a783b(X86 *RECOMP_CTX c) {
    {   /* 009a783b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a783c RET */
}
__attribute__((noinline)) void fn_009a7840(X86 *RECOMP_CTX c) {
    {   /* 009a7840 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7842 PUSH 0xa13ec4 */
        uint32_t v_ = 0xa13ec4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadccd8u;  /* 009a7847 MOV ECX,0xadccd8 */
    {   /* 009a784c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7851u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a784cu; recomp_jump(c, 0x9a7851u); return;
}
__attribute__((noinline)) void fn_009a7851(X86 *RECOMP_CTX c) {
    {   /* 009a7851 PUSH 0x9e1bf0 */
        uint32_t v_ = 0x9e1bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7856 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a785bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7856u; recomp_jump(c, 0x9a785bu); return;
}
__attribute__((noinline)) void fn_009a785b(X86 *RECOMP_CTX c) {
    {   /* 009a785b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a785c RET */
}
__attribute__((noinline)) void fn_009a7860(X86 *RECOMP_CTX c) {
    {   /* 009a7860 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7865 PUSH 0xa13ee8 */
        uint32_t v_ = 0xa13ee8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf20u;  /* 009a786a MOV ECX,0xadcf20 */
    {   /* 009a786f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7874u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a786fu; recomp_jump(c, 0x9a7874u); return;
}
__attribute__((noinline)) void fn_009a7874(X86 *RECOMP_CTX c) {
    {   /* 009a7874 PUSH 0x9e1c00 */
        uint32_t v_ = 0x9e1c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7879 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a787eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7879u; recomp_jump(c, 0x9a787eu); return;
}
__attribute__((noinline)) void fn_009a787e(X86 *RECOMP_CTX c) {
    {   /* 009a787e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a787f RET */
}
__attribute__((noinline)) void fn_009a7880(X86 *RECOMP_CTX c) {
    {   /* 009a7880 PUSH 0x451c4000 */
        uint32_t v_ = 0x451c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7885 PUSH 0xa13f0c */
        uint32_t v_ = 0xa13f0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce60u;  /* 009a788a MOV ECX,0xadce60 */
    {   /* 009a788f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7894u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a788fu; recomp_jump(c, 0x9a7894u); return;
}
__attribute__((noinline)) void fn_009a7894(X86 *RECOMP_CTX c) {
    {   /* 009a7894 PUSH 0x9e1c10 */
        uint32_t v_ = 0x9e1c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7899 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a789eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7899u; recomp_jump(c, 0x9a789eu); return;
}
__attribute__((noinline)) void fn_009a789e(X86 *RECOMP_CTX c) {
    {   /* 009a789e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a789f RET */
}
__attribute__((noinline)) void fn_009a78a0(X86 *RECOMP_CTX c) {
    {   /* 009a78a0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a78a5 PUSH 0xa13f2c */
        uint32_t v_ = 0xa13f2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcdd0u;  /* 009a78aa MOV ECX,0xadcdd0 */
    {   /* 009a78af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a78b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a78afu; recomp_jump(c, 0x9a78b4u); return;
}
__attribute__((noinline)) void fn_009a78b4(X86 *RECOMP_CTX c) {
    {   /* 009a78b4 PUSH 0x9e1c20 */
        uint32_t v_ = 0x9e1c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a78b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a78beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a78b9u; recomp_jump(c, 0x9a78beu); return;
}
__attribute__((noinline)) void fn_009a78be(X86 *RECOMP_CTX c) {
    {   /* 009a78be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a78bf RET */
}
__attribute__((noinline)) void fn_009a78c0(X86 *RECOMP_CTX c) {
    {   /* 009a78c0 PUSH 0x44000000 */
        uint32_t v_ = 0x44000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a78c5 PUSH 0xa13f4c */
        uint32_t v_ = 0xa13f4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd098u;  /* 009a78ca MOV ECX,0xadd098 */
    {   /* 009a78cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a78d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a78cfu; recomp_jump(c, 0x9a78d4u); return;
}
__attribute__((noinline)) void fn_009a78d4(X86 *RECOMP_CTX c) {
    {   /* 009a78d4 PUSH 0x9e1c30 */
        uint32_t v_ = 0x9e1c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a78d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a78deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a78d9u; recomp_jump(c, 0x9a78deu); return;
}
__attribute__((noinline)) void fn_009a78de(X86 *RECOMP_CTX c) {
    {   /* 009a78de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a78df RET */
}
__attribute__((noinline)) void fn_009a78e0(X86 *RECOMP_CTX c) {
    {   /* 009a78e0 PUSH 0x42f00000 */
        uint32_t v_ = 0x42f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a78e5 PUSH 0xa13f6c */
        uint32_t v_ = 0xa13f6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd068u;  /* 009a78ea MOV ECX,0xadd068 */
    {   /* 009a78ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a78f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a78efu; recomp_jump(c, 0x9a78f4u); return;
}
__attribute__((noinline)) void fn_009a78f4(X86 *RECOMP_CTX c) {
    {   /* 009a78f4 PUSH 0x9e1c40 */
        uint32_t v_ = 0x9e1c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a78f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a78feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a78f9u; recomp_jump(c, 0x9a78feu); return;
}
__attribute__((noinline)) void fn_009a78fe(X86 *RECOMP_CTX c) {
    {   /* 009a78fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a78ff RET */
}
__attribute__((noinline)) void fn_009a7900(X86 *RECOMP_CTX c) {
    {   /* 009a7900 PUSH 0x42700000 */
        uint32_t v_ = 0x42700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7905 PUSH 0xa13f84 */
        uint32_t v_ = 0xa13f84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd040u;  /* 009a790a MOV ECX,0xadd040 */
    {   /* 009a790f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7914u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a790fu; recomp_jump(c, 0x9a7914u); return;
}
__attribute__((noinline)) void fn_009a7914(X86 *RECOMP_CTX c) {
    {   /* 009a7914 PUSH 0x9e1c50 */
        uint32_t v_ = 0x9e1c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a791eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7919u; recomp_jump(c, 0x9a791eu); return;
}
__attribute__((noinline)) void fn_009a791e(X86 *RECOMP_CTX c) {
    {   /* 009a791e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a791f RET */
}
__attribute__((noinline)) void fn_009a7920(X86 *RECOMP_CTX c) {
    {   /* 009a7920 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7925 PUSH 0xa13f98 */
        uint32_t v_ = 0xa13f98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce10u;  /* 009a792a MOV ECX,0xadce10 */
    {   /* 009a792f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7934u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a792fu; recomp_jump(c, 0x9a7934u); return;
}
__attribute__((noinline)) void fn_009a7934(X86 *RECOMP_CTX c) {
    {   /* 009a7934 PUSH 0x9e1c60 */
        uint32_t v_ = 0x9e1c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a793eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7939u; recomp_jump(c, 0x9a793eu); return;
}
__attribute__((noinline)) void fn_009a793e(X86 *RECOMP_CTX c) {
    {   /* 009a793e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a793f RET */
}
__attribute__((noinline)) void fn_009a7940(X86 *RECOMP_CTX c) {
    {   /* 009a7940 PUSH 0x43c80000 */
        uint32_t v_ = 0x43c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7945 PUSH 0xa13fb8 */
        uint32_t v_ = 0xa13fb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf18u;  /* 009a794a MOV ECX,0xadcf18 */
    {   /* 009a794f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a794fu; recomp_jump(c, 0x9a7954u); return;
}
__attribute__((noinline)) void fn_009a7954(X86 *RECOMP_CTX c) {
    {   /* 009a7954 PUSH 0x9e1c70 */
        uint32_t v_ = 0x9e1c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a795eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7959u; recomp_jump(c, 0x9a795eu); return;
}
__attribute__((noinline)) void fn_009a795e(X86 *RECOMP_CTX c) {
    {   /* 009a795e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a795f RET */
}
__attribute__((noinline)) void fn_009a7960(X86 *RECOMP_CTX c) {
    {   /* 009a7960 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7965 PUSH 0xa13fd0 */
        uint32_t v_ = 0xa13fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcdb0u;  /* 009a796a MOV ECX,0xadcdb0 */
    {   /* 009a796f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7974u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a796fu; recomp_jump(c, 0x9a7974u); return;
}
__attribute__((noinline)) void fn_009a7974(X86 *RECOMP_CTX c) {
    {   /* 009a7974 PUSH 0x9e1c80 */
        uint32_t v_ = 0x9e1c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a797eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7979u; recomp_jump(c, 0x9a797eu); return;
}
__attribute__((noinline)) void fn_009a797e(X86 *RECOMP_CTX c) {
    {   /* 009a797e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a797f RET */
}
__attribute__((noinline)) void fn_009a7980(X86 *RECOMP_CTX c) {
    {   /* 009a7980 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7985 PUSH 0xa13fec */
        uint32_t v_ = 0xa13fecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf08u;  /* 009a798a MOV ECX,0xadcf08 */
    {   /* 009a798f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7994u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a798fu; recomp_jump(c, 0x9a7994u); return;
}
__attribute__((noinline)) void fn_009a7994(X86 *RECOMP_CTX c) {
    {   /* 009a7994 PUSH 0x9e1c90 */
        uint32_t v_ = 0x9e1c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a799eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7999u; recomp_jump(c, 0x9a799eu); return;
}
__attribute__((noinline)) void fn_009a799e(X86 *RECOMP_CTX c) {
    {   /* 009a799e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a799f RET */
}
__attribute__((noinline)) void fn_009a79a0(X86 *RECOMP_CTX c) {
    {   /* 009a79a0 PUSH 0x43160000 */
        uint32_t v_ = 0x43160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a79a5 PUSH 0xa14008 */
        uint32_t v_ = 0xa14008u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc90u;  /* 009a79aa MOV ECX,0xadcc90 */
    {   /* 009a79af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a79b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a79afu; recomp_jump(c, 0x9a79b4u); return;
}
__attribute__((noinline)) void fn_009a79b4(X86 *RECOMP_CTX c) {
    {   /* 009a79b4 PUSH 0x9e1ca0 */
        uint32_t v_ = 0x9e1ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a79b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a79beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a79b9u; recomp_jump(c, 0x9a79beu); return;
}
__attribute__((noinline)) void fn_009a79be(X86 *RECOMP_CTX c) {
    {   /* 009a79be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a79bf RET */
}
__attribute__((noinline)) void fn_009a79c0(X86 *RECOMP_CTX c) {
    {   /* 009a79c0 PUSH 0x43480000 */
        uint32_t v_ = 0x43480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a79c5 PUSH 0xa14020 */
        uint32_t v_ = 0xa14020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd138u;  /* 009a79ca MOV ECX,0xadd138 */
    {   /* 009a79cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a79d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a79cfu; recomp_jump(c, 0x9a79d4u); return;
}
__attribute__((noinline)) void fn_009a79d4(X86 *RECOMP_CTX c) {
    {   /* 009a79d4 PUSH 0x9e1cb0 */
        uint32_t v_ = 0x9e1cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a79d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a79deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a79d9u; recomp_jump(c, 0x9a79deu); return;
}
__attribute__((noinline)) void fn_009a79de(X86 *RECOMP_CTX c) {
    {   /* 009a79de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a79df RET */
}
__attribute__((noinline)) void fn_009a79e0(X86 *RECOMP_CTX c) {
    {   /* 009a79e0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a79e5 PUSH 0xa14034 */
        uint32_t v_ = 0xa14034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd70u;  /* 009a79ea MOV ECX,0xadcd70 */
    {   /* 009a79ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a79f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a79efu; recomp_jump(c, 0x9a79f4u); return;
}
__attribute__((noinline)) void fn_009a79f4(X86 *RECOMP_CTX c) {
    {   /* 009a79f4 PUSH 0x9e1cc0 */
        uint32_t v_ = 0x9e1cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a79f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a79feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a79f9u; recomp_jump(c, 0x9a79feu); return;
}
__attribute__((noinline)) void fn_009a79fe(X86 *RECOMP_CTX c) {
    {   /* 009a79fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a79ff RET */
}
__attribute__((noinline)) void fn_009a7a00(X86 *RECOMP_CTX c) {
    {   /* 009a7a00 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a05 PUSH 0xa14048 */
        uint32_t v_ = 0xa14048u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd10u;  /* 009a7a0a MOV ECX,0xadcd10 */
    {   /* 009a7a0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7a0fu; recomp_jump(c, 0x9a7a14u); return;
}
__attribute__((noinline)) void fn_009a7a14(X86 *RECOMP_CTX c) {
    {   /* 009a7a14 PUSH 0x9e1cd0 */
        uint32_t v_ = 0x9e1cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7a19u; recomp_jump(c, 0x9a7a1eu); return;
}
__attribute__((noinline)) void fn_009a7a1e(X86 *RECOMP_CTX c) {
    {   /* 009a7a1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7a1f RET */
}
__attribute__((noinline)) void fn_009a7a20(X86 *RECOMP_CTX c) {
    {   /* 009a7a20 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a25 PUSH 0xa14060 */
        uint32_t v_ = 0xa14060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfe8u;  /* 009a7a2a MOV ECX,0xadcfe8 */
    {   /* 009a7a2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7a2fu; recomp_jump(c, 0x9a7a34u); return;
}
__attribute__((noinline)) void fn_009a7a34(X86 *RECOMP_CTX c) {
    {   /* 009a7a34 PUSH 0x9e1ce0 */
        uint32_t v_ = 0x9e1ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7a39u; recomp_jump(c, 0x9a7a3eu); return;
}
__attribute__((noinline)) void fn_009a7a3e(X86 *RECOMP_CTX c) {
    {   /* 009a7a3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7a3f RET */
}
__attribute__((noinline)) void fn_009a7a40(X86 *RECOMP_CTX c) {
    {   /* 009a7a40 PUSH 0x43e10000 */
        uint32_t v_ = 0x43e10000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a45 PUSH 0xa14080 */
        uint32_t v_ = 0xa14080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf48u;  /* 009a7a4a MOV ECX,0xadcf48 */
    {   /* 009a7a4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7a4fu; recomp_jump(c, 0x9a7a54u); return;
}
__attribute__((noinline)) void fn_009a7a54(X86 *RECOMP_CTX c) {
    {   /* 009a7a54 PUSH 0x9e1cf0 */
        uint32_t v_ = 0x9e1cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7a59u; recomp_jump(c, 0x9a7a5eu); return;
}
__attribute__((noinline)) void fn_009a7a5e(X86 *RECOMP_CTX c) {
    {   /* 009a7a5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7a5f RET */
}
__attribute__((noinline)) void fn_009a7a60(X86 *RECOMP_CTX c) {
    {   /* 009a7a60 PUSH 0x44160000 */
        uint32_t v_ = 0x44160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a65 PUSH 0xa140a0 */
        uint32_t v_ = 0xa140a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd088u;  /* 009a7a6a MOV ECX,0xadd088 */
    {   /* 009a7a6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7a6fu; recomp_jump(c, 0x9a7a74u); return;
}
__attribute__((noinline)) void fn_009a7a74(X86 *RECOMP_CTX c) {
    {   /* 009a7a74 PUSH 0x9e1d00 */
        uint32_t v_ = 0x9e1d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7a79u; recomp_jump(c, 0x9a7a7eu); return;
}
__attribute__((noinline)) void fn_009a7a7e(X86 *RECOMP_CTX c) {
    {   /* 009a7a7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7a7f RET */
}
__attribute__((noinline)) void fn_009a7a80(X86 *RECOMP_CTX c) {
    {   /* 009a7a80 PUSH 0x43480000 */
        uint32_t v_ = 0x43480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a85 PUSH 0xa140c0 */
        uint32_t v_ = 0xa140c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcda8u;  /* 009a7a8a MOV ECX,0xadcda8 */
    {   /* 009a7a8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7a8fu; recomp_jump(c, 0x9a7a94u); return;
}
__attribute__((noinline)) void fn_009a7a94(X86 *RECOMP_CTX c) {
    {   /* 009a7a94 PUSH 0x9e1d10 */
        uint32_t v_ = 0x9e1d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7a99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7a9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7a99u; recomp_jump(c, 0x9a7a9eu); return;
}
__attribute__((noinline)) void fn_009a7a9e(X86 *RECOMP_CTX c) {
    {   /* 009a7a9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7a9f RET */
}
__attribute__((noinline)) void fn_009a7aa0(X86 *RECOMP_CTX c) {
    {   /* 009a7aa0 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7aa2 PUSH 0xa140e0 */
        uint32_t v_ = 0xa140e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0b0u;  /* 009a7aa7 MOV ECX,0xadd0b0 */
    {   /* 009a7aac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7ab1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a7aacu; recomp_jump(c, 0x9a7ab1u); return;
}
__attribute__((noinline)) void fn_009a7ab1(X86 *RECOMP_CTX c) {
    {   /* 009a7ab1 PUSH 0x9e1d20 */
        uint32_t v_ = 0x9e1d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ab6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7abbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7ab6u; recomp_jump(c, 0x9a7abbu); return;
}
__attribute__((noinline)) void fn_009a7abb(X86 *RECOMP_CTX c) {
    {   /* 009a7abb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7abc RET */
}
__attribute__((noinline)) void fn_009a7ac0(X86 *RECOMP_CTX c) {
    {   /* 009a7ac0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ac5 PUSH 0xa14100 */
        uint32_t v_ = 0xa14100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfc8u;  /* 009a7aca MOV ECX,0xadcfc8 */
    {   /* 009a7acf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7ad4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7acfu; recomp_jump(c, 0x9a7ad4u); return;
}
__attribute__((noinline)) void fn_009a7ad4(X86 *RECOMP_CTX c) {
    {   /* 009a7ad4 PUSH 0x9e1d30 */
        uint32_t v_ = 0x9e1d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ad9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7adeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7ad9u; recomp_jump(c, 0x9a7adeu); return;
}
__attribute__((noinline)) void fn_009a7ade(X86 *RECOMP_CTX c) {
    {   /* 009a7ade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7adf RET */
}
__attribute__((noinline)) void fn_009a7ae0(X86 *RECOMP_CTX c) {
    {   /* 009a7ae0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ae5 PUSH 0xa14118 */
        uint32_t v_ = 0xa14118u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcfa8u;  /* 009a7aea MOV ECX,0xadcfa8 */
    {   /* 009a7aef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7af4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7aefu; recomp_jump(c, 0x9a7af4u); return;
}
__attribute__((noinline)) void fn_009a7af4(X86 *RECOMP_CTX c) {
    {   /* 009a7af4 PUSH 0x9e1d40 */
        uint32_t v_ = 0x9e1d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7af9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7afeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7af9u; recomp_jump(c, 0x9a7afeu); return;
}
__attribute__((noinline)) void fn_009a7afe(X86 *RECOMP_CTX c) {
    {   /* 009a7afe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7aff RET */
}
__attribute__((noinline)) void fn_009a7b00(X86 *RECOMP_CTX c) {
    {   /* 009a7b00 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b05 PUSH 0xa14130 */
        uint32_t v_ = 0xa14130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf28u;  /* 009a7b0a MOV ECX,0xadcf28 */
    {   /* 009a7b0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7b0fu; recomp_jump(c, 0x9a7b14u); return;
}
__attribute__((noinline)) void fn_009a7b14(X86 *RECOMP_CTX c) {
    {   /* 009a7b14 PUSH 0x9e1d50 */
        uint32_t v_ = 0x9e1d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7b19u; recomp_jump(c, 0x9a7b1eu); return;
}
__attribute__((noinline)) void fn_009a7b1e(X86 *RECOMP_CTX c) {
    {   /* 009a7b1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7b1f RET */
}
__attribute__((noinline)) void fn_009a7b20(X86 *RECOMP_CTX c) {
    {   /* 009a7b20 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b25 PUSH 0xa1414c */
        uint32_t v_ = 0xa1414cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb88u;  /* 009a7b2a MOV ECX,0xadcb88 */
    {   /* 009a7b2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7b2fu; recomp_jump(c, 0x9a7b34u); return;
}
__attribute__((noinline)) void fn_009a7b34(X86 *RECOMP_CTX c) {
    {   /* 009a7b34 PUSH 0x9e1d60 */
        uint32_t v_ = 0x9e1d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7b39u; recomp_jump(c, 0x9a7b3eu); return;
}
__attribute__((noinline)) void fn_009a7b3e(X86 *RECOMP_CTX c) {
    {   /* 009a7b3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7b3f RET */
}
__attribute__((noinline)) void fn_009a7b40(X86 *RECOMP_CTX c) {
    {   /* 009a7b40 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b45 PUSH 0xa14160 */
        uint32_t v_ = 0xa14160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd000u;  /* 009a7b4a MOV ECX,0xadd000 */
    {   /* 009a7b4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7b4fu; recomp_jump(c, 0x9a7b54u); return;
}
__attribute__((noinline)) void fn_009a7b54(X86 *RECOMP_CTX c) {
    {   /* 009a7b54 PUSH 0x9e1d70 */
        uint32_t v_ = 0x9e1d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7b59u; recomp_jump(c, 0x9a7b5eu); return;
}
__attribute__((noinline)) void fn_009a7b5e(X86 *RECOMP_CTX c) {
    {   /* 009a7b5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7b5f RET */
}
__attribute__((noinline)) void fn_009a7b60(X86 *RECOMP_CTX c) {
    {   /* 009a7b60 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b65 PUSH 0xa14174 */
        uint32_t v_ = 0xa14174u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc28u;  /* 009a7b6a MOV ECX,0xadcc28 */
    {   /* 009a7b6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7b6fu; recomp_jump(c, 0x9a7b74u); return;
}
__attribute__((noinline)) void fn_009a7b74(X86 *RECOMP_CTX c) {
    {   /* 009a7b74 PUSH 0x9e1d80 */
        uint32_t v_ = 0x9e1d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7b79u; recomp_jump(c, 0x9a7b7eu); return;
}
__attribute__((noinline)) void fn_009a7b7e(X86 *RECOMP_CTX c) {
    {   /* 009a7b7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7b7f RET */
}
__attribute__((noinline)) void fn_009a7b80(X86 *RECOMP_CTX c) {
    {   /* 009a7b80 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b85 PUSH 0xa1418c */
        uint32_t v_ = 0xa1418cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc70u;  /* 009a7b8a MOV ECX,0xadcc70 */
    {   /* 009a7b8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7b8fu; recomp_jump(c, 0x9a7b94u); return;
}
__attribute__((noinline)) void fn_009a7b94(X86 *RECOMP_CTX c) {
    {   /* 009a7b94 PUSH 0x9e1d90 */
        uint32_t v_ = 0x9e1d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7b99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7b9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7b99u; recomp_jump(c, 0x9a7b9eu); return;
}
__attribute__((noinline)) void fn_009a7b9e(X86 *RECOMP_CTX c) {
    {   /* 009a7b9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7b9f RET */
}
__attribute__((noinline)) void fn_009a7ba0(X86 *RECOMP_CTX c) {
    {   /* 009a7ba0 PUSH 0x44160000 */
        uint32_t v_ = 0x44160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ba5 PUSH 0xa141a0 */
        uint32_t v_ = 0xa141a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0c8u;  /* 009a7baa MOV ECX,0xadd0c8 */
    {   /* 009a7baf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7bb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7bafu; recomp_jump(c, 0x9a7bb4u); return;
}
__attribute__((noinline)) void fn_009a7bb4(X86 *RECOMP_CTX c) {
    {   /* 009a7bb4 PUSH 0x9e1da0 */
        uint32_t v_ = 0x9e1da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7bb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7bbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7bb9u; recomp_jump(c, 0x9a7bbeu); return;
}
__attribute__((noinline)) void fn_009a7bbe(X86 *RECOMP_CTX c) {
    {   /* 009a7bbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7bbf RET */
}
__attribute__((noinline)) void fn_009a7bc0(X86 *RECOMP_CTX c) {
    {   /* 009a7bc0 PUSH 0x43160000 */
        uint32_t v_ = 0x43160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7bc5 PUSH 0xa141b4 */
        uint32_t v_ = 0xa141b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd80u;  /* 009a7bca MOV ECX,0xadcd80 */
    {   /* 009a7bcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7bd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7bcfu; recomp_jump(c, 0x9a7bd4u); return;
}
__attribute__((noinline)) void fn_009a7bd4(X86 *RECOMP_CTX c) {
    {   /* 009a7bd4 PUSH 0x9e1db0 */
        uint32_t v_ = 0x9e1db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7bd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7bdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7bd9u; recomp_jump(c, 0x9a7bdeu); return;
}
__attribute__((noinline)) void fn_009a7bde(X86 *RECOMP_CTX c) {
    {   /* 009a7bde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7bdf RET */
}
__attribute__((noinline)) void fn_009a7be0(X86 *RECOMP_CTX c) {
    {   /* 009a7be0 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7be5 PUSH 0xa141cc */
        uint32_t v_ = 0xa141ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd90u;  /* 009a7bea MOV ECX,0xadcd90 */
    {   /* 009a7bef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7bf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7befu; recomp_jump(c, 0x9a7bf4u); return;
}
__attribute__((noinline)) void fn_009a7bf4(X86 *RECOMP_CTX c) {
    {   /* 009a7bf4 PUSH 0x9e1dc0 */
        uint32_t v_ = 0x9e1dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7bf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7bfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7bf9u; recomp_jump(c, 0x9a7bfeu); return;
}
__attribute__((noinline)) void fn_009a7bfe(X86 *RECOMP_CTX c) {
    {   /* 009a7bfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7bff RET */
}
__attribute__((noinline)) void fn_009a7c00(X86 *RECOMP_CTX c) {
    {   /* 009a7c00 PUSH 0x42960000 */
        uint32_t v_ = 0x42960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c05 PUSH 0xa141e4 */
        uint32_t v_ = 0xa141e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce08u;  /* 009a7c0a MOV ECX,0xadce08 */
    {   /* 009a7c0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7c0fu; recomp_jump(c, 0x9a7c14u); return;
}
__attribute__((noinline)) void fn_009a7c14(X86 *RECOMP_CTX c) {
    {   /* 009a7c14 PUSH 0x9e1dd0 */
        uint32_t v_ = 0x9e1dd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7c19u; recomp_jump(c, 0x9a7c1eu); return;
}
__attribute__((noinline)) void fn_009a7c1e(X86 *RECOMP_CTX c) {
    {   /* 009a7c1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7c1f RET */
}
__attribute__((noinline)) void fn_009a7c20(X86 *RECOMP_CTX c) {
    {   /* 009a7c20 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c25 PUSH 0xa141fc */
        uint32_t v_ = 0xa141fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0a0u;  /* 009a7c2a MOV ECX,0xadd0a0 */
    {   /* 009a7c2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7c2fu; recomp_jump(c, 0x9a7c34u); return;
}
__attribute__((noinline)) void fn_009a7c34(X86 *RECOMP_CTX c) {
    {   /* 009a7c34 PUSH 0x9e1de0 */
        uint32_t v_ = 0x9e1de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7c39u; recomp_jump(c, 0x9a7c3eu); return;
}
__attribute__((noinline)) void fn_009a7c3e(X86 *RECOMP_CTX c) {
    {   /* 009a7c3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7c3f RET */
}
__attribute__((noinline)) void fn_009a7c40(X86 *RECOMP_CTX c) {
    {   /* 009a7c40 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c45 PUSH 0xa14210 */
        uint32_t v_ = 0xa14210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb80u;  /* 009a7c4a MOV ECX,0xadcb80 */
    {   /* 009a7c4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7c4fu; recomp_jump(c, 0x9a7c54u); return;
}
__attribute__((noinline)) void fn_009a7c54(X86 *RECOMP_CTX c) {
    {   /* 009a7c54 PUSH 0x9e1df0 */
        uint32_t v_ = 0x9e1df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7c59u; recomp_jump(c, 0x9a7c5eu); return;
}
__attribute__((noinline)) void fn_009a7c5e(X86 *RECOMP_CTX c) {
    {   /* 009a7c5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7c5f RET */
}
__attribute__((noinline)) void fn_009a7c60(X86 *RECOMP_CTX c) {
    {   /* 009a7c60 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c65 PUSH 0xa14224 */
        uint32_t v_ = 0xa14224u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb68u;  /* 009a7c6a MOV ECX,0xadcb68 */
    {   /* 009a7c6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7c6fu; recomp_jump(c, 0x9a7c74u); return;
}
__attribute__((noinline)) void fn_009a7c74(X86 *RECOMP_CTX c) {
    {   /* 009a7c74 PUSH 0x9e1e00 */
        uint32_t v_ = 0x9e1e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7c79u; recomp_jump(c, 0x9a7c7eu); return;
}
__attribute__((noinline)) void fn_009a7c7e(X86 *RECOMP_CTX c) {
    {   /* 009a7c7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7c7f RET */
}
__attribute__((noinline)) void fn_009a7c80(X86 *RECOMP_CTX c) {
    {   /* 009a7c80 PUSH 0x40e00000 */
        uint32_t v_ = 0x40e00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c85 PUSH 0xa1423c */
        uint32_t v_ = 0xa1423cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcdc0u;  /* 009a7c8a MOV ECX,0xadcdc0 */
    {   /* 009a7c8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7c8fu; recomp_jump(c, 0x9a7c94u); return;
}
__attribute__((noinline)) void fn_009a7c94(X86 *RECOMP_CTX c) {
    {   /* 009a7c94 PUSH 0x9e1e10 */
        uint32_t v_ = 0x9e1e10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7c99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7c9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7c99u; recomp_jump(c, 0x9a7c9eu); return;
}
__attribute__((noinline)) void fn_009a7c9e(X86 *RECOMP_CTX c) {
    {   /* 009a7c9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7c9f RET */
}
__attribute__((noinline)) void fn_009a7ca0(X86 *RECOMP_CTX c) {
    {   /* 009a7ca0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ca5 PUSH 0xa14254 */
        uint32_t v_ = 0xa14254u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0e8u;  /* 009a7caa MOV ECX,0xadd0e8 */
    {   /* 009a7caf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7cb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7cafu; recomp_jump(c, 0x9a7cb4u); return;
}
__attribute__((noinline)) void fn_009a7cb4(X86 *RECOMP_CTX c) {
    {   /* 009a7cb4 PUSH 0x9e1e20 */
        uint32_t v_ = 0x9e1e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7cb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7cbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7cb9u; recomp_jump(c, 0x9a7cbeu); return;
}
__attribute__((noinline)) void fn_009a7cbe(X86 *RECOMP_CTX c) {
    {   /* 009a7cbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7cbf RET */
}
__attribute__((noinline)) void fn_009a7cc0(X86 *RECOMP_CTX c) {
    {   /* 009a7cc0 PUSH 0x41b00000 */
        uint32_t v_ = 0x41b00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7cc5 PUSH 0xa1426c */
        uint32_t v_ = 0xa1426cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf40u;  /* 009a7cca MOV ECX,0xadcf40 */
    {   /* 009a7ccf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7cd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7ccfu; recomp_jump(c, 0x9a7cd4u); return;
}
__attribute__((noinline)) void fn_009a7cd4(X86 *RECOMP_CTX c) {
    {   /* 009a7cd4 PUSH 0x9e1e30 */
        uint32_t v_ = 0x9e1e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7cd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7cdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7cd9u; recomp_jump(c, 0x9a7cdeu); return;
}
__attribute__((noinline)) void fn_009a7cde(X86 *RECOMP_CTX c) {
    {   /* 009a7cde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7cdf RET */
}
__attribute__((noinline)) void fn_009a7ce0(X86 *RECOMP_CTX c) {
    {   /* 009a7ce0 PUSH 0xa1429c */
        uint32_t v_ = 0xa1429cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ce5 PUSH 0xa14284 */
        uint32_t v_ = 0xa14284u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcca8u;  /* 009a7cea MOV ECX,0xadcca8 */
    {   /* 009a7cef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7cf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a7cefu; recomp_jump(c, 0x9a7cf4u); return;
}
__attribute__((noinline)) void fn_009a7cf4(X86 *RECOMP_CTX c) {
    {   /* 009a7cf4 PUSH 0x9e1e40 */
        uint32_t v_ = 0x9e1e40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7cf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7cfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7cf9u; recomp_jump(c, 0x9a7cfeu); return;
}
__attribute__((noinline)) void fn_009a7cfe(X86 *RECOMP_CTX c) {
    {   /* 009a7cfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7cff RET */
}
__attribute__((noinline)) void fn_009a7d00(X86 *RECOMP_CTX c) {
    {   /* 009a7d00 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d05 PUSH 0xa142c0 */
        uint32_t v_ = 0xa142c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce48u;  /* 009a7d0a MOV ECX,0xadce48 */
    {   /* 009a7d0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7d0fu; recomp_jump(c, 0x9a7d14u); return;
}
__attribute__((noinline)) void fn_009a7d14(X86 *RECOMP_CTX c) {
    {   /* 009a7d14 PUSH 0x9e1e50 */
        uint32_t v_ = 0x9e1e50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7d19u; recomp_jump(c, 0x9a7d1eu); return;
}
__attribute__((noinline)) void fn_009a7d1e(X86 *RECOMP_CTX c) {
    {   /* 009a7d1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7d1f RET */
}
__attribute__((noinline)) void fn_009a7d20(X86 *RECOMP_CTX c) {
    {   /* 009a7d20 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d25 PUSH 0xa142dc */
        uint32_t v_ = 0xa142dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0b8u;  /* 009a7d2a MOV ECX,0xadd0b8 */
    {   /* 009a7d2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7d2fu; recomp_jump(c, 0x9a7d34u); return;
}
__attribute__((noinline)) void fn_009a7d34(X86 *RECOMP_CTX c) {
    {   /* 009a7d34 PUSH 0x9e1e60 */
        uint32_t v_ = 0x9e1e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7d39u; recomp_jump(c, 0x9a7d3eu); return;
}
__attribute__((noinline)) void fn_009a7d3e(X86 *RECOMP_CTX c) {
    {   /* 009a7d3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7d3f RET */
}
__attribute__((noinline)) void fn_009a7d40(X86 *RECOMP_CTX c) {
    {   /* 009a7d40 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d45 PUSH 0xa142f8 */
        uint32_t v_ = 0xa142f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf88u;  /* 009a7d4a MOV ECX,0xadcf88 */
    {   /* 009a7d4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7d4fu; recomp_jump(c, 0x9a7d54u); return;
}
__attribute__((noinline)) void fn_009a7d54(X86 *RECOMP_CTX c) {
    {   /* 009a7d54 PUSH 0x9e1e70 */
        uint32_t v_ = 0x9e1e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7d59u; recomp_jump(c, 0x9a7d5eu); return;
}
__attribute__((noinline)) void fn_009a7d5e(X86 *RECOMP_CTX c) {
    {   /* 009a7d5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7d5f RET */
}
__attribute__((noinline)) void fn_009a7d60(X86 *RECOMP_CTX c) {
    {   /* 009a7d60 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d65 PUSH 0xa14310 */
        uint32_t v_ = 0xa14310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd48u;  /* 009a7d6a MOV ECX,0xadcd48 */
    {   /* 009a7d6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7d6fu; recomp_jump(c, 0x9a7d74u); return;
}
__attribute__((noinline)) void fn_009a7d74(X86 *RECOMP_CTX c) {
    {   /* 009a7d74 PUSH 0x9e1e80 */
        uint32_t v_ = 0x9e1e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7d79u; recomp_jump(c, 0x9a7d7eu); return;
}
__attribute__((noinline)) void fn_009a7d7e(X86 *RECOMP_CTX c) {
    {   /* 009a7d7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7d7f RET */
}
__attribute__((noinline)) void fn_009a7d80(X86 *RECOMP_CTX c) {
    {   /* 009a7d80 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d85 PUSH 0xa1432c */
        uint32_t v_ = 0xa1432cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc98u;  /* 009a7d8a MOV ECX,0xadcc98 */
    {   /* 009a7d8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7d8fu; recomp_jump(c, 0x9a7d94u); return;
}
__attribute__((noinline)) void fn_009a7d94(X86 *RECOMP_CTX c) {
    {   /* 009a7d94 PUSH 0x9e1e90 */
        uint32_t v_ = 0x9e1e90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7d99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7d9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7d99u; recomp_jump(c, 0x9a7d9eu); return;
}
__attribute__((noinline)) void fn_009a7d9e(X86 *RECOMP_CTX c) {
    {   /* 009a7d9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7d9f RET */
}
__attribute__((noinline)) void fn_009a7da0(X86 *RECOMP_CTX c) {
    {   /* 009a7da0 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7da5 PUSH 0xa14344 */
        uint32_t v_ = 0xa14344u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0a8u;  /* 009a7daa MOV ECX,0xadd0a8 */
    {   /* 009a7daf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7db4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7dafu; recomp_jump(c, 0x9a7db4u); return;
}
__attribute__((noinline)) void fn_009a7db4(X86 *RECOMP_CTX c) {
    {   /* 009a7db4 PUSH 0x9e1ea0 */
        uint32_t v_ = 0x9e1ea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7db9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7dbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7db9u; recomp_jump(c, 0x9a7dbeu); return;
}
__attribute__((noinline)) void fn_009a7dbe(X86 *RECOMP_CTX c) {
    {   /* 009a7dbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7dbf RET */
}
__attribute__((noinline)) void fn_009a7dc0(X86 *RECOMP_CTX c) {
    {   /* 009a7dc0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7dc2 PUSH 0xa14364 */
        uint32_t v_ = 0xa14364u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf58u;  /* 009a7dc7 MOV ECX,0xadcf58 */
    {   /* 009a7dcc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7dd1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a7dccu; recomp_jump(c, 0x9a7dd1u); return;
}
__attribute__((noinline)) void fn_009a7dd1(X86 *RECOMP_CTX c) {
    {   /* 009a7dd1 PUSH 0x9e1eb0 */
        uint32_t v_ = 0x9e1eb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7dd6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7ddbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7dd6u; recomp_jump(c, 0x9a7ddbu); return;
}
__attribute__((noinline)) void fn_009a7ddb(X86 *RECOMP_CTX c) {
    {   /* 009a7ddb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7ddc RET */
}
__attribute__((noinline)) void fn_009a7de0(X86 *RECOMP_CTX c) {
    {   /* 009a7de0 PUSH 0x3e19999a */
        uint32_t v_ = 0x3e19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7de5 PUSH 0xa1437c */
        uint32_t v_ = 0xa1437cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd60u;  /* 009a7dea MOV ECX,0xadcd60 */
    {   /* 009a7def CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7df4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7defu; recomp_jump(c, 0x9a7df4u); return;
}
__attribute__((noinline)) void fn_009a7df4(X86 *RECOMP_CTX c) {
    {   /* 009a7df4 PUSH 0x9e1ec0 */
        uint32_t v_ = 0x9e1ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7df9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7dfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7df9u; recomp_jump(c, 0x9a7dfeu); return;
}
__attribute__((noinline)) void fn_009a7dfe(X86 *RECOMP_CTX c) {
    {   /* 009a7dfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7dff RET */
}
__attribute__((noinline)) void fn_009a7e00(X86 *RECOMP_CTX c) {
    {   /* 009a7e00 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e05 PUSH 0xa14398 */
        uint32_t v_ = 0xa14398u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadceb8u;  /* 009a7e0a MOV ECX,0xadceb8 */
    {   /* 009a7e0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7e0fu; recomp_jump(c, 0x9a7e14u); return;
}
__attribute__((noinline)) void fn_009a7e14(X86 *RECOMP_CTX c) {
    {   /* 009a7e14 PUSH 0x9e1ed0 */
        uint32_t v_ = 0x9e1ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7e19u; recomp_jump(c, 0x9a7e1eu); return;
}
__attribute__((noinline)) void fn_009a7e1e(X86 *RECOMP_CTX c) {
    {   /* 009a7e1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7e1f RET */
}
__attribute__((noinline)) void fn_009a7e20(X86 *RECOMP_CTX c) {
    {   /* 009a7e20 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e25 PUSH 0xa143ac */
        uint32_t v_ = 0xa143acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadccc8u;  /* 009a7e2a MOV ECX,0xadccc8 */
    {   /* 009a7e2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7e2fu; recomp_jump(c, 0x9a7e34u); return;
}
__attribute__((noinline)) void fn_009a7e34(X86 *RECOMP_CTX c) {
    {   /* 009a7e34 PUSH 0x9e1ee0 */
        uint32_t v_ = 0x9e1ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7e39u; recomp_jump(c, 0x9a7e3eu); return;
}
__attribute__((noinline)) void fn_009a7e3e(X86 *RECOMP_CTX c) {
    {   /* 009a7e3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7e3f RET */
}
__attribute__((noinline)) void fn_009a7e40(X86 *RECOMP_CTX c) {
    {   /* 009a7e40 PUSH 0x5a */
        uint32_t v_ = 0x5au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e42 PUSH 0xa143c4 */
        uint32_t v_ = 0xa143c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd88u;  /* 009a7e47 MOV ECX,0xadcd88 */
    {   /* 009a7e4c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e51u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a7e4cu; recomp_jump(c, 0x9a7e51u); return;
}
__attribute__((noinline)) void fn_009a7e51(X86 *RECOMP_CTX c) {
    {   /* 009a7e51 PUSH 0x9e1ef0 */
        uint32_t v_ = 0x9e1ef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7e56u; recomp_jump(c, 0x9a7e5bu); return;
}
__attribute__((noinline)) void fn_009a7e5b(X86 *RECOMP_CTX c) {
    {   /* 009a7e5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7e5c RET */
}
__attribute__((noinline)) void fn_009a7e60(X86 *RECOMP_CTX c) {
    {   /* 009a7e60 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e62 PUSH 0xa143d8 */
        uint32_t v_ = 0xa143d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcf80u;  /* 009a7e67 MOV ECX,0xadcf80 */
    {   /* 009a7e6c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e71u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a7e6cu; recomp_jump(c, 0x9a7e71u); return;
}
__attribute__((noinline)) void fn_009a7e71(X86 *RECOMP_CTX c) {
    {   /* 009a7e71 PUSH 0x9e1f00 */
        uint32_t v_ = 0x9e1f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7e76u; recomp_jump(c, 0x9a7e7bu); return;
}
__attribute__((noinline)) void fn_009a7e7b(X86 *RECOMP_CTX c) {
    {   /* 009a7e7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7e7c RET */
}
__attribute__((noinline)) void fn_009a7e80(X86 *RECOMP_CTX c) {
    {   /* 009a7e80 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e85 PUSH 0xa143f0 */
        uint32_t v_ = 0xa143f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd58u;  /* 009a7e8a MOV ECX,0xadcd58 */
    {   /* 009a7e8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7e8fu; recomp_jump(c, 0x9a7e94u); return;
}
__attribute__((noinline)) void fn_009a7e94(X86 *RECOMP_CTX c) {
    {   /* 009a7e94 PUSH 0x9e1f10 */
        uint32_t v_ = 0x9e1f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7e99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7e9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7e99u; recomp_jump(c, 0x9a7e9eu); return;
}
__attribute__((noinline)) void fn_009a7e9e(X86 *RECOMP_CTX c) {
    {   /* 009a7e9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7e9f RET */
}
__attribute__((noinline)) void fn_009a7ea0(X86 *RECOMP_CTX c) {
    {   /* 009a7ea0 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ea5 PUSH 0xa14408 */
        uint32_t v_ = 0xa14408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcec0u;  /* 009a7eaa MOV ECX,0xadcec0 */
    {   /* 009a7eaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7eb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7eafu; recomp_jump(c, 0x9a7eb4u); return;
}
__attribute__((noinline)) void fn_009a7eb4(X86 *RECOMP_CTX c) {
    {   /* 009a7eb4 PUSH 0x9e1f20 */
        uint32_t v_ = 0x9e1f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7eb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7ebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7eb9u; recomp_jump(c, 0x9a7ebeu); return;
}
__attribute__((noinline)) void fn_009a7ebe(X86 *RECOMP_CTX c) {
    {   /* 009a7ebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7ebf RET */
}
__attribute__((noinline)) void fn_009a7ec0(X86 *RECOMP_CTX c) {
    {   /* 009a7ec0 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ec2 PUSH 0xa14420 */
        uint32_t v_ = 0xa14420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd150u;  /* 009a7ec7 MOV ECX,0xadd150 */
    {   /* 009a7ecc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7ed1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a7eccu; recomp_jump(c, 0x9a7ed1u); return;
}
__attribute__((noinline)) void fn_009a7ed1(X86 *RECOMP_CTX c) {
    {   /* 009a7ed1 PUSH 0x9e1f30 */
        uint32_t v_ = 0x9e1f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ed6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7edbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7ed6u; recomp_jump(c, 0x9a7edbu); return;
}
__attribute__((noinline)) void fn_009a7edb(X86 *RECOMP_CTX c) {
    {   /* 009a7edb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7edc RET */
}
__attribute__((noinline)) void fn_009a7ee0(X86 *RECOMP_CTX c) {
    {   /* 009a7ee0 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ee2 PUSH 0xa14438 */
        uint32_t v_ = 0xa14438u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcdc8u;  /* 009a7ee7 MOV ECX,0xadcdc8 */
    {   /* 009a7eec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7ef1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a7eecu; recomp_jump(c, 0x9a7ef1u); return;
}
__attribute__((noinline)) void fn_009a7ef1(X86 *RECOMP_CTX c) {
    {   /* 009a7ef1 PUSH 0x9e1f40 */
        uint32_t v_ = 0x9e1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ef6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7efbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7ef6u; recomp_jump(c, 0x9a7efbu); return;
}
__attribute__((noinline)) void fn_009a7efb(X86 *RECOMP_CTX c) {
    {   /* 009a7efb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7efc RET */
}
__attribute__((noinline)) void fn_009a7f00(X86 *RECOMP_CTX c) {
    {   /* 009a7f00 PUSH 0x5a */
        uint32_t v_ = 0x5au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f02 PUSH 0xa14454 */
        uint32_t v_ = 0xa14454u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd070u;  /* 009a7f07 MOV ECX,0xadd070 */
    {   /* 009a7f0c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f11u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a7f0cu; recomp_jump(c, 0x9a7f11u); return;
}
__attribute__((noinline)) void fn_009a7f11(X86 *RECOMP_CTX c) {
    {   /* 009a7f11 PUSH 0x9e1f50 */
        uint32_t v_ = 0x9e1f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7f16u; recomp_jump(c, 0x9a7f1bu); return;
}
__attribute__((noinline)) void fn_009a7f1b(X86 *RECOMP_CTX c) {
    {   /* 009a7f1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7f1c RET */
}
__attribute__((noinline)) void fn_009a7f20(X86 *RECOMP_CTX c) {
    {   /* 009a7f20 PUSH 0x44160000 */
        uint32_t v_ = 0x44160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f25 PUSH 0xa14468 */
        uint32_t v_ = 0xa14468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc80u;  /* 009a7f2a MOV ECX,0xadcc80 */
    {   /* 009a7f2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7f2fu; recomp_jump(c, 0x9a7f34u); return;
}
__attribute__((noinline)) void fn_009a7f34(X86 *RECOMP_CTX c) {
    {   /* 009a7f34 PUSH 0x9e1f60 */
        uint32_t v_ = 0x9e1f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7f39u; recomp_jump(c, 0x9a7f3eu); return;
}
__attribute__((noinline)) void fn_009a7f3e(X86 *RECOMP_CTX c) {
    {   /* 009a7f3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7f3f RET */
}
__attribute__((noinline)) void fn_009a7f40(X86 *RECOMP_CTX c) {
    {   /* 009a7f40 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f45 PUSH 0xa14488 */
        uint32_t v_ = 0xa14488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc00u;  /* 009a7f4a MOV ECX,0xadcc00 */
    {   /* 009a7f4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7f4fu; recomp_jump(c, 0x9a7f54u); return;
}
__attribute__((noinline)) void fn_009a7f54(X86 *RECOMP_CTX c) {
    {   /* 009a7f54 PUSH 0x9e1f70 */
        uint32_t v_ = 0x9e1f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7f59u; recomp_jump(c, 0x9a7f5eu); return;
}
__attribute__((noinline)) void fn_009a7f5e(X86 *RECOMP_CTX c) {
    {   /* 009a7f5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7f5f RET */
}
__attribute__((noinline)) void fn_009a7f60(X86 *RECOMP_CTX c) {
    {   /* 009a7f60 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f65 PUSH 0xa144a8 */
        uint32_t v_ = 0xa144a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd130u;  /* 009a7f6a MOV ECX,0xadd130 */
    {   /* 009a7f6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7f6fu; recomp_jump(c, 0x9a7f74u); return;
}
__attribute__((noinline)) void fn_009a7f74(X86 *RECOMP_CTX c) {
    {   /* 009a7f74 PUSH 0x9e1f80 */
        uint32_t v_ = 0x9e1f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7f79u; recomp_jump(c, 0x9a7f7eu); return;
}
__attribute__((noinline)) void fn_009a7f7e(X86 *RECOMP_CTX c) {
    {   /* 009a7f7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7f7f RET */
}
__attribute__((noinline)) void fn_009a7f80(X86 *RECOMP_CTX c) {
    {   /* 009a7f80 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f85 PUSH 0xa144bc */
        uint32_t v_ = 0xa144bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc50u;  /* 009a7f8a MOV ECX,0xadcc50 */
    {   /* 009a7f8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7f8fu; recomp_jump(c, 0x9a7f94u); return;
}
__attribute__((noinline)) void fn_009a7f94(X86 *RECOMP_CTX c) {
    {   /* 009a7f94 PUSH 0x9e1f90 */
        uint32_t v_ = 0x9e1f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7f99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7f9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7f99u; recomp_jump(c, 0x9a7f9eu); return;
}
__attribute__((noinline)) void fn_009a7f9e(X86 *RECOMP_CTX c) {
    {   /* 009a7f9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7f9f RET */
}
__attribute__((noinline)) void fn_009a7fa0(X86 *RECOMP_CTX c) {
    {   /* 009a7fa0 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7fa5 PUSH 0xa144cc */
        uint32_t v_ = 0xa144ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcbd8u;  /* 009a7faa MOV ECX,0xadcbd8 */
    {   /* 009a7faf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7fb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7fafu; recomp_jump(c, 0x9a7fb4u); return;
}
__attribute__((noinline)) void fn_009a7fb4(X86 *RECOMP_CTX c) {
    {   /* 009a7fb4 PUSH 0x9e1fa0 */
        uint32_t v_ = 0x9e1fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7fb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7fbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7fb9u; recomp_jump(c, 0x9a7fbeu); return;
}
__attribute__((noinline)) void fn_009a7fbe(X86 *RECOMP_CTX c) {
    {   /* 009a7fbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7fbf RET */
}
__attribute__((noinline)) void fn_009a7fc0(X86 *RECOMP_CTX c) {
    {   /* 009a7fc0 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7fc2 PUSH 0xa144e0 */
        uint32_t v_ = 0xa144e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb58u;  /* 009a7fc7 MOV ECX,0xadcb58 */
    {   /* 009a7fcc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7fd1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a7fccu; recomp_jump(c, 0x9a7fd1u); return;
}
__attribute__((noinline)) void fn_009a7fd1(X86 *RECOMP_CTX c) {
    {   /* 009a7fd1 PUSH 0x9e1fb0 */
        uint32_t v_ = 0x9e1fb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7fd6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7fdbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7fd6u; recomp_jump(c, 0x9a7fdbu); return;
}
__attribute__((noinline)) void fn_009a7fdb(X86 *RECOMP_CTX c) {
    {   /* 009a7fdb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7fdc RET */
}
__attribute__((noinline)) void fn_009a7fe0(X86 *RECOMP_CTX c) {
    {   /* 009a7fe0 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7fe5 PUSH 0xa144f4 */
        uint32_t v_ = 0xa144f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd010u;  /* 009a7fea MOV ECX,0xadd010 */
    {   /* 009a7fef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7ff4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a7fefu; recomp_jump(c, 0x9a7ff4u); return;
}
__attribute__((noinline)) void fn_009a7ff4(X86 *RECOMP_CTX c) {
    {   /* 009a7ff4 PUSH 0x9e1fc0 */
        uint32_t v_ = 0x9e1fc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a7ff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a7ffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a7ff9u; recomp_jump(c, 0x9a7ffeu); return;
}
__attribute__((noinline)) void fn_009a7ffe(X86 *RECOMP_CTX c) {
    {   /* 009a7ffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a7fff RET */
}
__attribute__((noinline)) void fn_009a8000(X86 *RECOMP_CTX c) {
    {   /* 009a8000 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8005 PUSH 0xa14510 */
        uint32_t v_ = 0xa14510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc08u;  /* 009a800a MOV ECX,0xadcc08 */
    {   /* 009a800f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8014u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a800fu; recomp_jump(c, 0x9a8014u); return;
}
__attribute__((noinline)) void fn_009a8014(X86 *RECOMP_CTX c) {
    {   /* 009a8014 PUSH 0x9e1fd0 */
        uint32_t v_ = 0x9e1fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a801eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8019u; recomp_jump(c, 0x9a801eu); return;
}
__attribute__((noinline)) void fn_009a801e(X86 *RECOMP_CTX c) {
    {   /* 009a801e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a801f RET */
}
__attribute__((noinline)) void fn_009a8020(X86 *RECOMP_CTX c) {
    {   /* 009a8020 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8025 PUSH 0xa1451c */
        uint32_t v_ = 0xa1451cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd40u;  /* 009a802a MOV ECX,0xadcd40 */
    {   /* 009a802f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8034u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a802fu; recomp_jump(c, 0x9a8034u); return;
}
__attribute__((noinline)) void fn_009a8034(X86 *RECOMP_CTX c) {
    {   /* 009a8034 PUSH 0x9e1fe0 */
        uint32_t v_ = 0x9e1fe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a803eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8039u; recomp_jump(c, 0x9a803eu); return;
}
__attribute__((noinline)) void fn_009a803e(X86 *RECOMP_CTX c) {
    {   /* 009a803e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a803f RET */
}
__attribute__((noinline)) void fn_009a8040(X86 *RECOMP_CTX c) {
    {   /* 009a8040 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8045 PUSH 0xa14530 */
        uint32_t v_ = 0xa14530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd128u;  /* 009a804a MOV ECX,0xadd128 */
    {   /* 009a804f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8054u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a804fu; recomp_jump(c, 0x9a8054u); return;
}
__attribute__((noinline)) void fn_009a8054(X86 *RECOMP_CTX c) {
    {   /* 009a8054 PUSH 0x9e1ff0 */
        uint32_t v_ = 0x9e1ff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a805eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8059u; recomp_jump(c, 0x9a805eu); return;
}
__attribute__((noinline)) void fn_009a805e(X86 *RECOMP_CTX c) {
    {   /* 009a805e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a805f RET */
}
__attribute__((noinline)) void fn_009a8060(X86 *RECOMP_CTX c) {
    {   /* 009a8060 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8065 PUSH 0xa14548 */
        uint32_t v_ = 0xa14548u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb50u;  /* 009a806a MOV ECX,0xadcb50 */
    {   /* 009a806f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8074u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a806fu; recomp_jump(c, 0x9a8074u); return;
}
__attribute__((noinline)) void fn_009a8074(X86 *RECOMP_CTX c) {
    {   /* 009a8074 PUSH 0x9e2000 */
        uint32_t v_ = 0x9e2000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a807eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8079u; recomp_jump(c, 0x9a807eu); return;
}
__attribute__((noinline)) void fn_009a807e(X86 *RECOMP_CTX c) {
    {   /* 009a807e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a807f RET */
}
__attribute__((noinline)) void fn_009a8080(X86 *RECOMP_CTX c) {
    {   /* 009a8080 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8085 PUSH 0xa1456c */
        uint32_t v_ = 0xa1456cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadccf0u;  /* 009a808a MOV ECX,0xadccf0 */
    {   /* 009a808f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8094u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a808fu; recomp_jump(c, 0x9a8094u); return;
}
__attribute__((noinline)) void fn_009a8094(X86 *RECOMP_CTX c) {
    {   /* 009a8094 PUSH 0x9e2010 */
        uint32_t v_ = 0x9e2010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a809eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8099u; recomp_jump(c, 0x9a809eu); return;
}
__attribute__((noinline)) void fn_009a809e(X86 *RECOMP_CTX c) {
    {   /* 009a809e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a809f RET */
}
__attribute__((noinline)) void fn_009a80a0(X86 *RECOMP_CTX c) {
    {   /* 009a80a0 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a80a5 PUSH 0xa14588 */
        uint32_t v_ = 0xa14588u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcc88u;  /* 009a80aa MOV ECX,0xadcc88 */
    {   /* 009a80af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a80b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a80afu; recomp_jump(c, 0x9a80b4u); return;
}
__attribute__((noinline)) void fn_009a80b4(X86 *RECOMP_CTX c) {
    {   /* 009a80b4 PUSH 0x9e2020 */
        uint32_t v_ = 0x9e2020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a80b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a80beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a80b9u; recomp_jump(c, 0x9a80beu); return;
}
__attribute__((noinline)) void fn_009a80be(X86 *RECOMP_CTX c) {
    {   /* 009a80be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a80bf RET */
}
__attribute__((noinline)) void fn_009a80c0(X86 *RECOMP_CTX c) {
    {   /* 009a80c0 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a80c5 PUSH 0xa145ac */
        uint32_t v_ = 0xa145acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcdd8u;  /* 009a80ca MOV ECX,0xadcdd8 */
    {   /* 009a80cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a80d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a80cfu; recomp_jump(c, 0x9a80d4u); return;
}
__attribute__((noinline)) void fn_009a80d4(X86 *RECOMP_CTX c) {
    {   /* 009a80d4 PUSH 0x9e2030 */
        uint32_t v_ = 0x9e2030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a80d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a80deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a80d9u; recomp_jump(c, 0x9a80deu); return;
}
__attribute__((noinline)) void fn_009a80de(X86 *RECOMP_CTX c) {
    {   /* 009a80de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a80df RET */
}
__attribute__((noinline)) void fn_009a80e0(X86 *RECOMP_CTX c) {
    {   /* 009a80e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a80e2 PUSH 0xa145c4 */
        uint32_t v_ = 0xa145c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd018u;  /* 009a80e7 MOV ECX,0xadd018 */
    {   /* 009a80ec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a80f1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a80ecu; recomp_jump(c, 0x9a80f1u); return;
}
__attribute__((noinline)) void fn_009a80f1(X86 *RECOMP_CTX c) {
    {   /* 009a80f1 PUSH 0x9e2040 */
        uint32_t v_ = 0x9e2040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a80f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a80fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a80f6u; recomp_jump(c, 0x9a80fbu); return;
}
__attribute__((noinline)) void fn_009a80fb(X86 *RECOMP_CTX c) {
    {   /* 009a80fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a80fc RET */
}
__attribute__((noinline)) void fn_009a8100(X86 *RECOMP_CTX c) {
    {   /* 009a8100 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8105 PUSH 0xa145dc */
        uint32_t v_ = 0xa145dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcff0u;  /* 009a810a MOV ECX,0xadcff0 */
    {   /* 009a810f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8114u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a810fu; recomp_jump(c, 0x9a8114u); return;
}
__attribute__((noinline)) void fn_009a8114(X86 *RECOMP_CTX c) {
    {   /* 009a8114 PUSH 0x9e2050 */
        uint32_t v_ = 0x9e2050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a811eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8119u; recomp_jump(c, 0x9a811eu); return;
}
__attribute__((noinline)) void fn_009a811e(X86 *RECOMP_CTX c) {
    {   /* 009a811e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a811f RET */
}
__attribute__((noinline)) void fn_009a8120(X86 *RECOMP_CTX c) {
    {   /* 009a8120 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8125 PUSH 0xa145f0 */
        uint32_t v_ = 0xa145f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadce38u;  /* 009a812a MOV ECX,0xadce38 */
    {   /* 009a812f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8134u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a812fu; recomp_jump(c, 0x9a8134u); return;
}
__attribute__((noinline)) void fn_009a8134(X86 *RECOMP_CTX c) {
    {   /* 009a8134 PUSH 0x9e2060 */
        uint32_t v_ = 0x9e2060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a813eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8139u; recomp_jump(c, 0x9a813eu); return;
}
__attribute__((noinline)) void fn_009a813e(X86 *RECOMP_CTX c) {
    {   /* 009a813e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a813f RET */
}
__attribute__((noinline)) void fn_009a8140(X86 *RECOMP_CTX c) {
    {   /* 009a8140 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8142 PUSH 0xa1460c */
        uint32_t v_ = 0xa1460cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd0d8u;  /* 009a8147 MOV ECX,0xadd0d8 */
    {   /* 009a814c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8151u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a814cu; recomp_jump(c, 0x9a8151u); return;
}
__attribute__((noinline)) void fn_009a8151(X86 *RECOMP_CTX c) {
    {   /* 009a8151 PUSH 0x9e2070 */
        uint32_t v_ = 0x9e2070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8156 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a815bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8156u; recomp_jump(c, 0x9a815bu); return;
}
__attribute__((noinline)) void fn_009a815b(X86 *RECOMP_CTX c) {
    {   /* 009a815b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a815c RET */
}
__attribute__((noinline)) void fn_009a8160(X86 *RECOMP_CTX c) {
    {   /* 009a8160 PUSH 0x453b8000 */
        uint32_t v_ = 0x453b8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8165 PUSH 0xa14628 */
        uint32_t v_ = 0xa14628u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcb60u;  /* 009a816a MOV ECX,0xadcb60 */
    {   /* 009a816f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8174u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a816fu; recomp_jump(c, 0x9a8174u); return;
}
__attribute__((noinline)) void fn_009a8174(X86 *RECOMP_CTX c) {
    {   /* 009a8174 PUSH 0x9e2080 */
        uint32_t v_ = 0x9e2080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a817eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8179u; recomp_jump(c, 0x9a817eu); return;
}
__attribute__((noinline)) void fn_009a817e(X86 *RECOMP_CTX c) {
    {   /* 009a817e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a817f RET */
}
__attribute__((noinline)) void fn_009a8180(X86 *RECOMP_CTX c) {
    {   /* 009a8180 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8185 PUSH 0xa14644 */
        uint32_t v_ = 0xa14644u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadced0u;  /* 009a818a MOV ECX,0xadced0 */
    {   /* 009a818f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8194u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a818fu; recomp_jump(c, 0x9a8194u); return;
}
__attribute__((noinline)) void fn_009a8194(X86 *RECOMP_CTX c) {
    {   /* 009a8194 PUSH 0x9e2090 */
        uint32_t v_ = 0x9e2090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a819eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8199u; recomp_jump(c, 0x9a819eu); return;
}
__attribute__((noinline)) void fn_009a819e(X86 *RECOMP_CTX c) {
    {   /* 009a819e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a819f RET */
}
__attribute__((noinline)) void fn_009a81a0(X86 *RECOMP_CTX c) {
    {   /* 009a81a0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a81a2 PUSH 0xa14660 */
        uint32_t v_ = 0xa14660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcd98u;  /* 009a81a7 MOV ECX,0xadcd98 */
    {   /* 009a81ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a81b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a81acu; recomp_jump(c, 0x9a81b1u); return;
}
__attribute__((noinline)) void fn_009a81b1(X86 *RECOMP_CTX c) {
    {   /* 009a81b1 PUSH 0x9e20a0 */
        uint32_t v_ = 0x9e20a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a81b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a81bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a81b6u; recomp_jump(c, 0x9a81bbu); return;
}
__attribute__((noinline)) void fn_009a81bb(X86 *RECOMP_CTX c) {
    {   /* 009a81bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a81bc RET */
}
__attribute__((noinline)) void fn_009a81c0(X86 *RECOMP_CTX c) {
    {   /* 009a81c0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a81c2 PUSH 0xa14670 */
        uint32_t v_ = 0xa14670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd090u;  /* 009a81c7 MOV ECX,0xadd090 */
    {   /* 009a81cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a81d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a81ccu; recomp_jump(c, 0x9a81d1u); return;
}
__attribute__((noinline)) void fn_009a81d1(X86 *RECOMP_CTX c) {
    {   /* 009a81d1 PUSH 0x9e20b0 */
        uint32_t v_ = 0x9e20b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a81d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a81dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a81d6u; recomp_jump(c, 0x9a81dbu); return;
}
__attribute__((noinline)) void fn_009a81db(X86 *RECOMP_CTX c) {
    {   /* 009a81db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a81dc RET */
}
__attribute__((noinline)) void fn_009a81e0(X86 *RECOMP_CTX c) {
    {   /* 009a81e0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a81e5 PUSH 0xa14680 */
        uint32_t v_ = 0xa14680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadcba8u;  /* 009a81ea MOV ECX,0xadcba8 */
    {   /* 009a81ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a81f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a81efu; recomp_jump(c, 0x9a81f4u); return;
}
__attribute__((noinline)) void fn_009a81f4(X86 *RECOMP_CTX c) {
    {   /* 009a81f4 PUSH 0x9e20c0 */
        uint32_t v_ = 0x9e20c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a81f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a81feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a81f9u; recomp_jump(c, 0x9a81feu); return;
}
__attribute__((noinline)) void fn_009a81fe(X86 *RECOMP_CTX c) {
    {   /* 009a81fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a81ff RET */
}
__attribute__((noinline)) void fn_009a8200(X86 *RECOMP_CTX c) {
    {   /* 009a8200 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8205u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a8200u; recomp_jump(c, 0x9a8205u); return;
}
__attribute__((noinline)) void fn_009a8205(X86 *RECOMP_CTX c) {
    wr32(0xadd380u, (uint32_t)(c->r[0]));  /* 009a8205 MOV dword ptr [0xadd380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a820a RET */
}
__attribute__((noinline)) void fn_009a8210(X86 *RECOMP_CTX c) {
    {   /* 009a8210 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8215u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a8210u; recomp_jump(c, 0x9a8215u); return;
}
__attribute__((noinline)) void fn_009a8215(X86 *RECOMP_CTX c) {
    wr32(0xadd254u, (uint32_t)(c->r[0]));  /* 009a8215 MOV dword ptr [0xadd254],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a821a RET */
}
__attribute__((noinline)) void fn_009a8220(X86 *RECOMP_CTX c) {
    {   /* 009a8220 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8225u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a8220u; recomp_jump(c, 0x9a8225u); return;
}
__attribute__((noinline)) void fn_009a8225(X86 *RECOMP_CTX c) {
    wr32(0xadd30cu, (uint32_t)(c->r[0]));  /* 009a8225 MOV dword ptr [0xadd30c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a822a RET */
}
__attribute__((noinline)) void fn_009a8230(X86 *RECOMP_CTX c) {
    {   /* 009a8230 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8235u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a8230u; recomp_jump(c, 0x9a8235u); return;
}
__attribute__((noinline)) void fn_009a8235(X86 *RECOMP_CTX c) {
    wr32(0xadd70cu, (uint32_t)(c->r[0]));  /* 009a8235 MOV dword ptr [0xadd70c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a823a RET */
}
__attribute__((noinline)) void fn_009a8240(X86 *RECOMP_CTX c) {
    {   /* 009a8240 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8245u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a8240u; recomp_jump(c, 0x9a8245u); return;
}
__attribute__((noinline)) void fn_009a8245(X86 *RECOMP_CTX c) {
    wr32(0xadd488u, (uint32_t)(c->r[0]));  /* 009a8245 MOV dword ptr [0xadd488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a824a RET */
}
__attribute__((noinline)) void fn_009a8250(X86 *RECOMP_CTX c) {
    {   /* 009a8250 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8255u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a8250u; recomp_jump(c, 0x9a8255u); return;
}
__attribute__((noinline)) void fn_009a8255(X86 *RECOMP_CTX c) {
    wr32(0xadd238u, (uint32_t)(c->r[0]));  /* 009a8255 MOV dword ptr [0xadd238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a825a RET */
}
__attribute__((noinline)) void fn_009a8260(X86 *RECOMP_CTX c) {
    {   /* 009a8260 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8265u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a8260u; recomp_jump(c, 0x9a8265u); return;
}
__attribute__((noinline)) void fn_009a8265(X86 *RECOMP_CTX c) {
    wr32(0xadd7f8u, (uint32_t)(c->r[0]));  /* 009a8265 MOV dword ptr [0xadd7f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a826a RET */
}
__attribute__((noinline)) void fn_009a8270(X86 *RECOMP_CTX c) {
    {   /* 009a8270 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8275u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a8270u; recomp_jump(c, 0x9a8275u); return;
}
__attribute__((noinline)) void fn_009a8275(X86 *RECOMP_CTX c) {
    wr32(0xadd2a4u, (uint32_t)(c->r[0]));  /* 009a8275 MOV dword ptr [0xadd2a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a827a RET */
}
__attribute__((noinline)) void fn_009a8280(X86 *RECOMP_CTX c) {
    {   /* 009a8280 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8285u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a8280u; recomp_jump(c, 0x9a8285u); return;
}
__attribute__((noinline)) void fn_009a8285(X86 *RECOMP_CTX c) {
    wr32(0xadd2c4u, (uint32_t)(c->r[0]));  /* 009a8285 MOV dword ptr [0xadd2c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a828a RET */
}
__attribute__((noinline)) void fn_009a8290(X86 *RECOMP_CTX c) {
    {   /* 009a8290 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8295u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a8290u; recomp_jump(c, 0x9a8295u); return;
}
__attribute__((noinline)) void fn_009a8295(X86 *RECOMP_CTX c) {
    wr32(0xadd83cu, (uint32_t)(c->r[0]));  /* 009a8295 MOV dword ptr [0xadd83c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a829a RET */
}
__attribute__((noinline)) void fn_009a82a0(X86 *RECOMP_CTX c) {
    {   /* 009a82a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a82a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a82a0u; recomp_jump(c, 0x9a82a5u); return;
}
__attribute__((noinline)) void fn_009a82a5(X86 *RECOMP_CTX c) {
    wr32(0xadd6ccu, (uint32_t)(c->r[0]));  /* 009a82a5 MOV dword ptr [0xadd6cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a82aa RET */
}
__attribute__((noinline)) void fn_009a82b0(X86 *RECOMP_CTX c) {
    {   /* 009a82b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a82b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a82b0u; recomp_jump(c, 0x9a82b5u); return;
}
__attribute__((noinline)) void fn_009a82b5(X86 *RECOMP_CTX c) {
    wr32(0xadd2b0u, (uint32_t)(c->r[0]));  /* 009a82b5 MOV dword ptr [0xadd2b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a82ba RET */
}
__attribute__((noinline)) void fn_009a82c0(X86 *RECOMP_CTX c) {
    {   /* 009a82c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a82c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a82c0u; recomp_jump(c, 0x9a82c5u); return;
}
__attribute__((noinline)) void fn_009a82c5(X86 *RECOMP_CTX c) {
    wr32(0xadd7e4u, (uint32_t)(c->r[0]));  /* 009a82c5 MOV dword ptr [0xadd7e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a82ca RET */
}
__attribute__((noinline)) void fn_009a82d0(X86 *RECOMP_CTX c) {
    {   /* 009a82d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a82d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a82d0u; recomp_jump(c, 0x9a82d5u); return;
}
__attribute__((noinline)) void fn_009a82d5(X86 *RECOMP_CTX c) {
    wr32(0xadd280u, (uint32_t)(c->r[0]));  /* 009a82d5 MOV dword ptr [0xadd280],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a82da RET */
}
__attribute__((noinline)) void fn_009a82e0(X86 *RECOMP_CTX c) {
    {   /* 009a82e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a82e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a82e0u; recomp_jump(c, 0x9a82e5u); return;
}
__attribute__((noinline)) void fn_009a82e5(X86 *RECOMP_CTX c) {
    wr32(0xadd3ecu, (uint32_t)(c->r[0]));  /* 009a82e5 MOV dword ptr [0xadd3ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a82ea RET */
}
__attribute__((noinline)) void fn_009a82f0(X86 *RECOMP_CTX c) {
    {   /* 009a82f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a82f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a82f0u; recomp_jump(c, 0x9a82f5u); return;
}
__attribute__((noinline)) void fn_009a82f5(X86 *RECOMP_CTX c) {
    wr32(0xadd4dcu, (uint32_t)(c->r[0]));  /* 009a82f5 MOV dword ptr [0xadd4dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a82fa RET */
}
__attribute__((noinline)) void fn_009a8300(X86 *RECOMP_CTX c) {
    {   /* 009a8300 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8305u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a8300u; recomp_jump(c, 0x9a8305u); return;
}
__attribute__((noinline)) void fn_009a8305(X86 *RECOMP_CTX c) {
    wr32(0xadd4d8u, (uint32_t)(c->r[0]));  /* 009a8305 MOV dword ptr [0xadd4d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a830a RET */
}
__attribute__((noinline)) void fn_009a8310(X86 *RECOMP_CTX c) {
    {   /* 009a8310 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8315u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a8310u; recomp_jump(c, 0x9a8315u); return;
}
__attribute__((noinline)) void fn_009a8315(X86 *RECOMP_CTX c) {
    wr32(0xadd6c8u, (uint32_t)(c->r[0]));  /* 009a8315 MOV dword ptr [0xadd6c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a831a RET */
}
__attribute__((noinline)) void fn_009a8320(X86 *RECOMP_CTX c) {
    {   /* 009a8320 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8325u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a8320u; recomp_jump(c, 0x9a8325u); return;
}
__attribute__((noinline)) void fn_009a8325(X86 *RECOMP_CTX c) {
    wr32(0xadd4c4u, (uint32_t)(c->r[0]));  /* 009a8325 MOV dword ptr [0xadd4c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a832a RET */
}
__attribute__((noinline)) void fn_009a8330(X86 *RECOMP_CTX c) {
    {   /* 009a8330 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8335u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a8330u; recomp_jump(c, 0x9a8335u); return;
}
__attribute__((noinline)) void fn_009a8335(X86 *RECOMP_CTX c) {
    wr32(0xadd2c8u, (uint32_t)(c->r[0]));  /* 009a8335 MOV dword ptr [0xadd2c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a833a RET */
}
__attribute__((noinline)) void fn_009a8340(X86 *RECOMP_CTX c) {
    {   /* 009a8340 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8345u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a8340u; recomp_jump(c, 0x9a8345u); return;
}
__attribute__((noinline)) void fn_009a8345(X86 *RECOMP_CTX c) {
    wr32(0xadd6e0u, (uint32_t)(c->r[0]));  /* 009a8345 MOV dword ptr [0xadd6e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a834a RET */
}
__attribute__((noinline)) void fn_009a8350(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadd758u;  /* 009a8350 MOV ECX,0xadd758 */
    c->eip = 0x9a8355u; recomp_jump(c, 0x6f0c20u); return;  /* 009a8355 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a8360(X86 *RECOMP_CTX c) {
    {   /* 009a8360 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8365 PUSH 0xa146a8 */
        uint32_t v_ = 0xa146a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4f8u;  /* 009a836a MOV ECX,0xadd4f8 */
    {   /* 009a836f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8374u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a836fu; recomp_jump(c, 0x9a8374u); return;
}
__attribute__((noinline)) void fn_009a8374(X86 *RECOMP_CTX c) {
    {   /* 009a8374 PUSH 0x9e20d0 */
        uint32_t v_ = 0x9e20d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a837eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8379u; recomp_jump(c, 0x9a837eu); return;
}
__attribute__((noinline)) void fn_009a837e(X86 *RECOMP_CTX c) {
    {   /* 009a837e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a837f RET */
}
__attribute__((noinline)) void fn_009a8380(X86 *RECOMP_CTX c) {
    {   /* 009a8380 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8385 PUSH 0xa146bc */
        uint32_t v_ = 0xa146bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3f8u;  /* 009a838a MOV ECX,0xadd3f8 */
    {   /* 009a838f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8394u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a838fu; recomp_jump(c, 0x9a8394u); return;
}
__attribute__((noinline)) void fn_009a8394(X86 *RECOMP_CTX c) {
    {   /* 009a8394 PUSH 0x9e20e0 */
        uint32_t v_ = 0x9e20e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a839eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8399u; recomp_jump(c, 0x9a839eu); return;
}
__attribute__((noinline)) void fn_009a839e(X86 *RECOMP_CTX c) {
    {   /* 009a839e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a839f RET */
}
__attribute__((noinline)) void fn_009a83a0(X86 *RECOMP_CTX c) {
    {   /* 009a83a0 PUSH 0x3fa66666 */
        uint32_t v_ = 0x3fa66666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a83a5 PUSH 0xa146d0 */
        uint32_t v_ = 0xa146d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3f0u;  /* 009a83aa MOV ECX,0xadd3f0 */
    {   /* 009a83af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a83b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a83afu; recomp_jump(c, 0x9a83b4u); return;
}
__attribute__((noinline)) void fn_009a83b4(X86 *RECOMP_CTX c) {
    {   /* 009a83b4 PUSH 0x9e20f0 */
        uint32_t v_ = 0x9e20f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a83b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a83beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a83b9u; recomp_jump(c, 0x9a83beu); return;
}
__attribute__((noinline)) void fn_009a83be(X86 *RECOMP_CTX c) {
    {   /* 009a83be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a83bf RET */
}
__attribute__((noinline)) void fn_009a83c0(X86 *RECOMP_CTX c) {
    {   /* 009a83c0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a83c5 PUSH 0xa146e4 */
        uint32_t v_ = 0xa146e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd208u;  /* 009a83ca MOV ECX,0xadd208 */
    {   /* 009a83cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a83d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a83cfu; recomp_jump(c, 0x9a83d4u); return;
}
__attribute__((noinline)) void fn_009a83d4(X86 *RECOMP_CTX c) {
    {   /* 009a83d4 PUSH 0x9e2100 */
        uint32_t v_ = 0x9e2100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a83d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a83deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a83d9u; recomp_jump(c, 0x9a83deu); return;
}
__attribute__((noinline)) void fn_009a83de(X86 *RECOMP_CTX c) {
    {   /* 009a83de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a83df RET */
}
__attribute__((noinline)) void fn_009a83e0(X86 *RECOMP_CTX c) {
    {   /* 009a83e0 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a83e5 PUSH 0xa146f8 */
        uint32_t v_ = 0xa146f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3e4u;  /* 009a83ea MOV ECX,0xadd3e4 */
    {   /* 009a83ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a83f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a83efu; recomp_jump(c, 0x9a83f4u); return;
}
__attribute__((noinline)) void fn_009a83f4(X86 *RECOMP_CTX c) {
    {   /* 009a83f4 PUSH 0x9e2110 */
        uint32_t v_ = 0x9e2110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a83f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a83feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a83f9u; recomp_jump(c, 0x9a83feu); return;
}
__attribute__((noinline)) void fn_009a83fe(X86 *RECOMP_CTX c) {
    {   /* 009a83fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a83ff RET */
}
__attribute__((noinline)) void fn_009a8400(X86 *RECOMP_CTX c) {
    {   /* 009a8400 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8405 PUSH 0xa1470c */
        uint32_t v_ = 0xa1470cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd600u;  /* 009a840a MOV ECX,0xadd600 */
    {   /* 009a840f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8414u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a840fu; recomp_jump(c, 0x9a8414u); return;
}
__attribute__((noinline)) void fn_009a8414(X86 *RECOMP_CTX c) {
    {   /* 009a8414 PUSH 0x9e2120 */
        uint32_t v_ = 0x9e2120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a841eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8419u; recomp_jump(c, 0x9a841eu); return;
}
__attribute__((noinline)) void fn_009a841e(X86 *RECOMP_CTX c) {
    {   /* 009a841e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a841f RET */
}
__attribute__((noinline)) void fn_009a8420(X86 *RECOMP_CTX c) {
    {   /* 009a8420 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8425 PUSH 0xa14724 */
        uint32_t v_ = 0xa14724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd670u;  /* 009a842a MOV ECX,0xadd670 */
    {   /* 009a842f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8434u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a842fu; recomp_jump(c, 0x9a8434u); return;
}
__attribute__((noinline)) void fn_009a8434(X86 *RECOMP_CTX c) {
    {   /* 009a8434 PUSH 0x9e2130 */
        uint32_t v_ = 0x9e2130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a843eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8439u; recomp_jump(c, 0x9a843eu); return;
}
__attribute__((noinline)) void fn_009a843e(X86 *RECOMP_CTX c) {
    {   /* 009a843e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a843f RET */
}
__attribute__((noinline)) void fn_009a8440(X86 *RECOMP_CTX c) {
    {   /* 009a8440 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8445 PUSH 0xa14738 */
        uint32_t v_ = 0xa14738u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4c8u;  /* 009a844a MOV ECX,0xadd4c8 */
    {   /* 009a844f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8454u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a844fu; recomp_jump(c, 0x9a8454u); return;
}
__attribute__((noinline)) void fn_009a8454(X86 *RECOMP_CTX c) {
    {   /* 009a8454 PUSH 0x9e2140 */
        uint32_t v_ = 0x9e2140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a845eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8459u; recomp_jump(c, 0x9a845eu); return;
}
__attribute__((noinline)) void fn_009a845e(X86 *RECOMP_CTX c) {
    {   /* 009a845e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a845f RET */
}
__attribute__((noinline)) void fn_009a8460(X86 *RECOMP_CTX c) {
    {   /* 009a8460 PUSH 0xbf000000 */
        uint32_t v_ = 0xbf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8465 PUSH 0xa14748 */
        uint32_t v_ = 0xa14748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd418u;  /* 009a846a MOV ECX,0xadd418 */
    {   /* 009a846f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8474u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a846fu; recomp_jump(c, 0x9a8474u); return;
}
__attribute__((noinline)) void fn_009a8474(X86 *RECOMP_CTX c) {
    {   /* 009a8474 PUSH 0x9e2150 */
        uint32_t v_ = 0x9e2150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a847eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8479u; recomp_jump(c, 0x9a847eu); return;
}
__attribute__((noinline)) void fn_009a847e(X86 *RECOMP_CTX c) {
    {   /* 009a847e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a847f RET */
}
__attribute__((noinline)) void fn_009a8480(X86 *RECOMP_CTX c) {
    {   /* 009a8480 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8482 PUSH 0xa14758 */
        uint32_t v_ = 0xa14758u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3b4u;  /* 009a8487 MOV ECX,0xadd3b4 */
    {   /* 009a848c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8491u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a848cu; recomp_jump(c, 0x9a8491u); return;
}
__attribute__((noinline)) void fn_009a8491(X86 *RECOMP_CTX c) {
    {   /* 009a8491 PUSH 0x9e2160 */
        uint32_t v_ = 0x9e2160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8496 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a849bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8496u; recomp_jump(c, 0x9a849bu); return;
}
__attribute__((noinline)) void fn_009a849b(X86 *RECOMP_CTX c) {
    {   /* 009a849b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a849c RET */
}
__attribute__((noinline)) void fn_009a84a0(X86 *RECOMP_CTX c) {
    {   /* 009a84a0 PUSH 0x42f00000 */
        uint32_t v_ = 0x42f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a84a5 PUSH 0xa1476c */
        uint32_t v_ = 0xa1476cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1b8u;  /* 009a84aa MOV ECX,0xadd1b8 */
    {   /* 009a84af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a84b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a84afu; recomp_jump(c, 0x9a84b4u); return;
}
__attribute__((noinline)) void fn_009a84b4(X86 *RECOMP_CTX c) {
    {   /* 009a84b4 PUSH 0x9e2170 */
        uint32_t v_ = 0x9e2170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a84b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a84beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a84b9u; recomp_jump(c, 0x9a84beu); return;
}
__attribute__((noinline)) void fn_009a84be(X86 *RECOMP_CTX c) {
    {   /* 009a84be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a84bf RET */
}
__attribute__((noinline)) void fn_009a84c0(X86 *RECOMP_CTX c) {
    {   /* 009a84c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a84c2 PUSH 0xa14784 */
        uint32_t v_ = 0xa14784u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5c8u;  /* 009a84c7 MOV ECX,0xadd5c8 */
    {   /* 009a84cc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a84d1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a84ccu; recomp_jump(c, 0x9a84d1u); return;
}
__attribute__((noinline)) void fn_009a84d1(X86 *RECOMP_CTX c) {
    {   /* 009a84d1 PUSH 0x9e2180 */
        uint32_t v_ = 0x9e2180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a84d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a84dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a84d6u; recomp_jump(c, 0x9a84dbu); return;
}
__attribute__((noinline)) void fn_009a84db(X86 *RECOMP_CTX c) {
    {   /* 009a84db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a84dc RET */
}
__attribute__((noinline)) void fn_009a84e0(X86 *RECOMP_CTX c) {
    {   /* 009a84e0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a84e5 PUSH 0xa14794 */
        uint32_t v_ = 0xa14794u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3d4u;  /* 009a84ea MOV ECX,0xadd3d4 */
    {   /* 009a84ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a84f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a84efu; recomp_jump(c, 0x9a84f4u); return;
}
__attribute__((noinline)) void fn_009a84f4(X86 *RECOMP_CTX c) {
    {   /* 009a84f4 PUSH 0x9e2190 */
        uint32_t v_ = 0x9e2190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a84f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a84feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a84f9u; recomp_jump(c, 0x9a84feu); return;
}
__attribute__((noinline)) void fn_009a84fe(X86 *RECOMP_CTX c) {
    {   /* 009a84fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a84ff RET */
}
__attribute__((noinline)) void fn_009a8500(X86 *RECOMP_CTX c) {
    {   /* 009a8500 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8505 PUSH 0xa147a4 */
        uint32_t v_ = 0xa147a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd814u;  /* 009a850a MOV ECX,0xadd814 */
    {   /* 009a850f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8514u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a850fu; recomp_jump(c, 0x9a8514u); return;
}
__attribute__((noinline)) void fn_009a8514(X86 *RECOMP_CTX c) {
    {   /* 009a8514 PUSH 0x9e21a0 */
        uint32_t v_ = 0x9e21a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a851eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8519u; recomp_jump(c, 0x9a851eu); return;
}
__attribute__((noinline)) void fn_009a851e(X86 *RECOMP_CTX c) {
    {   /* 009a851e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a851f RET */
}
__attribute__((noinline)) void fn_009a8520(X86 *RECOMP_CTX c) {
    {   /* 009a8520 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8525 PUSH 0xa147bc */
        uint32_t v_ = 0xa147bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd530u;  /* 009a852a MOV ECX,0xadd530 */
    {   /* 009a852f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8534u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a852fu; recomp_jump(c, 0x9a8534u); return;
}
__attribute__((noinline)) void fn_009a8534(X86 *RECOMP_CTX c) {
    {   /* 009a8534 PUSH 0x9e21b0 */
        uint32_t v_ = 0x9e21b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a853eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8539u; recomp_jump(c, 0x9a853eu); return;
}
__attribute__((noinline)) void fn_009a853e(X86 *RECOMP_CTX c) {
    {   /* 009a853e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a853f RET */
}
__attribute__((noinline)) void fn_009a8540(X86 *RECOMP_CTX c) {
    {   /* 009a8540 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8542 PUSH 0xa147d4 */
        uint32_t v_ = 0xa147d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6c0u;  /* 009a8547 MOV ECX,0xadd6c0 */
    {   /* 009a854c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8551u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a854cu; recomp_jump(c, 0x9a8551u); return;
}
__attribute__((noinline)) void fn_009a8551(X86 *RECOMP_CTX c) {
    {   /* 009a8551 PUSH 0x9e21c0 */
        uint32_t v_ = 0x9e21c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8556 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a855bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8556u; recomp_jump(c, 0x9a855bu); return;
}
__attribute__((noinline)) void fn_009a855b(X86 *RECOMP_CTX c) {
    {   /* 009a855b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a855c RET */
}
__attribute__((noinline)) void fn_009a8560(X86 *RECOMP_CTX c) {
    {   /* 009a8560 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8565 PUSH 0xa147e8 */
        uint32_t v_ = 0xa147e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5c0u;  /* 009a856a MOV ECX,0xadd5c0 */
    {   /* 009a856f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8574u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a856fu; recomp_jump(c, 0x9a8574u); return;
}
__attribute__((noinline)) void fn_009a8574(X86 *RECOMP_CTX c) {
    {   /* 009a8574 PUSH 0x9e21d0 */
        uint32_t v_ = 0x9e21d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a857eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8579u; recomp_jump(c, 0x9a857eu); return;
}
__attribute__((noinline)) void fn_009a857e(X86 *RECOMP_CTX c) {
    {   /* 009a857e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a857f RET */
}
__attribute__((noinline)) void fn_009a8580(X86 *RECOMP_CTX c) {
    {   /* 009a8580 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8585 PUSH 0xa14804 */
        uint32_t v_ = 0xa14804u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4b4u;  /* 009a858a MOV ECX,0xadd4b4 */
    {   /* 009a858f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8594u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a858fu; recomp_jump(c, 0x9a8594u); return;
}
__attribute__((noinline)) void fn_009a8594(X86 *RECOMP_CTX c) {
    {   /* 009a8594 PUSH 0x9e21e0 */
        uint32_t v_ = 0x9e21e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8599 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a859eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8599u; recomp_jump(c, 0x9a859eu); return;
}
__attribute__((noinline)) void fn_009a859e(X86 *RECOMP_CTX c) {
    {   /* 009a859e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a859f RET */
}
__attribute__((noinline)) void fn_009a85a0(X86 *RECOMP_CTX c) {
    {   /* 009a85a0 PUSH 0x42960000 */
        uint32_t v_ = 0x42960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a85a5 PUSH 0xa1481c */
        uint32_t v_ = 0xa1481cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd710u;  /* 009a85aa MOV ECX,0xadd710 */
    {   /* 009a85af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a85b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a85afu; recomp_jump(c, 0x9a85b4u); return;
}
__attribute__((noinline)) void fn_009a85b4(X86 *RECOMP_CTX c) {
    {   /* 009a85b4 PUSH 0x9e21f0 */
        uint32_t v_ = 0x9e21f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a85b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a85beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a85b9u; recomp_jump(c, 0x9a85beu); return;
}
__attribute__((noinline)) void fn_009a85be(X86 *RECOMP_CTX c) {
    {   /* 009a85be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a85bf RET */
}
__attribute__((noinline)) void fn_009a85c0(X86 *RECOMP_CTX c) {
    {   /* 009a85c0 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a85c5 PUSH 0xa14830 */
        uint32_t v_ = 0xa14830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd468u;  /* 009a85ca MOV ECX,0xadd468 */
    {   /* 009a85cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a85d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a85cfu; recomp_jump(c, 0x9a85d4u); return;
}
__attribute__((noinline)) void fn_009a85d4(X86 *RECOMP_CTX c) {
    {   /* 009a85d4 PUSH 0x9e2200 */
        uint32_t v_ = 0x9e2200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a85d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a85deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a85d9u; recomp_jump(c, 0x9a85deu); return;
}
__attribute__((noinline)) void fn_009a85de(X86 *RECOMP_CTX c) {
    {   /* 009a85de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a85df RET */
}
__attribute__((noinline)) void fn_009a85e0(X86 *RECOMP_CTX c) {
    {   /* 009a85e0 PUSH 0x420c0000 */
        uint32_t v_ = 0x420c0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a85e5 PUSH 0xa14854 */
        uint32_t v_ = 0xa14854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1b0u;  /* 009a85ea MOV ECX,0xadd1b0 */
    {   /* 009a85ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a85f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a85efu; recomp_jump(c, 0x9a85f4u); return;
}
__attribute__((noinline)) void fn_009a85f4(X86 *RECOMP_CTX c) {
    {   /* 009a85f4 PUSH 0x9e2210 */
        uint32_t v_ = 0x9e2210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a85f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a85feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a85f9u; recomp_jump(c, 0x9a85feu); return;
}
__attribute__((noinline)) void fn_009a85fe(X86 *RECOMP_CTX c) {
    {   /* 009a85fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a85ff RET */
}
__attribute__((noinline)) void fn_009a8600(X86 *RECOMP_CTX c) {
    {   /* 009a8600 PUSH 0x42960000 */
        uint32_t v_ = 0x42960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8605 PUSH 0xa14870 */
        uint32_t v_ = 0xa14870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd480u;  /* 009a860a MOV ECX,0xadd480 */
    {   /* 009a860f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8614u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a860fu; recomp_jump(c, 0x9a8614u); return;
}
__attribute__((noinline)) void fn_009a8614(X86 *RECOMP_CTX c) {
    {   /* 009a8614 PUSH 0x9e2220 */
        uint32_t v_ = 0x9e2220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8619 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a861eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8619u; recomp_jump(c, 0x9a861eu); return;
}
__attribute__((noinline)) void fn_009a861e(X86 *RECOMP_CTX c) {
    {   /* 009a861e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a861f RET */
}
__attribute__((noinline)) void fn_009a8620(X86 *RECOMP_CTX c) {
    {   /* 009a8620 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8625 PUSH 0xa14890 */
        uint32_t v_ = 0xa14890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd560u;  /* 009a862a MOV ECX,0xadd560 */
    {   /* 009a862f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8634u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a862fu; recomp_jump(c, 0x9a8634u); return;
}
__attribute__((noinline)) void fn_009a8634(X86 *RECOMP_CTX c) {
    {   /* 009a8634 PUSH 0x9e2230 */
        uint32_t v_ = 0x9e2230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8639 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a863eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8639u; recomp_jump(c, 0x9a863eu); return;
}
__attribute__((noinline)) void fn_009a863e(X86 *RECOMP_CTX c) {
    {   /* 009a863e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a863f RET */
}
__attribute__((noinline)) void fn_009a8640(X86 *RECOMP_CTX c) {
    {   /* 009a8640 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8645 PUSH 0xa148a8 */
        uint32_t v_ = 0xa148a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd470u;  /* 009a864a MOV ECX,0xadd470 */
    {   /* 009a864f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8654u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a864fu; recomp_jump(c, 0x9a8654u); return;
}
__attribute__((noinline)) void fn_009a8654(X86 *RECOMP_CTX c) {
    {   /* 009a8654 PUSH 0x9e2240 */
        uint32_t v_ = 0x9e2240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a865eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8659u; recomp_jump(c, 0x9a865eu); return;
}
__attribute__((noinline)) void fn_009a865e(X86 *RECOMP_CTX c) {
    {   /* 009a865e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a865f RET */
}
__attribute__((noinline)) void fn_009a8660(X86 *RECOMP_CTX c) {
    {   /* 009a8660 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8665 PUSH 0xa148c4 */
        uint32_t v_ = 0xa148c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd658u;  /* 009a866a MOV ECX,0xadd658 */
    {   /* 009a866f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8674u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a866fu; recomp_jump(c, 0x9a8674u); return;
}
__attribute__((noinline)) void fn_009a8674(X86 *RECOMP_CTX c) {
    {   /* 009a8674 PUSH 0x9e2250 */
        uint32_t v_ = 0x9e2250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a867eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8679u; recomp_jump(c, 0x9a867eu); return;
}
__attribute__((noinline)) void fn_009a867e(X86 *RECOMP_CTX c) {
    {   /* 009a867e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a867f RET */
}
__attribute__((noinline)) void fn_009a8680(X86 *RECOMP_CTX c) {
    {   /* 009a8680 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8685 PUSH 0xa148e4 */
        uint32_t v_ = 0xa148e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd79cu;  /* 009a868a MOV ECX,0xadd79c */
    {   /* 009a868f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8694u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a868fu; recomp_jump(c, 0x9a8694u); return;
}
__attribute__((noinline)) void fn_009a8694(X86 *RECOMP_CTX c) {
    {   /* 009a8694 PUSH 0x9e2260 */
        uint32_t v_ = 0x9e2260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a869eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8699u; recomp_jump(c, 0x9a869eu); return;
}
__attribute__((noinline)) void fn_009a869e(X86 *RECOMP_CTX c) {
    {   /* 009a869e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a869f RET */
}
__attribute__((noinline)) void fn_009a86a0(X86 *RECOMP_CTX c) {
    {   /* 009a86a0 PUSH 0xc1700000 */
        uint32_t v_ = 0xc1700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a86a5 PUSH 0xa14900 */
        uint32_t v_ = 0xa14900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd550u;  /* 009a86aa MOV ECX,0xadd550 */
    {   /* 009a86af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a86b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a86afu; recomp_jump(c, 0x9a86b4u); return;
}
__attribute__((noinline)) void fn_009a86b4(X86 *RECOMP_CTX c) {
    {   /* 009a86b4 PUSH 0x9e2270 */
        uint32_t v_ = 0x9e2270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a86b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a86beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a86b9u; recomp_jump(c, 0x9a86beu); return;
}
__attribute__((noinline)) void fn_009a86be(X86 *RECOMP_CTX c) {
    {   /* 009a86be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a86bf RET */
}
__attribute__((noinline)) void fn_009a86c0(X86 *RECOMP_CTX c) {
    {   /* 009a86c0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a86c5 PUSH 0xa1491c */
        uint32_t v_ = 0xa1491cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd330u;  /* 009a86ca MOV ECX,0xadd330 */
    {   /* 009a86cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a86d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a86cfu; recomp_jump(c, 0x9a86d4u); return;
}
__attribute__((noinline)) void fn_009a86d4(X86 *RECOMP_CTX c) {
    {   /* 009a86d4 PUSH 0x9e2280 */
        uint32_t v_ = 0x9e2280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a86d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a86deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a86d9u; recomp_jump(c, 0x9a86deu); return;
}
__attribute__((noinline)) void fn_009a86de(X86 *RECOMP_CTX c) {
    {   /* 009a86de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a86df RET */
}
__attribute__((noinline)) void fn_009a86e0(X86 *RECOMP_CTX c) {
    {   /* 009a86e0 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a86e5 PUSH 0xa14930 */
        uint32_t v_ = 0xa14930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd75cu;  /* 009a86ea MOV ECX,0xadd75c */
    {   /* 009a86ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a86f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a86efu; recomp_jump(c, 0x9a86f4u); return;
}
__attribute__((noinline)) void fn_009a86f4(X86 *RECOMP_CTX c) {
    {   /* 009a86f4 PUSH 0x9e2290 */
        uint32_t v_ = 0x9e2290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a86f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a86feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a86f9u; recomp_jump(c, 0x9a86feu); return;
}
__attribute__((noinline)) void fn_009a86fe(X86 *RECOMP_CTX c) {
    {   /* 009a86fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a86ff RET */
}
__attribute__((noinline)) void fn_009a8700(X86 *RECOMP_CTX c) {
    {   /* 009a8700 PUSH 0x3fe66666 */
        uint32_t v_ = 0x3fe66666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8705 PUSH 0xa14944 */
        uint32_t v_ = 0xa14944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5d8u;  /* 009a870a MOV ECX,0xadd5d8 */
    {   /* 009a870f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8714u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a870fu; recomp_jump(c, 0x9a8714u); return;
}
__attribute__((noinline)) void fn_009a8714(X86 *RECOMP_CTX c) {
    {   /* 009a8714 PUSH 0x9e22a0 */
        uint32_t v_ = 0x9e22a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a871eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8719u; recomp_jump(c, 0x9a871eu); return;
}
__attribute__((noinline)) void fn_009a871e(X86 *RECOMP_CTX c) {
    {   /* 009a871e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a871f RET */
}
__attribute__((noinline)) void fn_009a8720(X86 *RECOMP_CTX c) {
    {   /* 009a8720 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8722 PUSH 0xa14958 */
        uint32_t v_ = 0xa14958u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd220u;  /* 009a8727 MOV ECX,0xadd220 */
    {   /* 009a872c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8731u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a872cu; recomp_jump(c, 0x9a8731u); return;
}
__attribute__((noinline)) void fn_009a8731(X86 *RECOMP_CTX c) {
    {   /* 009a8731 PUSH 0x9e22b0 */
        uint32_t v_ = 0x9e22b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8736 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a873bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8736u; recomp_jump(c, 0x9a873bu); return;
}
__attribute__((noinline)) void fn_009a873b(X86 *RECOMP_CTX c) {
    {   /* 009a873b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a873c RET */
}
__attribute__((noinline)) void fn_009a8740(X86 *RECOMP_CTX c) {
    {   /* 009a8740 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8745 PUSH 0xa14974 */
        uint32_t v_ = 0xa14974u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd160u;  /* 009a874a MOV ECX,0xadd160 */
    {   /* 009a874f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8754u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a874fu; recomp_jump(c, 0x9a8754u); return;
}
__attribute__((noinline)) void fn_009a8754(X86 *RECOMP_CTX c) {
    {   /* 009a8754 PUSH 0x9e22c0 */
        uint32_t v_ = 0x9e22c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a875eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8759u; recomp_jump(c, 0x9a875eu); return;
}
__attribute__((noinline)) void fn_009a875e(X86 *RECOMP_CTX c) {
    {   /* 009a875e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a875f RET */
}
__attribute__((noinline)) void fn_009a8760(X86 *RECOMP_CTX c) {
    {   /* 009a8760 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8765 PUSH 0xa14990 */
        uint32_t v_ = 0xa14990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3acu;  /* 009a876a MOV ECX,0xadd3ac */
    {   /* 009a876f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8774u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a876fu; recomp_jump(c, 0x9a8774u); return;
}
__attribute__((noinline)) void fn_009a8774(X86 *RECOMP_CTX c) {
    {   /* 009a8774 PUSH 0x9e22d0 */
        uint32_t v_ = 0x9e22d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8779 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a877eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8779u; recomp_jump(c, 0x9a877eu); return;
}
__attribute__((noinline)) void fn_009a877e(X86 *RECOMP_CTX c) {
    {   /* 009a877e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a877f RET */
}
__attribute__((noinline)) void fn_009a8780(X86 *RECOMP_CTX c) {
    {   /* 009a8780 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8785 PUSH 0xa149a4 */
        uint32_t v_ = 0xa149a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd618u;  /* 009a878a MOV ECX,0xadd618 */
    {   /* 009a878f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8794u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a878fu; recomp_jump(c, 0x9a8794u); return;
}
__attribute__((noinline)) void fn_009a8794(X86 *RECOMP_CTX c) {
    {   /* 009a8794 PUSH 0x9e22e0 */
        uint32_t v_ = 0x9e22e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a879eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8799u; recomp_jump(c, 0x9a879eu); return;
}
__attribute__((noinline)) void fn_009a879e(X86 *RECOMP_CTX c) {
    {   /* 009a879e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a879f RET */
}
__attribute__((noinline)) void fn_009a87a0(X86 *RECOMP_CTX c) {
    {   /* 009a87a0 PUSH 0x3c23d70a */
        uint32_t v_ = 0x3c23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a87a5 PUSH 0xa149b8 */
        uint32_t v_ = 0xa149b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd180u;  /* 009a87aa MOV ECX,0xadd180 */
    {   /* 009a87af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a87b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a87afu; recomp_jump(c, 0x9a87b4u); return;
}
__attribute__((noinline)) void fn_009a87b4(X86 *RECOMP_CTX c) {
    {   /* 009a87b4 PUSH 0x9e22f0 */
        uint32_t v_ = 0x9e22f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a87b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a87beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a87b9u; recomp_jump(c, 0x9a87beu); return;
}
__attribute__((noinline)) void fn_009a87be(X86 *RECOMP_CTX c) {
    {   /* 009a87be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a87bf RET */
}
__attribute__((noinline)) void fn_009a87c0(X86 *RECOMP_CTX c) {
    {   /* 009a87c0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a87c5 PUSH 0xa149d4 */
        uint32_t v_ = 0xa149d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd438u;  /* 009a87ca MOV ECX,0xadd438 */
    {   /* 009a87cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a87d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a87cfu; recomp_jump(c, 0x9a87d4u); return;
}
__attribute__((noinline)) void fn_009a87d4(X86 *RECOMP_CTX c) {
    {   /* 009a87d4 PUSH 0x9e2300 */
        uint32_t v_ = 0x9e2300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a87d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a87deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a87d9u; recomp_jump(c, 0x9a87deu); return;
}
__attribute__((noinline)) void fn_009a87de(X86 *RECOMP_CTX c) {
    {   /* 009a87de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a87df RET */
}
__attribute__((noinline)) void fn_009a87e0(X86 *RECOMP_CTX c) {
    {   /* 009a87e0 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a87e5 PUSH 0xa149f0 */
        uint32_t v_ = 0xa149f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5b0u;  /* 009a87ea MOV ECX,0xadd5b0 */
    {   /* 009a87ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a87f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a87efu; recomp_jump(c, 0x9a87f4u); return;
}
__attribute__((noinline)) void fn_009a87f4(X86 *RECOMP_CTX c) {
    {   /* 009a87f4 PUSH 0x9e2310 */
        uint32_t v_ = 0x9e2310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a87f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a87feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a87f9u; recomp_jump(c, 0x9a87feu); return;
}
__attribute__((noinline)) void fn_009a87fe(X86 *RECOMP_CTX c) {
    {   /* 009a87fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a87ff RET */
}
__attribute__((noinline)) void fn_009a8800(X86 *RECOMP_CTX c) {
    {   /* 009a8800 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8805 PUSH 0xa14a08 */
        uint32_t v_ = 0xa14a08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd368u;  /* 009a880a MOV ECX,0xadd368 */
    {   /* 009a880f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8814u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a880fu; recomp_jump(c, 0x9a8814u); return;
}
__attribute__((noinline)) void fn_009a8814(X86 *RECOMP_CTX c) {
    {   /* 009a8814 PUSH 0x9e2320 */
        uint32_t v_ = 0x9e2320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8819 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a881eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8819u; recomp_jump(c, 0x9a881eu); return;
}
__attribute__((noinline)) void fn_009a881e(X86 *RECOMP_CTX c) {
    {   /* 009a881e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a881f RET */
}
__attribute__((noinline)) void fn_009a8820(X86 *RECOMP_CTX c) {
    {   /* 009a8820 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8825 PUSH 0xa14a28 */
        uint32_t v_ = 0xa14a28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd774u;  /* 009a882a MOV ECX,0xadd774 */
    {   /* 009a882f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8834u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a882fu; recomp_jump(c, 0x9a8834u); return;
}
__attribute__((noinline)) void fn_009a8834(X86 *RECOMP_CTX c) {
    {   /* 009a8834 PUSH 0x9e2330 */
        uint32_t v_ = 0x9e2330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8839 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a883eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8839u; recomp_jump(c, 0x9a883eu); return;
}
__attribute__((noinline)) void fn_009a883e(X86 *RECOMP_CTX c) {
    {   /* 009a883e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a883f RET */
}
__attribute__((noinline)) void fn_009a8840(X86 *RECOMP_CTX c) {
    {   /* 009a8840 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8845 PUSH 0xa14a44 */
        uint32_t v_ = 0xa14a44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7acu;  /* 009a884a MOV ECX,0xadd7ac */
    {   /* 009a884f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8854u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a884fu; recomp_jump(c, 0x9a8854u); return;
}
__attribute__((noinline)) void fn_009a8854(X86 *RECOMP_CTX c) {
    {   /* 009a8854 PUSH 0x9e2340 */
        uint32_t v_ = 0x9e2340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8859 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a885eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8859u; recomp_jump(c, 0x9a885eu); return;
}
__attribute__((noinline)) void fn_009a885e(X86 *RECOMP_CTX c) {
    {   /* 009a885e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a885f RET */
}
__attribute__((noinline)) void fn_009a8860(X86 *RECOMP_CTX c) {
    {   /* 009a8860 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8865 PUSH 0xa14a60 */
        uint32_t v_ = 0xa14a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd318u;  /* 009a886a MOV ECX,0xadd318 */
    {   /* 009a886f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8874u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a886fu; recomp_jump(c, 0x9a8874u); return;
}
__attribute__((noinline)) void fn_009a8874(X86 *RECOMP_CTX c) {
    {   /* 009a8874 PUSH 0x9e2350 */
        uint32_t v_ = 0x9e2350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8879 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a887eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8879u; recomp_jump(c, 0x9a887eu); return;
}
__attribute__((noinline)) void fn_009a887e(X86 *RECOMP_CTX c) {
    {   /* 009a887e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a887f RET */
}
__attribute__((noinline)) void fn_009a8880(X86 *RECOMP_CTX c) {
    {   /* 009a8880 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8885 PUSH 0xa14a80 */
        uint32_t v_ = 0xa14a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd518u;  /* 009a888a MOV ECX,0xadd518 */
    {   /* 009a888f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8894u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a888fu; recomp_jump(c, 0x9a8894u); return;
}
__attribute__((noinline)) void fn_009a8894(X86 *RECOMP_CTX c) {
    {   /* 009a8894 PUSH 0x9e2360 */
        uint32_t v_ = 0x9e2360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8899 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a889eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8899u; recomp_jump(c, 0x9a889eu); return;
}
__attribute__((noinline)) void fn_009a889e(X86 *RECOMP_CTX c) {
    {   /* 009a889e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a889f RET */
}
__attribute__((noinline)) void fn_009a88a0(X86 *RECOMP_CTX c) {
    {   /* 009a88a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a88a2 PUSH 0xa14a98 */
        uint32_t v_ = 0xa14a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7d4u;  /* 009a88a7 MOV ECX,0xadd7d4 */
    {   /* 009a88ac CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a88b1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a88acu; recomp_jump(c, 0x9a88b1u); return;
}
__attribute__((noinline)) void fn_009a88b1(X86 *RECOMP_CTX c) {
    {   /* 009a88b1 PUSH 0x9e2370 */
        uint32_t v_ = 0x9e2370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a88b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a88bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a88b6u; recomp_jump(c, 0x9a88bbu); return;
}
__attribute__((noinline)) void fn_009a88bb(X86 *RECOMP_CTX c) {
    {   /* 009a88bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a88bc RET */
}
__attribute__((noinline)) void fn_009a88c0(X86 *RECOMP_CTX c) {
    {   /* 009a88c0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a88c5 PUSH 0xa14ab0 */
        uint32_t v_ = 0xa14ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd558u;  /* 009a88ca MOV ECX,0xadd558 */
    {   /* 009a88cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a88d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a88cfu; recomp_jump(c, 0x9a88d4u); return;
}
__attribute__((noinline)) void fn_009a88d4(X86 *RECOMP_CTX c) {
    {   /* 009a88d4 PUSH 0x9e2380 */
        uint32_t v_ = 0x9e2380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a88d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a88deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a88d9u; recomp_jump(c, 0x9a88deu); return;
}
__attribute__((noinline)) void fn_009a88de(X86 *RECOMP_CTX c) {
    {   /* 009a88de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a88df RET */
}
__attribute__((noinline)) void fn_009a88e0(X86 *RECOMP_CTX c) {
    {   /* 009a88e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a88e2 PUSH 0xa14ac8 */
        uint32_t v_ = 0xa14ac8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd384u;  /* 009a88e7 MOV ECX,0xadd384 */
    {   /* 009a88ec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a88f1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a88ecu; recomp_jump(c, 0x9a88f1u); return;
}
__attribute__((noinline)) void fn_009a88f1(X86 *RECOMP_CTX c) {
    {   /* 009a88f1 PUSH 0x9e2390 */
        uint32_t v_ = 0x9e2390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a88f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a88fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a88f6u; recomp_jump(c, 0x9a88fbu); return;
}
__attribute__((noinline)) void fn_009a88fb(X86 *RECOMP_CTX c) {
    {   /* 009a88fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a88fc RET */
}
__attribute__((noinline)) void fn_009a8900(X86 *RECOMP_CTX c) {
    {   /* 009a8900 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8905 PUSH 0xa14ae0 */
        uint32_t v_ = 0xa14ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd620u;  /* 009a890a MOV ECX,0xadd620 */
    {   /* 009a890f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8914u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a890fu; recomp_jump(c, 0x9a8914u); return;
}
__attribute__((noinline)) void fn_009a8914(X86 *RECOMP_CTX c) {
    {   /* 009a8914 PUSH 0x9e23a0 */
        uint32_t v_ = 0x9e23a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a891eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8919u; recomp_jump(c, 0x9a891eu); return;
}
__attribute__((noinline)) void fn_009a891e(X86 *RECOMP_CTX c) {
    {   /* 009a891e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a891f RET */
}
__attribute__((noinline)) void fn_009a8920(X86 *RECOMP_CTX c) {
    {   /* 009a8920 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8925 PUSH 0xa14af8 */
        uint32_t v_ = 0xa14af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2dcu;  /* 009a892a MOV ECX,0xadd2dc */
    {   /* 009a892f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8934u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a892fu; recomp_jump(c, 0x9a8934u); return;
}
__attribute__((noinline)) void fn_009a8934(X86 *RECOMP_CTX c) {
    {   /* 009a8934 PUSH 0x9e23b0 */
        uint32_t v_ = 0x9e23b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a893eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8939u; recomp_jump(c, 0x9a893eu); return;
}
__attribute__((noinline)) void fn_009a893e(X86 *RECOMP_CTX c) {
    {   /* 009a893e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a893f RET */
}
__attribute__((noinline)) void fn_009a8940(X86 *RECOMP_CTX c) {
    {   /* 009a8940 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8945 PUSH 0xa14b08 */
        uint32_t v_ = 0xa14b08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd210u;  /* 009a894a MOV ECX,0xadd210 */
    {   /* 009a894f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a894fu; recomp_jump(c, 0x9a8954u); return;
}
__attribute__((noinline)) void fn_009a8954(X86 *RECOMP_CTX c) {
    {   /* 009a8954 PUSH 0x9e23c0 */
        uint32_t v_ = 0x9e23c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a895eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8959u; recomp_jump(c, 0x9a895eu); return;
}
__attribute__((noinline)) void fn_009a895e(X86 *RECOMP_CTX c) {
    {   /* 009a895e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a895f RET */
}
__attribute__((noinline)) void fn_009a8960(X86 *RECOMP_CTX c) {
    {   /* 009a8960 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8965 PUSH 0xa14b18 */
        uint32_t v_ = 0xa14b18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd690u;  /* 009a896a MOV ECX,0xadd690 */
    {   /* 009a896f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8974u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a896fu; recomp_jump(c, 0x9a8974u); return;
}
__attribute__((noinline)) void fn_009a8974(X86 *RECOMP_CTX c) {
    {   /* 009a8974 PUSH 0x9e23d0 */
        uint32_t v_ = 0x9e23d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a897eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8979u; recomp_jump(c, 0x9a897eu); return;
}
__attribute__((noinline)) void fn_009a897e(X86 *RECOMP_CTX c) {
    {   /* 009a897e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a897f RET */
}
__attribute__((noinline)) void fn_009a8980(X86 *RECOMP_CTX c) {
    {   /* 009a8980 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8982 PUSH 0xa14b30 */
        uint32_t v_ = 0xa14b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3a4u;  /* 009a8987 MOV ECX,0xadd3a4 */
    {   /* 009a898c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8991u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a898cu; recomp_jump(c, 0x9a8991u); return;
}
__attribute__((noinline)) void fn_009a8991(X86 *RECOMP_CTX c) {
    {   /* 009a8991 PUSH 0x9e23e0 */
        uint32_t v_ = 0x9e23e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8996 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a899bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8996u; recomp_jump(c, 0x9a899bu); return;
}
__attribute__((noinline)) void fn_009a899b(X86 *RECOMP_CTX c) {
    {   /* 009a899b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a899c RET */
}
__attribute__((noinline)) void fn_009a89a0(X86 *RECOMP_CTX c) {
    {   /* 009a89a0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a89a5 PUSH 0xa14b48 */
        uint32_t v_ = 0xa14b48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd588u;  /* 009a89aa MOV ECX,0xadd588 */
    {   /* 009a89af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a89b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a89afu; recomp_jump(c, 0x9a89b4u); return;
}
__attribute__((noinline)) void fn_009a89b4(X86 *RECOMP_CTX c) {
    {   /* 009a89b4 PUSH 0x9e23f0 */
        uint32_t v_ = 0x9e23f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a89b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a89beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a89b9u; recomp_jump(c, 0x9a89beu); return;
}
__attribute__((noinline)) void fn_009a89be(X86 *RECOMP_CTX c) {
    {   /* 009a89be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a89bf RET */
}
__attribute__((noinline)) void fn_009a89c0(X86 *RECOMP_CTX c) {
    {   /* 009a89c0 PUSH 0x3eb33333 */
        uint32_t v_ = 0x3eb33333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a89c5 PUSH 0xa14b58 */
        uint32_t v_ = 0xa14b58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd520u;  /* 009a89ca MOV ECX,0xadd520 */
    {   /* 009a89cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a89d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a89cfu; recomp_jump(c, 0x9a89d4u); return;
}
__attribute__((noinline)) void fn_009a89d4(X86 *RECOMP_CTX c) {
    {   /* 009a89d4 PUSH 0x9e2400 */
        uint32_t v_ = 0x9e2400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a89d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a89deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a89d9u; recomp_jump(c, 0x9a89deu); return;
}
__attribute__((noinline)) void fn_009a89de(X86 *RECOMP_CTX c) {
    {   /* 009a89de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a89df RET */
}
__attribute__((noinline)) void fn_009a89e0(X86 *RECOMP_CTX c) {
    {   /* 009a89e0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a89e5 PUSH 0xa14b6c */
        uint32_t v_ = 0xa14b6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4e8u;  /* 009a89ea MOV ECX,0xadd4e8 */
    {   /* 009a89ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a89f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a89efu; recomp_jump(c, 0x9a89f4u); return;
}
__attribute__((noinline)) void fn_009a89f4(X86 *RECOMP_CTX c) {
    {   /* 009a89f4 PUSH 0x9e2410 */
        uint32_t v_ = 0x9e2410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a89f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a89feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a89f9u; recomp_jump(c, 0x9a89feu); return;
}
__attribute__((noinline)) void fn_009a89fe(X86 *RECOMP_CTX c) {
    {   /* 009a89fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a89ff RET */
}
__attribute__((noinline)) void fn_009a8a00(X86 *RECOMP_CTX c) {
    {   /* 009a8a00 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a02 PUSH 0xa14b7c */
        uint32_t v_ = 0xa14b7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7a4u;  /* 009a8a07 MOV ECX,0xadd7a4 */
    {   /* 009a8a0c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a11u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8a0cu; recomp_jump(c, 0x9a8a11u); return;
}
__attribute__((noinline)) void fn_009a8a11(X86 *RECOMP_CTX c) {
    {   /* 009a8a11 PUSH 0x9e2420 */
        uint32_t v_ = 0x9e2420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8a16u; recomp_jump(c, 0x9a8a1bu); return;
}
__attribute__((noinline)) void fn_009a8a1b(X86 *RECOMP_CTX c) {
    {   /* 009a8a1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8a1c RET */
}
__attribute__((noinline)) void fn_009a8a20(X86 *RECOMP_CTX c) {
    {   /* 009a8a20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a25 PUSH 0xa14b98 */
        uint32_t v_ = 0xa14b98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3bcu;  /* 009a8a2a MOV ECX,0xadd3bc */
    {   /* 009a8a2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8a2fu; recomp_jump(c, 0x9a8a34u); return;
}
__attribute__((noinline)) void fn_009a8a34(X86 *RECOMP_CTX c) {
    {   /* 009a8a34 PUSH 0x9e2430 */
        uint32_t v_ = 0x9e2430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8a39u; recomp_jump(c, 0x9a8a3eu); return;
}
__attribute__((noinline)) void fn_009a8a3e(X86 *RECOMP_CTX c) {
    {   /* 009a8a3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8a3f RET */
}
__attribute__((noinline)) void fn_009a8a40(X86 *RECOMP_CTX c) {
    {   /* 009a8a40 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a42 PUSH 0xa14bb4 */
        uint32_t v_ = 0xa14bb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6d8u;  /* 009a8a47 MOV ECX,0xadd6d8 */
    {   /* 009a8a4c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a51u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a8a4cu; recomp_jump(c, 0x9a8a51u); return;
}
__attribute__((noinline)) void fn_009a8a51(X86 *RECOMP_CTX c) {
    {   /* 009a8a51 PUSH 0x9e2440 */
        uint32_t v_ = 0x9e2440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8a56u; recomp_jump(c, 0x9a8a5bu); return;
}
__attribute__((noinline)) void fn_009a8a5b(X86 *RECOMP_CTX c) {
    {   /* 009a8a5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8a5c RET */
}
__attribute__((noinline)) void fn_009a8a60(X86 *RECOMP_CTX c) {
    {   /* 009a8a60 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a62 PUSH 0xa14bd0 */
        uint32_t v_ = 0xa14bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd218u;  /* 009a8a67 MOV ECX,0xadd218 */
    {   /* 009a8a6c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a71u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a8a6cu; recomp_jump(c, 0x9a8a71u); return;
}
__attribute__((noinline)) void fn_009a8a71(X86 *RECOMP_CTX c) {
    {   /* 009a8a71 PUSH 0x9e2450 */
        uint32_t v_ = 0x9e2450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8a76u; recomp_jump(c, 0x9a8a7bu); return;
}
__attribute__((noinline)) void fn_009a8a7b(X86 *RECOMP_CTX c) {
    {   /* 009a8a7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8a7c RET */
}
__attribute__((noinline)) void fn_009a8a80(X86 *RECOMP_CTX c) {
    {   /* 009a8a80 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a82 PUSH 0xa14bec */
        uint32_t v_ = 0xa14becu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd408u;  /* 009a8a87 MOV ECX,0xadd408 */
    {   /* 009a8a8c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a91u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a8a8cu; recomp_jump(c, 0x9a8a91u); return;
}
__attribute__((noinline)) void fn_009a8a91(X86 *RECOMP_CTX c) {
    {   /* 009a8a91 PUSH 0x9e2460 */
        uint32_t v_ = 0x9e2460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8a96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8a9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8a96u; recomp_jump(c, 0x9a8a9bu); return;
}
__attribute__((noinline)) void fn_009a8a9b(X86 *RECOMP_CTX c) {
    {   /* 009a8a9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8a9c RET */
}
__attribute__((noinline)) void fn_009a8aa0(X86 *RECOMP_CTX c) {
    {   /* 009a8aa0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8aa2 PUSH 0xa14c04 */
        uint32_t v_ = 0xa14c04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5f8u;  /* 009a8aa7 MOV ECX,0xadd5f8 */
    {   /* 009a8aac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8ab1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a8aacu; recomp_jump(c, 0x9a8ab1u); return;
}
__attribute__((noinline)) void fn_009a8ab1(X86 *RECOMP_CTX c) {
    {   /* 009a8ab1 PUSH 0x9e2470 */
        uint32_t v_ = 0x9e2470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ab6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8abbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8ab6u; recomp_jump(c, 0x9a8abbu); return;
}
__attribute__((noinline)) void fn_009a8abb(X86 *RECOMP_CTX c) {
    {   /* 009a8abb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8abc RET */
}
__attribute__((noinline)) void fn_009a8ac0(X86 *RECOMP_CTX c) {
    {   /* 009a8ac0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ac2 PUSH 0xa14c20 */
        uint32_t v_ = 0xa14c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd718u;  /* 009a8ac7 MOV ECX,0xadd718 */
    {   /* 009a8acc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8ad1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a8accu; recomp_jump(c, 0x9a8ad1u); return;
}
__attribute__((noinline)) void fn_009a8ad1(X86 *RECOMP_CTX c) {
    {   /* 009a8ad1 PUSH 0x9e2480 */
        uint32_t v_ = 0x9e2480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ad6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8adbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8ad6u; recomp_jump(c, 0x9a8adbu); return;
}
__attribute__((noinline)) void fn_009a8adb(X86 *RECOMP_CTX c) {
    {   /* 009a8adb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8adc RET */
}
__attribute__((noinline)) void fn_009a8ae0(X86 *RECOMP_CTX c) {
    {   /* 009a8ae0 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ae2 PUSH 0xa14c38 */
        uint32_t v_ = 0xa14c38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd678u;  /* 009a8ae7 MOV ECX,0xadd678 */
    {   /* 009a8aec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8af1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a8aecu; recomp_jump(c, 0x9a8af1u); return;
}
__attribute__((noinline)) void fn_009a8af1(X86 *RECOMP_CTX c) {
    {   /* 009a8af1 PUSH 0x9e2490 */
        uint32_t v_ = 0x9e2490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8af6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8afbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8af6u; recomp_jump(c, 0x9a8afbu); return;
}
__attribute__((noinline)) void fn_009a8afb(X86 *RECOMP_CTX c) {
    {   /* 009a8afb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8afc RET */
}
__attribute__((noinline)) void fn_009a8b00(X86 *RECOMP_CTX c) {
    {   /* 009a8b00 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b02 PUSH 0xa14c54 */
        uint32_t v_ = 0xa14c54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd528u;  /* 009a8b07 MOV ECX,0xadd528 */
    {   /* 009a8b0c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b11u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8b0cu; recomp_jump(c, 0x9a8b11u); return;
}
__attribute__((noinline)) void fn_009a8b11(X86 *RECOMP_CTX c) {
    {   /* 009a8b11 PUSH 0x9e24a0 */
        uint32_t v_ = 0x9e24a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8b16u; recomp_jump(c, 0x9a8b1bu); return;
}
__attribute__((noinline)) void fn_009a8b1b(X86 *RECOMP_CTX c) {
    {   /* 009a8b1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8b1c RET */
}
__attribute__((noinline)) void fn_009a8b20(X86 *RECOMP_CTX c) {
    {   /* 009a8b20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b25 PUSH 0xa14c64 */
        uint32_t v_ = 0xa14c64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7e8u;  /* 009a8b2a MOV ECX,0xadd7e8 */
    {   /* 009a8b2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8b2fu; recomp_jump(c, 0x9a8b34u); return;
}
__attribute__((noinline)) void fn_009a8b34(X86 *RECOMP_CTX c) {
    {   /* 009a8b34 PUSH 0x9e24b0 */
        uint32_t v_ = 0x9e24b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8b39u; recomp_jump(c, 0x9a8b3eu); return;
}
__attribute__((noinline)) void fn_009a8b3e(X86 *RECOMP_CTX c) {
    {   /* 009a8b3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8b3f RET */
}
__attribute__((noinline)) void fn_009a8b40(X86 *RECOMP_CTX c) {
    {   /* 009a8b40 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b45 PUSH 0xa14c74 */
        uint32_t v_ = 0xa14c74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd548u;  /* 009a8b4a MOV ECX,0xadd548 */
    {   /* 009a8b4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8b4fu; recomp_jump(c, 0x9a8b54u); return;
}
__attribute__((noinline)) void fn_009a8b54(X86 *RECOMP_CTX c) {
    {   /* 009a8b54 PUSH 0x9e24c0 */
        uint32_t v_ = 0x9e24c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8b59u; recomp_jump(c, 0x9a8b5eu); return;
}
__attribute__((noinline)) void fn_009a8b5e(X86 *RECOMP_CTX c) {
    {   /* 009a8b5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8b5f RET */
}
__attribute__((noinline)) void fn_009a8b60(X86 *RECOMP_CTX c) {
    {   /* 009a8b60 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b65 PUSH 0xa14c80 */
        uint32_t v_ = 0xa14c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2ccu;  /* 009a8b6a MOV ECX,0xadd2cc */
    {   /* 009a8b6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8b6fu; recomp_jump(c, 0x9a8b74u); return;
}
__attribute__((noinline)) void fn_009a8b74(X86 *RECOMP_CTX c) {
    {   /* 009a8b74 PUSH 0x9e24d0 */
        uint32_t v_ = 0x9e24d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8b79u; recomp_jump(c, 0x9a8b7eu); return;
}
__attribute__((noinline)) void fn_009a8b7e(X86 *RECOMP_CTX c) {
    {   /* 009a8b7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8b7f RET */
}
__attribute__((noinline)) void fn_009a8b80(X86 *RECOMP_CTX c) {
    {   /* 009a8b80 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b85 PUSH 0xa14c98 */
        uint32_t v_ = 0xa14c98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd668u;  /* 009a8b8a MOV ECX,0xadd668 */
    {   /* 009a8b8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8b8fu; recomp_jump(c, 0x9a8b94u); return;
}
__attribute__((noinline)) void fn_009a8b94(X86 *RECOMP_CTX c) {
    {   /* 009a8b94 PUSH 0x9e24e0 */
        uint32_t v_ = 0x9e24e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8b99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8b9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8b99u; recomp_jump(c, 0x9a8b9eu); return;
}
__attribute__((noinline)) void fn_009a8b9e(X86 *RECOMP_CTX c) {
    {   /* 009a8b9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8b9f RET */
}
__attribute__((noinline)) void fn_009a8ba0(X86 *RECOMP_CTX c) {
    {   /* 009a8ba0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ba5 PUSH 0xa14cb4 */
        uint32_t v_ = 0xa14cb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5a8u;  /* 009a8baa MOV ECX,0xadd5a8 */
    {   /* 009a8baf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8bb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8bafu; recomp_jump(c, 0x9a8bb4u); return;
}
__attribute__((noinline)) void fn_009a8bb4(X86 *RECOMP_CTX c) {
    {   /* 009a8bb4 PUSH 0x9e24f0 */
        uint32_t v_ = 0x9e24f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8bb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8bbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8bb9u; recomp_jump(c, 0x9a8bbeu); return;
}
__attribute__((noinline)) void fn_009a8bbe(X86 *RECOMP_CTX c) {
    {   /* 009a8bbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8bbf RET */
}
__attribute__((noinline)) void fn_009a8bc0(X86 *RECOMP_CTX c) {
    {   /* 009a8bc0 PUSH 0x42800000 */
        uint32_t v_ = 0x42800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8bc5 PUSH 0xa14ccc */
        uint32_t v_ = 0xa14cccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd23cu;  /* 009a8bca MOV ECX,0xadd23c */
    {   /* 009a8bcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8bd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8bcfu; recomp_jump(c, 0x9a8bd4u); return;
}
__attribute__((noinline)) void fn_009a8bd4(X86 *RECOMP_CTX c) {
    {   /* 009a8bd4 PUSH 0x9e2500 */
        uint32_t v_ = 0x9e2500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8bd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8bdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8bd9u; recomp_jump(c, 0x9a8bdeu); return;
}
__attribute__((noinline)) void fn_009a8bde(X86 *RECOMP_CTX c) {
    {   /* 009a8bde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8bdf RET */
}
__attribute__((noinline)) void fn_009a8be0(X86 *RECOMP_CTX c) {
    {   /* 009a8be0 PUSH 0x43000000 */
        uint32_t v_ = 0x43000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8be5 PUSH 0xa14ce8 */
        uint32_t v_ = 0xa14ce8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd338u;  /* 009a8bea MOV ECX,0xadd338 */
    {   /* 009a8bef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8bf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8befu; recomp_jump(c, 0x9a8bf4u); return;
}
__attribute__((noinline)) void fn_009a8bf4(X86 *RECOMP_CTX c) {
    {   /* 009a8bf4 PUSH 0x9e2510 */
        uint32_t v_ = 0x9e2510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8bf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8bfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8bf9u; recomp_jump(c, 0x9a8bfeu); return;
}
__attribute__((noinline)) void fn_009a8bfe(X86 *RECOMP_CTX c) {
    {   /* 009a8bfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8bff RET */
}
__attribute__((noinline)) void fn_009a8c00(X86 *RECOMP_CTX c) {
    {   /* 009a8c00 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c05 PUSH 0xa14cf8 */
        uint32_t v_ = 0xa14cf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd510u;  /* 009a8c0a MOV ECX,0xadd510 */
    {   /* 009a8c0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8c0fu; recomp_jump(c, 0x9a8c14u); return;
}
__attribute__((noinline)) void fn_009a8c14(X86 *RECOMP_CTX c) {
    {   /* 009a8c14 PUSH 0x9e2520 */
        uint32_t v_ = 0x9e2520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8c19u; recomp_jump(c, 0x9a8c1eu); return;
}
__attribute__((noinline)) void fn_009a8c1e(X86 *RECOMP_CTX c) {
    {   /* 009a8c1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8c1f RET */
}
__attribute__((noinline)) void fn_009a8c20(X86 *RECOMP_CTX c) {
    {   /* 009a8c20 PUSH 0x43000000 */
        uint32_t v_ = 0x43000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c25 PUSH 0xa14d0c */
        uint32_t v_ = 0xa14d0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd538u;  /* 009a8c2a MOV ECX,0xadd538 */
    {   /* 009a8c2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8c2fu; recomp_jump(c, 0x9a8c34u); return;
}
__attribute__((noinline)) void fn_009a8c34(X86 *RECOMP_CTX c) {
    {   /* 009a8c34 PUSH 0x9e2530 */
        uint32_t v_ = 0x9e2530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8c39u; recomp_jump(c, 0x9a8c3eu); return;
}
__attribute__((noinline)) void fn_009a8c3e(X86 *RECOMP_CTX c) {
    {   /* 009a8c3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8c3f RET */
}
__attribute__((noinline)) void fn_009a8c40(X86 *RECOMP_CTX c) {
    {   /* 009a8c40 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c45 PUSH 0xa14d28 */
        uint32_t v_ = 0xa14d28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3c4u;  /* 009a8c4a MOV ECX,0xadd3c4 */
    {   /* 009a8c4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8c4fu; recomp_jump(c, 0x9a8c54u); return;
}
__attribute__((noinline)) void fn_009a8c54(X86 *RECOMP_CTX c) {
    {   /* 009a8c54 PUSH 0x9e2540 */
        uint32_t v_ = 0x9e2540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8c59u; recomp_jump(c, 0x9a8c5eu); return;
}
__attribute__((noinline)) void fn_009a8c5e(X86 *RECOMP_CTX c) {
    {   /* 009a8c5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8c5f RET */
}
__attribute__((noinline)) void fn_009a8c60(X86 *RECOMP_CTX c) {
    {   /* 009a8c60 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c65 PUSH 0xa14d44 */
        uint32_t v_ = 0xa14d44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6e4u;  /* 009a8c6a MOV ECX,0xadd6e4 */
    {   /* 009a8c6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8c6fu; recomp_jump(c, 0x9a8c74u); return;
}
__attribute__((noinline)) void fn_009a8c74(X86 *RECOMP_CTX c) {
    {   /* 009a8c74 PUSH 0x9e2550 */
        uint32_t v_ = 0x9e2550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8c79u; recomp_jump(c, 0x9a8c7eu); return;
}
__attribute__((noinline)) void fn_009a8c7e(X86 *RECOMP_CTX c) {
    {   /* 009a8c7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8c7f RET */
}
__attribute__((noinline)) void fn_009a8c80(X86 *RECOMP_CTX c) {
    {   /* 009a8c80 PUSH 0x3c23d70a */
        uint32_t v_ = 0x3c23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c85 PUSH 0xa14d64 */
        uint32_t v_ = 0xa14d64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7f0u;  /* 009a8c8a MOV ECX,0xadd7f0 */
    {   /* 009a8c8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8c8fu; recomp_jump(c, 0x9a8c94u); return;
}
__attribute__((noinline)) void fn_009a8c94(X86 *RECOMP_CTX c) {
    {   /* 009a8c94 PUSH 0x9e2560 */
        uint32_t v_ = 0x9e2560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8c99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8c9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8c99u; recomp_jump(c, 0x9a8c9eu); return;
}
__attribute__((noinline)) void fn_009a8c9e(X86 *RECOMP_CTX c) {
    {   /* 009a8c9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8c9f RET */
}
__attribute__((noinline)) void fn_009a8ca0(X86 *RECOMP_CTX c) {
    {   /* 009a8ca0 PUSH 0x3eb33333 */
        uint32_t v_ = 0x3eb33333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ca5 PUSH 0xa14d7c */
        uint32_t v_ = 0xa14d7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4bcu;  /* 009a8caa MOV ECX,0xadd4bc */
    {   /* 009a8caf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8cb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8cafu; recomp_jump(c, 0x9a8cb4u); return;
}
__attribute__((noinline)) void fn_009a8cb4(X86 *RECOMP_CTX c) {
    {   /* 009a8cb4 PUSH 0x9e2570 */
        uint32_t v_ = 0x9e2570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8cb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8cbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8cb9u; recomp_jump(c, 0x9a8cbeu); return;
}
__attribute__((noinline)) void fn_009a8cbe(X86 *RECOMP_CTX c) {
    {   /* 009a8cbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8cbf RET */
}
__attribute__((noinline)) void fn_009a8cc0(X86 *RECOMP_CTX c) {
    {   /* 009a8cc0 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8cc5 PUSH 0xa14d94 */
        uint32_t v_ = 0xa14d94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd508u;  /* 009a8cca MOV ECX,0xadd508 */
    {   /* 009a8ccf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8cd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8ccfu; recomp_jump(c, 0x9a8cd4u); return;
}
__attribute__((noinline)) void fn_009a8cd4(X86 *RECOMP_CTX c) {
    {   /* 009a8cd4 PUSH 0x9e2580 */
        uint32_t v_ = 0x9e2580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8cd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8cdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8cd9u; recomp_jump(c, 0x9a8cdeu); return;
}
__attribute__((noinline)) void fn_009a8cde(X86 *RECOMP_CTX c) {
    {   /* 009a8cde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8cdf RET */
}
__attribute__((noinline)) void fn_009a8ce0(X86 *RECOMP_CTX c) {
    {   /* 009a8ce0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ce5 PUSH 0xa14db0 */
        uint32_t v_ = 0xa14db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd540u;  /* 009a8cea MOV ECX,0xadd540 */
    {   /* 009a8cef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8cf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8cefu; recomp_jump(c, 0x9a8cf4u); return;
}
__attribute__((noinline)) void fn_009a8cf4(X86 *RECOMP_CTX c) {
    {   /* 009a8cf4 PUSH 0x9e2590 */
        uint32_t v_ = 0x9e2590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8cf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8cfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8cf9u; recomp_jump(c, 0x9a8cfeu); return;
}
__attribute__((noinline)) void fn_009a8cfe(X86 *RECOMP_CTX c) {
    {   /* 009a8cfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8cff RET */
}
__attribute__((noinline)) void fn_009a8d00(X86 *RECOMP_CTX c) {
    {   /* 009a8d00 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d05 PUSH 0xa14dcc */
        uint32_t v_ = 0xa14dccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5b8u;  /* 009a8d0a MOV ECX,0xadd5b8 */
    {   /* 009a8d0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8d0fu; recomp_jump(c, 0x9a8d14u); return;
}
__attribute__((noinline)) void fn_009a8d14(X86 *RECOMP_CTX c) {
    {   /* 009a8d14 PUSH 0x9e25a0 */
        uint32_t v_ = 0x9e25a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8d19u; recomp_jump(c, 0x9a8d1eu); return;
}
__attribute__((noinline)) void fn_009a8d1e(X86 *RECOMP_CTX c) {
    {   /* 009a8d1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8d1f RET */
}
__attribute__((noinline)) void fn_009a8d20(X86 *RECOMP_CTX c) {
    {   /* 009a8d20 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d25 PUSH 0xa14df0 */
        uint32_t v_ = 0xa14df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1c0u;  /* 009a8d2a MOV ECX,0xadd1c0 */
    {   /* 009a8d2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8d2fu; recomp_jump(c, 0x9a8d34u); return;
}
__attribute__((noinline)) void fn_009a8d34(X86 *RECOMP_CTX c) {
    {   /* 009a8d34 PUSH 0x9e25b0 */
        uint32_t v_ = 0x9e25b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8d39u; recomp_jump(c, 0x9a8d3eu); return;
}
__attribute__((noinline)) void fn_009a8d3e(X86 *RECOMP_CTX c) {
    {   /* 009a8d3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8d3f RET */
}
__attribute__((noinline)) void fn_009a8d40(X86 *RECOMP_CTX c) {
    {   /* 009a8d40 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d45 PUSH 0xa14e0c */
        uint32_t v_ = 0xa14e0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2d4u;  /* 009a8d4a MOV ECX,0xadd2d4 */
    {   /* 009a8d4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8d4fu; recomp_jump(c, 0x9a8d54u); return;
}
__attribute__((noinline)) void fn_009a8d54(X86 *RECOMP_CTX c) {
    {   /* 009a8d54 PUSH 0x9e25c0 */
        uint32_t v_ = 0x9e25c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8d59u; recomp_jump(c, 0x9a8d5eu); return;
}
__attribute__((noinline)) void fn_009a8d5e(X86 *RECOMP_CTX c) {
    {   /* 009a8d5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8d5f RET */
}
__attribute__((noinline)) void fn_009a8d60(X86 *RECOMP_CTX c) {
    {   /* 009a8d60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d62 PUSH 0xa14e20 */
        uint32_t v_ = 0xa14e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7b4u;  /* 009a8d67 MOV ECX,0xadd7b4 */
    {   /* 009a8d6c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d71u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8d6cu; recomp_jump(c, 0x9a8d71u); return;
}
__attribute__((noinline)) void fn_009a8d71(X86 *RECOMP_CTX c) {
    {   /* 009a8d71 PUSH 0x9e25d0 */
        uint32_t v_ = 0x9e25d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8d76u; recomp_jump(c, 0x9a8d7bu); return;
}
__attribute__((noinline)) void fn_009a8d7b(X86 *RECOMP_CTX c) {
    {   /* 009a8d7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8d7c RET */
}
__attribute__((noinline)) void fn_009a8d80(X86 *RECOMP_CTX c) {
    {   /* 009a8d80 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d85 PUSH 0xa14e34 */
        uint32_t v_ = 0xa14e34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2b4u;  /* 009a8d8a MOV ECX,0xadd2b4 */
    {   /* 009a8d8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8d8fu; recomp_jump(c, 0x9a8d94u); return;
}
__attribute__((noinline)) void fn_009a8d94(X86 *RECOMP_CTX c) {
    {   /* 009a8d94 PUSH 0x9e25e0 */
        uint32_t v_ = 0x9e25e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8d99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8d9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8d99u; recomp_jump(c, 0x9a8d9eu); return;
}
__attribute__((noinline)) void fn_009a8d9e(X86 *RECOMP_CTX c) {
    {   /* 009a8d9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8d9f RET */
}
__attribute__((noinline)) void fn_009a8da0(X86 *RECOMP_CTX c) {
    {   /* 009a8da0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8da2 PUSH 0xa14e48 */
        uint32_t v_ = 0xa14e48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd590u;  /* 009a8da7 MOV ECX,0xadd590 */
    {   /* 009a8dac CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8db1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8dacu; recomp_jump(c, 0x9a8db1u); return;
}
__attribute__((noinline)) void fn_009a8db1(X86 *RECOMP_CTX c) {
    {   /* 009a8db1 PUSH 0x9e25f0 */
        uint32_t v_ = 0x9e25f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8db6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8dbbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8db6u; recomp_jump(c, 0x9a8dbbu); return;
}
__attribute__((noinline)) void fn_009a8dbb(X86 *RECOMP_CTX c) {
    {   /* 009a8dbb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8dbc RET */
}
__attribute__((noinline)) void fn_009a8dc0(X86 *RECOMP_CTX c) {
    {   /* 009a8dc0 PUSH 0xc0400000 */
        uint32_t v_ = 0xc0400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8dc5 PUSH 0xa14e60 */
        uint32_t v_ = 0xa14e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd430u;  /* 009a8dca MOV ECX,0xadd430 */
    {   /* 009a8dcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8dd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8dcfu; recomp_jump(c, 0x9a8dd4u); return;
}
__attribute__((noinline)) void fn_009a8dd4(X86 *RECOMP_CTX c) {
    {   /* 009a8dd4 PUSH 0x9e2600 */
        uint32_t v_ = 0x9e2600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8dd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8ddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8dd9u; recomp_jump(c, 0x9a8ddeu); return;
}
__attribute__((noinline)) void fn_009a8dde(X86 *RECOMP_CTX c) {
    {   /* 009a8dde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8ddf RET */
}
__attribute__((noinline)) void fn_009a8de0(X86 *RECOMP_CTX c) {
    {   /* 009a8de0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8de5 PUSH 0xa14e78 */
        uint32_t v_ = 0xa14e78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd28cu;  /* 009a8dea MOV ECX,0xadd28c */
    {   /* 009a8def CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8df4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8defu; recomp_jump(c, 0x9a8df4u); return;
}
__attribute__((noinline)) void fn_009a8df4(X86 *RECOMP_CTX c) {
    {   /* 009a8df4 PUSH 0x9e2610 */
        uint32_t v_ = 0x9e2610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8df9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8dfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8df9u; recomp_jump(c, 0x9a8dfeu); return;
}
__attribute__((noinline)) void fn_009a8dfe(X86 *RECOMP_CTX c) {
    {   /* 009a8dfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8dff RET */
}
__attribute__((noinline)) void fn_009a8e00(X86 *RECOMP_CTX c) {
    {   /* 009a8e00 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e05 PUSH 0xa14e8c */
        uint32_t v_ = 0xa14e8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd628u;  /* 009a8e0a MOV ECX,0xadd628 */
    {   /* 009a8e0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8e0fu; recomp_jump(c, 0x9a8e14u); return;
}
__attribute__((noinline)) void fn_009a8e14(X86 *RECOMP_CTX c) {
    {   /* 009a8e14 PUSH 0x9e2620 */
        uint32_t v_ = 0x9e2620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8e19u; recomp_jump(c, 0x9a8e1eu); return;
}
__attribute__((noinline)) void fn_009a8e1e(X86 *RECOMP_CTX c) {
    {   /* 009a8e1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8e1f RET */
}
__attribute__((noinline)) void fn_009a8e20(X86 *RECOMP_CTX c) {
    {   /* 009a8e20 PUSH 0xbc03126f */
        uint32_t v_ = 0xbc03126fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e25 PUSH 0xa14ea0 */
        uint32_t v_ = 0xa14ea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1d8u;  /* 009a8e2a MOV ECX,0xadd1d8 */
    {   /* 009a8e2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8e2fu; recomp_jump(c, 0x9a8e34u); return;
}
__attribute__((noinline)) void fn_009a8e34(X86 *RECOMP_CTX c) {
    {   /* 009a8e34 PUSH 0x9e2630 */
        uint32_t v_ = 0x9e2630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8e39u; recomp_jump(c, 0x9a8e3eu); return;
}
__attribute__((noinline)) void fn_009a8e3e(X86 *RECOMP_CTX c) {
    {   /* 009a8e3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8e3f RET */
}
__attribute__((noinline)) void fn_009a8e40(X86 *RECOMP_CTX c) {
    {   /* 009a8e40 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e45 PUSH 0xa14eb4 */
        uint32_t v_ = 0xa14eb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd728u;  /* 009a8e4a MOV ECX,0xadd728 */
    {   /* 009a8e4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8e4fu; recomp_jump(c, 0x9a8e54u); return;
}
__attribute__((noinline)) void fn_009a8e54(X86 *RECOMP_CTX c) {
    {   /* 009a8e54 PUSH 0x9e2640 */
        uint32_t v_ = 0x9e2640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8e59u; recomp_jump(c, 0x9a8e5eu); return;
}
__attribute__((noinline)) void fn_009a8e5e(X86 *RECOMP_CTX c) {
    {   /* 009a8e5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8e5f RET */
}
__attribute__((noinline)) void fn_009a8e60(X86 *RECOMP_CTX c) {
    {   /* 009a8e60 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e65 PUSH 0xa14ecc */
        uint32_t v_ = 0xa14eccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd748u;  /* 009a8e6a MOV ECX,0xadd748 */
    {   /* 009a8e6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8e6fu; recomp_jump(c, 0x9a8e74u); return;
}
__attribute__((noinline)) void fn_009a8e74(X86 *RECOMP_CTX c) {
    {   /* 009a8e74 PUSH 0x9e2650 */
        uint32_t v_ = 0x9e2650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8e79u; recomp_jump(c, 0x9a8e7eu); return;
}
__attribute__((noinline)) void fn_009a8e7e(X86 *RECOMP_CTX c) {
    {   /* 009a8e7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8e7f RET */
}
__attribute__((noinline)) void fn_009a8e80(X86 *RECOMP_CTX c) {
    {   /* 009a8e80 PUSH 0x44000000 */
        uint32_t v_ = 0x44000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e85 PUSH 0xa14ee4 */
        uint32_t v_ = 0xa14ee4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd77cu;  /* 009a8e8a MOV ECX,0xadd77c */
    {   /* 009a8e8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8e8fu; recomp_jump(c, 0x9a8e94u); return;
}
__attribute__((noinline)) void fn_009a8e94(X86 *RECOMP_CTX c) {
    {   /* 009a8e94 PUSH 0x9e2660 */
        uint32_t v_ = 0x9e2660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8e99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8e9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8e99u; recomp_jump(c, 0x9a8e9eu); return;
}
__attribute__((noinline)) void fn_009a8e9e(X86 *RECOMP_CTX c) {
    {   /* 009a8e9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8e9f RET */
}
__attribute__((noinline)) void fn_009a8ea0(X86 *RECOMP_CTX c) {
    {   /* 009a8ea0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ea5 PUSH 0xa14ef8 */
        uint32_t v_ = 0xa14ef8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd304u;  /* 009a8eaa MOV ECX,0xadd304 */
    {   /* 009a8eaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8eb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8eafu; recomp_jump(c, 0x9a8eb4u); return;
}
__attribute__((noinline)) void fn_009a8eb4(X86 *RECOMP_CTX c) {
    {   /* 009a8eb4 PUSH 0x9e2670 */
        uint32_t v_ = 0x9e2670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8eb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8ebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8eb9u; recomp_jump(c, 0x9a8ebeu); return;
}
__attribute__((noinline)) void fn_009a8ebe(X86 *RECOMP_CTX c) {
    {   /* 009a8ebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8ebf RET */
}
__attribute__((noinline)) void fn_009a8ec0(X86 *RECOMP_CTX c) {
    {   /* 009a8ec0 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ec5 PUSH 0xa14f08 */
        uint32_t v_ = 0xa14f08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4d0u;  /* 009a8eca MOV ECX,0xadd4d0 */
    {   /* 009a8ecf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8ed4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8ecfu; recomp_jump(c, 0x9a8ed4u); return;
}
__attribute__((noinline)) void fn_009a8ed4(X86 *RECOMP_CTX c) {
    {   /* 009a8ed4 PUSH 0x9e2680 */
        uint32_t v_ = 0x9e2680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ed9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8edeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8ed9u; recomp_jump(c, 0x9a8edeu); return;
}
__attribute__((noinline)) void fn_009a8ede(X86 *RECOMP_CTX c) {
    {   /* 009a8ede POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8edf RET */
}
__attribute__((noinline)) void fn_009a8ee0(X86 *RECOMP_CTX c) {
    {   /* 009a8ee0 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ee5 PUSH 0xa14f24 */
        uint32_t v_ = 0xa14f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd360u;  /* 009a8eea MOV ECX,0xadd360 */
    {   /* 009a8eef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8ef4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8eefu; recomp_jump(c, 0x9a8ef4u); return;
}
__attribute__((noinline)) void fn_009a8ef4(X86 *RECOMP_CTX c) {
    {   /* 009a8ef4 PUSH 0x9e2690 */
        uint32_t v_ = 0x9e2690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8efeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8ef9u; recomp_jump(c, 0x9a8efeu); return;
}
__attribute__((noinline)) void fn_009a8efe(X86 *RECOMP_CTX c) {
    {   /* 009a8efe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8eff RET */
}
__attribute__((noinline)) void fn_009a8f00(X86 *RECOMP_CTX c) {
    {   /* 009a8f00 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f05 PUSH 0xa14f40 */
        uint32_t v_ = 0xa14f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5e8u;  /* 009a8f0a MOV ECX,0xadd5e8 */
    {   /* 009a8f0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8f0fu; recomp_jump(c, 0x9a8f14u); return;
}
__attribute__((noinline)) void fn_009a8f14(X86 *RECOMP_CTX c) {
    {   /* 009a8f14 PUSH 0x9e26a0 */
        uint32_t v_ = 0x9e26a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8f19u; recomp_jump(c, 0x9a8f1eu); return;
}
__attribute__((noinline)) void fn_009a8f1e(X86 *RECOMP_CTX c) {
    {   /* 009a8f1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8f1f RET */
}
__attribute__((noinline)) void fn_009a8f20(X86 *RECOMP_CTX c) {
    {   /* 009a8f20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f22 PUSH 0xa14f5c */
        uint32_t v_ = 0xa14f5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1f0u;  /* 009a8f27 MOV ECX,0xadd1f0 */
    {   /* 009a8f2c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f31u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8f2cu; recomp_jump(c, 0x9a8f31u); return;
}
__attribute__((noinline)) void fn_009a8f31(X86 *RECOMP_CTX c) {
    {   /* 009a8f31 PUSH 0x9e26b0 */
        uint32_t v_ = 0x9e26b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8f36u; recomp_jump(c, 0x9a8f3bu); return;
}
__attribute__((noinline)) void fn_009a8f3b(X86 *RECOMP_CTX c) {
    {   /* 009a8f3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8f3c RET */
}
__attribute__((noinline)) void fn_009a8f40(X86 *RECOMP_CTX c) {
    {   /* 009a8f40 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f45 PUSH 0xa14f70 */
        uint32_t v_ = 0xa14f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd320u;  /* 009a8f4a MOV ECX,0xadd320 */
    {   /* 009a8f4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8f4fu; recomp_jump(c, 0x9a8f54u); return;
}
__attribute__((noinline)) void fn_009a8f54(X86 *RECOMP_CTX c) {
    {   /* 009a8f54 PUSH 0x9e26c0 */
        uint32_t v_ = 0x9e26c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8f59u; recomp_jump(c, 0x9a8f5eu); return;
}
__attribute__((noinline)) void fn_009a8f5e(X86 *RECOMP_CTX c) {
    {   /* 009a8f5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8f5f RET */
}
__attribute__((noinline)) void fn_009a8f60(X86 *RECOMP_CTX c) {
    {   /* 009a8f60 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f65 PUSH 0xa14f84 */
        uint32_t v_ = 0xa14f84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1a0u;  /* 009a8f6a MOV ECX,0xadd1a0 */
    {   /* 009a8f6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8f6fu; recomp_jump(c, 0x9a8f74u); return;
}
__attribute__((noinline)) void fn_009a8f74(X86 *RECOMP_CTX c) {
    {   /* 009a8f74 PUSH 0x9e26d0 */
        uint32_t v_ = 0x9e26d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8f79u; recomp_jump(c, 0x9a8f7eu); return;
}
__attribute__((noinline)) void fn_009a8f7e(X86 *RECOMP_CTX c) {
    {   /* 009a8f7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8f7f RET */
}
__attribute__((noinline)) void fn_009a8f80(X86 *RECOMP_CTX c) {
    {   /* 009a8f80 PUSH 0xbd23d70a */
        uint32_t v_ = 0xbd23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f85 PUSH 0xa14f9c */
        uint32_t v_ = 0xa14f9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7bcu;  /* 009a8f8a MOV ECX,0xadd7bc */
    {   /* 009a8f8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8f8fu; recomp_jump(c, 0x9a8f94u); return;
}
__attribute__((noinline)) void fn_009a8f94(X86 *RECOMP_CTX c) {
    {   /* 009a8f94 PUSH 0x9e26e0 */
        uint32_t v_ = 0x9e26e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8f99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8f9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8f99u; recomp_jump(c, 0x9a8f9eu); return;
}
__attribute__((noinline)) void fn_009a8f9e(X86 *RECOMP_CTX c) {
    {   /* 009a8f9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8f9f RET */
}
__attribute__((noinline)) void fn_009a8fa0(X86 *RECOMP_CTX c) {
    {   /* 009a8fa0 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8fa5 PUSH 0xa14fb4 */
        uint32_t v_ = 0xa14fb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd680u;  /* 009a8faa MOV ECX,0xadd680 */
    {   /* 009a8faf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8fb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8fafu; recomp_jump(c, 0x9a8fb4u); return;
}
__attribute__((noinline)) void fn_009a8fb4(X86 *RECOMP_CTX c) {
    {   /* 009a8fb4 PUSH 0x9e26f0 */
        uint32_t v_ = 0x9e26f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8fb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8fbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8fb9u; recomp_jump(c, 0x9a8fbeu); return;
}
__attribute__((noinline)) void fn_009a8fbe(X86 *RECOMP_CTX c) {
    {   /* 009a8fbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8fbf RET */
}
__attribute__((noinline)) void fn_009a8fc0(X86 *RECOMP_CTX c) {
    {   /* 009a8fc0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8fc2 PUSH 0xa14fd4 */
        uint32_t v_ = 0xa14fd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd29cu;  /* 009a8fc7 MOV ECX,0xadd29c */
    {   /* 009a8fcc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8fd1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a8fccu; recomp_jump(c, 0x9a8fd1u); return;
}
__attribute__((noinline)) void fn_009a8fd1(X86 *RECOMP_CTX c) {
    {   /* 009a8fd1 PUSH 0x9e2700 */
        uint32_t v_ = 0x9e2700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8fd6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8fdbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8fd6u; recomp_jump(c, 0x9a8fdbu); return;
}
__attribute__((noinline)) void fn_009a8fdb(X86 *RECOMP_CTX c) {
    {   /* 009a8fdb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8fdc RET */
}
__attribute__((noinline)) void fn_009a8fe0(X86 *RECOMP_CTX c) {
    {   /* 009a8fe0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8fe5 PUSH 0xa14ff8 */
        uint32_t v_ = 0xa14ff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd580u;  /* 009a8fea MOV ECX,0xadd580 */
    {   /* 009a8fef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8ff4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a8fefu; recomp_jump(c, 0x9a8ff4u); return;
}
__attribute__((noinline)) void fn_009a8ff4(X86 *RECOMP_CTX c) {
    {   /* 009a8ff4 PUSH 0x9e2710 */
        uint32_t v_ = 0x9e2710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a8ff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a8ffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a8ff9u; recomp_jump(c, 0x9a8ffeu); return;
}
__attribute__((noinline)) void fn_009a8ffe(X86 *RECOMP_CTX c) {
    {   /* 009a8ffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a8fff RET */
}
__attribute__((noinline)) void fn_009a9000(X86 *RECOMP_CTX c) {
    {   /* 009a9000 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9005 PUSH 0xa15014 */
        uint32_t v_ = 0xa15014u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd190u;  /* 009a900a MOV ECX,0xadd190 */
    {   /* 009a900f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9014u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a900fu; recomp_jump(c, 0x9a9014u); return;
}
__attribute__((noinline)) void fn_009a9014(X86 *RECOMP_CTX c) {
    {   /* 009a9014 PUSH 0x9e2720 */
        uint32_t v_ = 0x9e2720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a901eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9019u; recomp_jump(c, 0x9a901eu); return;
}
__attribute__((noinline)) void fn_009a901e(X86 *RECOMP_CTX c) {
    {   /* 009a901e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a901f RET */
}
__attribute__((noinline)) void fn_009a9020(X86 *RECOMP_CTX c) {
    {   /* 009a9020 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9025 PUSH 0xa1502c */
        uint32_t v_ = 0xa1502cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd394u;  /* 009a902a MOV ECX,0xadd394 */
    {   /* 009a902f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9034u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a902fu; recomp_jump(c, 0x9a9034u); return;
}
__attribute__((noinline)) void fn_009a9034(X86 *RECOMP_CTX c) {
    {   /* 009a9034 PUSH 0x9e2730 */
        uint32_t v_ = 0x9e2730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a903eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9039u; recomp_jump(c, 0x9a903eu); return;
}
__attribute__((noinline)) void fn_009a903e(X86 *RECOMP_CTX c) {
    {   /* 009a903e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a903f RET */
}
__attribute__((noinline)) void fn_009a9040(X86 *RECOMP_CTX c) {
    {   /* 009a9040 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9045 PUSH 0xa15044 */
        uint32_t v_ = 0xa15044u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd608u;  /* 009a904a MOV ECX,0xadd608 */
    {   /* 009a904f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9054u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a904fu; recomp_jump(c, 0x9a9054u); return;
}
__attribute__((noinline)) void fn_009a9054(X86 *RECOMP_CTX c) {
    {   /* 009a9054 PUSH 0x9e2740 */
        uint32_t v_ = 0x9e2740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a905eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9059u; recomp_jump(c, 0x9a905eu); return;
}
__attribute__((noinline)) void fn_009a905e(X86 *RECOMP_CTX c) {
    {   /* 009a905e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a905f RET */
}
__attribute__((noinline)) void fn_009a9060(X86 *RECOMP_CTX c) {
    {   /* 009a9060 PUSH 0x44bb8000 */
        uint32_t v_ = 0x44bb8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9065 PUSH 0xa15060 */
        uint32_t v_ = 0xa15060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd24cu;  /* 009a906a MOV ECX,0xadd24c */
    {   /* 009a906f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9074u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a906fu; recomp_jump(c, 0x9a9074u); return;
}
__attribute__((noinline)) void fn_009a9074(X86 *RECOMP_CTX c) {
    {   /* 009a9074 PUSH 0x9e2750 */
        uint32_t v_ = 0x9e2750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a907eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9079u; recomp_jump(c, 0x9a907eu); return;
}
__attribute__((noinline)) void fn_009a907e(X86 *RECOMP_CTX c) {
    {   /* 009a907e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a907f RET */
}
__attribute__((noinline)) void fn_009a9080(X86 *RECOMP_CTX c) {
    {   /* 009a9080 PUSH 0x42b40000 */
        uint32_t v_ = 0x42b40000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9085 PUSH 0xa15070 */
        uint32_t v_ = 0xa15070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2ecu;  /* 009a908a MOV ECX,0xadd2ec */
    {   /* 009a908f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9094u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a908fu; recomp_jump(c, 0x9a9094u); return;
}
__attribute__((noinline)) void fn_009a9094(X86 *RECOMP_CTX c) {
    {   /* 009a9094 PUSH 0x9e2760 */
        uint32_t v_ = 0x9e2760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a909eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9099u; recomp_jump(c, 0x9a909eu); return;
}
__attribute__((noinline)) void fn_009a909e(X86 *RECOMP_CTX c) {
    {   /* 009a909e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a909f RET */
}
__attribute__((noinline)) void fn_009a90a0(X86 *RECOMP_CTX c) {
    {   /* 009a90a0 PUSH 0x40f00000 */
        uint32_t v_ = 0x40f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a90a5 PUSH 0xa15080 */
        uint32_t v_ = 0xa15080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd478u;  /* 009a90aa MOV ECX,0xadd478 */
    {   /* 009a90af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a90b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a90afu; recomp_jump(c, 0x9a90b4u); return;
}
__attribute__((noinline)) void fn_009a90b4(X86 *RECOMP_CTX c) {
    {   /* 009a90b4 PUSH 0x9e2770 */
        uint32_t v_ = 0x9e2770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a90b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a90beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a90b9u; recomp_jump(c, 0x9a90beu); return;
}
__attribute__((noinline)) void fn_009a90be(X86 *RECOMP_CTX c) {
    {   /* 009a90be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a90bf RET */
}
__attribute__((noinline)) void fn_009a90c0(X86 *RECOMP_CTX c) {
    {   /* 009a90c0 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a90c5 PUSH 0xa15098 */
        uint32_t v_ = 0xa15098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5e0u;  /* 009a90ca MOV ECX,0xadd5e0 */
    {   /* 009a90cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a90d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a90cfu; recomp_jump(c, 0x9a90d4u); return;
}
__attribute__((noinline)) void fn_009a90d4(X86 *RECOMP_CTX c) {
    {   /* 009a90d4 PUSH 0x9e2780 */
        uint32_t v_ = 0x9e2780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a90d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a90deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a90d9u; recomp_jump(c, 0x9a90deu); return;
}
__attribute__((noinline)) void fn_009a90de(X86 *RECOMP_CTX c) {
    {   /* 009a90de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a90df RET */
}
__attribute__((noinline)) void fn_009a90e0(X86 *RECOMP_CTX c) {
    {   /* 009a90e0 PUSH 0x3f733333 */
        uint32_t v_ = 0x3f733333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a90e5 PUSH 0xa150b0 */
        uint32_t v_ = 0xa150b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd568u;  /* 009a90ea MOV ECX,0xadd568 */
    {   /* 009a90ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a90f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a90efu; recomp_jump(c, 0x9a90f4u); return;
}
__attribute__((noinline)) void fn_009a90f4(X86 *RECOMP_CTX c) {
    {   /* 009a90f4 PUSH 0x9e2790 */
        uint32_t v_ = 0x9e2790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a90f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a90feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a90f9u; recomp_jump(c, 0x9a90feu); return;
}
__attribute__((noinline)) void fn_009a90fe(X86 *RECOMP_CTX c) {
    {   /* 009a90fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a90ff RET */
}
__attribute__((noinline)) void fn_009a9100(X86 *RECOMP_CTX c) {
    {   /* 009a9100 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9105 PUSH 0xa150cc */
        uint32_t v_ = 0xa150ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1f8u;  /* 009a910a MOV ECX,0xadd1f8 */
    {   /* 009a910f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9114u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a910fu; recomp_jump(c, 0x9a9114u); return;
}
__attribute__((noinline)) void fn_009a9114(X86 *RECOMP_CTX c) {
    {   /* 009a9114 PUSH 0x9e27a0 */
        uint32_t v_ = 0x9e27a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a911eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9119u; recomp_jump(c, 0x9a911eu); return;
}
__attribute__((noinline)) void fn_009a911e(X86 *RECOMP_CTX c) {
    {   /* 009a911e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a911f RET */
}
__attribute__((noinline)) void fn_009a9120(X86 *RECOMP_CTX c) {
    {   /* 009a9120 PUSH 0x3b03126f */
        uint32_t v_ = 0x3b03126fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9125 PUSH 0xa150e0 */
        uint32_t v_ = 0xa150e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd784u;  /* 009a912a MOV ECX,0xadd784 */
    {   /* 009a912f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9134u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a912fu; recomp_jump(c, 0x9a9134u); return;
}
__attribute__((noinline)) void fn_009a9134(X86 *RECOMP_CTX c) {
    {   /* 009a9134 PUSH 0x9e27b0 */
        uint32_t v_ = 0x9e27b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a913eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9139u; recomp_jump(c, 0x9a913eu); return;
}
__attribute__((noinline)) void fn_009a913e(X86 *RECOMP_CTX c) {
    {   /* 009a913e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a913f RET */
}
__attribute__((noinline)) void fn_009a9140(X86 *RECOMP_CTX c) {
    {   /* 009a9140 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9145 PUSH 0xa150f4 */
        uint32_t v_ = 0xa150f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1e8u;  /* 009a914a MOV ECX,0xadd1e8 */
    {   /* 009a914f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9154u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a914fu; recomp_jump(c, 0x9a9154u); return;
}
__attribute__((noinline)) void fn_009a9154(X86 *RECOMP_CTX c) {
    {   /* 009a9154 PUSH 0x9e27c0 */
        uint32_t v_ = 0x9e27c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a915eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9159u; recomp_jump(c, 0x9a915eu); return;
}
__attribute__((noinline)) void fn_009a915e(X86 *RECOMP_CTX c) {
    {   /* 009a915e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a915f RET */
}
__attribute__((noinline)) void fn_009a9160(X86 *RECOMP_CTX c) {
    {   /* 009a9160 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9165 PUSH 0xa15108 */
        uint32_t v_ = 0xa15108u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd458u;  /* 009a916a MOV ECX,0xadd458 */
    {   /* 009a916f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9174u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a916fu; recomp_jump(c, 0x9a9174u); return;
}
__attribute__((noinline)) void fn_009a9174(X86 *RECOMP_CTX c) {
    {   /* 009a9174 PUSH 0x9e27d0 */
        uint32_t v_ = 0x9e27d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a917eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9179u; recomp_jump(c, 0x9a917eu); return;
}
__attribute__((noinline)) void fn_009a917e(X86 *RECOMP_CTX c) {
    {   /* 009a917e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a917f RET */
}
__attribute__((noinline)) void fn_009a9180(X86 *RECOMP_CTX c) {
    {   /* 009a9180 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9185 PUSH 0xa1511c */
        uint32_t v_ = 0xa1511cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd704u;  /* 009a918a MOV ECX,0xadd704 */
    {   /* 009a918f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9194u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a918fu; recomp_jump(c, 0x9a9194u); return;
}
__attribute__((noinline)) void fn_009a9194(X86 *RECOMP_CTX c) {
    {   /* 009a9194 PUSH 0x9e27e0 */
        uint32_t v_ = 0x9e27e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a919eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9199u; recomp_jump(c, 0x9a919eu); return;
}
__attribute__((noinline)) void fn_009a919e(X86 *RECOMP_CTX c) {
    {   /* 009a919e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a919f RET */
}
__attribute__((noinline)) void fn_009a91a0(X86 *RECOMP_CTX c) {
    {   /* 009a91a0 PUSH 0x3c23d70a */
        uint32_t v_ = 0x3c23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a91a5 PUSH 0xa15130 */
        uint32_t v_ = 0xa15130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd598u;  /* 009a91aa MOV ECX,0xadd598 */
    {   /* 009a91af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a91b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a91afu; recomp_jump(c, 0x9a91b4u); return;
}
__attribute__((noinline)) void fn_009a91b4(X86 *RECOMP_CTX c) {
    {   /* 009a91b4 PUSH 0x9e27f0 */
        uint32_t v_ = 0x9e27f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a91b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a91beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a91b9u; recomp_jump(c, 0x9a91beu); return;
}
__attribute__((noinline)) void fn_009a91be(X86 *RECOMP_CTX c) {
    {   /* 009a91be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a91bf RET */
}
__attribute__((noinline)) void fn_009a91c0(X86 *RECOMP_CTX c) {
    {   /* 009a91c0 PUSH 0x3fe00000 */
        uint32_t v_ = 0x3fe00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a91c5 PUSH 0xa15140 */
        uint32_t v_ = 0xa15140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7fcu;  /* 009a91ca MOV ECX,0xadd7fc */
    {   /* 009a91cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a91d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a91cfu; recomp_jump(c, 0x9a91d4u); return;
}
__attribute__((noinline)) void fn_009a91d4(X86 *RECOMP_CTX c) {
    {   /* 009a91d4 PUSH 0x9e2800 */
        uint32_t v_ = 0x9e2800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a91d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a91deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a91d9u; recomp_jump(c, 0x9a91deu); return;
}
__attribute__((noinline)) void fn_009a91de(X86 *RECOMP_CTX c) {
    {   /* 009a91de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a91df RET */
}
__attribute__((noinline)) void fn_009a91e0(X86 *RECOMP_CTX c) {
    {   /* 009a91e0 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a91e5 PUSH 0xa15154 */
        uint32_t v_ = 0xa15154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd698u;  /* 009a91ea MOV ECX,0xadd698 */
    {   /* 009a91ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a91f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a91efu; recomp_jump(c, 0x9a91f4u); return;
}
__attribute__((noinline)) void fn_009a91f4(X86 *RECOMP_CTX c) {
    {   /* 009a91f4 PUSH 0x9e2810 */
        uint32_t v_ = 0x9e2810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a91f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a91feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a91f9u; recomp_jump(c, 0x9a91feu); return;
}
__attribute__((noinline)) void fn_009a91fe(X86 *RECOMP_CTX c) {
    {   /* 009a91fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a91ff RET */
}
__attribute__((noinline)) void fn_009a9200(X86 *RECOMP_CTX c) {
    {   /* 009a9200 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9205 PUSH 0xa15164 */
        uint32_t v_ = 0xa15164u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd230u;  /* 009a920a MOV ECX,0xadd230 */
    {   /* 009a920f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9214u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a920fu; recomp_jump(c, 0x9a9214u); return;
}
__attribute__((noinline)) void fn_009a9214(X86 *RECOMP_CTX c) {
    {   /* 009a9214 PUSH 0x9e2820 */
        uint32_t v_ = 0x9e2820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a921eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9219u; recomp_jump(c, 0x9a921eu); return;
}
__attribute__((noinline)) void fn_009a921e(X86 *RECOMP_CTX c) {
    {   /* 009a921e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a921f RET */
}
__attribute__((noinline)) void fn_009a9220(X86 *RECOMP_CTX c) {
    {   /* 009a9220 PUSH 0x40300000 */
        uint32_t v_ = 0x40300000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9225 PUSH 0xa15178 */
        uint32_t v_ = 0xa15178u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd49cu;  /* 009a922a MOV ECX,0xadd49c */
    {   /* 009a922f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9234u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a922fu; recomp_jump(c, 0x9a9234u); return;
}
__attribute__((noinline)) void fn_009a9234(X86 *RECOMP_CTX c) {
    {   /* 009a9234 PUSH 0x9e2830 */
        uint32_t v_ = 0x9e2830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9239 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a923eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9239u; recomp_jump(c, 0x9a923eu); return;
}
__attribute__((noinline)) void fn_009a923e(X86 *RECOMP_CTX c) {
    {   /* 009a923e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a923f RET */
}
__attribute__((noinline)) void fn_009a9240(X86 *RECOMP_CTX c) {
    {   /* 009a9240 PUSH 0x47000000 */
        uint32_t v_ = 0x47000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9245 PUSH 0xa1518c */
        uint32_t v_ = 0xa1518cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1a8u;  /* 009a924a MOV ECX,0xadd1a8 */
    {   /* 009a924f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9254u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a924fu; recomp_jump(c, 0x9a9254u); return;
}
__attribute__((noinline)) void fn_009a9254(X86 *RECOMP_CTX c) {
    {   /* 009a9254 PUSH 0x9e2840 */
        uint32_t v_ = 0x9e2840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a925eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9259u; recomp_jump(c, 0x9a925eu); return;
}
__attribute__((noinline)) void fn_009a925e(X86 *RECOMP_CTX c) {
    {   /* 009a925e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a925f RET */
}
bool unit_009a45d5(X86* c, uint32_t va) {
    switch (va) {
    case 0x9a45d5: fn_009a45d5(c); return true;
    case 0x9a45e0: fn_009a45e0(c); return true;
    case 0x9a45e5: fn_009a45e5(c); return true;
    case 0x9a45f0: fn_009a45f0(c); return true;
    case 0x9a45f5: fn_009a45f5(c); return true;
    case 0x9a4600: fn_009a4600(c); return true;
    case 0x9a4605: fn_009a4605(c); return true;
    case 0x9a4610: fn_009a4610(c); return true;
    case 0x9a4615: fn_009a4615(c); return true;
    case 0x9a4620: fn_009a4620(c); return true;
    case 0x9a4625: fn_009a4625(c); return true;
    case 0x9a4630: fn_009a4630(c); return true;
    case 0x9a4635: fn_009a4635(c); return true;
    case 0x9a4640: fn_009a4640(c); return true;
    case 0x9a4645: fn_009a4645(c); return true;
    case 0x9a4650: fn_009a4650(c); return true;
    case 0x9a4655: fn_009a4655(c); return true;
    case 0x9a4660: fn_009a4660(c); return true;
    case 0x9a4665: fn_009a4665(c); return true;
    case 0x9a4670: fn_009a4670(c); return true;
    case 0x9a4675: fn_009a4675(c); return true;
    case 0x9a4680: fn_009a4680(c); return true;
    case 0x9a4685: fn_009a4685(c); return true;
    case 0x9a4690: fn_009a4690(c); return true;
    case 0x9a46a0: fn_009a46a0(c); return true;
    case 0x9a46b4: fn_009a46b4(c); return true;
    case 0x9a46be: fn_009a46be(c); return true;
    case 0x9a46c0: fn_009a46c0(c); return true;
    case 0x9a46d4: fn_009a46d4(c); return true;
    case 0x9a46de: fn_009a46de(c); return true;
    case 0x9a46e0: fn_009a46e0(c); return true;
    case 0x9a46f4: fn_009a46f4(c); return true;
    case 0x9a46fe: fn_009a46fe(c); return true;
    case 0x9a4700: fn_009a4700(c); return true;
    case 0x9a4714: fn_009a4714(c); return true;
    case 0x9a471e: fn_009a471e(c); return true;
    case 0x9a4720: fn_009a4720(c); return true;
    case 0x9a4734: fn_009a4734(c); return true;
    case 0x9a473e: fn_009a473e(c); return true;
    case 0x9a4740: fn_009a4740(c); return true;
    case 0x9a4754: fn_009a4754(c); return true;
    case 0x9a475e: fn_009a475e(c); return true;
    case 0x9a4760: fn_009a4760(c); return true;
    case 0x9a4774: fn_009a4774(c); return true;
    case 0x9a477e: fn_009a477e(c); return true;
    case 0x9a4780: fn_009a4780(c); return true;
    case 0x9a4794: fn_009a4794(c); return true;
    case 0x9a479e: fn_009a479e(c); return true;
    case 0x9a47a0: fn_009a47a0(c); return true;
    case 0x9a47a5: fn_009a47a5(c); return true;
    case 0x9a47b0: fn_009a47b0(c); return true;
    case 0x9a47b5: fn_009a47b5(c); return true;
    case 0x9a47c0: fn_009a47c0(c); return true;
    case 0x9a47c5: fn_009a47c5(c); return true;
    case 0x9a47d0: fn_009a47d0(c); return true;
    case 0x9a47d5: fn_009a47d5(c); return true;
    case 0x9a47e0: fn_009a47e0(c); return true;
    case 0x9a47e5: fn_009a47e5(c); return true;
    case 0x9a47f0: fn_009a47f0(c); return true;
    case 0x9a47f5: fn_009a47f5(c); return true;
    case 0x9a4800: fn_009a4800(c); return true;
    case 0x9a4805: fn_009a4805(c); return true;
    case 0x9a4810: fn_009a4810(c); return true;
    case 0x9a4815: fn_009a4815(c); return true;
    case 0x9a4820: fn_009a4820(c); return true;
    case 0x9a4825: fn_009a4825(c); return true;
    case 0x9a4830: fn_009a4830(c); return true;
    case 0x9a4835: fn_009a4835(c); return true;
    case 0x9a4840: fn_009a4840(c); return true;
    case 0x9a4845: fn_009a4845(c); return true;
    case 0x9a4850: fn_009a4850(c); return true;
    case 0x9a4855: fn_009a4855(c); return true;
    case 0x9a4860: fn_009a4860(c); return true;
    case 0x9a4865: fn_009a4865(c); return true;
    case 0x9a4870: fn_009a4870(c); return true;
    case 0x9a4875: fn_009a4875(c); return true;
    case 0x9a4880: fn_009a4880(c); return true;
    case 0x9a4885: fn_009a4885(c); return true;
    case 0x9a4890: fn_009a4890(c); return true;
    case 0x9a4895: fn_009a4895(c); return true;
    case 0x9a48a0: fn_009a48a0(c); return true;
    case 0x9a48a5: fn_009a48a5(c); return true;
    case 0x9a48b0: fn_009a48b0(c); return true;
    case 0x9a48b5: fn_009a48b5(c); return true;
    case 0x9a48c0: fn_009a48c0(c); return true;
    case 0x9a48c5: fn_009a48c5(c); return true;
    case 0x9a48d0: fn_009a48d0(c); return true;
    case 0x9a48d5: fn_009a48d5(c); return true;
    case 0x9a48e0: fn_009a48e0(c); return true;
    case 0x9a48e5: fn_009a48e5(c); return true;
    case 0x9a48f0: fn_009a48f0(c); return true;
    case 0x9a4900: fn_009a4900(c); return true;
    case 0x9a490a: fn_009a490a(c); return true;
    case 0x9a4910: fn_009a4910(c); return true;
    case 0x9a491a: fn_009a491a(c); return true;
    case 0x9a4920: fn_009a4920(c); return true;
    case 0x9a4925: fn_009a4925(c); return true;
    case 0x9a4930: fn_009a4930(c); return true;
    case 0x9a4935: fn_009a4935(c); return true;
    case 0x9a4940: fn_009a4940(c); return true;
    case 0x9a4945: fn_009a4945(c); return true;
    case 0x9a4950: fn_009a4950(c); return true;
    case 0x9a4955: fn_009a4955(c); return true;
    case 0x9a4960: fn_009a4960(c); return true;
    case 0x9a4965: fn_009a4965(c); return true;
    case 0x9a4970: fn_009a4970(c); return true;
    case 0x9a4975: fn_009a4975(c); return true;
    case 0x9a4980: fn_009a4980(c); return true;
    case 0x9a4985: fn_009a4985(c); return true;
    case 0x9a4990: fn_009a4990(c); return true;
    case 0x9a4995: fn_009a4995(c); return true;
    case 0x9a49a0: fn_009a49a0(c); return true;
    case 0x9a49a5: fn_009a49a5(c); return true;
    case 0x9a49b0: fn_009a49b0(c); return true;
    case 0x9a49b5: fn_009a49b5(c); return true;
    case 0x9a49c0: fn_009a49c0(c); return true;
    case 0x9a49c5: fn_009a49c5(c); return true;
    case 0x9a49d0: fn_009a49d0(c); return true;
    case 0x9a49d5: fn_009a49d5(c); return true;
    case 0x9a49e0: fn_009a49e0(c); return true;
    case 0x9a49e5: fn_009a49e5(c); return true;
    case 0x9a49f0: fn_009a49f0(c); return true;
    case 0x9a49f5: fn_009a49f5(c); return true;
    case 0x9a4a00: fn_009a4a00(c); return true;
    case 0x9a4a05: fn_009a4a05(c); return true;
    case 0x9a4a10: fn_009a4a10(c); return true;
    case 0x9a4a15: fn_009a4a15(c); return true;
    case 0x9a4a20: fn_009a4a20(c); return true;
    case 0x9a4a25: fn_009a4a25(c); return true;
    case 0x9a4a30: fn_009a4a30(c); return true;
    case 0x9a4a35: fn_009a4a35(c); return true;
    case 0x9a4a40: fn_009a4a40(c); return true;
    case 0x9a4a45: fn_009a4a45(c); return true;
    case 0x9a4a50: fn_009a4a50(c); return true;
    case 0x9a4a55: fn_009a4a55(c); return true;
    case 0x9a4a60: fn_009a4a60(c); return true;
    case 0x9a4a65: fn_009a4a65(c); return true;
    case 0x9a4a70: fn_009a4a70(c); return true;
    case 0x9a4a80: fn_009a4a80(c); return true;
    case 0x9a4a8a: fn_009a4a8a(c); return true;
    case 0x9a4a94: fn_009a4a94(c); return true;
    case 0x9a4aa0: fn_009a4aa0(c); return true;
    case 0x9a4aa5: fn_009a4aa5(c); return true;
    case 0x9a4ab0: fn_009a4ab0(c); return true;
    case 0x9a4ab5: fn_009a4ab5(c); return true;
    case 0x9a4ac0: fn_009a4ac0(c); return true;
    case 0x9a4ac5: fn_009a4ac5(c); return true;
    case 0x9a4ad0: fn_009a4ad0(c); return true;
    case 0x9a4ad5: fn_009a4ad5(c); return true;
    case 0x9a4ae0: fn_009a4ae0(c); return true;
    case 0x9a4ae5: fn_009a4ae5(c); return true;
    case 0x9a4af0: fn_009a4af0(c); return true;
    case 0x9a4af5: fn_009a4af5(c); return true;
    case 0x9a4b00: fn_009a4b00(c); return true;
    case 0x9a4b05: fn_009a4b05(c); return true;
    case 0x9a4b10: fn_009a4b10(c); return true;
    case 0x9a4b15: fn_009a4b15(c); return true;
    case 0x9a4b20: fn_009a4b20(c); return true;
    case 0x9a4b25: fn_009a4b25(c); return true;
    case 0x9a4b30: fn_009a4b30(c); return true;
    case 0x9a4b35: fn_009a4b35(c); return true;
    case 0x9a4b40: fn_009a4b40(c); return true;
    case 0x9a4b45: fn_009a4b45(c); return true;
    case 0x9a4b50: fn_009a4b50(c); return true;
    case 0x9a4b55: fn_009a4b55(c); return true;
    case 0x9a4b60: fn_009a4b60(c); return true;
    case 0x9a4b65: fn_009a4b65(c); return true;
    case 0x9a4b70: fn_009a4b70(c); return true;
    case 0x9a4b75: fn_009a4b75(c); return true;
    case 0x9a4b80: fn_009a4b80(c); return true;
    case 0x9a4b85: fn_009a4b85(c); return true;
    case 0x9a4b90: fn_009a4b90(c); return true;
    case 0x9a4b95: fn_009a4b95(c); return true;
    case 0x9a4ba0: fn_009a4ba0(c); return true;
    case 0x9a4ba5: fn_009a4ba5(c); return true;
    case 0x9a4bb0: fn_009a4bb0(c); return true;
    case 0x9a4bb5: fn_009a4bb5(c); return true;
    case 0x9a4bc0: fn_009a4bc0(c); return true;
    case 0x9a4bc5: fn_009a4bc5(c); return true;
    case 0x9a4bd0: fn_009a4bd0(c); return true;
    case 0x9a4bd5: fn_009a4bd5(c); return true;
    case 0x9a4be0: fn_009a4be0(c); return true;
    case 0x9a4be5: fn_009a4be5(c); return true;
    case 0x9a4bf0: fn_009a4bf0(c); return true;
    case 0x9a4c00: fn_009a4c00(c); return true;
    case 0x9a4c14: fn_009a4c14(c); return true;
    case 0x9a4c1e: fn_009a4c1e(c); return true;
    case 0x9a4c20: fn_009a4c20(c); return true;
    case 0x9a4c31: fn_009a4c31(c); return true;
    case 0x9a4c3b: fn_009a4c3b(c); return true;
    case 0x9a4c40: fn_009a4c40(c); return true;
    case 0x9a4c45: fn_009a4c45(c); return true;
    case 0x9a4c50: fn_009a4c50(c); return true;
    case 0x9a4c55: fn_009a4c55(c); return true;
    case 0x9a4c60: fn_009a4c60(c); return true;
    case 0x9a4c65: fn_009a4c65(c); return true;
    case 0x9a4c70: fn_009a4c70(c); return true;
    case 0x9a4c75: fn_009a4c75(c); return true;
    case 0x9a4c80: fn_009a4c80(c); return true;
    case 0x9a4c85: fn_009a4c85(c); return true;
    case 0x9a4c90: fn_009a4c90(c); return true;
    case 0x9a4c95: fn_009a4c95(c); return true;
    case 0x9a4ca0: fn_009a4ca0(c); return true;
    case 0x9a4ca5: fn_009a4ca5(c); return true;
    case 0x9a4cb0: fn_009a4cb0(c); return true;
    case 0x9a4cb5: fn_009a4cb5(c); return true;
    case 0x9a4cc0: fn_009a4cc0(c); return true;
    case 0x9a4cc5: fn_009a4cc5(c); return true;
    case 0x9a4cd0: fn_009a4cd0(c); return true;
    case 0x9a4cd5: fn_009a4cd5(c); return true;
    case 0x9a4ce0: fn_009a4ce0(c); return true;
    case 0x9a4ce5: fn_009a4ce5(c); return true;
    case 0x9a4cf0: fn_009a4cf0(c); return true;
    case 0x9a4cf5: fn_009a4cf5(c); return true;
    case 0x9a4d00: fn_009a4d00(c); return true;
    case 0x9a4d05: fn_009a4d05(c); return true;
    case 0x9a4d10: fn_009a4d10(c); return true;
    case 0x9a4d15: fn_009a4d15(c); return true;
    case 0x9a4d20: fn_009a4d20(c); return true;
    case 0x9a4d25: fn_009a4d25(c); return true;
    case 0x9a4d30: fn_009a4d30(c); return true;
    case 0x9a4d35: fn_009a4d35(c); return true;
    case 0x9a4d40: fn_009a4d40(c); return true;
    case 0x9a4d45: fn_009a4d45(c); return true;
    case 0x9a4d50: fn_009a4d50(c); return true;
    case 0x9a4d55: fn_009a4d55(c); return true;
    case 0x9a4d60: fn_009a4d60(c); return true;
    case 0x9a4d65: fn_009a4d65(c); return true;
    case 0x9a4d70: fn_009a4d70(c); return true;
    case 0x9a4d75: fn_009a4d75(c); return true;
    case 0x9a4d80: fn_009a4d80(c); return true;
    case 0x9a4d85: fn_009a4d85(c); return true;
    case 0x9a4d90: fn_009a4d90(c); return true;
    case 0x9a4da0: fn_009a4da0(c); return true;
    case 0x9a4da5: fn_009a4da5(c); return true;
    case 0x9a4db0: fn_009a4db0(c); return true;
    case 0x9a4db5: fn_009a4db5(c); return true;
    case 0x9a4dc0: fn_009a4dc0(c); return true;
    case 0x9a4dc5: fn_009a4dc5(c); return true;
    case 0x9a4dd0: fn_009a4dd0(c); return true;
    case 0x9a4dd5: fn_009a4dd5(c); return true;
    case 0x9a4de0: fn_009a4de0(c); return true;
    case 0x9a4de5: fn_009a4de5(c); return true;
    case 0x9a4df0: fn_009a4df0(c); return true;
    case 0x9a4df5: fn_009a4df5(c); return true;
    case 0x9a4e00: fn_009a4e00(c); return true;
    case 0x9a4e05: fn_009a4e05(c); return true;
    case 0x9a4e10: fn_009a4e10(c); return true;
    case 0x9a4e15: fn_009a4e15(c); return true;
    case 0x9a4e20: fn_009a4e20(c); return true;
    case 0x9a4e25: fn_009a4e25(c); return true;
    case 0x9a4e30: fn_009a4e30(c); return true;
    case 0x9a4e35: fn_009a4e35(c); return true;
    case 0x9a4e40: fn_009a4e40(c); return true;
    case 0x9a4e45: fn_009a4e45(c); return true;
    case 0x9a4e50: fn_009a4e50(c); return true;
    case 0x9a4e55: fn_009a4e55(c); return true;
    case 0x9a4e60: fn_009a4e60(c); return true;
    case 0x9a4e65: fn_009a4e65(c); return true;
    case 0x9a4e70: fn_009a4e70(c); return true;
    case 0x9a4e75: fn_009a4e75(c); return true;
    case 0x9a4e80: fn_009a4e80(c); return true;
    case 0x9a4e85: fn_009a4e85(c); return true;
    case 0x9a4e90: fn_009a4e90(c); return true;
    case 0x9a4e95: fn_009a4e95(c); return true;
    case 0x9a4ea0: fn_009a4ea0(c); return true;
    case 0x9a4ea5: fn_009a4ea5(c); return true;
    case 0x9a4eb0: fn_009a4eb0(c); return true;
    case 0x9a4eb5: fn_009a4eb5(c); return true;
    case 0x9a4ec0: fn_009a4ec0(c); return true;
    case 0x9a4ec5: fn_009a4ec5(c); return true;
    case 0x9a4ed0: fn_009a4ed0(c); return true;
    case 0x9a4ed5: fn_009a4ed5(c); return true;
    case 0x9a4ee0: fn_009a4ee0(c); return true;
    case 0x9a4ee5: fn_009a4ee5(c); return true;
    case 0x9a4ef0: fn_009a4ef0(c); return true;
    case 0x9a4f00: fn_009a4f00(c); return true;
    case 0x9a4f05: fn_009a4f05(c); return true;
    case 0x9a4f10: fn_009a4f10(c); return true;
    case 0x9a4f15: fn_009a4f15(c); return true;
    case 0x9a4f20: fn_009a4f20(c); return true;
    case 0x9a4f25: fn_009a4f25(c); return true;
    case 0x9a4f30: fn_009a4f30(c); return true;
    case 0x9a4f35: fn_009a4f35(c); return true;
    case 0x9a4f40: fn_009a4f40(c); return true;
    case 0x9a4f45: fn_009a4f45(c); return true;
    case 0x9a4f50: fn_009a4f50(c); return true;
    case 0x9a4f55: fn_009a4f55(c); return true;
    case 0x9a4f60: fn_009a4f60(c); return true;
    case 0x9a4f65: fn_009a4f65(c); return true;
    case 0x9a4f70: fn_009a4f70(c); return true;
    case 0x9a4f75: fn_009a4f75(c); return true;
    case 0x9a4f80: fn_009a4f80(c); return true;
    case 0x9a4f85: fn_009a4f85(c); return true;
    case 0x9a4f90: fn_009a4f90(c); return true;
    case 0x9a4f95: fn_009a4f95(c); return true;
    case 0x9a4fa0: fn_009a4fa0(c); return true;
    case 0x9a4fa5: fn_009a4fa5(c); return true;
    case 0x9a4fb0: fn_009a4fb0(c); return true;
    case 0x9a4fb5: fn_009a4fb5(c); return true;
    case 0x9a4fc0: fn_009a4fc0(c); return true;
    case 0x9a4fc5: fn_009a4fc5(c); return true;
    case 0x9a4fd0: fn_009a4fd0(c); return true;
    case 0x9a4fd5: fn_009a4fd5(c); return true;
    case 0x9a4fe0: fn_009a4fe0(c); return true;
    case 0x9a4fe5: fn_009a4fe5(c); return true;
    case 0x9a4ff0: fn_009a4ff0(c); return true;
    case 0x9a4ff5: fn_009a4ff5(c); return true;
    case 0x9a5000: fn_009a5000(c); return true;
    case 0x9a5005: fn_009a5005(c); return true;
    case 0x9a5010: fn_009a5010(c); return true;
    case 0x9a5015: fn_009a5015(c); return true;
    case 0x9a5020: fn_009a5020(c); return true;
    case 0x9a5025: fn_009a5025(c); return true;
    case 0x9a5030: fn_009a5030(c); return true;
    case 0x9a5035: fn_009a5035(c); return true;
    case 0x9a5040: fn_009a5040(c); return true;
    case 0x9a5045: fn_009a5045(c); return true;
    case 0x9a5050: fn_009a5050(c); return true;
    case 0x9a5060: fn_009a5060(c); return true;
    case 0x9a5065: fn_009a5065(c); return true;
    case 0x9a5070: fn_009a5070(c); return true;
    case 0x9a5075: fn_009a5075(c); return true;
    case 0x9a5080: fn_009a5080(c); return true;
    case 0x9a5085: fn_009a5085(c); return true;
    case 0x9a5090: fn_009a5090(c); return true;
    case 0x9a5095: fn_009a5095(c); return true;
    case 0x9a50a0: fn_009a50a0(c); return true;
    case 0x9a50a5: fn_009a50a5(c); return true;
    case 0x9a50b0: fn_009a50b0(c); return true;
    case 0x9a50b5: fn_009a50b5(c); return true;
    case 0x9a50c0: fn_009a50c0(c); return true;
    case 0x9a50c5: fn_009a50c5(c); return true;
    case 0x9a50d0: fn_009a50d0(c); return true;
    case 0x9a50d5: fn_009a50d5(c); return true;
    case 0x9a50e0: fn_009a50e0(c); return true;
    case 0x9a50e5: fn_009a50e5(c); return true;
    case 0x9a50f0: fn_009a50f0(c); return true;
    case 0x9a50f5: fn_009a50f5(c); return true;
    case 0x9a5100: fn_009a5100(c); return true;
    case 0x9a5105: fn_009a5105(c); return true;
    case 0x9a5110: fn_009a5110(c); return true;
    case 0x9a5115: fn_009a5115(c); return true;
    case 0x9a5120: fn_009a5120(c); return true;
    case 0x9a5125: fn_009a5125(c); return true;
    case 0x9a5130: fn_009a5130(c); return true;
    case 0x9a5135: fn_009a5135(c); return true;
    case 0x9a5140: fn_009a5140(c); return true;
    case 0x9a5145: fn_009a5145(c); return true;
    case 0x9a5150: fn_009a5150(c); return true;
    case 0x9a5155: fn_009a5155(c); return true;
    case 0x9a5160: fn_009a5160(c); return true;
    case 0x9a5165: fn_009a5165(c); return true;
    case 0x9a5170: fn_009a5170(c); return true;
    case 0x9a5175: fn_009a5175(c); return true;
    case 0x9a5180: fn_009a5180(c); return true;
    case 0x9a5185: fn_009a5185(c); return true;
    case 0x9a5190: fn_009a5190(c); return true;
    case 0x9a5195: fn_009a5195(c); return true;
    case 0x9a51a0: fn_009a51a0(c); return true;
    case 0x9a51a5: fn_009a51a5(c); return true;
    case 0x9a51b0: fn_009a51b0(c); return true;
    case 0x9a51c0: fn_009a51c0(c); return true;
    case 0x9a51d1: fn_009a51d1(c); return true;
    case 0x9a51db: fn_009a51db(c); return true;
    case 0x9a51e0: fn_009a51e0(c); return true;
    case 0x9a51f1: fn_009a51f1(c); return true;
    case 0x9a51fb: fn_009a51fb(c); return true;
    case 0x9a5200: fn_009a5200(c); return true;
    case 0x9a5211: fn_009a5211(c); return true;
    case 0x9a521b: fn_009a521b(c); return true;
    case 0x9a5220: fn_009a5220(c); return true;
    case 0x9a5231: fn_009a5231(c); return true;
    case 0x9a523b: fn_009a523b(c); return true;
    case 0x9a5240: fn_009a5240(c); return true;
    case 0x9a5254: fn_009a5254(c); return true;
    case 0x9a5260: fn_009a5260(c); return true;
    case 0x9a526a: fn_009a526a(c); return true;
    case 0x9a5274: fn_009a5274(c); return true;
    case 0x9a5280: fn_009a5280(c); return true;
    case 0x9a5294: fn_009a5294(c); return true;
    case 0x9a529e: fn_009a529e(c); return true;
    case 0x9a52a0: fn_009a52a0(c); return true;
    case 0x9a52b4: fn_009a52b4(c); return true;
    case 0x9a52be: fn_009a52be(c); return true;
    case 0x9a52c0: fn_009a52c0(c); return true;
    case 0x9a52d4: fn_009a52d4(c); return true;
    case 0x9a52de: fn_009a52de(c); return true;
    case 0x9a52e0: fn_009a52e0(c); return true;
    case 0x9a52f4: fn_009a52f4(c); return true;
    case 0x9a52fe: fn_009a52fe(c); return true;
    case 0x9a5300: fn_009a5300(c); return true;
    case 0x9a5311: fn_009a5311(c); return true;
    case 0x9a531b: fn_009a531b(c); return true;
    case 0x9a5320: fn_009a5320(c); return true;
    case 0x9a5331: fn_009a5331(c); return true;
    case 0x9a533b: fn_009a533b(c); return true;
    case 0x9a5340: fn_009a5340(c); return true;
    case 0x9a5351: fn_009a5351(c); return true;
    case 0x9a535b: fn_009a535b(c); return true;
    case 0x9a5360: fn_009a5360(c); return true;
    case 0x9a5371: fn_009a5371(c); return true;
    case 0x9a537b: fn_009a537b(c); return true;
    case 0x9a5380: fn_009a5380(c); return true;
    case 0x9a5394: fn_009a5394(c); return true;
    case 0x9a539e: fn_009a539e(c); return true;
    case 0x9a53a0: fn_009a53a0(c); return true;
    case 0x9a53b4: fn_009a53b4(c); return true;
    case 0x9a53be: fn_009a53be(c); return true;
    case 0x9a53c0: fn_009a53c0(c); return true;
    case 0x9a53d4: fn_009a53d4(c); return true;
    case 0x9a53de: fn_009a53de(c); return true;
    case 0x9a53e0: fn_009a53e0(c); return true;
    case 0x9a53f4: fn_009a53f4(c); return true;
    case 0x9a53fe: fn_009a53fe(c); return true;
    case 0x9a5400: fn_009a5400(c); return true;
    case 0x9a5414: fn_009a5414(c); return true;
    case 0x9a541e: fn_009a541e(c); return true;
    case 0x9a5420: fn_009a5420(c); return true;
    case 0x9a5434: fn_009a5434(c); return true;
    case 0x9a543e: fn_009a543e(c); return true;
    case 0x9a5440: fn_009a5440(c); return true;
    case 0x9a5454: fn_009a5454(c); return true;
    case 0x9a545e: fn_009a545e(c); return true;
    case 0x9a5460: fn_009a5460(c); return true;
    case 0x9a5474: fn_009a5474(c); return true;
    case 0x9a547e: fn_009a547e(c); return true;
    case 0x9a5480: fn_009a5480(c); return true;
    case 0x9a5494: fn_009a5494(c); return true;
    case 0x9a549e: fn_009a549e(c); return true;
    case 0x9a54a0: fn_009a54a0(c); return true;
    case 0x9a54b4: fn_009a54b4(c); return true;
    case 0x9a54be: fn_009a54be(c); return true;
    case 0x9a54c0: fn_009a54c0(c); return true;
    case 0x9a54d4: fn_009a54d4(c); return true;
    case 0x9a54de: fn_009a54de(c); return true;
    case 0x9a54e0: fn_009a54e0(c); return true;
    case 0x9a54f4: fn_009a54f4(c); return true;
    case 0x9a54fe: fn_009a54fe(c); return true;
    case 0x9a5500: fn_009a5500(c); return true;
    case 0x9a5514: fn_009a5514(c); return true;
    case 0x9a551e: fn_009a551e(c); return true;
    case 0x9a5520: fn_009a5520(c); return true;
    case 0x9a5534: fn_009a5534(c); return true;
    case 0x9a553e: fn_009a553e(c); return true;
    case 0x9a5540: fn_009a5540(c); return true;
    case 0x9a5554: fn_009a5554(c); return true;
    case 0x9a555e: fn_009a555e(c); return true;
    case 0x9a5560: fn_009a5560(c); return true;
    case 0x9a5574: fn_009a5574(c); return true;
    case 0x9a557e: fn_009a557e(c); return true;
    case 0x9a5580: fn_009a5580(c); return true;
    case 0x9a5594: fn_009a5594(c); return true;
    case 0x9a559e: fn_009a559e(c); return true;
    case 0x9a55a0: fn_009a55a0(c); return true;
    case 0x9a55b4: fn_009a55b4(c); return true;
    case 0x9a55be: fn_009a55be(c); return true;
    case 0x9a55c0: fn_009a55c0(c); return true;
    case 0x9a55d4: fn_009a55d4(c); return true;
    case 0x9a55de: fn_009a55de(c); return true;
    case 0x9a55e0: fn_009a55e0(c); return true;
    case 0x9a55f4: fn_009a55f4(c); return true;
    case 0x9a55fe: fn_009a55fe(c); return true;
    case 0x9a5600: fn_009a5600(c); return true;
    case 0x9a5614: fn_009a5614(c); return true;
    case 0x9a561e: fn_009a561e(c); return true;
    case 0x9a5620: fn_009a5620(c); return true;
    case 0x9a5634: fn_009a5634(c); return true;
    case 0x9a563e: fn_009a563e(c); return true;
    case 0x9a5640: fn_009a5640(c); return true;
    case 0x9a5654: fn_009a5654(c); return true;
    case 0x9a565e: fn_009a565e(c); return true;
    case 0x9a5660: fn_009a5660(c); return true;
    case 0x9a5674: fn_009a5674(c); return true;
    case 0x9a567e: fn_009a567e(c); return true;
    case 0x9a5680: fn_009a5680(c); return true;
    case 0x9a5694: fn_009a5694(c); return true;
    case 0x9a569e: fn_009a569e(c); return true;
    case 0x9a56a0: fn_009a56a0(c); return true;
    case 0x9a56b4: fn_009a56b4(c); return true;
    case 0x9a56be: fn_009a56be(c); return true;
    case 0x9a56c0: fn_009a56c0(c); return true;
    case 0x9a56d4: fn_009a56d4(c); return true;
    case 0x9a56de: fn_009a56de(c); return true;
    case 0x9a56e0: fn_009a56e0(c); return true;
    case 0x9a56f4: fn_009a56f4(c); return true;
    case 0x9a56fe: fn_009a56fe(c); return true;
    case 0x9a5700: fn_009a5700(c); return true;
    case 0x9a5714: fn_009a5714(c); return true;
    case 0x9a571e: fn_009a571e(c); return true;
    case 0x9a5720: fn_009a5720(c); return true;
    case 0x9a5734: fn_009a5734(c); return true;
    case 0x9a573e: fn_009a573e(c); return true;
    case 0x9a5740: fn_009a5740(c); return true;
    case 0x9a5754: fn_009a5754(c); return true;
    case 0x9a575e: fn_009a575e(c); return true;
    case 0x9a5760: fn_009a5760(c); return true;
    case 0x9a5774: fn_009a5774(c); return true;
    case 0x9a577e: fn_009a577e(c); return true;
    case 0x9a5780: fn_009a5780(c); return true;
    case 0x9a5794: fn_009a5794(c); return true;
    case 0x9a579e: fn_009a579e(c); return true;
    case 0x9a57a0: fn_009a57a0(c); return true;
    case 0x9a57b4: fn_009a57b4(c); return true;
    case 0x9a57be: fn_009a57be(c); return true;
    case 0x9a57c0: fn_009a57c0(c); return true;
    case 0x9a57d4: fn_009a57d4(c); return true;
    case 0x9a57de: fn_009a57de(c); return true;
    case 0x9a57e0: fn_009a57e0(c); return true;
    case 0x9a57f4: fn_009a57f4(c); return true;
    case 0x9a57fe: fn_009a57fe(c); return true;
    case 0x9a5800: fn_009a5800(c); return true;
    case 0x9a5814: fn_009a5814(c); return true;
    case 0x9a581e: fn_009a581e(c); return true;
    case 0x9a5820: fn_009a5820(c); return true;
    case 0x9a5834: fn_009a5834(c); return true;
    case 0x9a583e: fn_009a583e(c); return true;
    case 0x9a5840: fn_009a5840(c); return true;
    case 0x9a5854: fn_009a5854(c); return true;
    case 0x9a585e: fn_009a585e(c); return true;
    case 0x9a5860: fn_009a5860(c); return true;
    case 0x9a5874: fn_009a5874(c); return true;
    case 0x9a587e: fn_009a587e(c); return true;
    case 0x9a5880: fn_009a5880(c); return true;
    case 0x9a5894: fn_009a5894(c); return true;
    case 0x9a589e: fn_009a589e(c); return true;
    case 0x9a58a0: fn_009a58a0(c); return true;
    case 0x9a58b4: fn_009a58b4(c); return true;
    case 0x9a58be: fn_009a58be(c); return true;
    case 0x9a58c0: fn_009a58c0(c); return true;
    case 0x9a58d4: fn_009a58d4(c); return true;
    case 0x9a58de: fn_009a58de(c); return true;
    case 0x9a58e0: fn_009a58e0(c); return true;
    case 0x9a58f4: fn_009a58f4(c); return true;
    case 0x9a58fe: fn_009a58fe(c); return true;
    case 0x9a5900: fn_009a5900(c); return true;
    case 0x9a5914: fn_009a5914(c); return true;
    case 0x9a591e: fn_009a591e(c); return true;
    case 0x9a5920: fn_009a5920(c); return true;
    case 0x9a5934: fn_009a5934(c); return true;
    case 0x9a593e: fn_009a593e(c); return true;
    case 0x9a5940: fn_009a5940(c); return true;
    case 0x9a5954: fn_009a5954(c); return true;
    case 0x9a595e: fn_009a595e(c); return true;
    case 0x9a5960: fn_009a5960(c); return true;
    case 0x9a5974: fn_009a5974(c); return true;
    case 0x9a597e: fn_009a597e(c); return true;
    case 0x9a5980: fn_009a5980(c); return true;
    case 0x9a5994: fn_009a5994(c); return true;
    case 0x9a599e: fn_009a599e(c); return true;
    case 0x9a59a0: fn_009a59a0(c); return true;
    case 0x9a59b4: fn_009a59b4(c); return true;
    case 0x9a59be: fn_009a59be(c); return true;
    case 0x9a59c0: fn_009a59c0(c); return true;
    case 0x9a59d4: fn_009a59d4(c); return true;
    case 0x9a59de: fn_009a59de(c); return true;
    case 0x9a59e0: fn_009a59e0(c); return true;
    case 0x9a59f4: fn_009a59f4(c); return true;
    case 0x9a59fe: fn_009a59fe(c); return true;
    case 0x9a5a00: fn_009a5a00(c); return true;
    case 0x9a5a14: fn_009a5a14(c); return true;
    case 0x9a5a1e: fn_009a5a1e(c); return true;
    case 0x9a5a20: fn_009a5a20(c); return true;
    case 0x9a5a34: fn_009a5a34(c); return true;
    case 0x9a5a3e: fn_009a5a3e(c); return true;
    case 0x9a5a40: fn_009a5a40(c); return true;
    case 0x9a5a45: fn_009a5a45(c); return true;
    case 0x9a5a50: fn_009a5a50(c); return true;
    case 0x9a5a55: fn_009a5a55(c); return true;
    case 0x9a5a60: fn_009a5a60(c); return true;
    case 0x9a5a65: fn_009a5a65(c); return true;
    case 0x9a5a70: fn_009a5a70(c); return true;
    case 0x9a5a75: fn_009a5a75(c); return true;
    case 0x9a5a80: fn_009a5a80(c); return true;
    case 0x9a5a85: fn_009a5a85(c); return true;
    case 0x9a5a90: fn_009a5a90(c); return true;
    case 0x9a5a95: fn_009a5a95(c); return true;
    case 0x9a5aa0: fn_009a5aa0(c); return true;
    case 0x9a5aa5: fn_009a5aa5(c); return true;
    case 0x9a5ab0: fn_009a5ab0(c); return true;
    case 0x9a5ab5: fn_009a5ab5(c); return true;
    case 0x9a5ac0: fn_009a5ac0(c); return true;
    case 0x9a5ac5: fn_009a5ac5(c); return true;
    case 0x9a5ad0: fn_009a5ad0(c); return true;
    case 0x9a5ad5: fn_009a5ad5(c); return true;
    case 0x9a5ae0: fn_009a5ae0(c); return true;
    case 0x9a5ae5: fn_009a5ae5(c); return true;
    case 0x9a5af0: fn_009a5af0(c); return true;
    case 0x9a5af5: fn_009a5af5(c); return true;
    case 0x9a5b00: fn_009a5b00(c); return true;
    case 0x9a5b05: fn_009a5b05(c); return true;
    case 0x9a5b10: fn_009a5b10(c); return true;
    case 0x9a5b15: fn_009a5b15(c); return true;
    case 0x9a5b20: fn_009a5b20(c); return true;
    case 0x9a5b25: fn_009a5b25(c); return true;
    case 0x9a5b30: fn_009a5b30(c); return true;
    case 0x9a5b35: fn_009a5b35(c); return true;
    case 0x9a5b40: fn_009a5b40(c); return true;
    case 0x9a5b45: fn_009a5b45(c); return true;
    case 0x9a5b50: fn_009a5b50(c); return true;
    case 0x9a5b55: fn_009a5b55(c); return true;
    case 0x9a5b60: fn_009a5b60(c); return true;
    case 0x9a5b65: fn_009a5b65(c); return true;
    case 0x9a5b70: fn_009a5b70(c); return true;
    case 0x9a5b75: fn_009a5b75(c); return true;
    case 0x9a5b80: fn_009a5b80(c); return true;
    case 0x9a5b85: fn_009a5b85(c); return true;
    case 0x9a5b90: fn_009a5b90(c); return true;
    case 0x9a5ba0: fn_009a5ba0(c); return true;
    case 0x9a5ba5: fn_009a5ba5(c); return true;
    case 0x9a5bb0: fn_009a5bb0(c); return true;
    case 0x9a5bb5: fn_009a5bb5(c); return true;
    case 0x9a5bc0: fn_009a5bc0(c); return true;
    case 0x9a5bc5: fn_009a5bc5(c); return true;
    case 0x9a5bd0: fn_009a5bd0(c); return true;
    case 0x9a5bd5: fn_009a5bd5(c); return true;
    case 0x9a5be0: fn_009a5be0(c); return true;
    case 0x9a5be5: fn_009a5be5(c); return true;
    case 0x9a5bf0: fn_009a5bf0(c); return true;
    case 0x9a5bf5: fn_009a5bf5(c); return true;
    case 0x9a5c00: fn_009a5c00(c); return true;
    case 0x9a5c05: fn_009a5c05(c); return true;
    case 0x9a5c10: fn_009a5c10(c); return true;
    case 0x9a5c15: fn_009a5c15(c); return true;
    case 0x9a5c20: fn_009a5c20(c); return true;
    case 0x9a5c25: fn_009a5c25(c); return true;
    case 0x9a5c30: fn_009a5c30(c); return true;
    case 0x9a5c35: fn_009a5c35(c); return true;
    case 0x9a5c40: fn_009a5c40(c); return true;
    case 0x9a5c45: fn_009a5c45(c); return true;
    case 0x9a5c50: fn_009a5c50(c); return true;
    case 0x9a5c55: fn_009a5c55(c); return true;
    case 0x9a5c60: fn_009a5c60(c); return true;
    case 0x9a5c65: fn_009a5c65(c); return true;
    case 0x9a5c70: fn_009a5c70(c); return true;
    case 0x9a5c75: fn_009a5c75(c); return true;
    case 0x9a5c80: fn_009a5c80(c); return true;
    case 0x9a5c85: fn_009a5c85(c); return true;
    case 0x9a5c90: fn_009a5c90(c); return true;
    case 0x9a5c95: fn_009a5c95(c); return true;
    case 0x9a5ca0: fn_009a5ca0(c); return true;
    case 0x9a5ca5: fn_009a5ca5(c); return true;
    case 0x9a5cb0: fn_009a5cb0(c); return true;
    case 0x9a5cb5: fn_009a5cb5(c); return true;
    case 0x9a5cc0: fn_009a5cc0(c); return true;
    case 0x9a5cc5: fn_009a5cc5(c); return true;
    case 0x9a5cd0: fn_009a5cd0(c); return true;
    case 0x9a5cd5: fn_009a5cd5(c); return true;
    case 0x9a5ce0: fn_009a5ce0(c); return true;
    case 0x9a5ce5: fn_009a5ce5(c); return true;
    case 0x9a5cf0: fn_009a5cf0(c); return true;
    case 0x9a5d00: fn_009a5d00(c); return true;
    case 0x9a5d14: fn_009a5d14(c); return true;
    case 0x9a5d1e: fn_009a5d1e(c); return true;
    case 0x9a5d20: fn_009a5d20(c); return true;
    case 0x9a5d25: fn_009a5d25(c); return true;
    case 0x9a5d30: fn_009a5d30(c); return true;
    case 0x9a5d35: fn_009a5d35(c); return true;
    case 0x9a5d40: fn_009a5d40(c); return true;
    case 0x9a5d45: fn_009a5d45(c); return true;
    case 0x9a5d50: fn_009a5d50(c); return true;
    case 0x9a5d55: fn_009a5d55(c); return true;
    case 0x9a5d60: fn_009a5d60(c); return true;
    case 0x9a5d65: fn_009a5d65(c); return true;
    case 0x9a5d70: fn_009a5d70(c); return true;
    case 0x9a5d75: fn_009a5d75(c); return true;
    case 0x9a5d80: fn_009a5d80(c); return true;
    case 0x9a5d85: fn_009a5d85(c); return true;
    case 0x9a5d90: fn_009a5d90(c); return true;
    case 0x9a5d95: fn_009a5d95(c); return true;
    case 0x9a5da0: fn_009a5da0(c); return true;
    case 0x9a5da5: fn_009a5da5(c); return true;
    case 0x9a5db0: fn_009a5db0(c); return true;
    case 0x9a5db5: fn_009a5db5(c); return true;
    case 0x9a5dc0: fn_009a5dc0(c); return true;
    case 0x9a5dc5: fn_009a5dc5(c); return true;
    case 0x9a5dd0: fn_009a5dd0(c); return true;
    case 0x9a5dd5: fn_009a5dd5(c); return true;
    case 0x9a5de0: fn_009a5de0(c); return true;
    case 0x9a5de5: fn_009a5de5(c); return true;
    case 0x9a5df0: fn_009a5df0(c); return true;
    case 0x9a5df5: fn_009a5df5(c); return true;
    case 0x9a5e00: fn_009a5e00(c); return true;
    case 0x9a5e05: fn_009a5e05(c); return true;
    case 0x9a5e10: fn_009a5e10(c); return true;
    case 0x9a5e15: fn_009a5e15(c); return true;
    case 0x9a5e20: fn_009a5e20(c); return true;
    case 0x9a5e25: fn_009a5e25(c); return true;
    case 0x9a5e30: fn_009a5e30(c); return true;
    case 0x9a5e35: fn_009a5e35(c); return true;
    case 0x9a5e40: fn_009a5e40(c); return true;
    case 0x9a5e45: fn_009a5e45(c); return true;
    case 0x9a5e50: fn_009a5e50(c); return true;
    case 0x9a5e55: fn_009a5e55(c); return true;
    case 0x9a5e60: fn_009a5e60(c); return true;
    case 0x9a5e65: fn_009a5e65(c); return true;
    case 0x9a5e70: fn_009a5e70(c); return true;
    case 0x9a5e80: fn_009a5e80(c); return true;
    case 0x9a5e85: fn_009a5e85(c); return true;
    case 0x9a5e90: fn_009a5e90(c); return true;
    case 0x9a5e95: fn_009a5e95(c); return true;
    case 0x9a5ea0: fn_009a5ea0(c); return true;
    case 0x9a5ea5: fn_009a5ea5(c); return true;
    case 0x9a5eb0: fn_009a5eb0(c); return true;
    case 0x9a5eb5: fn_009a5eb5(c); return true;
    case 0x9a5ec0: fn_009a5ec0(c); return true;
    case 0x9a5ec5: fn_009a5ec5(c); return true;
    case 0x9a5ed0: fn_009a5ed0(c); return true;
    case 0x9a5ed5: fn_009a5ed5(c); return true;
    case 0x9a5ee0: fn_009a5ee0(c); return true;
    case 0x9a5ee5: fn_009a5ee5(c); return true;
    case 0x9a5ef0: fn_009a5ef0(c); return true;
    case 0x9a5ef5: fn_009a5ef5(c); return true;
    case 0x9a5f00: fn_009a5f00(c); return true;
    case 0x9a5f05: fn_009a5f05(c); return true;
    case 0x9a5f10: fn_009a5f10(c); return true;
    case 0x9a5f15: fn_009a5f15(c); return true;
    case 0x9a5f20: fn_009a5f20(c); return true;
    case 0x9a5f25: fn_009a5f25(c); return true;
    case 0x9a5f30: fn_009a5f30(c); return true;
    case 0x9a5f35: fn_009a5f35(c); return true;
    case 0x9a5f40: fn_009a5f40(c); return true;
    case 0x9a5f45: fn_009a5f45(c); return true;
    case 0x9a5f50: fn_009a5f50(c); return true;
    case 0x9a5f55: fn_009a5f55(c); return true;
    case 0x9a5f60: fn_009a5f60(c); return true;
    case 0x9a5f65: fn_009a5f65(c); return true;
    case 0x9a5f70: fn_009a5f70(c); return true;
    case 0x9a5f75: fn_009a5f75(c); return true;
    case 0x9a5f80: fn_009a5f80(c); return true;
    case 0x9a5f85: fn_009a5f85(c); return true;
    case 0x9a5f90: fn_009a5f90(c); return true;
    case 0x9a5f95: fn_009a5f95(c); return true;
    case 0x9a5fa0: fn_009a5fa0(c); return true;
    case 0x9a5fa5: fn_009a5fa5(c); return true;
    case 0x9a5fb0: fn_009a5fb0(c); return true;
    case 0x9a5fb5: fn_009a5fb5(c); return true;
    case 0x9a5fc0: fn_009a5fc0(c); return true;
    case 0x9a5fc5: fn_009a5fc5(c); return true;
    case 0x9a5fd0: fn_009a5fd0(c); return true;
    case 0x9a5fe0: fn_009a5fe0(c); return true;
    case 0x9a5fe5: fn_009a5fe5(c); return true;
    case 0x9a5ff0: fn_009a5ff0(c); return true;
    case 0x9a5ff5: fn_009a5ff5(c); return true;
    case 0x9a6000: fn_009a6000(c); return true;
    case 0x9a6005: fn_009a6005(c); return true;
    case 0x9a6010: fn_009a6010(c); return true;
    case 0x9a6015: fn_009a6015(c); return true;
    case 0x9a6020: fn_009a6020(c); return true;
    case 0x9a6025: fn_009a6025(c); return true;
    case 0x9a6030: fn_009a6030(c); return true;
    case 0x9a6035: fn_009a6035(c); return true;
    case 0x9a6040: fn_009a6040(c); return true;
    case 0x9a6045: fn_009a6045(c); return true;
    case 0x9a6050: fn_009a6050(c); return true;
    case 0x9a6055: fn_009a6055(c); return true;
    case 0x9a6060: fn_009a6060(c); return true;
    case 0x9a6065: fn_009a6065(c); return true;
    case 0x9a6070: fn_009a6070(c); return true;
    case 0x9a6075: fn_009a6075(c); return true;
    case 0x9a6080: fn_009a6080(c); return true;
    case 0x9a6085: fn_009a6085(c); return true;
    case 0x9a6090: fn_009a6090(c); return true;
    case 0x9a6095: fn_009a6095(c); return true;
    case 0x9a60a0: fn_009a60a0(c); return true;
    case 0x9a60a5: fn_009a60a5(c); return true;
    case 0x9a60b0: fn_009a60b0(c); return true;
    case 0x9a60b5: fn_009a60b5(c); return true;
    case 0x9a60c0: fn_009a60c0(c); return true;
    case 0x9a60c5: fn_009a60c5(c); return true;
    case 0x9a60d0: fn_009a60d0(c); return true;
    case 0x9a60d5: fn_009a60d5(c); return true;
    case 0x9a60e0: fn_009a60e0(c); return true;
    case 0x9a60e5: fn_009a60e5(c); return true;
    case 0x9a60f0: fn_009a60f0(c); return true;
    case 0x9a60f5: fn_009a60f5(c); return true;
    case 0x9a6100: fn_009a6100(c); return true;
    case 0x9a6105: fn_009a6105(c); return true;
    case 0x9a6110: fn_009a6110(c); return true;
    case 0x9a6115: fn_009a6115(c); return true;
    case 0x9a6120: fn_009a6120(c); return true;
    case 0x9a6125: fn_009a6125(c); return true;
    case 0x9a6130: fn_009a6130(c); return true;
    case 0x9a6140: fn_009a6140(c); return true;
    case 0x9a6154: fn_009a6154(c); return true;
    case 0x9a615e: fn_009a615e(c); return true;
    case 0x9a6160: fn_009a6160(c); return true;
    case 0x9a6174: fn_009a6174(c); return true;
    case 0x9a617e: fn_009a617e(c); return true;
    case 0x9a6180: fn_009a6180(c); return true;
    case 0x9a6194: fn_009a6194(c); return true;
    case 0x9a619e: fn_009a619e(c); return true;
    case 0x9a61a0: fn_009a61a0(c); return true;
    case 0x9a61b4: fn_009a61b4(c); return true;
    case 0x9a61be: fn_009a61be(c); return true;
    case 0x9a61c0: fn_009a61c0(c); return true;
    case 0x9a61d4: fn_009a61d4(c); return true;
    case 0x9a61de: fn_009a61de(c); return true;
    case 0x9a61e0: fn_009a61e0(c); return true;
    case 0x9a61f1: fn_009a61f1(c); return true;
    case 0x9a61fb: fn_009a61fb(c); return true;
    case 0x9a6200: fn_009a6200(c); return true;
    case 0x9a6214: fn_009a6214(c); return true;
    case 0x9a621e: fn_009a621e(c); return true;
    case 0x9a6220: fn_009a6220(c); return true;
    case 0x9a6234: fn_009a6234(c); return true;
    case 0x9a623e: fn_009a623e(c); return true;
    case 0x9a6240: fn_009a6240(c); return true;
    case 0x9a6254: fn_009a6254(c); return true;
    case 0x9a625e: fn_009a625e(c); return true;
    case 0x9a6260: fn_009a6260(c); return true;
    case 0x9a6274: fn_009a6274(c); return true;
    case 0x9a627e: fn_009a627e(c); return true;
    case 0x9a6280: fn_009a6280(c); return true;
    case 0x9a6294: fn_009a6294(c); return true;
    case 0x9a629e: fn_009a629e(c); return true;
    case 0x9a62a0: fn_009a62a0(c); return true;
    case 0x9a62b1: fn_009a62b1(c); return true;
    case 0x9a62bb: fn_009a62bb(c); return true;
    case 0x9a62c0: fn_009a62c0(c); return true;
    case 0x9a62d4: fn_009a62d4(c); return true;
    case 0x9a62de: fn_009a62de(c); return true;
    case 0x9a62e0: fn_009a62e0(c); return true;
    case 0x9a62f4: fn_009a62f4(c); return true;
    case 0x9a62fe: fn_009a62fe(c); return true;
    case 0x9a6300: fn_009a6300(c); return true;
    case 0x9a6314: fn_009a6314(c); return true;
    case 0x9a631e: fn_009a631e(c); return true;
    case 0x9a6320: fn_009a6320(c); return true;
    case 0x9a6334: fn_009a6334(c); return true;
    case 0x9a633e: fn_009a633e(c); return true;
    case 0x9a6340: fn_009a6340(c); return true;
    case 0x9a6354: fn_009a6354(c); return true;
    case 0x9a635e: fn_009a635e(c); return true;
    case 0x9a6360: fn_009a6360(c); return true;
    case 0x9a6374: fn_009a6374(c); return true;
    case 0x9a637e: fn_009a637e(c); return true;
    case 0x9a6380: fn_009a6380(c); return true;
    case 0x9a6394: fn_009a6394(c); return true;
    case 0x9a639e: fn_009a639e(c); return true;
    case 0x9a63a0: fn_009a63a0(c); return true;
    case 0x9a63b4: fn_009a63b4(c); return true;
    case 0x9a63be: fn_009a63be(c); return true;
    case 0x9a63c0: fn_009a63c0(c); return true;
    case 0x9a63d4: fn_009a63d4(c); return true;
    case 0x9a63de: fn_009a63de(c); return true;
    case 0x9a63e0: fn_009a63e0(c); return true;
    case 0x9a63f1: fn_009a63f1(c); return true;
    case 0x9a63fb: fn_009a63fb(c); return true;
    case 0x9a6400: fn_009a6400(c); return true;
    case 0x9a6420: fn_009a6420(c); return true;
    case 0x9a6425: fn_009a6425(c); return true;
    case 0x9a6430: fn_009a6430(c); return true;
    case 0x9a6435: fn_009a6435(c); return true;
    case 0x9a6440: fn_009a6440(c); return true;
    case 0x9a6445: fn_009a6445(c); return true;
    case 0x9a6450: fn_009a6450(c); return true;
    case 0x9a6455: fn_009a6455(c); return true;
    case 0x9a6460: fn_009a6460(c); return true;
    case 0x9a6465: fn_009a6465(c); return true;
    case 0x9a6470: fn_009a6470(c); return true;
    case 0x9a6475: fn_009a6475(c); return true;
    case 0x9a6480: fn_009a6480(c); return true;
    case 0x9a6485: fn_009a6485(c); return true;
    case 0x9a6490: fn_009a6490(c); return true;
    case 0x9a6495: fn_009a6495(c); return true;
    case 0x9a64a0: fn_009a64a0(c); return true;
    case 0x9a64a5: fn_009a64a5(c); return true;
    case 0x9a64b0: fn_009a64b0(c); return true;
    case 0x9a64b5: fn_009a64b5(c); return true;
    case 0x9a64c0: fn_009a64c0(c); return true;
    case 0x9a64c5: fn_009a64c5(c); return true;
    case 0x9a64d0: fn_009a64d0(c); return true;
    case 0x9a64d5: fn_009a64d5(c); return true;
    case 0x9a64e0: fn_009a64e0(c); return true;
    case 0x9a64e5: fn_009a64e5(c); return true;
    case 0x9a64f0: fn_009a64f0(c); return true;
    case 0x9a64f5: fn_009a64f5(c); return true;
    case 0x9a6500: fn_009a6500(c); return true;
    case 0x9a6505: fn_009a6505(c); return true;
    case 0x9a6510: fn_009a6510(c); return true;
    case 0x9a6515: fn_009a6515(c); return true;
    case 0x9a6520: fn_009a6520(c); return true;
    case 0x9a6525: fn_009a6525(c); return true;
    case 0x9a6530: fn_009a6530(c); return true;
    case 0x9a6535: fn_009a6535(c); return true;
    case 0x9a6540: fn_009a6540(c); return true;
    case 0x9a6545: fn_009a6545(c); return true;
    case 0x9a6550: fn_009a6550(c); return true;
    case 0x9a6555: fn_009a6555(c); return true;
    case 0x9a6560: fn_009a6560(c); return true;
    case 0x9a6565: fn_009a6565(c); return true;
    case 0x9a6570: fn_009a6570(c); return true;
    case 0x9a6580: fn_009a6580(c); return true;
    case 0x9a6585: fn_009a6585(c); return true;
    case 0x9a6590: fn_009a6590(c); return true;
    case 0x9a6595: fn_009a6595(c); return true;
    case 0x9a65a0: fn_009a65a0(c); return true;
    case 0x9a65a5: fn_009a65a5(c); return true;
    case 0x9a65b0: fn_009a65b0(c); return true;
    case 0x9a65b5: fn_009a65b5(c); return true;
    case 0x9a65c0: fn_009a65c0(c); return true;
    case 0x9a65c5: fn_009a65c5(c); return true;
    case 0x9a65d0: fn_009a65d0(c); return true;
    case 0x9a65d5: fn_009a65d5(c); return true;
    case 0x9a65e0: fn_009a65e0(c); return true;
    case 0x9a65e5: fn_009a65e5(c); return true;
    case 0x9a65f0: fn_009a65f0(c); return true;
    case 0x9a65f5: fn_009a65f5(c); return true;
    case 0x9a6600: fn_009a6600(c); return true;
    case 0x9a6605: fn_009a6605(c); return true;
    case 0x9a6610: fn_009a6610(c); return true;
    case 0x9a6615: fn_009a6615(c); return true;
    case 0x9a6620: fn_009a6620(c); return true;
    case 0x9a6625: fn_009a6625(c); return true;
    case 0x9a6630: fn_009a6630(c); return true;
    case 0x9a6635: fn_009a6635(c); return true;
    case 0x9a6640: fn_009a6640(c); return true;
    case 0x9a6645: fn_009a6645(c); return true;
    case 0x9a6650: fn_009a6650(c); return true;
    case 0x9a6655: fn_009a6655(c); return true;
    case 0x9a6660: fn_009a6660(c); return true;
    case 0x9a6665: fn_009a6665(c); return true;
    case 0x9a6670: fn_009a6670(c); return true;
    case 0x9a6675: fn_009a6675(c); return true;
    case 0x9a6680: fn_009a6680(c); return true;
    case 0x9a6685: fn_009a6685(c); return true;
    case 0x9a6690: fn_009a6690(c); return true;
    case 0x9a6695: fn_009a6695(c); return true;
    case 0x9a66a0: fn_009a66a0(c); return true;
    case 0x9a66a5: fn_009a66a5(c); return true;
    case 0x9a66b0: fn_009a66b0(c); return true;
    case 0x9a66b5: fn_009a66b5(c); return true;
    case 0x9a66c0: fn_009a66c0(c); return true;
    case 0x9a66c5: fn_009a66c5(c); return true;
    case 0x9a66d0: fn_009a66d0(c); return true;
    case 0x9a66e0: fn_009a66e0(c); return true;
    case 0x9a66f4: fn_009a66f4(c); return true;
    case 0x9a66fe: fn_009a66fe(c); return true;
    case 0x9a6700: fn_009a6700(c); return true;
    case 0x9a6711: fn_009a6711(c); return true;
    case 0x9a671b: fn_009a671b(c); return true;
    case 0x9a6720: fn_009a6720(c); return true;
    case 0x9a6731: fn_009a6731(c); return true;
    case 0x9a673b: fn_009a673b(c); return true;
    case 0x9a6740: fn_009a6740(c); return true;
    case 0x9a6754: fn_009a6754(c); return true;
    case 0x9a675e: fn_009a675e(c); return true;
    case 0x9a6760: fn_009a6760(c); return true;
    case 0x9a6765: fn_009a6765(c); return true;
    case 0x9a6770: fn_009a6770(c); return true;
    case 0x9a6775: fn_009a6775(c); return true;
    case 0x9a6780: fn_009a6780(c); return true;
    case 0x9a6785: fn_009a6785(c); return true;
    case 0x9a6790: fn_009a6790(c); return true;
    case 0x9a6795: fn_009a6795(c); return true;
    case 0x9a67a0: fn_009a67a0(c); return true;
    case 0x9a67a5: fn_009a67a5(c); return true;
    case 0x9a67b0: fn_009a67b0(c); return true;
    case 0x9a67b5: fn_009a67b5(c); return true;
    case 0x9a67c0: fn_009a67c0(c); return true;
    case 0x9a67c5: fn_009a67c5(c); return true;
    case 0x9a67d0: fn_009a67d0(c); return true;
    case 0x9a67d5: fn_009a67d5(c); return true;
    case 0x9a67e0: fn_009a67e0(c); return true;
    case 0x9a67e5: fn_009a67e5(c); return true;
    case 0x9a67f0: fn_009a67f0(c); return true;
    case 0x9a67f5: fn_009a67f5(c); return true;
    case 0x9a6800: fn_009a6800(c); return true;
    case 0x9a6805: fn_009a6805(c); return true;
    case 0x9a6810: fn_009a6810(c); return true;
    case 0x9a6815: fn_009a6815(c); return true;
    case 0x9a6820: fn_009a6820(c); return true;
    case 0x9a6825: fn_009a6825(c); return true;
    case 0x9a6830: fn_009a6830(c); return true;
    case 0x9a6835: fn_009a6835(c); return true;
    case 0x9a6840: fn_009a6840(c); return true;
    case 0x9a6845: fn_009a6845(c); return true;
    case 0x9a6850: fn_009a6850(c); return true;
    case 0x9a6855: fn_009a6855(c); return true;
    case 0x9a6860: fn_009a6860(c); return true;
    case 0x9a6865: fn_009a6865(c); return true;
    case 0x9a6870: fn_009a6870(c); return true;
    case 0x9a6875: fn_009a6875(c); return true;
    case 0x9a6880: fn_009a6880(c); return true;
    case 0x9a6885: fn_009a6885(c); return true;
    case 0x9a6890: fn_009a6890(c); return true;
    case 0x9a6895: fn_009a6895(c); return true;
    case 0x9a68a0: fn_009a68a0(c); return true;
    case 0x9a68a5: fn_009a68a5(c); return true;
    case 0x9a68b0: fn_009a68b0(c); return true;
    case 0x9a68c0: fn_009a68c0(c); return true;
    case 0x9a68d4: fn_009a68d4(c); return true;
    case 0x9a68de: fn_009a68de(c); return true;
    case 0x9a68e0: fn_009a68e0(c); return true;
    case 0x9a68f4: fn_009a68f4(c); return true;
    case 0x9a68fe: fn_009a68fe(c); return true;
    case 0x9a6900: fn_009a6900(c); return true;
    case 0x9a6914: fn_009a6914(c); return true;
    case 0x9a691e: fn_009a691e(c); return true;
    case 0x9a6920: fn_009a6920(c); return true;
    case 0x9a6934: fn_009a6934(c); return true;
    case 0x9a693e: fn_009a693e(c); return true;
    case 0x9a6940: fn_009a6940(c); return true;
    case 0x9a6954: fn_009a6954(c); return true;
    case 0x9a695e: fn_009a695e(c); return true;
    case 0x9a6960: fn_009a6960(c); return true;
    case 0x9a6974: fn_009a6974(c); return true;
    case 0x9a697e: fn_009a697e(c); return true;
    case 0x9a6980: fn_009a6980(c); return true;
    case 0x9a6994: fn_009a6994(c); return true;
    case 0x9a699e: fn_009a699e(c); return true;
    case 0x9a69a0: fn_009a69a0(c); return true;
    case 0x9a69b4: fn_009a69b4(c); return true;
    case 0x9a69be: fn_009a69be(c); return true;
    case 0x9a69c0: fn_009a69c0(c); return true;
    case 0x9a69d4: fn_009a69d4(c); return true;
    case 0x9a69de: fn_009a69de(c); return true;
    case 0x9a69e0: fn_009a69e0(c); return true;
    case 0x9a69f4: fn_009a69f4(c); return true;
    case 0x9a69fe: fn_009a69fe(c); return true;
    case 0x9a6a00: fn_009a6a00(c); return true;
    case 0x9a6a14: fn_009a6a14(c); return true;
    case 0x9a6a1e: fn_009a6a1e(c); return true;
    case 0x9a6a20: fn_009a6a20(c); return true;
    case 0x9a6a34: fn_009a6a34(c); return true;
    case 0x9a6a3e: fn_009a6a3e(c); return true;
    case 0x9a6a40: fn_009a6a40(c); return true;
    case 0x9a6a54: fn_009a6a54(c); return true;
    case 0x9a6a5e: fn_009a6a5e(c); return true;
    case 0x9a6a60: fn_009a6a60(c); return true;
    case 0x9a6a74: fn_009a6a74(c); return true;
    case 0x9a6a7e: fn_009a6a7e(c); return true;
    case 0x9a6a80: fn_009a6a80(c); return true;
    case 0x9a6a94: fn_009a6a94(c); return true;
    case 0x9a6a9e: fn_009a6a9e(c); return true;
    case 0x9a6aa0: fn_009a6aa0(c); return true;
    case 0x9a6ab4: fn_009a6ab4(c); return true;
    case 0x9a6abe: fn_009a6abe(c); return true;
    case 0x9a6ac0: fn_009a6ac0(c); return true;
    case 0x9a6ad4: fn_009a6ad4(c); return true;
    case 0x9a6ade: fn_009a6ade(c); return true;
    case 0x9a6ae0: fn_009a6ae0(c); return true;
    case 0x9a6af4: fn_009a6af4(c); return true;
    case 0x9a6afe: fn_009a6afe(c); return true;
    case 0x9a6b00: fn_009a6b00(c); return true;
    case 0x9a6b14: fn_009a6b14(c); return true;
    case 0x9a6b1e: fn_009a6b1e(c); return true;
    case 0x9a6b20: fn_009a6b20(c); return true;
    case 0x9a6b34: fn_009a6b34(c); return true;
    case 0x9a6b3e: fn_009a6b3e(c); return true;
    case 0x9a6b40: fn_009a6b40(c); return true;
    case 0x9a6b54: fn_009a6b54(c); return true;
    case 0x9a6b5e: fn_009a6b5e(c); return true;
    case 0x9a6b60: fn_009a6b60(c); return true;
    case 0x9a6b74: fn_009a6b74(c); return true;
    case 0x9a6b7e: fn_009a6b7e(c); return true;
    case 0x9a6b80: fn_009a6b80(c); return true;
    case 0x9a6b94: fn_009a6b94(c); return true;
    case 0x9a6b9e: fn_009a6b9e(c); return true;
    case 0x9a6ba0: fn_009a6ba0(c); return true;
    case 0x9a6bb4: fn_009a6bb4(c); return true;
    case 0x9a6bbe: fn_009a6bbe(c); return true;
    case 0x9a6bc0: fn_009a6bc0(c); return true;
    case 0x9a6bd4: fn_009a6bd4(c); return true;
    case 0x9a6bde: fn_009a6bde(c); return true;
    case 0x9a6be0: fn_009a6be0(c); return true;
    case 0x9a6bf1: fn_009a6bf1(c); return true;
    case 0x9a6bfb: fn_009a6bfb(c); return true;
    case 0x9a6c00: fn_009a6c00(c); return true;
    case 0x9a6c14: fn_009a6c14(c); return true;
    case 0x9a6c1e: fn_009a6c1e(c); return true;
    case 0x9a6c20: fn_009a6c20(c); return true;
    case 0x9a6c31: fn_009a6c31(c); return true;
    case 0x9a6c3b: fn_009a6c3b(c); return true;
    case 0x9a6c40: fn_009a6c40(c); return true;
    case 0x9a6c51: fn_009a6c51(c); return true;
    case 0x9a6c5b: fn_009a6c5b(c); return true;
    case 0x9a6c60: fn_009a6c60(c); return true;
    case 0x9a6c74: fn_009a6c74(c); return true;
    case 0x9a6c7e: fn_009a6c7e(c); return true;
    case 0x9a6c80: fn_009a6c80(c); return true;
    case 0x9a6c94: fn_009a6c94(c); return true;
    case 0x9a6c9e: fn_009a6c9e(c); return true;
    case 0x9a6ca0: fn_009a6ca0(c); return true;
    case 0x9a6cb4: fn_009a6cb4(c); return true;
    case 0x9a6cbe: fn_009a6cbe(c); return true;
    case 0x9a6cc0: fn_009a6cc0(c); return true;
    case 0x9a6cd4: fn_009a6cd4(c); return true;
    case 0x9a6cde: fn_009a6cde(c); return true;
    case 0x9a6ce0: fn_009a6ce0(c); return true;
    case 0x9a6cf4: fn_009a6cf4(c); return true;
    case 0x9a6cfe: fn_009a6cfe(c); return true;
    case 0x9a6d00: fn_009a6d00(c); return true;
    case 0x9a6d14: fn_009a6d14(c); return true;
    case 0x9a6d1e: fn_009a6d1e(c); return true;
    case 0x9a6d20: fn_009a6d20(c); return true;
    case 0x9a6d31: fn_009a6d31(c); return true;
    case 0x9a6d3b: fn_009a6d3b(c); return true;
    case 0x9a6d40: fn_009a6d40(c); return true;
    case 0x9a6d54: fn_009a6d54(c); return true;
    case 0x9a6d5e: fn_009a6d5e(c); return true;
    case 0x9a6d60: fn_009a6d60(c); return true;
    case 0x9a6d71: fn_009a6d71(c); return true;
    case 0x9a6d7b: fn_009a6d7b(c); return true;
    case 0x9a6d80: fn_009a6d80(c); return true;
    case 0x9a6d94: fn_009a6d94(c); return true;
    case 0x9a6d9e: fn_009a6d9e(c); return true;
    case 0x9a6da0: fn_009a6da0(c); return true;
    case 0x9a6db4: fn_009a6db4(c); return true;
    case 0x9a6dbe: fn_009a6dbe(c); return true;
    case 0x9a6dc0: fn_009a6dc0(c); return true;
    case 0x9a6dd4: fn_009a6dd4(c); return true;
    case 0x9a6dde: fn_009a6dde(c); return true;
    case 0x9a6de0: fn_009a6de0(c); return true;
    case 0x9a6df4: fn_009a6df4(c); return true;
    case 0x9a6dfe: fn_009a6dfe(c); return true;
    case 0x9a6e00: fn_009a6e00(c); return true;
    case 0x9a6e14: fn_009a6e14(c); return true;
    case 0x9a6e1e: fn_009a6e1e(c); return true;
    case 0x9a6e20: fn_009a6e20(c); return true;
    case 0x9a6e34: fn_009a6e34(c); return true;
    case 0x9a6e3e: fn_009a6e3e(c); return true;
    case 0x9a6e40: fn_009a6e40(c); return true;
    case 0x9a6e54: fn_009a6e54(c); return true;
    case 0x9a6e5e: fn_009a6e5e(c); return true;
    case 0x9a6e60: fn_009a6e60(c); return true;
    case 0x9a6e74: fn_009a6e74(c); return true;
    case 0x9a6e7e: fn_009a6e7e(c); return true;
    case 0x9a6e80: fn_009a6e80(c); return true;
    case 0x9a6e94: fn_009a6e94(c); return true;
    case 0x9a6e9e: fn_009a6e9e(c); return true;
    case 0x9a6ea0: fn_009a6ea0(c); return true;
    case 0x9a6eb4: fn_009a6eb4(c); return true;
    case 0x9a6ebe: fn_009a6ebe(c); return true;
    case 0x9a6ec0: fn_009a6ec0(c); return true;
    case 0x9a6ed4: fn_009a6ed4(c); return true;
    case 0x9a6ede: fn_009a6ede(c); return true;
    case 0x9a6ee0: fn_009a6ee0(c); return true;
    case 0x9a6ef4: fn_009a6ef4(c); return true;
    case 0x9a6efe: fn_009a6efe(c); return true;
    case 0x9a6f00: fn_009a6f00(c); return true;
    case 0x9a6f14: fn_009a6f14(c); return true;
    case 0x9a6f1e: fn_009a6f1e(c); return true;
    case 0x9a6f20: fn_009a6f20(c); return true;
    case 0x9a6f34: fn_009a6f34(c); return true;
    case 0x9a6f3e: fn_009a6f3e(c); return true;
    case 0x9a6f40: fn_009a6f40(c); return true;
    case 0x9a6f54: fn_009a6f54(c); return true;
    case 0x9a6f5e: fn_009a6f5e(c); return true;
    case 0x9a6f60: fn_009a6f60(c); return true;
    case 0x9a6f74: fn_009a6f74(c); return true;
    case 0x9a6f7e: fn_009a6f7e(c); return true;
    case 0x9a6f80: fn_009a6f80(c); return true;
    case 0x9a6f94: fn_009a6f94(c); return true;
    case 0x9a6f9e: fn_009a6f9e(c); return true;
    case 0x9a6fa0: fn_009a6fa0(c); return true;
    case 0x9a6fb4: fn_009a6fb4(c); return true;
    case 0x9a6fbe: fn_009a6fbe(c); return true;
    case 0x9a6fc0: fn_009a6fc0(c); return true;
    case 0x9a6fd4: fn_009a6fd4(c); return true;
    case 0x9a6fde: fn_009a6fde(c); return true;
    case 0x9a6fe0: fn_009a6fe0(c); return true;
    case 0x9a6ff4: fn_009a6ff4(c); return true;
    case 0x9a6ffe: fn_009a6ffe(c); return true;
    case 0x9a7000: fn_009a7000(c); return true;
    case 0x9a7014: fn_009a7014(c); return true;
    case 0x9a701e: fn_009a701e(c); return true;
    case 0x9a7020: fn_009a7020(c); return true;
    case 0x9a7034: fn_009a7034(c); return true;
    case 0x9a703e: fn_009a703e(c); return true;
    case 0x9a7040: fn_009a7040(c); return true;
    case 0x9a7054: fn_009a7054(c); return true;
    case 0x9a705e: fn_009a705e(c); return true;
    case 0x9a7060: fn_009a7060(c); return true;
    case 0x9a7071: fn_009a7071(c); return true;
    case 0x9a707b: fn_009a707b(c); return true;
    case 0x9a7080: fn_009a7080(c); return true;
    case 0x9a7094: fn_009a7094(c); return true;
    case 0x9a709e: fn_009a709e(c); return true;
    case 0x9a70a0: fn_009a70a0(c); return true;
    case 0x9a70b4: fn_009a70b4(c); return true;
    case 0x9a70be: fn_009a70be(c); return true;
    case 0x9a70c0: fn_009a70c0(c); return true;
    case 0x9a70d4: fn_009a70d4(c); return true;
    case 0x9a70de: fn_009a70de(c); return true;
    case 0x9a70e0: fn_009a70e0(c); return true;
    case 0x9a70f1: fn_009a70f1(c); return true;
    case 0x9a70fb: fn_009a70fb(c); return true;
    case 0x9a7100: fn_009a7100(c); return true;
    case 0x9a7111: fn_009a7111(c); return true;
    case 0x9a711b: fn_009a711b(c); return true;
    case 0x9a7120: fn_009a7120(c); return true;
    case 0x9a7134: fn_009a7134(c); return true;
    case 0x9a713e: fn_009a713e(c); return true;
    case 0x9a7140: fn_009a7140(c); return true;
    case 0x9a7151: fn_009a7151(c); return true;
    case 0x9a715b: fn_009a715b(c); return true;
    case 0x9a7160: fn_009a7160(c); return true;
    case 0x9a7174: fn_009a7174(c); return true;
    case 0x9a717e: fn_009a717e(c); return true;
    case 0x9a7180: fn_009a7180(c); return true;
    case 0x9a7194: fn_009a7194(c); return true;
    case 0x9a719e: fn_009a719e(c); return true;
    case 0x9a71a0: fn_009a71a0(c); return true;
    case 0x9a71b4: fn_009a71b4(c); return true;
    case 0x9a71be: fn_009a71be(c); return true;
    case 0x9a71c0: fn_009a71c0(c); return true;
    case 0x9a71d1: fn_009a71d1(c); return true;
    case 0x9a71db: fn_009a71db(c); return true;
    case 0x9a71e0: fn_009a71e0(c); return true;
    case 0x9a71f4: fn_009a71f4(c); return true;
    case 0x9a71fe: fn_009a71fe(c); return true;
    case 0x9a7200: fn_009a7200(c); return true;
    case 0x9a7214: fn_009a7214(c); return true;
    case 0x9a721e: fn_009a721e(c); return true;
    case 0x9a7220: fn_009a7220(c); return true;
    case 0x9a7234: fn_009a7234(c); return true;
    case 0x9a723e: fn_009a723e(c); return true;
    case 0x9a7240: fn_009a7240(c); return true;
    case 0x9a7254: fn_009a7254(c); return true;
    case 0x9a725e: fn_009a725e(c); return true;
    case 0x9a7260: fn_009a7260(c); return true;
    case 0x9a7274: fn_009a7274(c); return true;
    case 0x9a727e: fn_009a727e(c); return true;
    case 0x9a7280: fn_009a7280(c); return true;
    case 0x9a7294: fn_009a7294(c); return true;
    case 0x9a729e: fn_009a729e(c); return true;
    case 0x9a72a0: fn_009a72a0(c); return true;
    case 0x9a72b4: fn_009a72b4(c); return true;
    case 0x9a72be: fn_009a72be(c); return true;
    case 0x9a72c0: fn_009a72c0(c); return true;
    case 0x9a72d4: fn_009a72d4(c); return true;
    case 0x9a72de: fn_009a72de(c); return true;
    case 0x9a72e0: fn_009a72e0(c); return true;
    case 0x9a72f4: fn_009a72f4(c); return true;
    case 0x9a72fe: fn_009a72fe(c); return true;
    case 0x9a7300: fn_009a7300(c); return true;
    case 0x9a7314: fn_009a7314(c); return true;
    case 0x9a731e: fn_009a731e(c); return true;
    case 0x9a7320: fn_009a7320(c); return true;
    case 0x9a7334: fn_009a7334(c); return true;
    case 0x9a733e: fn_009a733e(c); return true;
    case 0x9a7340: fn_009a7340(c); return true;
    case 0x9a7354: fn_009a7354(c); return true;
    case 0x9a735e: fn_009a735e(c); return true;
    case 0x9a7360: fn_009a7360(c); return true;
    case 0x9a7374: fn_009a7374(c); return true;
    case 0x9a737e: fn_009a737e(c); return true;
    case 0x9a7380: fn_009a7380(c); return true;
    case 0x9a7391: fn_009a7391(c); return true;
    case 0x9a739b: fn_009a739b(c); return true;
    case 0x9a73a0: fn_009a73a0(c); return true;
    case 0x9a73b4: fn_009a73b4(c); return true;
    case 0x9a73be: fn_009a73be(c); return true;
    case 0x9a73c0: fn_009a73c0(c); return true;
    case 0x9a73d1: fn_009a73d1(c); return true;
    case 0x9a73db: fn_009a73db(c); return true;
    case 0x9a73e0: fn_009a73e0(c); return true;
    case 0x9a73f4: fn_009a73f4(c); return true;
    case 0x9a73fe: fn_009a73fe(c); return true;
    case 0x9a7400: fn_009a7400(c); return true;
    case 0x9a7411: fn_009a7411(c); return true;
    case 0x9a741b: fn_009a741b(c); return true;
    case 0x9a7420: fn_009a7420(c); return true;
    case 0x9a7434: fn_009a7434(c); return true;
    case 0x9a743e: fn_009a743e(c); return true;
    case 0x9a7440: fn_009a7440(c); return true;
    case 0x9a7451: fn_009a7451(c); return true;
    case 0x9a745b: fn_009a745b(c); return true;
    case 0x9a7460: fn_009a7460(c); return true;
    case 0x9a7474: fn_009a7474(c); return true;
    case 0x9a747e: fn_009a747e(c); return true;
    case 0x9a7480: fn_009a7480(c); return true;
    case 0x9a7494: fn_009a7494(c); return true;
    case 0x9a749e: fn_009a749e(c); return true;
    case 0x9a74a0: fn_009a74a0(c); return true;
    case 0x9a74b1: fn_009a74b1(c); return true;
    case 0x9a74bb: fn_009a74bb(c); return true;
    case 0x9a74c0: fn_009a74c0(c); return true;
    case 0x9a74d4: fn_009a74d4(c); return true;
    case 0x9a74de: fn_009a74de(c); return true;
    case 0x9a74e0: fn_009a74e0(c); return true;
    case 0x9a74f4: fn_009a74f4(c); return true;
    case 0x9a74fe: fn_009a74fe(c); return true;
    case 0x9a7500: fn_009a7500(c); return true;
    case 0x9a7514: fn_009a7514(c); return true;
    case 0x9a751e: fn_009a751e(c); return true;
    case 0x9a7520: fn_009a7520(c); return true;
    case 0x9a7534: fn_009a7534(c); return true;
    case 0x9a753e: fn_009a753e(c); return true;
    case 0x9a7540: fn_009a7540(c); return true;
    case 0x9a7554: fn_009a7554(c); return true;
    case 0x9a755e: fn_009a755e(c); return true;
    case 0x9a7560: fn_009a7560(c); return true;
    case 0x9a7574: fn_009a7574(c); return true;
    case 0x9a757e: fn_009a757e(c); return true;
    case 0x9a7580: fn_009a7580(c); return true;
    case 0x9a7594: fn_009a7594(c); return true;
    case 0x9a759e: fn_009a759e(c); return true;
    case 0x9a75a0: fn_009a75a0(c); return true;
    case 0x9a75b4: fn_009a75b4(c); return true;
    case 0x9a75be: fn_009a75be(c); return true;
    case 0x9a75c0: fn_009a75c0(c); return true;
    case 0x9a75d4: fn_009a75d4(c); return true;
    case 0x9a75de: fn_009a75de(c); return true;
    case 0x9a75e0: fn_009a75e0(c); return true;
    case 0x9a75f1: fn_009a75f1(c); return true;
    case 0x9a75fb: fn_009a75fb(c); return true;
    case 0x9a7600: fn_009a7600(c); return true;
    case 0x9a7611: fn_009a7611(c); return true;
    case 0x9a761b: fn_009a761b(c); return true;
    case 0x9a7620: fn_009a7620(c); return true;
    case 0x9a7631: fn_009a7631(c); return true;
    case 0x9a763b: fn_009a763b(c); return true;
    case 0x9a7640: fn_009a7640(c); return true;
    case 0x9a7654: fn_009a7654(c); return true;
    case 0x9a765e: fn_009a765e(c); return true;
    case 0x9a7660: fn_009a7660(c); return true;
    case 0x9a7671: fn_009a7671(c); return true;
    case 0x9a767b: fn_009a767b(c); return true;
    case 0x9a7680: fn_009a7680(c); return true;
    case 0x9a7694: fn_009a7694(c); return true;
    case 0x9a769e: fn_009a769e(c); return true;
    case 0x9a76a0: fn_009a76a0(c); return true;
    case 0x9a76b4: fn_009a76b4(c); return true;
    case 0x9a76be: fn_009a76be(c); return true;
    case 0x9a76c0: fn_009a76c0(c); return true;
    case 0x9a76d4: fn_009a76d4(c); return true;
    case 0x9a76de: fn_009a76de(c); return true;
    case 0x9a76e0: fn_009a76e0(c); return true;
    case 0x9a76f4: fn_009a76f4(c); return true;
    case 0x9a76fe: fn_009a76fe(c); return true;
    case 0x9a7700: fn_009a7700(c); return true;
    case 0x9a7714: fn_009a7714(c); return true;
    case 0x9a771e: fn_009a771e(c); return true;
    case 0x9a7720: fn_009a7720(c); return true;
    case 0x9a7734: fn_009a7734(c); return true;
    case 0x9a773e: fn_009a773e(c); return true;
    case 0x9a7740: fn_009a7740(c); return true;
    case 0x9a7754: fn_009a7754(c); return true;
    case 0x9a775e: fn_009a775e(c); return true;
    case 0x9a7760: fn_009a7760(c); return true;
    case 0x9a7771: fn_009a7771(c); return true;
    case 0x9a777b: fn_009a777b(c); return true;
    case 0x9a7780: fn_009a7780(c); return true;
    case 0x9a7794: fn_009a7794(c); return true;
    case 0x9a779e: fn_009a779e(c); return true;
    case 0x9a77a0: fn_009a77a0(c); return true;
    case 0x9a77b4: fn_009a77b4(c); return true;
    case 0x9a77be: fn_009a77be(c); return true;
    case 0x9a77c0: fn_009a77c0(c); return true;
    case 0x9a77d4: fn_009a77d4(c); return true;
    case 0x9a77de: fn_009a77de(c); return true;
    case 0x9a77e0: fn_009a77e0(c); return true;
    case 0x9a77f4: fn_009a77f4(c); return true;
    case 0x9a77fe: fn_009a77fe(c); return true;
    case 0x9a7800: fn_009a7800(c); return true;
    case 0x9a7811: fn_009a7811(c); return true;
    case 0x9a781b: fn_009a781b(c); return true;
    case 0x9a7820: fn_009a7820(c); return true;
    case 0x9a7831: fn_009a7831(c); return true;
    case 0x9a783b: fn_009a783b(c); return true;
    case 0x9a7840: fn_009a7840(c); return true;
    case 0x9a7851: fn_009a7851(c); return true;
    case 0x9a785b: fn_009a785b(c); return true;
    case 0x9a7860: fn_009a7860(c); return true;
    case 0x9a7874: fn_009a7874(c); return true;
    case 0x9a787e: fn_009a787e(c); return true;
    case 0x9a7880: fn_009a7880(c); return true;
    case 0x9a7894: fn_009a7894(c); return true;
    case 0x9a789e: fn_009a789e(c); return true;
    case 0x9a78a0: fn_009a78a0(c); return true;
    case 0x9a78b4: fn_009a78b4(c); return true;
    case 0x9a78be: fn_009a78be(c); return true;
    case 0x9a78c0: fn_009a78c0(c); return true;
    case 0x9a78d4: fn_009a78d4(c); return true;
    case 0x9a78de: fn_009a78de(c); return true;
    case 0x9a78e0: fn_009a78e0(c); return true;
    case 0x9a78f4: fn_009a78f4(c); return true;
    case 0x9a78fe: fn_009a78fe(c); return true;
    case 0x9a7900: fn_009a7900(c); return true;
    case 0x9a7914: fn_009a7914(c); return true;
    case 0x9a791e: fn_009a791e(c); return true;
    case 0x9a7920: fn_009a7920(c); return true;
    case 0x9a7934: fn_009a7934(c); return true;
    case 0x9a793e: fn_009a793e(c); return true;
    case 0x9a7940: fn_009a7940(c); return true;
    case 0x9a7954: fn_009a7954(c); return true;
    case 0x9a795e: fn_009a795e(c); return true;
    case 0x9a7960: fn_009a7960(c); return true;
    case 0x9a7974: fn_009a7974(c); return true;
    case 0x9a797e: fn_009a797e(c); return true;
    case 0x9a7980: fn_009a7980(c); return true;
    case 0x9a7994: fn_009a7994(c); return true;
    case 0x9a799e: fn_009a799e(c); return true;
    case 0x9a79a0: fn_009a79a0(c); return true;
    case 0x9a79b4: fn_009a79b4(c); return true;
    case 0x9a79be: fn_009a79be(c); return true;
    case 0x9a79c0: fn_009a79c0(c); return true;
    case 0x9a79d4: fn_009a79d4(c); return true;
    case 0x9a79de: fn_009a79de(c); return true;
    case 0x9a79e0: fn_009a79e0(c); return true;
    case 0x9a79f4: fn_009a79f4(c); return true;
    case 0x9a79fe: fn_009a79fe(c); return true;
    case 0x9a7a00: fn_009a7a00(c); return true;
    case 0x9a7a14: fn_009a7a14(c); return true;
    case 0x9a7a1e: fn_009a7a1e(c); return true;
    case 0x9a7a20: fn_009a7a20(c); return true;
    case 0x9a7a34: fn_009a7a34(c); return true;
    case 0x9a7a3e: fn_009a7a3e(c); return true;
    case 0x9a7a40: fn_009a7a40(c); return true;
    case 0x9a7a54: fn_009a7a54(c); return true;
    case 0x9a7a5e: fn_009a7a5e(c); return true;
    case 0x9a7a60: fn_009a7a60(c); return true;
    case 0x9a7a74: fn_009a7a74(c); return true;
    case 0x9a7a7e: fn_009a7a7e(c); return true;
    case 0x9a7a80: fn_009a7a80(c); return true;
    case 0x9a7a94: fn_009a7a94(c); return true;
    case 0x9a7a9e: fn_009a7a9e(c); return true;
    case 0x9a7aa0: fn_009a7aa0(c); return true;
    case 0x9a7ab1: fn_009a7ab1(c); return true;
    case 0x9a7abb: fn_009a7abb(c); return true;
    case 0x9a7ac0: fn_009a7ac0(c); return true;
    case 0x9a7ad4: fn_009a7ad4(c); return true;
    case 0x9a7ade: fn_009a7ade(c); return true;
    case 0x9a7ae0: fn_009a7ae0(c); return true;
    case 0x9a7af4: fn_009a7af4(c); return true;
    case 0x9a7afe: fn_009a7afe(c); return true;
    case 0x9a7b00: fn_009a7b00(c); return true;
    case 0x9a7b14: fn_009a7b14(c); return true;
    case 0x9a7b1e: fn_009a7b1e(c); return true;
    case 0x9a7b20: fn_009a7b20(c); return true;
    case 0x9a7b34: fn_009a7b34(c); return true;
    case 0x9a7b3e: fn_009a7b3e(c); return true;
    case 0x9a7b40: fn_009a7b40(c); return true;
    case 0x9a7b54: fn_009a7b54(c); return true;
    case 0x9a7b5e: fn_009a7b5e(c); return true;
    case 0x9a7b60: fn_009a7b60(c); return true;
    case 0x9a7b74: fn_009a7b74(c); return true;
    case 0x9a7b7e: fn_009a7b7e(c); return true;
    case 0x9a7b80: fn_009a7b80(c); return true;
    case 0x9a7b94: fn_009a7b94(c); return true;
    case 0x9a7b9e: fn_009a7b9e(c); return true;
    case 0x9a7ba0: fn_009a7ba0(c); return true;
    case 0x9a7bb4: fn_009a7bb4(c); return true;
    case 0x9a7bbe: fn_009a7bbe(c); return true;
    case 0x9a7bc0: fn_009a7bc0(c); return true;
    case 0x9a7bd4: fn_009a7bd4(c); return true;
    case 0x9a7bde: fn_009a7bde(c); return true;
    case 0x9a7be0: fn_009a7be0(c); return true;
    case 0x9a7bf4: fn_009a7bf4(c); return true;
    case 0x9a7bfe: fn_009a7bfe(c); return true;
    case 0x9a7c00: fn_009a7c00(c); return true;
    case 0x9a7c14: fn_009a7c14(c); return true;
    case 0x9a7c1e: fn_009a7c1e(c); return true;
    case 0x9a7c20: fn_009a7c20(c); return true;
    case 0x9a7c34: fn_009a7c34(c); return true;
    case 0x9a7c3e: fn_009a7c3e(c); return true;
    case 0x9a7c40: fn_009a7c40(c); return true;
    case 0x9a7c54: fn_009a7c54(c); return true;
    case 0x9a7c5e: fn_009a7c5e(c); return true;
    case 0x9a7c60: fn_009a7c60(c); return true;
    case 0x9a7c74: fn_009a7c74(c); return true;
    case 0x9a7c7e: fn_009a7c7e(c); return true;
    case 0x9a7c80: fn_009a7c80(c); return true;
    case 0x9a7c94: fn_009a7c94(c); return true;
    case 0x9a7c9e: fn_009a7c9e(c); return true;
    case 0x9a7ca0: fn_009a7ca0(c); return true;
    case 0x9a7cb4: fn_009a7cb4(c); return true;
    case 0x9a7cbe: fn_009a7cbe(c); return true;
    case 0x9a7cc0: fn_009a7cc0(c); return true;
    case 0x9a7cd4: fn_009a7cd4(c); return true;
    case 0x9a7cde: fn_009a7cde(c); return true;
    case 0x9a7ce0: fn_009a7ce0(c); return true;
    case 0x9a7cf4: fn_009a7cf4(c); return true;
    case 0x9a7cfe: fn_009a7cfe(c); return true;
    case 0x9a7d00: fn_009a7d00(c); return true;
    case 0x9a7d14: fn_009a7d14(c); return true;
    case 0x9a7d1e: fn_009a7d1e(c); return true;
    case 0x9a7d20: fn_009a7d20(c); return true;
    case 0x9a7d34: fn_009a7d34(c); return true;
    case 0x9a7d3e: fn_009a7d3e(c); return true;
    case 0x9a7d40: fn_009a7d40(c); return true;
    case 0x9a7d54: fn_009a7d54(c); return true;
    case 0x9a7d5e: fn_009a7d5e(c); return true;
    case 0x9a7d60: fn_009a7d60(c); return true;
    case 0x9a7d74: fn_009a7d74(c); return true;
    case 0x9a7d7e: fn_009a7d7e(c); return true;
    case 0x9a7d80: fn_009a7d80(c); return true;
    case 0x9a7d94: fn_009a7d94(c); return true;
    case 0x9a7d9e: fn_009a7d9e(c); return true;
    case 0x9a7da0: fn_009a7da0(c); return true;
    case 0x9a7db4: fn_009a7db4(c); return true;
    case 0x9a7dbe: fn_009a7dbe(c); return true;
    case 0x9a7dc0: fn_009a7dc0(c); return true;
    case 0x9a7dd1: fn_009a7dd1(c); return true;
    case 0x9a7ddb: fn_009a7ddb(c); return true;
    case 0x9a7de0: fn_009a7de0(c); return true;
    case 0x9a7df4: fn_009a7df4(c); return true;
    case 0x9a7dfe: fn_009a7dfe(c); return true;
    case 0x9a7e00: fn_009a7e00(c); return true;
    case 0x9a7e14: fn_009a7e14(c); return true;
    case 0x9a7e1e: fn_009a7e1e(c); return true;
    case 0x9a7e20: fn_009a7e20(c); return true;
    case 0x9a7e34: fn_009a7e34(c); return true;
    case 0x9a7e3e: fn_009a7e3e(c); return true;
    case 0x9a7e40: fn_009a7e40(c); return true;
    case 0x9a7e51: fn_009a7e51(c); return true;
    case 0x9a7e5b: fn_009a7e5b(c); return true;
    case 0x9a7e60: fn_009a7e60(c); return true;
    case 0x9a7e71: fn_009a7e71(c); return true;
    case 0x9a7e7b: fn_009a7e7b(c); return true;
    case 0x9a7e80: fn_009a7e80(c); return true;
    case 0x9a7e94: fn_009a7e94(c); return true;
    case 0x9a7e9e: fn_009a7e9e(c); return true;
    case 0x9a7ea0: fn_009a7ea0(c); return true;
    case 0x9a7eb4: fn_009a7eb4(c); return true;
    case 0x9a7ebe: fn_009a7ebe(c); return true;
    case 0x9a7ec0: fn_009a7ec0(c); return true;
    case 0x9a7ed1: fn_009a7ed1(c); return true;
    case 0x9a7edb: fn_009a7edb(c); return true;
    case 0x9a7ee0: fn_009a7ee0(c); return true;
    case 0x9a7ef1: fn_009a7ef1(c); return true;
    case 0x9a7efb: fn_009a7efb(c); return true;
    case 0x9a7f00: fn_009a7f00(c); return true;
    case 0x9a7f11: fn_009a7f11(c); return true;
    case 0x9a7f1b: fn_009a7f1b(c); return true;
    case 0x9a7f20: fn_009a7f20(c); return true;
    case 0x9a7f34: fn_009a7f34(c); return true;
    case 0x9a7f3e: fn_009a7f3e(c); return true;
    case 0x9a7f40: fn_009a7f40(c); return true;
    case 0x9a7f54: fn_009a7f54(c); return true;
    case 0x9a7f5e: fn_009a7f5e(c); return true;
    case 0x9a7f60: fn_009a7f60(c); return true;
    case 0x9a7f74: fn_009a7f74(c); return true;
    case 0x9a7f7e: fn_009a7f7e(c); return true;
    case 0x9a7f80: fn_009a7f80(c); return true;
    case 0x9a7f94: fn_009a7f94(c); return true;
    case 0x9a7f9e: fn_009a7f9e(c); return true;
    case 0x9a7fa0: fn_009a7fa0(c); return true;
    case 0x9a7fb4: fn_009a7fb4(c); return true;
    case 0x9a7fbe: fn_009a7fbe(c); return true;
    case 0x9a7fc0: fn_009a7fc0(c); return true;
    case 0x9a7fd1: fn_009a7fd1(c); return true;
    case 0x9a7fdb: fn_009a7fdb(c); return true;
    case 0x9a7fe0: fn_009a7fe0(c); return true;
    case 0x9a7ff4: fn_009a7ff4(c); return true;
    case 0x9a7ffe: fn_009a7ffe(c); return true;
    case 0x9a8000: fn_009a8000(c); return true;
    case 0x9a8014: fn_009a8014(c); return true;
    case 0x9a801e: fn_009a801e(c); return true;
    case 0x9a8020: fn_009a8020(c); return true;
    case 0x9a8034: fn_009a8034(c); return true;
    case 0x9a803e: fn_009a803e(c); return true;
    case 0x9a8040: fn_009a8040(c); return true;
    case 0x9a8054: fn_009a8054(c); return true;
    case 0x9a805e: fn_009a805e(c); return true;
    case 0x9a8060: fn_009a8060(c); return true;
    case 0x9a8074: fn_009a8074(c); return true;
    case 0x9a807e: fn_009a807e(c); return true;
    case 0x9a8080: fn_009a8080(c); return true;
    case 0x9a8094: fn_009a8094(c); return true;
    case 0x9a809e: fn_009a809e(c); return true;
    case 0x9a80a0: fn_009a80a0(c); return true;
    case 0x9a80b4: fn_009a80b4(c); return true;
    case 0x9a80be: fn_009a80be(c); return true;
    case 0x9a80c0: fn_009a80c0(c); return true;
    case 0x9a80d4: fn_009a80d4(c); return true;
    case 0x9a80de: fn_009a80de(c); return true;
    case 0x9a80e0: fn_009a80e0(c); return true;
    case 0x9a80f1: fn_009a80f1(c); return true;
    case 0x9a80fb: fn_009a80fb(c); return true;
    case 0x9a8100: fn_009a8100(c); return true;
    case 0x9a8114: fn_009a8114(c); return true;
    case 0x9a811e: fn_009a811e(c); return true;
    case 0x9a8120: fn_009a8120(c); return true;
    case 0x9a8134: fn_009a8134(c); return true;
    case 0x9a813e: fn_009a813e(c); return true;
    case 0x9a8140: fn_009a8140(c); return true;
    case 0x9a8151: fn_009a8151(c); return true;
    case 0x9a815b: fn_009a815b(c); return true;
    case 0x9a8160: fn_009a8160(c); return true;
    case 0x9a8174: fn_009a8174(c); return true;
    case 0x9a817e: fn_009a817e(c); return true;
    case 0x9a8180: fn_009a8180(c); return true;
    case 0x9a8194: fn_009a8194(c); return true;
    case 0x9a819e: fn_009a819e(c); return true;
    case 0x9a81a0: fn_009a81a0(c); return true;
    case 0x9a81b1: fn_009a81b1(c); return true;
    case 0x9a81bb: fn_009a81bb(c); return true;
    case 0x9a81c0: fn_009a81c0(c); return true;
    case 0x9a81d1: fn_009a81d1(c); return true;
    case 0x9a81db: fn_009a81db(c); return true;
    case 0x9a81e0: fn_009a81e0(c); return true;
    case 0x9a81f4: fn_009a81f4(c); return true;
    case 0x9a81fe: fn_009a81fe(c); return true;
    case 0x9a8200: fn_009a8200(c); return true;
    case 0x9a8205: fn_009a8205(c); return true;
    case 0x9a8210: fn_009a8210(c); return true;
    case 0x9a8215: fn_009a8215(c); return true;
    case 0x9a8220: fn_009a8220(c); return true;
    case 0x9a8225: fn_009a8225(c); return true;
    case 0x9a8230: fn_009a8230(c); return true;
    case 0x9a8235: fn_009a8235(c); return true;
    case 0x9a8240: fn_009a8240(c); return true;
    case 0x9a8245: fn_009a8245(c); return true;
    case 0x9a8250: fn_009a8250(c); return true;
    case 0x9a8255: fn_009a8255(c); return true;
    case 0x9a8260: fn_009a8260(c); return true;
    case 0x9a8265: fn_009a8265(c); return true;
    case 0x9a8270: fn_009a8270(c); return true;
    case 0x9a8275: fn_009a8275(c); return true;
    case 0x9a8280: fn_009a8280(c); return true;
    case 0x9a8285: fn_009a8285(c); return true;
    case 0x9a8290: fn_009a8290(c); return true;
    case 0x9a8295: fn_009a8295(c); return true;
    case 0x9a82a0: fn_009a82a0(c); return true;
    case 0x9a82a5: fn_009a82a5(c); return true;
    case 0x9a82b0: fn_009a82b0(c); return true;
    case 0x9a82b5: fn_009a82b5(c); return true;
    case 0x9a82c0: fn_009a82c0(c); return true;
    case 0x9a82c5: fn_009a82c5(c); return true;
    case 0x9a82d0: fn_009a82d0(c); return true;
    case 0x9a82d5: fn_009a82d5(c); return true;
    case 0x9a82e0: fn_009a82e0(c); return true;
    case 0x9a82e5: fn_009a82e5(c); return true;
    case 0x9a82f0: fn_009a82f0(c); return true;
    case 0x9a82f5: fn_009a82f5(c); return true;
    case 0x9a8300: fn_009a8300(c); return true;
    case 0x9a8305: fn_009a8305(c); return true;
    case 0x9a8310: fn_009a8310(c); return true;
    case 0x9a8315: fn_009a8315(c); return true;
    case 0x9a8320: fn_009a8320(c); return true;
    case 0x9a8325: fn_009a8325(c); return true;
    case 0x9a8330: fn_009a8330(c); return true;
    case 0x9a8335: fn_009a8335(c); return true;
    case 0x9a8340: fn_009a8340(c); return true;
    case 0x9a8345: fn_009a8345(c); return true;
    case 0x9a8350: fn_009a8350(c); return true;
    case 0x9a8360: fn_009a8360(c); return true;
    case 0x9a8374: fn_009a8374(c); return true;
    case 0x9a837e: fn_009a837e(c); return true;
    case 0x9a8380: fn_009a8380(c); return true;
    case 0x9a8394: fn_009a8394(c); return true;
    case 0x9a839e: fn_009a839e(c); return true;
    case 0x9a83a0: fn_009a83a0(c); return true;
    case 0x9a83b4: fn_009a83b4(c); return true;
    case 0x9a83be: fn_009a83be(c); return true;
    case 0x9a83c0: fn_009a83c0(c); return true;
    case 0x9a83d4: fn_009a83d4(c); return true;
    case 0x9a83de: fn_009a83de(c); return true;
    case 0x9a83e0: fn_009a83e0(c); return true;
    case 0x9a83f4: fn_009a83f4(c); return true;
    case 0x9a83fe: fn_009a83fe(c); return true;
    case 0x9a8400: fn_009a8400(c); return true;
    case 0x9a8414: fn_009a8414(c); return true;
    case 0x9a841e: fn_009a841e(c); return true;
    case 0x9a8420: fn_009a8420(c); return true;
    case 0x9a8434: fn_009a8434(c); return true;
    case 0x9a843e: fn_009a843e(c); return true;
    case 0x9a8440: fn_009a8440(c); return true;
    case 0x9a8454: fn_009a8454(c); return true;
    case 0x9a845e: fn_009a845e(c); return true;
    case 0x9a8460: fn_009a8460(c); return true;
    case 0x9a8474: fn_009a8474(c); return true;
    case 0x9a847e: fn_009a847e(c); return true;
    case 0x9a8480: fn_009a8480(c); return true;
    case 0x9a8491: fn_009a8491(c); return true;
    case 0x9a849b: fn_009a849b(c); return true;
    case 0x9a84a0: fn_009a84a0(c); return true;
    case 0x9a84b4: fn_009a84b4(c); return true;
    case 0x9a84be: fn_009a84be(c); return true;
    case 0x9a84c0: fn_009a84c0(c); return true;
    case 0x9a84d1: fn_009a84d1(c); return true;
    case 0x9a84db: fn_009a84db(c); return true;
    case 0x9a84e0: fn_009a84e0(c); return true;
    case 0x9a84f4: fn_009a84f4(c); return true;
    case 0x9a84fe: fn_009a84fe(c); return true;
    case 0x9a8500: fn_009a8500(c); return true;
    case 0x9a8514: fn_009a8514(c); return true;
    case 0x9a851e: fn_009a851e(c); return true;
    case 0x9a8520: fn_009a8520(c); return true;
    case 0x9a8534: fn_009a8534(c); return true;
    case 0x9a853e: fn_009a853e(c); return true;
    case 0x9a8540: fn_009a8540(c); return true;
    case 0x9a8551: fn_009a8551(c); return true;
    case 0x9a855b: fn_009a855b(c); return true;
    case 0x9a8560: fn_009a8560(c); return true;
    case 0x9a8574: fn_009a8574(c); return true;
    case 0x9a857e: fn_009a857e(c); return true;
    case 0x9a8580: fn_009a8580(c); return true;
    case 0x9a8594: fn_009a8594(c); return true;
    case 0x9a859e: fn_009a859e(c); return true;
    case 0x9a85a0: fn_009a85a0(c); return true;
    case 0x9a85b4: fn_009a85b4(c); return true;
    case 0x9a85be: fn_009a85be(c); return true;
    case 0x9a85c0: fn_009a85c0(c); return true;
    case 0x9a85d4: fn_009a85d4(c); return true;
    case 0x9a85de: fn_009a85de(c); return true;
    case 0x9a85e0: fn_009a85e0(c); return true;
    case 0x9a85f4: fn_009a85f4(c); return true;
    case 0x9a85fe: fn_009a85fe(c); return true;
    case 0x9a8600: fn_009a8600(c); return true;
    case 0x9a8614: fn_009a8614(c); return true;
    case 0x9a861e: fn_009a861e(c); return true;
    case 0x9a8620: fn_009a8620(c); return true;
    case 0x9a8634: fn_009a8634(c); return true;
    case 0x9a863e: fn_009a863e(c); return true;
    case 0x9a8640: fn_009a8640(c); return true;
    case 0x9a8654: fn_009a8654(c); return true;
    case 0x9a865e: fn_009a865e(c); return true;
    case 0x9a8660: fn_009a8660(c); return true;
    case 0x9a8674: fn_009a8674(c); return true;
    case 0x9a867e: fn_009a867e(c); return true;
    case 0x9a8680: fn_009a8680(c); return true;
    case 0x9a8694: fn_009a8694(c); return true;
    case 0x9a869e: fn_009a869e(c); return true;
    case 0x9a86a0: fn_009a86a0(c); return true;
    case 0x9a86b4: fn_009a86b4(c); return true;
    case 0x9a86be: fn_009a86be(c); return true;
    case 0x9a86c0: fn_009a86c0(c); return true;
    case 0x9a86d4: fn_009a86d4(c); return true;
    case 0x9a86de: fn_009a86de(c); return true;
    case 0x9a86e0: fn_009a86e0(c); return true;
    case 0x9a86f4: fn_009a86f4(c); return true;
    case 0x9a86fe: fn_009a86fe(c); return true;
    case 0x9a8700: fn_009a8700(c); return true;
    case 0x9a8714: fn_009a8714(c); return true;
    case 0x9a871e: fn_009a871e(c); return true;
    case 0x9a8720: fn_009a8720(c); return true;
    case 0x9a8731: fn_009a8731(c); return true;
    case 0x9a873b: fn_009a873b(c); return true;
    case 0x9a8740: fn_009a8740(c); return true;
    case 0x9a8754: fn_009a8754(c); return true;
    case 0x9a875e: fn_009a875e(c); return true;
    case 0x9a8760: fn_009a8760(c); return true;
    case 0x9a8774: fn_009a8774(c); return true;
    case 0x9a877e: fn_009a877e(c); return true;
    case 0x9a8780: fn_009a8780(c); return true;
    case 0x9a8794: fn_009a8794(c); return true;
    case 0x9a879e: fn_009a879e(c); return true;
    case 0x9a87a0: fn_009a87a0(c); return true;
    case 0x9a87b4: fn_009a87b4(c); return true;
    case 0x9a87be: fn_009a87be(c); return true;
    case 0x9a87c0: fn_009a87c0(c); return true;
    case 0x9a87d4: fn_009a87d4(c); return true;
    case 0x9a87de: fn_009a87de(c); return true;
    case 0x9a87e0: fn_009a87e0(c); return true;
    case 0x9a87f4: fn_009a87f4(c); return true;
    case 0x9a87fe: fn_009a87fe(c); return true;
    case 0x9a8800: fn_009a8800(c); return true;
    case 0x9a8814: fn_009a8814(c); return true;
    case 0x9a881e: fn_009a881e(c); return true;
    case 0x9a8820: fn_009a8820(c); return true;
    case 0x9a8834: fn_009a8834(c); return true;
    case 0x9a883e: fn_009a883e(c); return true;
    case 0x9a8840: fn_009a8840(c); return true;
    case 0x9a8854: fn_009a8854(c); return true;
    case 0x9a885e: fn_009a885e(c); return true;
    case 0x9a8860: fn_009a8860(c); return true;
    case 0x9a8874: fn_009a8874(c); return true;
    case 0x9a887e: fn_009a887e(c); return true;
    case 0x9a8880: fn_009a8880(c); return true;
    case 0x9a8894: fn_009a8894(c); return true;
    case 0x9a889e: fn_009a889e(c); return true;
    case 0x9a88a0: fn_009a88a0(c); return true;
    case 0x9a88b1: fn_009a88b1(c); return true;
    case 0x9a88bb: fn_009a88bb(c); return true;
    case 0x9a88c0: fn_009a88c0(c); return true;
    case 0x9a88d4: fn_009a88d4(c); return true;
    case 0x9a88de: fn_009a88de(c); return true;
    case 0x9a88e0: fn_009a88e0(c); return true;
    case 0x9a88f1: fn_009a88f1(c); return true;
    case 0x9a88fb: fn_009a88fb(c); return true;
    case 0x9a8900: fn_009a8900(c); return true;
    case 0x9a8914: fn_009a8914(c); return true;
    case 0x9a891e: fn_009a891e(c); return true;
    case 0x9a8920: fn_009a8920(c); return true;
    case 0x9a8934: fn_009a8934(c); return true;
    case 0x9a893e: fn_009a893e(c); return true;
    case 0x9a8940: fn_009a8940(c); return true;
    case 0x9a8954: fn_009a8954(c); return true;
    case 0x9a895e: fn_009a895e(c); return true;
    case 0x9a8960: fn_009a8960(c); return true;
    case 0x9a8974: fn_009a8974(c); return true;
    case 0x9a897e: fn_009a897e(c); return true;
    case 0x9a8980: fn_009a8980(c); return true;
    case 0x9a8991: fn_009a8991(c); return true;
    case 0x9a899b: fn_009a899b(c); return true;
    case 0x9a89a0: fn_009a89a0(c); return true;
    case 0x9a89b4: fn_009a89b4(c); return true;
    case 0x9a89be: fn_009a89be(c); return true;
    case 0x9a89c0: fn_009a89c0(c); return true;
    case 0x9a89d4: fn_009a89d4(c); return true;
    case 0x9a89de: fn_009a89de(c); return true;
    case 0x9a89e0: fn_009a89e0(c); return true;
    case 0x9a89f4: fn_009a89f4(c); return true;
    case 0x9a89fe: fn_009a89fe(c); return true;
    case 0x9a8a00: fn_009a8a00(c); return true;
    case 0x9a8a11: fn_009a8a11(c); return true;
    case 0x9a8a1b: fn_009a8a1b(c); return true;
    case 0x9a8a20: fn_009a8a20(c); return true;
    case 0x9a8a34: fn_009a8a34(c); return true;
    case 0x9a8a3e: fn_009a8a3e(c); return true;
    case 0x9a8a40: fn_009a8a40(c); return true;
    case 0x9a8a51: fn_009a8a51(c); return true;
    case 0x9a8a5b: fn_009a8a5b(c); return true;
    case 0x9a8a60: fn_009a8a60(c); return true;
    case 0x9a8a71: fn_009a8a71(c); return true;
    case 0x9a8a7b: fn_009a8a7b(c); return true;
    case 0x9a8a80: fn_009a8a80(c); return true;
    case 0x9a8a91: fn_009a8a91(c); return true;
    case 0x9a8a9b: fn_009a8a9b(c); return true;
    case 0x9a8aa0: fn_009a8aa0(c); return true;
    case 0x9a8ab1: fn_009a8ab1(c); return true;
    case 0x9a8abb: fn_009a8abb(c); return true;
    case 0x9a8ac0: fn_009a8ac0(c); return true;
    case 0x9a8ad1: fn_009a8ad1(c); return true;
    case 0x9a8adb: fn_009a8adb(c); return true;
    case 0x9a8ae0: fn_009a8ae0(c); return true;
    case 0x9a8af1: fn_009a8af1(c); return true;
    case 0x9a8afb: fn_009a8afb(c); return true;
    case 0x9a8b00: fn_009a8b00(c); return true;
    case 0x9a8b11: fn_009a8b11(c); return true;
    case 0x9a8b1b: fn_009a8b1b(c); return true;
    case 0x9a8b20: fn_009a8b20(c); return true;
    case 0x9a8b34: fn_009a8b34(c); return true;
    case 0x9a8b3e: fn_009a8b3e(c); return true;
    case 0x9a8b40: fn_009a8b40(c); return true;
    case 0x9a8b54: fn_009a8b54(c); return true;
    case 0x9a8b5e: fn_009a8b5e(c); return true;
    case 0x9a8b60: fn_009a8b60(c); return true;
    case 0x9a8b74: fn_009a8b74(c); return true;
    case 0x9a8b7e: fn_009a8b7e(c); return true;
    case 0x9a8b80: fn_009a8b80(c); return true;
    case 0x9a8b94: fn_009a8b94(c); return true;
    case 0x9a8b9e: fn_009a8b9e(c); return true;
    case 0x9a8ba0: fn_009a8ba0(c); return true;
    case 0x9a8bb4: fn_009a8bb4(c); return true;
    case 0x9a8bbe: fn_009a8bbe(c); return true;
    case 0x9a8bc0: fn_009a8bc0(c); return true;
    case 0x9a8bd4: fn_009a8bd4(c); return true;
    case 0x9a8bde: fn_009a8bde(c); return true;
    case 0x9a8be0: fn_009a8be0(c); return true;
    case 0x9a8bf4: fn_009a8bf4(c); return true;
    case 0x9a8bfe: fn_009a8bfe(c); return true;
    case 0x9a8c00: fn_009a8c00(c); return true;
    case 0x9a8c14: fn_009a8c14(c); return true;
    case 0x9a8c1e: fn_009a8c1e(c); return true;
    case 0x9a8c20: fn_009a8c20(c); return true;
    case 0x9a8c34: fn_009a8c34(c); return true;
    case 0x9a8c3e: fn_009a8c3e(c); return true;
    case 0x9a8c40: fn_009a8c40(c); return true;
    case 0x9a8c54: fn_009a8c54(c); return true;
    case 0x9a8c5e: fn_009a8c5e(c); return true;
    case 0x9a8c60: fn_009a8c60(c); return true;
    case 0x9a8c74: fn_009a8c74(c); return true;
    case 0x9a8c7e: fn_009a8c7e(c); return true;
    case 0x9a8c80: fn_009a8c80(c); return true;
    case 0x9a8c94: fn_009a8c94(c); return true;
    case 0x9a8c9e: fn_009a8c9e(c); return true;
    case 0x9a8ca0: fn_009a8ca0(c); return true;
    case 0x9a8cb4: fn_009a8cb4(c); return true;
    case 0x9a8cbe: fn_009a8cbe(c); return true;
    case 0x9a8cc0: fn_009a8cc0(c); return true;
    case 0x9a8cd4: fn_009a8cd4(c); return true;
    case 0x9a8cde: fn_009a8cde(c); return true;
    case 0x9a8ce0: fn_009a8ce0(c); return true;
    case 0x9a8cf4: fn_009a8cf4(c); return true;
    case 0x9a8cfe: fn_009a8cfe(c); return true;
    case 0x9a8d00: fn_009a8d00(c); return true;
    case 0x9a8d14: fn_009a8d14(c); return true;
    case 0x9a8d1e: fn_009a8d1e(c); return true;
    case 0x9a8d20: fn_009a8d20(c); return true;
    case 0x9a8d34: fn_009a8d34(c); return true;
    case 0x9a8d3e: fn_009a8d3e(c); return true;
    case 0x9a8d40: fn_009a8d40(c); return true;
    case 0x9a8d54: fn_009a8d54(c); return true;
    case 0x9a8d5e: fn_009a8d5e(c); return true;
    case 0x9a8d60: fn_009a8d60(c); return true;
    case 0x9a8d71: fn_009a8d71(c); return true;
    case 0x9a8d7b: fn_009a8d7b(c); return true;
    case 0x9a8d80: fn_009a8d80(c); return true;
    case 0x9a8d94: fn_009a8d94(c); return true;
    case 0x9a8d9e: fn_009a8d9e(c); return true;
    case 0x9a8da0: fn_009a8da0(c); return true;
    case 0x9a8db1: fn_009a8db1(c); return true;
    case 0x9a8dbb: fn_009a8dbb(c); return true;
    case 0x9a8dc0: fn_009a8dc0(c); return true;
    case 0x9a8dd4: fn_009a8dd4(c); return true;
    case 0x9a8dde: fn_009a8dde(c); return true;
    case 0x9a8de0: fn_009a8de0(c); return true;
    case 0x9a8df4: fn_009a8df4(c); return true;
    case 0x9a8dfe: fn_009a8dfe(c); return true;
    case 0x9a8e00: fn_009a8e00(c); return true;
    case 0x9a8e14: fn_009a8e14(c); return true;
    case 0x9a8e1e: fn_009a8e1e(c); return true;
    case 0x9a8e20: fn_009a8e20(c); return true;
    case 0x9a8e34: fn_009a8e34(c); return true;
    case 0x9a8e3e: fn_009a8e3e(c); return true;
    case 0x9a8e40: fn_009a8e40(c); return true;
    case 0x9a8e54: fn_009a8e54(c); return true;
    case 0x9a8e5e: fn_009a8e5e(c); return true;
    case 0x9a8e60: fn_009a8e60(c); return true;
    case 0x9a8e74: fn_009a8e74(c); return true;
    case 0x9a8e7e: fn_009a8e7e(c); return true;
    case 0x9a8e80: fn_009a8e80(c); return true;
    case 0x9a8e94: fn_009a8e94(c); return true;
    case 0x9a8e9e: fn_009a8e9e(c); return true;
    case 0x9a8ea0: fn_009a8ea0(c); return true;
    case 0x9a8eb4: fn_009a8eb4(c); return true;
    case 0x9a8ebe: fn_009a8ebe(c); return true;
    case 0x9a8ec0: fn_009a8ec0(c); return true;
    case 0x9a8ed4: fn_009a8ed4(c); return true;
    case 0x9a8ede: fn_009a8ede(c); return true;
    case 0x9a8ee0: fn_009a8ee0(c); return true;
    case 0x9a8ef4: fn_009a8ef4(c); return true;
    case 0x9a8efe: fn_009a8efe(c); return true;
    case 0x9a8f00: fn_009a8f00(c); return true;
    case 0x9a8f14: fn_009a8f14(c); return true;
    case 0x9a8f1e: fn_009a8f1e(c); return true;
    case 0x9a8f20: fn_009a8f20(c); return true;
    case 0x9a8f31: fn_009a8f31(c); return true;
    case 0x9a8f3b: fn_009a8f3b(c); return true;
    case 0x9a8f40: fn_009a8f40(c); return true;
    case 0x9a8f54: fn_009a8f54(c); return true;
    case 0x9a8f5e: fn_009a8f5e(c); return true;
    case 0x9a8f60: fn_009a8f60(c); return true;
    case 0x9a8f74: fn_009a8f74(c); return true;
    case 0x9a8f7e: fn_009a8f7e(c); return true;
    case 0x9a8f80: fn_009a8f80(c); return true;
    case 0x9a8f94: fn_009a8f94(c); return true;
    case 0x9a8f9e: fn_009a8f9e(c); return true;
    case 0x9a8fa0: fn_009a8fa0(c); return true;
    case 0x9a8fb4: fn_009a8fb4(c); return true;
    case 0x9a8fbe: fn_009a8fbe(c); return true;
    case 0x9a8fc0: fn_009a8fc0(c); return true;
    case 0x9a8fd1: fn_009a8fd1(c); return true;
    case 0x9a8fdb: fn_009a8fdb(c); return true;
    case 0x9a8fe0: fn_009a8fe0(c); return true;
    case 0x9a8ff4: fn_009a8ff4(c); return true;
    case 0x9a8ffe: fn_009a8ffe(c); return true;
    case 0x9a9000: fn_009a9000(c); return true;
    case 0x9a9014: fn_009a9014(c); return true;
    case 0x9a901e: fn_009a901e(c); return true;
    case 0x9a9020: fn_009a9020(c); return true;
    case 0x9a9034: fn_009a9034(c); return true;
    case 0x9a903e: fn_009a903e(c); return true;
    case 0x9a9040: fn_009a9040(c); return true;
    case 0x9a9054: fn_009a9054(c); return true;
    case 0x9a905e: fn_009a905e(c); return true;
    case 0x9a9060: fn_009a9060(c); return true;
    case 0x9a9074: fn_009a9074(c); return true;
    case 0x9a907e: fn_009a907e(c); return true;
    case 0x9a9080: fn_009a9080(c); return true;
    case 0x9a9094: fn_009a9094(c); return true;
    case 0x9a909e: fn_009a909e(c); return true;
    case 0x9a90a0: fn_009a90a0(c); return true;
    case 0x9a90b4: fn_009a90b4(c); return true;
    case 0x9a90be: fn_009a90be(c); return true;
    case 0x9a90c0: fn_009a90c0(c); return true;
    case 0x9a90d4: fn_009a90d4(c); return true;
    case 0x9a90de: fn_009a90de(c); return true;
    case 0x9a90e0: fn_009a90e0(c); return true;
    case 0x9a90f4: fn_009a90f4(c); return true;
    case 0x9a90fe: fn_009a90fe(c); return true;
    case 0x9a9100: fn_009a9100(c); return true;
    case 0x9a9114: fn_009a9114(c); return true;
    case 0x9a911e: fn_009a911e(c); return true;
    case 0x9a9120: fn_009a9120(c); return true;
    case 0x9a9134: fn_009a9134(c); return true;
    case 0x9a913e: fn_009a913e(c); return true;
    case 0x9a9140: fn_009a9140(c); return true;
    case 0x9a9154: fn_009a9154(c); return true;
    case 0x9a915e: fn_009a915e(c); return true;
    case 0x9a9160: fn_009a9160(c); return true;
    case 0x9a9174: fn_009a9174(c); return true;
    case 0x9a917e: fn_009a917e(c); return true;
    case 0x9a9180: fn_009a9180(c); return true;
    case 0x9a9194: fn_009a9194(c); return true;
    case 0x9a919e: fn_009a919e(c); return true;
    case 0x9a91a0: fn_009a91a0(c); return true;
    case 0x9a91b4: fn_009a91b4(c); return true;
    case 0x9a91be: fn_009a91be(c); return true;
    case 0x9a91c0: fn_009a91c0(c); return true;
    case 0x9a91d4: fn_009a91d4(c); return true;
    case 0x9a91de: fn_009a91de(c); return true;
    case 0x9a91e0: fn_009a91e0(c); return true;
    case 0x9a91f4: fn_009a91f4(c); return true;
    case 0x9a91fe: fn_009a91fe(c); return true;
    case 0x9a9200: fn_009a9200(c); return true;
    case 0x9a9214: fn_009a9214(c); return true;
    case 0x9a921e: fn_009a921e(c); return true;
    case 0x9a9220: fn_009a9220(c); return true;
    case 0x9a9234: fn_009a9234(c); return true;
    case 0x9a923e: fn_009a923e(c); return true;
    case 0x9a9240: fn_009a9240(c); return true;
    case 0x9a9254: fn_009a9254(c); return true;
    case 0x9a925e: fn_009a925e(c); return true;
    default: return false;
    }
}
