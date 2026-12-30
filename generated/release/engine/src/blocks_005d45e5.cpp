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
__attribute__((noinline)) void fn_009d45e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c17cu, (uint32_t)(c->r[0]));  /* 009d45e5 MOV dword ptr [0xb4c17c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d45ea RET */
}
__attribute__((noinline)) void fn_009d45f0(X86 *RECOMP_CTX c) {
    {   /* 009d45f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d45f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d45f0u; recomp_jump(c, 0x9d45f5u); return;
}
__attribute__((noinline)) void fn_009d45f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1d4u, (uint32_t)(c->r[0]));  /* 009d45f5 MOV dword ptr [0xb4c1d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d45fa RET */
}
__attribute__((noinline)) void fn_009d4600(X86 *RECOMP_CTX c) {
    {   /* 009d4600 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4605u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4600u; recomp_jump(c, 0x9d4605u); return;
}
__attribute__((noinline)) void fn_009d4605(X86 *RECOMP_CTX c) {
    wr32(0xb4c188u, (uint32_t)(c->r[0]));  /* 009d4605 MOV dword ptr [0xb4c188],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d460a RET */
}
__attribute__((noinline)) void fn_009d4610(X86 *RECOMP_CTX c) {
    {   /* 009d4610 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4615u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d4610u; recomp_jump(c, 0x9d4615u); return;
}
__attribute__((noinline)) void fn_009d4615(X86 *RECOMP_CTX c) {
    wr32(0xb4c190u, (uint32_t)(c->r[0]));  /* 009d4615 MOV dword ptr [0xb4c190],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d461a RET */
}
__attribute__((noinline)) void fn_009d4620(X86 *RECOMP_CTX c) {
    {   /* 009d4620 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4625u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4620u; recomp_jump(c, 0x9d4625u); return;
}
__attribute__((noinline)) void fn_009d4625(X86 *RECOMP_CTX c) {
    wr32(0xb4c1d8u, (uint32_t)(c->r[0]));  /* 009d4625 MOV dword ptr [0xb4c1d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d462a RET */
}
__attribute__((noinline)) void fn_009d4630(X86 *RECOMP_CTX c) {
    {   /* 009d4630 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4635u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d4630u; recomp_jump(c, 0x9d4635u); return;
}
__attribute__((noinline)) void fn_009d4635(X86 *RECOMP_CTX c) {
    wr32(0xb4c1b8u, (uint32_t)(c->r[0]));  /* 009d4635 MOV dword ptr [0xb4c1b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d463a RET */
}
__attribute__((noinline)) void fn_009d4640(X86 *RECOMP_CTX c) {
    {   /* 009d4640 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4645u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4640u; recomp_jump(c, 0x9d4645u); return;
}
__attribute__((noinline)) void fn_009d4645(X86 *RECOMP_CTX c) {
    wr32(0xb4c18cu, (uint32_t)(c->r[0]));  /* 009d4645 MOV dword ptr [0xb4c18c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d464a RET */
}
__attribute__((noinline)) void fn_009d4650(X86 *RECOMP_CTX c) {
    {   /* 009d4650 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4655u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d4650u; recomp_jump(c, 0x9d4655u); return;
}
__attribute__((noinline)) void fn_009d4655(X86 *RECOMP_CTX c) {
    wr32(0xb4c1d0u, (uint32_t)(c->r[0]));  /* 009d4655 MOV dword ptr [0xb4c1d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d465a RET */
}
__attribute__((noinline)) void fn_009d4660(X86 *RECOMP_CTX c) {
    {   /* 009d4660 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4665u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d4660u; recomp_jump(c, 0x9d4665u); return;
}
__attribute__((noinline)) void fn_009d4665(X86 *RECOMP_CTX c) {
    wr32(0xb4c184u, (uint32_t)(c->r[0]));  /* 009d4665 MOV dword ptr [0xb4c184],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d466a RET */
}
__attribute__((noinline)) void fn_009d4670(X86 *RECOMP_CTX c) {
    {   /* 009d4670 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4675u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4670u; recomp_jump(c, 0x9d4675u); return;
}
__attribute__((noinline)) void fn_009d4675(X86 *RECOMP_CTX c) {
    wr32(0xb4c1a0u, (uint32_t)(c->r[0]));  /* 009d4675 MOV dword ptr [0xb4c1a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d467a RET */
}
__attribute__((noinline)) void fn_009d4680(X86 *RECOMP_CTX c) {
    {   /* 009d4680 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4685u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d4680u; recomp_jump(c, 0x9d4685u); return;
}
__attribute__((noinline)) void fn_009d4685(X86 *RECOMP_CTX c) {
    wr32(0xb4c1b0u, (uint32_t)(c->r[0]));  /* 009d4685 MOV dword ptr [0xb4c1b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d468a RET */
}
__attribute__((noinline)) void fn_009d4690(X86 *RECOMP_CTX c) {
    {   /* 009d4690 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4695u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4690u; recomp_jump(c, 0x9d4695u); return;
}
__attribute__((noinline)) void fn_009d4695(X86 *RECOMP_CTX c) {
    wr32(0xb4c1acu, (uint32_t)(c->r[0]));  /* 009d4695 MOV dword ptr [0xb4c1ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d469a RET */
}
__attribute__((noinline)) void fn_009d46a0(X86 *RECOMP_CTX c) {
    {   /* 009d46a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d46a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d46a0u; recomp_jump(c, 0x9d46a5u); return;
}
__attribute__((noinline)) void fn_009d46a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1b4u, (uint32_t)(c->r[0]));  /* 009d46a5 MOV dword ptr [0xb4c1b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d46aa RET */
}
__attribute__((noinline)) void fn_009d46b0(X86 *RECOMP_CTX c) {
    {   /* 009d46b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d46b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d46b0u; recomp_jump(c, 0x9d46b5u); return;
}
__attribute__((noinline)) void fn_009d46b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1a8u, (uint32_t)(c->r[0]));  /* 009d46b5 MOV dword ptr [0xb4c1a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d46ba RET */
}
__attribute__((noinline)) void fn_009d46c0(X86 *RECOMP_CTX c) {
    {   /* 009d46c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d46c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d46c0u; recomp_jump(c, 0x9d46c5u); return;
}
__attribute__((noinline)) void fn_009d46c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c194u, (uint32_t)(c->r[0]));  /* 009d46c5 MOV dword ptr [0xb4c194],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d46ca RET */
}
__attribute__((noinline)) void fn_009d46d0(X86 *RECOMP_CTX c) {
    {   /* 009d46d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d46d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d46d0u; recomp_jump(c, 0x9d46d5u); return;
}
__attribute__((noinline)) void fn_009d46d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1bcu, (uint32_t)(c->r[0]));  /* 009d46d5 MOV dword ptr [0xb4c1bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d46da RET */
}
__attribute__((noinline)) void fn_009d46e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c1ccu;  /* 009d46e0 MOV ECX,0xb4c1cc */
    c->eip = 0x9d46e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d46e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d46f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c178u;  /* 009d46f0 MOV ECX,0xb4c178 */
    c->eip = 0x9d46f5u; recomp_jump(c, 0x721d00u); return;  /* 009d46f5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d4700(X86 *RECOMP_CTX c) {
    {   /* 009d4700 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d4705 PUSH 0xa3d414 */
        uint32_t v_ = 0xa3d414u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c1c0u;  /* 009d470a MOV ECX,0xb4c1c0 */
    {   /* 009d470f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4714u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d470fu; recomp_jump(c, 0x9d4714u); return;
}
__attribute__((noinline)) void fn_009d4714(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4714 RET */
}
__attribute__((noinline)) void fn_009d4720(X86 *RECOMP_CTX c) {
    {   /* 009d4720 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4725u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d4720u; recomp_jump(c, 0x9d4725u); return;
}
__attribute__((noinline)) void fn_009d4725(X86 *RECOMP_CTX c) {
    wr32(0xb4c200u, (uint32_t)(c->r[0]));  /* 009d4725 MOV dword ptr [0xb4c200],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d472a RET */
}
__attribute__((noinline)) void fn_009d4730(X86 *RECOMP_CTX c) {
    {   /* 009d4730 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4735u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d4730u; recomp_jump(c, 0x9d4735u); return;
}
__attribute__((noinline)) void fn_009d4735(X86 *RECOMP_CTX c) {
    wr32(0xb4c1e4u, (uint32_t)(c->r[0]));  /* 009d4735 MOV dword ptr [0xb4c1e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d473a RET */
}
__attribute__((noinline)) void fn_009d4740(X86 *RECOMP_CTX c) {
    {   /* 009d4740 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4745u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d4740u; recomp_jump(c, 0x9d4745u); return;
}
__attribute__((noinline)) void fn_009d4745(X86 *RECOMP_CTX c) {
    wr32(0xb4c1fcu, (uint32_t)(c->r[0]));  /* 009d4745 MOV dword ptr [0xb4c1fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d474a RET */
}
__attribute__((noinline)) void fn_009d4750(X86 *RECOMP_CTX c) {
    {   /* 009d4750 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4755u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d4750u; recomp_jump(c, 0x9d4755u); return;
}
__attribute__((noinline)) void fn_009d4755(X86 *RECOMP_CTX c) {
    wr32(0xb4c22cu, (uint32_t)(c->r[0]));  /* 009d4755 MOV dword ptr [0xb4c22c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d475a RET */
}
__attribute__((noinline)) void fn_009d4760(X86 *RECOMP_CTX c) {
    {   /* 009d4760 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4765u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d4760u; recomp_jump(c, 0x9d4765u); return;
}
__attribute__((noinline)) void fn_009d4765(X86 *RECOMP_CTX c) {
    wr32(0xb4c208u, (uint32_t)(c->r[0]));  /* 009d4765 MOV dword ptr [0xb4c208],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d476a RET */
}
__attribute__((noinline)) void fn_009d4770(X86 *RECOMP_CTX c) {
    {   /* 009d4770 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4775u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d4770u; recomp_jump(c, 0x9d4775u); return;
}
__attribute__((noinline)) void fn_009d4775(X86 *RECOMP_CTX c) {
    wr32(0xb4c1e0u, (uint32_t)(c->r[0]));  /* 009d4775 MOV dword ptr [0xb4c1e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d477a RET */
}
__attribute__((noinline)) void fn_009d4780(X86 *RECOMP_CTX c) {
    {   /* 009d4780 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4785u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d4780u; recomp_jump(c, 0x9d4785u); return;
}
__attribute__((noinline)) void fn_009d4785(X86 *RECOMP_CTX c) {
    wr32(0xb4c238u, (uint32_t)(c->r[0]));  /* 009d4785 MOV dword ptr [0xb4c238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d478a RET */
}
__attribute__((noinline)) void fn_009d4790(X86 *RECOMP_CTX c) {
    {   /* 009d4790 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4795u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4790u; recomp_jump(c, 0x9d4795u); return;
}
__attribute__((noinline)) void fn_009d4795(X86 *RECOMP_CTX c) {
    wr32(0xb4c1ecu, (uint32_t)(c->r[0]));  /* 009d4795 MOV dword ptr [0xb4c1ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d479a RET */
}
__attribute__((noinline)) void fn_009d47a0(X86 *RECOMP_CTX c) {
    {   /* 009d47a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d47a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d47a0u; recomp_jump(c, 0x9d47a5u); return;
}
__attribute__((noinline)) void fn_009d47a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1f4u, (uint32_t)(c->r[0]));  /* 009d47a5 MOV dword ptr [0xb4c1f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d47aa RET */
}
__attribute__((noinline)) void fn_009d47b0(X86 *RECOMP_CTX c) {
    {   /* 009d47b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d47b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d47b0u; recomp_jump(c, 0x9d47b5u); return;
}
__attribute__((noinline)) void fn_009d47b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c23cu, (uint32_t)(c->r[0]));  /* 009d47b5 MOV dword ptr [0xb4c23c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d47ba RET */
}
__attribute__((noinline)) void fn_009d47c0(X86 *RECOMP_CTX c) {
    {   /* 009d47c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d47c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d47c0u; recomp_jump(c, 0x9d47c5u); return;
}
__attribute__((noinline)) void fn_009d47c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c21cu, (uint32_t)(c->r[0]));  /* 009d47c5 MOV dword ptr [0xb4c21c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d47ca RET */
}
__attribute__((noinline)) void fn_009d47d0(X86 *RECOMP_CTX c) {
    {   /* 009d47d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d47d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d47d0u; recomp_jump(c, 0x9d47d5u); return;
}
__attribute__((noinline)) void fn_009d47d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1f0u, (uint32_t)(c->r[0]));  /* 009d47d5 MOV dword ptr [0xb4c1f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d47da RET */
}
__attribute__((noinline)) void fn_009d47e0(X86 *RECOMP_CTX c) {
    {   /* 009d47e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d47e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d47e0u; recomp_jump(c, 0x9d47e5u); return;
}
__attribute__((noinline)) void fn_009d47e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c234u, (uint32_t)(c->r[0]));  /* 009d47e5 MOV dword ptr [0xb4c234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d47ea RET */
}
__attribute__((noinline)) void fn_009d47f0(X86 *RECOMP_CTX c) {
    {   /* 009d47f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d47f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d47f0u; recomp_jump(c, 0x9d47f5u); return;
}
__attribute__((noinline)) void fn_009d47f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1e8u, (uint32_t)(c->r[0]));  /* 009d47f5 MOV dword ptr [0xb4c1e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d47fa RET */
}
__attribute__((noinline)) void fn_009d4800(X86 *RECOMP_CTX c) {
    {   /* 009d4800 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4805u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4800u; recomp_jump(c, 0x9d4805u); return;
}
__attribute__((noinline)) void fn_009d4805(X86 *RECOMP_CTX c) {
    wr32(0xb4c204u, (uint32_t)(c->r[0]));  /* 009d4805 MOV dword ptr [0xb4c204],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d480a RET */
}
__attribute__((noinline)) void fn_009d4810(X86 *RECOMP_CTX c) {
    {   /* 009d4810 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4815u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d4810u; recomp_jump(c, 0x9d4815u); return;
}
__attribute__((noinline)) void fn_009d4815(X86 *RECOMP_CTX c) {
    wr32(0xb4c214u, (uint32_t)(c->r[0]));  /* 009d4815 MOV dword ptr [0xb4c214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d481a RET */
}
__attribute__((noinline)) void fn_009d4820(X86 *RECOMP_CTX c) {
    {   /* 009d4820 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4825u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4820u; recomp_jump(c, 0x9d4825u); return;
}
__attribute__((noinline)) void fn_009d4825(X86 *RECOMP_CTX c) {
    wr32(0xb4c210u, (uint32_t)(c->r[0]));  /* 009d4825 MOV dword ptr [0xb4c210],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d482a RET */
}
__attribute__((noinline)) void fn_009d4830(X86 *RECOMP_CTX c) {
    {   /* 009d4830 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4835u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d4830u; recomp_jump(c, 0x9d4835u); return;
}
__attribute__((noinline)) void fn_009d4835(X86 *RECOMP_CTX c) {
    wr32(0xb4c218u, (uint32_t)(c->r[0]));  /* 009d4835 MOV dword ptr [0xb4c218],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d483a RET */
}
__attribute__((noinline)) void fn_009d4840(X86 *RECOMP_CTX c) {
    {   /* 009d4840 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4845u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d4840u; recomp_jump(c, 0x9d4845u); return;
}
__attribute__((noinline)) void fn_009d4845(X86 *RECOMP_CTX c) {
    wr32(0xb4c20cu, (uint32_t)(c->r[0]));  /* 009d4845 MOV dword ptr [0xb4c20c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d484a RET */
}
__attribute__((noinline)) void fn_009d4850(X86 *RECOMP_CTX c) {
    {   /* 009d4850 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4855u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d4850u; recomp_jump(c, 0x9d4855u); return;
}
__attribute__((noinline)) void fn_009d4855(X86 *RECOMP_CTX c) {
    wr32(0xb4c1f8u, (uint32_t)(c->r[0]));  /* 009d4855 MOV dword ptr [0xb4c1f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d485a RET */
}
__attribute__((noinline)) void fn_009d4860(X86 *RECOMP_CTX c) {
    {   /* 009d4860 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4865u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d4860u; recomp_jump(c, 0x9d4865u); return;
}
__attribute__((noinline)) void fn_009d4865(X86 *RECOMP_CTX c) {
    wr32(0xb4c220u, (uint32_t)(c->r[0]));  /* 009d4865 MOV dword ptr [0xb4c220],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d486a RET */
}
__attribute__((noinline)) void fn_009d4870(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c230u;  /* 009d4870 MOV ECX,0xb4c230 */
    c->eip = 0x9d4875u; recomp_jump(c, 0x6f0c20u); return;  /* 009d4875 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d4880(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c1dcu;  /* 009d4880 MOV ECX,0xb4c1dc */
    c->eip = 0x9d4885u; recomp_jump(c, 0x721d00u); return;  /* 009d4885 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d4890(X86 *RECOMP_CTX c) {
    {   /* 009d4890 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d4895 PUSH 0xa3d430 */
        uint32_t v_ = 0xa3d430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c224u;  /* 009d489a MOV ECX,0xb4c224 */
    {   /* 009d489f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d48a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d489fu; recomp_jump(c, 0x9d48a4u); return;
}
__attribute__((noinline)) void fn_009d48a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d48a4 RET */
}
__attribute__((noinline)) void fn_009d48b0(X86 *RECOMP_CTX c) {
    {   /* 009d48b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d48b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d48b0u; recomp_jump(c, 0x9d48b5u); return;
}
__attribute__((noinline)) void fn_009d48b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c264u, (uint32_t)(c->r[0]));  /* 009d48b5 MOV dword ptr [0xb4c264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d48ba RET */
}
__attribute__((noinline)) void fn_009d48c0(X86 *RECOMP_CTX c) {
    {   /* 009d48c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d48c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d48c0u; recomp_jump(c, 0x9d48c5u); return;
}
__attribute__((noinline)) void fn_009d48c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c248u, (uint32_t)(c->r[0]));  /* 009d48c5 MOV dword ptr [0xb4c248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d48ca RET */
}
__attribute__((noinline)) void fn_009d48d0(X86 *RECOMP_CTX c) {
    {   /* 009d48d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d48d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d48d0u; recomp_jump(c, 0x9d48d5u); return;
}
__attribute__((noinline)) void fn_009d48d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c260u, (uint32_t)(c->r[0]));  /* 009d48d5 MOV dword ptr [0xb4c260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d48da RET */
}
__attribute__((noinline)) void fn_009d48e0(X86 *RECOMP_CTX c) {
    {   /* 009d48e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d48e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d48e0u; recomp_jump(c, 0x9d48e5u); return;
}
__attribute__((noinline)) void fn_009d48e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c290u, (uint32_t)(c->r[0]));  /* 009d48e5 MOV dword ptr [0xb4c290],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d48ea RET */
}
__attribute__((noinline)) void fn_009d48f0(X86 *RECOMP_CTX c) {
    {   /* 009d48f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d48f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d48f0u; recomp_jump(c, 0x9d48f5u); return;
}
__attribute__((noinline)) void fn_009d48f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c26cu, (uint32_t)(c->r[0]));  /* 009d48f5 MOV dword ptr [0xb4c26c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d48fa RET */
}
__attribute__((noinline)) void fn_009d4900(X86 *RECOMP_CTX c) {
    {   /* 009d4900 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4905u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d4900u; recomp_jump(c, 0x9d4905u); return;
}
__attribute__((noinline)) void fn_009d4905(X86 *RECOMP_CTX c) {
    wr32(0xb4c244u, (uint32_t)(c->r[0]));  /* 009d4905 MOV dword ptr [0xb4c244],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d490a RET */
}
__attribute__((noinline)) void fn_009d4910(X86 *RECOMP_CTX c) {
    {   /* 009d4910 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4915u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d4910u; recomp_jump(c, 0x9d4915u); return;
}
__attribute__((noinline)) void fn_009d4915(X86 *RECOMP_CTX c) {
    wr32(0xb4c29cu, (uint32_t)(c->r[0]));  /* 009d4915 MOV dword ptr [0xb4c29c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d491a RET */
}
__attribute__((noinline)) void fn_009d4920(X86 *RECOMP_CTX c) {
    {   /* 009d4920 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4925u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4920u; recomp_jump(c, 0x9d4925u); return;
}
__attribute__((noinline)) void fn_009d4925(X86 *RECOMP_CTX c) {
    wr32(0xb4c250u, (uint32_t)(c->r[0]));  /* 009d4925 MOV dword ptr [0xb4c250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d492a RET */
}
__attribute__((noinline)) void fn_009d4930(X86 *RECOMP_CTX c) {
    {   /* 009d4930 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4935u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d4930u; recomp_jump(c, 0x9d4935u); return;
}
__attribute__((noinline)) void fn_009d4935(X86 *RECOMP_CTX c) {
    wr32(0xb4c258u, (uint32_t)(c->r[0]));  /* 009d4935 MOV dword ptr [0xb4c258],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d493a RET */
}
__attribute__((noinline)) void fn_009d4940(X86 *RECOMP_CTX c) {
    {   /* 009d4940 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4945u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4940u; recomp_jump(c, 0x9d4945u); return;
}
__attribute__((noinline)) void fn_009d4945(X86 *RECOMP_CTX c) {
    wr32(0xb4c2a0u, (uint32_t)(c->r[0]));  /* 009d4945 MOV dword ptr [0xb4c2a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d494a RET */
}
__attribute__((noinline)) void fn_009d4950(X86 *RECOMP_CTX c) {
    {   /* 009d4950 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4955u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d4950u; recomp_jump(c, 0x9d4955u); return;
}
__attribute__((noinline)) void fn_009d4955(X86 *RECOMP_CTX c) {
    wr32(0xb4c280u, (uint32_t)(c->r[0]));  /* 009d4955 MOV dword ptr [0xb4c280],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d495a RET */
}
__attribute__((noinline)) void fn_009d4960(X86 *RECOMP_CTX c) {
    {   /* 009d4960 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4965u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4960u; recomp_jump(c, 0x9d4965u); return;
}
__attribute__((noinline)) void fn_009d4965(X86 *RECOMP_CTX c) {
    wr32(0xb4c254u, (uint32_t)(c->r[0]));  /* 009d4965 MOV dword ptr [0xb4c254],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d496a RET */
}
__attribute__((noinline)) void fn_009d4970(X86 *RECOMP_CTX c) {
    {   /* 009d4970 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4975u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d4970u; recomp_jump(c, 0x9d4975u); return;
}
__attribute__((noinline)) void fn_009d4975(X86 *RECOMP_CTX c) {
    wr32(0xb4c298u, (uint32_t)(c->r[0]));  /* 009d4975 MOV dword ptr [0xb4c298],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d497a RET */
}
__attribute__((noinline)) void fn_009d4980(X86 *RECOMP_CTX c) {
    {   /* 009d4980 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4985u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d4980u; recomp_jump(c, 0x9d4985u); return;
}
__attribute__((noinline)) void fn_009d4985(X86 *RECOMP_CTX c) {
    wr32(0xb4c24cu, (uint32_t)(c->r[0]));  /* 009d4985 MOV dword ptr [0xb4c24c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d498a RET */
}
__attribute__((noinline)) void fn_009d4990(X86 *RECOMP_CTX c) {
    {   /* 009d4990 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4995u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4990u; recomp_jump(c, 0x9d4995u); return;
}
__attribute__((noinline)) void fn_009d4995(X86 *RECOMP_CTX c) {
    wr32(0xb4c268u, (uint32_t)(c->r[0]));  /* 009d4995 MOV dword ptr [0xb4c268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d499a RET */
}
__attribute__((noinline)) void fn_009d49a0(X86 *RECOMP_CTX c) {
    {   /* 009d49a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d49a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d49a0u; recomp_jump(c, 0x9d49a5u); return;
}
__attribute__((noinline)) void fn_009d49a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c278u, (uint32_t)(c->r[0]));  /* 009d49a5 MOV dword ptr [0xb4c278],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d49aa RET */
}
__attribute__((noinline)) void fn_009d49b0(X86 *RECOMP_CTX c) {
    {   /* 009d49b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d49b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d49b0u; recomp_jump(c, 0x9d49b5u); return;
}
__attribute__((noinline)) void fn_009d49b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c274u, (uint32_t)(c->r[0]));  /* 009d49b5 MOV dword ptr [0xb4c274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d49ba RET */
}
__attribute__((noinline)) void fn_009d49c0(X86 *RECOMP_CTX c) {
    {   /* 009d49c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d49c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d49c0u; recomp_jump(c, 0x9d49c5u); return;
}
__attribute__((noinline)) void fn_009d49c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c27cu, (uint32_t)(c->r[0]));  /* 009d49c5 MOV dword ptr [0xb4c27c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d49ca RET */
}
__attribute__((noinline)) void fn_009d49d0(X86 *RECOMP_CTX c) {
    {   /* 009d49d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d49d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d49d0u; recomp_jump(c, 0x9d49d5u); return;
}
__attribute__((noinline)) void fn_009d49d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c270u, (uint32_t)(c->r[0]));  /* 009d49d5 MOV dword ptr [0xb4c270],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d49da RET */
}
__attribute__((noinline)) void fn_009d49e0(X86 *RECOMP_CTX c) {
    {   /* 009d49e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d49e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d49e0u; recomp_jump(c, 0x9d49e5u); return;
}
__attribute__((noinline)) void fn_009d49e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c25cu, (uint32_t)(c->r[0]));  /* 009d49e5 MOV dword ptr [0xb4c25c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d49ea RET */
}
__attribute__((noinline)) void fn_009d49f0(X86 *RECOMP_CTX c) {
    {   /* 009d49f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d49f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d49f0u; recomp_jump(c, 0x9d49f5u); return;
}
__attribute__((noinline)) void fn_009d49f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c284u, (uint32_t)(c->r[0]));  /* 009d49f5 MOV dword ptr [0xb4c284],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d49fa RET */
}
__attribute__((noinline)) void fn_009d4a00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c294u;  /* 009d4a00 MOV ECX,0xb4c294 */
    c->eip = 0x9d4a05u; recomp_jump(c, 0x6f0c20u); return;  /* 009d4a05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d4a10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c240u;  /* 009d4a10 MOV ECX,0xb4c240 */
    c->eip = 0x9d4a15u; recomp_jump(c, 0x721d00u); return;  /* 009d4a15 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d4a20(X86 *RECOMP_CTX c) {
    {   /* 009d4a20 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d4a25 PUSH 0xa3d450 */
        uint32_t v_ = 0xa3d450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c288u;  /* 009d4a2a MOV ECX,0xb4c288 */
    {   /* 009d4a2f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4a34u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d4a2fu; recomp_jump(c, 0x9d4a34u); return;
}
__attribute__((noinline)) void fn_009d4a34(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4a34 RET */
}
__attribute__((noinline)) void fn_009d4a40(X86 *RECOMP_CTX c) {
    {   /* 009d4a40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4a45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d4a40u; recomp_jump(c, 0x9d4a45u); return;
}
__attribute__((noinline)) void fn_009d4a45(X86 *RECOMP_CTX c) {
    wr32(0xb4c2c8u, (uint32_t)(c->r[0]));  /* 009d4a45 MOV dword ptr [0xb4c2c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4a4a RET */
}
__attribute__((noinline)) void fn_009d4a50(X86 *RECOMP_CTX c) {
    {   /* 009d4a50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4a55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d4a50u; recomp_jump(c, 0x9d4a55u); return;
}
__attribute__((noinline)) void fn_009d4a55(X86 *RECOMP_CTX c) {
    wr32(0xb4c2acu, (uint32_t)(c->r[0]));  /* 009d4a55 MOV dword ptr [0xb4c2ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4a5a RET */
}
__attribute__((noinline)) void fn_009d4a60(X86 *RECOMP_CTX c) {
    {   /* 009d4a60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4a65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d4a60u; recomp_jump(c, 0x9d4a65u); return;
}
__attribute__((noinline)) void fn_009d4a65(X86 *RECOMP_CTX c) {
    wr32(0xb4c2c4u, (uint32_t)(c->r[0]));  /* 009d4a65 MOV dword ptr [0xb4c2c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4a6a RET */
}
__attribute__((noinline)) void fn_009d4a70(X86 *RECOMP_CTX c) {
    {   /* 009d4a70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4a75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d4a70u; recomp_jump(c, 0x9d4a75u); return;
}
__attribute__((noinline)) void fn_009d4a75(X86 *RECOMP_CTX c) {
    wr32(0xb4c2f4u, (uint32_t)(c->r[0]));  /* 009d4a75 MOV dword ptr [0xb4c2f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4a7a RET */
}
__attribute__((noinline)) void fn_009d4a80(X86 *RECOMP_CTX c) {
    {   /* 009d4a80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4a85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d4a80u; recomp_jump(c, 0x9d4a85u); return;
}
__attribute__((noinline)) void fn_009d4a85(X86 *RECOMP_CTX c) {
    wr32(0xb4c2d0u, (uint32_t)(c->r[0]));  /* 009d4a85 MOV dword ptr [0xb4c2d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4a8a RET */
}
__attribute__((noinline)) void fn_009d4a90(X86 *RECOMP_CTX c) {
    {   /* 009d4a90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4a95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d4a90u; recomp_jump(c, 0x9d4a95u); return;
}
__attribute__((noinline)) void fn_009d4a95(X86 *RECOMP_CTX c) {
    wr32(0xb4c2a8u, (uint32_t)(c->r[0]));  /* 009d4a95 MOV dword ptr [0xb4c2a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4a9a RET */
}
__attribute__((noinline)) void fn_009d4aa0(X86 *RECOMP_CTX c) {
    {   /* 009d4aa0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4aa5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d4aa0u; recomp_jump(c, 0x9d4aa5u); return;
}
__attribute__((noinline)) void fn_009d4aa5(X86 *RECOMP_CTX c) {
    wr32(0xb4c300u, (uint32_t)(c->r[0]));  /* 009d4aa5 MOV dword ptr [0xb4c300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4aaa RET */
}
__attribute__((noinline)) void fn_009d4ab0(X86 *RECOMP_CTX c) {
    {   /* 009d4ab0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ab5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4ab0u; recomp_jump(c, 0x9d4ab5u); return;
}
__attribute__((noinline)) void fn_009d4ab5(X86 *RECOMP_CTX c) {
    wr32(0xb4c2b4u, (uint32_t)(c->r[0]));  /* 009d4ab5 MOV dword ptr [0xb4c2b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4aba RET */
}
__attribute__((noinline)) void fn_009d4ac0(X86 *RECOMP_CTX c) {
    {   /* 009d4ac0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ac5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d4ac0u; recomp_jump(c, 0x9d4ac5u); return;
}
__attribute__((noinline)) void fn_009d4ac5(X86 *RECOMP_CTX c) {
    wr32(0xb4c2bcu, (uint32_t)(c->r[0]));  /* 009d4ac5 MOV dword ptr [0xb4c2bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4aca RET */
}
__attribute__((noinline)) void fn_009d4ad0(X86 *RECOMP_CTX c) {
    {   /* 009d4ad0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ad5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4ad0u; recomp_jump(c, 0x9d4ad5u); return;
}
__attribute__((noinline)) void fn_009d4ad5(X86 *RECOMP_CTX c) {
    wr32(0xb4c304u, (uint32_t)(c->r[0]));  /* 009d4ad5 MOV dword ptr [0xb4c304],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4ada RET */
}
__attribute__((noinline)) void fn_009d4ae0(X86 *RECOMP_CTX c) {
    {   /* 009d4ae0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ae5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d4ae0u; recomp_jump(c, 0x9d4ae5u); return;
}
__attribute__((noinline)) void fn_009d4ae5(X86 *RECOMP_CTX c) {
    wr32(0xb4c2e4u, (uint32_t)(c->r[0]));  /* 009d4ae5 MOV dword ptr [0xb4c2e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4aea RET */
}
__attribute__((noinline)) void fn_009d4af0(X86 *RECOMP_CTX c) {
    {   /* 009d4af0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4af5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4af0u; recomp_jump(c, 0x9d4af5u); return;
}
__attribute__((noinline)) void fn_009d4af5(X86 *RECOMP_CTX c) {
    wr32(0xb4c2b8u, (uint32_t)(c->r[0]));  /* 009d4af5 MOV dword ptr [0xb4c2b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4afa RET */
}
__attribute__((noinline)) void fn_009d4b00(X86 *RECOMP_CTX c) {
    {   /* 009d4b00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d4b00u; recomp_jump(c, 0x9d4b05u); return;
}
__attribute__((noinline)) void fn_009d4b05(X86 *RECOMP_CTX c) {
    wr32(0xb4c2fcu, (uint32_t)(c->r[0]));  /* 009d4b05 MOV dword ptr [0xb4c2fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b0a RET */
}
__attribute__((noinline)) void fn_009d4b10(X86 *RECOMP_CTX c) {
    {   /* 009d4b10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d4b10u; recomp_jump(c, 0x9d4b15u); return;
}
__attribute__((noinline)) void fn_009d4b15(X86 *RECOMP_CTX c) {
    wr32(0xb4c2b0u, (uint32_t)(c->r[0]));  /* 009d4b15 MOV dword ptr [0xb4c2b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b1a RET */
}
__attribute__((noinline)) void fn_009d4b20(X86 *RECOMP_CTX c) {
    {   /* 009d4b20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4b20u; recomp_jump(c, 0x9d4b25u); return;
}
__attribute__((noinline)) void fn_009d4b25(X86 *RECOMP_CTX c) {
    wr32(0xb4c2ccu, (uint32_t)(c->r[0]));  /* 009d4b25 MOV dword ptr [0xb4c2cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b2a RET */
}
__attribute__((noinline)) void fn_009d4b30(X86 *RECOMP_CTX c) {
    {   /* 009d4b30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d4b30u; recomp_jump(c, 0x9d4b35u); return;
}
__attribute__((noinline)) void fn_009d4b35(X86 *RECOMP_CTX c) {
    wr32(0xb4c2dcu, (uint32_t)(c->r[0]));  /* 009d4b35 MOV dword ptr [0xb4c2dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b3a RET */
}
__attribute__((noinline)) void fn_009d4b40(X86 *RECOMP_CTX c) {
    {   /* 009d4b40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4b40u; recomp_jump(c, 0x9d4b45u); return;
}
__attribute__((noinline)) void fn_009d4b45(X86 *RECOMP_CTX c) {
    wr32(0xb4c2d8u, (uint32_t)(c->r[0]));  /* 009d4b45 MOV dword ptr [0xb4c2d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b4a RET */
}
__attribute__((noinline)) void fn_009d4b50(X86 *RECOMP_CTX c) {
    {   /* 009d4b50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d4b50u; recomp_jump(c, 0x9d4b55u); return;
}
__attribute__((noinline)) void fn_009d4b55(X86 *RECOMP_CTX c) {
    wr32(0xb4c2e0u, (uint32_t)(c->r[0]));  /* 009d4b55 MOV dword ptr [0xb4c2e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b5a RET */
}
__attribute__((noinline)) void fn_009d4b60(X86 *RECOMP_CTX c) {
    {   /* 009d4b60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d4b60u; recomp_jump(c, 0x9d4b65u); return;
}
__attribute__((noinline)) void fn_009d4b65(X86 *RECOMP_CTX c) {
    wr32(0xb4c2d4u, (uint32_t)(c->r[0]));  /* 009d4b65 MOV dword ptr [0xb4c2d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b6a RET */
}
__attribute__((noinline)) void fn_009d4b70(X86 *RECOMP_CTX c) {
    {   /* 009d4b70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d4b70u; recomp_jump(c, 0x9d4b75u); return;
}
__attribute__((noinline)) void fn_009d4b75(X86 *RECOMP_CTX c) {
    wr32(0xb4c2c0u, (uint32_t)(c->r[0]));  /* 009d4b75 MOV dword ptr [0xb4c2c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b7a RET */
}
__attribute__((noinline)) void fn_009d4b80(X86 *RECOMP_CTX c) {
    {   /* 009d4b80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4b85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d4b80u; recomp_jump(c, 0x9d4b85u); return;
}
__attribute__((noinline)) void fn_009d4b85(X86 *RECOMP_CTX c) {
    wr32(0xb4c2e8u, (uint32_t)(c->r[0]));  /* 009d4b85 MOV dword ptr [0xb4c2e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4b8a RET */
}
__attribute__((noinline)) void fn_009d4b90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c2f8u;  /* 009d4b90 MOV ECX,0xb4c2f8 */
    c->eip = 0x9d4b95u; recomp_jump(c, 0x6f0c20u); return;  /* 009d4b95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d4ba0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c2a4u;  /* 009d4ba0 MOV ECX,0xb4c2a4 */
    c->eip = 0x9d4ba5u; recomp_jump(c, 0x721d00u); return;  /* 009d4ba5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d4bb0(X86 *RECOMP_CTX c) {
    {   /* 009d4bb0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d4bb5 PUSH 0xa3d46c */
        uint32_t v_ = 0xa3d46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c2ecu;  /* 009d4bba MOV ECX,0xb4c2ec */
    {   /* 009d4bbf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4bc4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d4bbfu; recomp_jump(c, 0x9d4bc4u); return;
}
__attribute__((noinline)) void fn_009d4bc4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4bc4 RET */
}
__attribute__((noinline)) void fn_009d4bd0(X86 *RECOMP_CTX c) {
    {   /* 009d4bd0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4bd5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d4bd0u; recomp_jump(c, 0x9d4bd5u); return;
}
__attribute__((noinline)) void fn_009d4bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4c32cu, (uint32_t)(c->r[0]));  /* 009d4bd5 MOV dword ptr [0xb4c32c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4bda RET */
}
__attribute__((noinline)) void fn_009d4be0(X86 *RECOMP_CTX c) {
    {   /* 009d4be0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4be5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d4be0u; recomp_jump(c, 0x9d4be5u); return;
}
__attribute__((noinline)) void fn_009d4be5(X86 *RECOMP_CTX c) {
    wr32(0xb4c310u, (uint32_t)(c->r[0]));  /* 009d4be5 MOV dword ptr [0xb4c310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4bea RET */
}
__attribute__((noinline)) void fn_009d4bf0(X86 *RECOMP_CTX c) {
    {   /* 009d4bf0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4bf5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d4bf0u; recomp_jump(c, 0x9d4bf5u); return;
}
__attribute__((noinline)) void fn_009d4bf5(X86 *RECOMP_CTX c) {
    wr32(0xb4c328u, (uint32_t)(c->r[0]));  /* 009d4bf5 MOV dword ptr [0xb4c328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4bfa RET */
}
__attribute__((noinline)) void fn_009d4c00(X86 *RECOMP_CTX c) {
    {   /* 009d4c00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d4c00u; recomp_jump(c, 0x9d4c05u); return;
}
__attribute__((noinline)) void fn_009d4c05(X86 *RECOMP_CTX c) {
    wr32(0xb4c358u, (uint32_t)(c->r[0]));  /* 009d4c05 MOV dword ptr [0xb4c358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c0a RET */
}
__attribute__((noinline)) void fn_009d4c10(X86 *RECOMP_CTX c) {
    {   /* 009d4c10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d4c10u; recomp_jump(c, 0x9d4c15u); return;
}
__attribute__((noinline)) void fn_009d4c15(X86 *RECOMP_CTX c) {
    wr32(0xb4c334u, (uint32_t)(c->r[0]));  /* 009d4c15 MOV dword ptr [0xb4c334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c1a RET */
}
__attribute__((noinline)) void fn_009d4c20(X86 *RECOMP_CTX c) {
    {   /* 009d4c20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d4c20u; recomp_jump(c, 0x9d4c25u); return;
}
__attribute__((noinline)) void fn_009d4c25(X86 *RECOMP_CTX c) {
    wr32(0xb4c30cu, (uint32_t)(c->r[0]));  /* 009d4c25 MOV dword ptr [0xb4c30c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c2a RET */
}
__attribute__((noinline)) void fn_009d4c30(X86 *RECOMP_CTX c) {
    {   /* 009d4c30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d4c30u; recomp_jump(c, 0x9d4c35u); return;
}
__attribute__((noinline)) void fn_009d4c35(X86 *RECOMP_CTX c) {
    wr32(0xb4c364u, (uint32_t)(c->r[0]));  /* 009d4c35 MOV dword ptr [0xb4c364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c3a RET */
}
__attribute__((noinline)) void fn_009d4c40(X86 *RECOMP_CTX c) {
    {   /* 009d4c40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4c40u; recomp_jump(c, 0x9d4c45u); return;
}
__attribute__((noinline)) void fn_009d4c45(X86 *RECOMP_CTX c) {
    wr32(0xb4c318u, (uint32_t)(c->r[0]));  /* 009d4c45 MOV dword ptr [0xb4c318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c4a RET */
}
__attribute__((noinline)) void fn_009d4c50(X86 *RECOMP_CTX c) {
    {   /* 009d4c50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d4c50u; recomp_jump(c, 0x9d4c55u); return;
}
__attribute__((noinline)) void fn_009d4c55(X86 *RECOMP_CTX c) {
    wr32(0xb4c320u, (uint32_t)(c->r[0]));  /* 009d4c55 MOV dword ptr [0xb4c320],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c5a RET */
}
__attribute__((noinline)) void fn_009d4c60(X86 *RECOMP_CTX c) {
    {   /* 009d4c60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4c60u; recomp_jump(c, 0x9d4c65u); return;
}
__attribute__((noinline)) void fn_009d4c65(X86 *RECOMP_CTX c) {
    wr32(0xb4c368u, (uint32_t)(c->r[0]));  /* 009d4c65 MOV dword ptr [0xb4c368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c6a RET */
}
__attribute__((noinline)) void fn_009d4c70(X86 *RECOMP_CTX c) {
    {   /* 009d4c70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d4c70u; recomp_jump(c, 0x9d4c75u); return;
}
__attribute__((noinline)) void fn_009d4c75(X86 *RECOMP_CTX c) {
    wr32(0xb4c348u, (uint32_t)(c->r[0]));  /* 009d4c75 MOV dword ptr [0xb4c348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c7a RET */
}
__attribute__((noinline)) void fn_009d4c80(X86 *RECOMP_CTX c) {
    {   /* 009d4c80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4c80u; recomp_jump(c, 0x9d4c85u); return;
}
__attribute__((noinline)) void fn_009d4c85(X86 *RECOMP_CTX c) {
    wr32(0xb4c31cu, (uint32_t)(c->r[0]));  /* 009d4c85 MOV dword ptr [0xb4c31c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c8a RET */
}
__attribute__((noinline)) void fn_009d4c90(X86 *RECOMP_CTX c) {
    {   /* 009d4c90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4c95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d4c90u; recomp_jump(c, 0x9d4c95u); return;
}
__attribute__((noinline)) void fn_009d4c95(X86 *RECOMP_CTX c) {
    wr32(0xb4c360u, (uint32_t)(c->r[0]));  /* 009d4c95 MOV dword ptr [0xb4c360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4c9a RET */
}
__attribute__((noinline)) void fn_009d4ca0(X86 *RECOMP_CTX c) {
    {   /* 009d4ca0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ca5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d4ca0u; recomp_jump(c, 0x9d4ca5u); return;
}
__attribute__((noinline)) void fn_009d4ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4c314u, (uint32_t)(c->r[0]));  /* 009d4ca5 MOV dword ptr [0xb4c314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4caa RET */
}
__attribute__((noinline)) void fn_009d4cb0(X86 *RECOMP_CTX c) {
    {   /* 009d4cb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4cb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4cb0u; recomp_jump(c, 0x9d4cb5u); return;
}
__attribute__((noinline)) void fn_009d4cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4c330u, (uint32_t)(c->r[0]));  /* 009d4cb5 MOV dword ptr [0xb4c330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4cba RET */
}
__attribute__((noinline)) void fn_009d4cc0(X86 *RECOMP_CTX c) {
    {   /* 009d4cc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4cc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d4cc0u; recomp_jump(c, 0x9d4cc5u); return;
}
__attribute__((noinline)) void fn_009d4cc5(X86 *RECOMP_CTX c) {
    wr32(0xb4c340u, (uint32_t)(c->r[0]));  /* 009d4cc5 MOV dword ptr [0xb4c340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4cca RET */
}
__attribute__((noinline)) void fn_009d4cd0(X86 *RECOMP_CTX c) {
    {   /* 009d4cd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4cd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4cd0u; recomp_jump(c, 0x9d4cd5u); return;
}
__attribute__((noinline)) void fn_009d4cd5(X86 *RECOMP_CTX c) {
    wr32(0xb4c33cu, (uint32_t)(c->r[0]));  /* 009d4cd5 MOV dword ptr [0xb4c33c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4cda RET */
}
__attribute__((noinline)) void fn_009d4ce0(X86 *RECOMP_CTX c) {
    {   /* 009d4ce0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ce5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d4ce0u; recomp_jump(c, 0x9d4ce5u); return;
}
__attribute__((noinline)) void fn_009d4ce5(X86 *RECOMP_CTX c) {
    wr32(0xb4c344u, (uint32_t)(c->r[0]));  /* 009d4ce5 MOV dword ptr [0xb4c344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4cea RET */
}
__attribute__((noinline)) void fn_009d4cf0(X86 *RECOMP_CTX c) {
    {   /* 009d4cf0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4cf5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d4cf0u; recomp_jump(c, 0x9d4cf5u); return;
}
__attribute__((noinline)) void fn_009d4cf5(X86 *RECOMP_CTX c) {
    wr32(0xb4c338u, (uint32_t)(c->r[0]));  /* 009d4cf5 MOV dword ptr [0xb4c338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4cfa RET */
}
__attribute__((noinline)) void fn_009d4d00(X86 *RECOMP_CTX c) {
    {   /* 009d4d00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4d05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d4d00u; recomp_jump(c, 0x9d4d05u); return;
}
__attribute__((noinline)) void fn_009d4d05(X86 *RECOMP_CTX c) {
    wr32(0xb4c324u, (uint32_t)(c->r[0]));  /* 009d4d05 MOV dword ptr [0xb4c324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4d0a RET */
}
__attribute__((noinline)) void fn_009d4d10(X86 *RECOMP_CTX c) {
    {   /* 009d4d10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4d15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d4d10u; recomp_jump(c, 0x9d4d15u); return;
}
__attribute__((noinline)) void fn_009d4d15(X86 *RECOMP_CTX c) {
    wr32(0xb4c34cu, (uint32_t)(c->r[0]));  /* 009d4d15 MOV dword ptr [0xb4c34c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4d1a RET */
}
__attribute__((noinline)) void fn_009d4d20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c35cu;  /* 009d4d20 MOV ECX,0xb4c35c */
    c->eip = 0x9d4d25u; recomp_jump(c, 0x6f0c20u); return;  /* 009d4d25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d4d30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c308u;  /* 009d4d30 MOV ECX,0xb4c308 */
    c->eip = 0x9d4d35u; recomp_jump(c, 0x721d00u); return;  /* 009d4d35 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d4d40(X86 *RECOMP_CTX c) {
    {   /* 009d4d40 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d4d45 PUSH 0xa3d484 */
        uint32_t v_ = 0xa3d484u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c350u;  /* 009d4d4a MOV ECX,0xb4c350 */
    {   /* 009d4d4f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4d54u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d4d4fu; recomp_jump(c, 0x9d4d54u); return;
}
__attribute__((noinline)) void fn_009d4d54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4d54 RET */
}
__attribute__((noinline)) void fn_009d4d60(X86 *RECOMP_CTX c) {
    {   /* 009d4d60 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4d65u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d4d60u; recomp_jump(c, 0x9d4d65u); return;
}
__attribute__((noinline)) void fn_009d4d65(X86 *RECOMP_CTX c) {
    wr32(0xb4c390u, (uint32_t)(c->r[0]));  /* 009d4d65 MOV dword ptr [0xb4c390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4d6a RET */
}
__attribute__((noinline)) void fn_009d4d70(X86 *RECOMP_CTX c) {
    {   /* 009d4d70 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4d75u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d4d70u; recomp_jump(c, 0x9d4d75u); return;
}
__attribute__((noinline)) void fn_009d4d75(X86 *RECOMP_CTX c) {
    wr32(0xb4c374u, (uint32_t)(c->r[0]));  /* 009d4d75 MOV dword ptr [0xb4c374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4d7a RET */
}
__attribute__((noinline)) void fn_009d4d80(X86 *RECOMP_CTX c) {
    {   /* 009d4d80 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4d85u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d4d80u; recomp_jump(c, 0x9d4d85u); return;
}
__attribute__((noinline)) void fn_009d4d85(X86 *RECOMP_CTX c) {
    wr32(0xb4c38cu, (uint32_t)(c->r[0]));  /* 009d4d85 MOV dword ptr [0xb4c38c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4d8a RET */
}
__attribute__((noinline)) void fn_009d4d90(X86 *RECOMP_CTX c) {
    {   /* 009d4d90 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4d95u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d4d90u; recomp_jump(c, 0x9d4d95u); return;
}
__attribute__((noinline)) void fn_009d4d95(X86 *RECOMP_CTX c) {
    wr32(0xb4c3bcu, (uint32_t)(c->r[0]));  /* 009d4d95 MOV dword ptr [0xb4c3bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4d9a RET */
}
__attribute__((noinline)) void fn_009d4da0(X86 *RECOMP_CTX c) {
    {   /* 009d4da0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4da5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d4da0u; recomp_jump(c, 0x9d4da5u); return;
}
__attribute__((noinline)) void fn_009d4da5(X86 *RECOMP_CTX c) {
    wr32(0xb4c398u, (uint32_t)(c->r[0]));  /* 009d4da5 MOV dword ptr [0xb4c398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4daa RET */
}
__attribute__((noinline)) void fn_009d4db0(X86 *RECOMP_CTX c) {
    {   /* 009d4db0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4db5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d4db0u; recomp_jump(c, 0x9d4db5u); return;
}
__attribute__((noinline)) void fn_009d4db5(X86 *RECOMP_CTX c) {
    wr32(0xb4c370u, (uint32_t)(c->r[0]));  /* 009d4db5 MOV dword ptr [0xb4c370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4dba RET */
}
__attribute__((noinline)) void fn_009d4dc0(X86 *RECOMP_CTX c) {
    {   /* 009d4dc0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4dc5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d4dc0u; recomp_jump(c, 0x9d4dc5u); return;
}
__attribute__((noinline)) void fn_009d4dc5(X86 *RECOMP_CTX c) {
    wr32(0xb4c3c8u, (uint32_t)(c->r[0]));  /* 009d4dc5 MOV dword ptr [0xb4c3c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4dca RET */
}
__attribute__((noinline)) void fn_009d4dd0(X86 *RECOMP_CTX c) {
    {   /* 009d4dd0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4dd5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4dd0u; recomp_jump(c, 0x9d4dd5u); return;
}
__attribute__((noinline)) void fn_009d4dd5(X86 *RECOMP_CTX c) {
    wr32(0xb4c37cu, (uint32_t)(c->r[0]));  /* 009d4dd5 MOV dword ptr [0xb4c37c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4dda RET */
}
__attribute__((noinline)) void fn_009d4de0(X86 *RECOMP_CTX c) {
    {   /* 009d4de0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4de5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d4de0u; recomp_jump(c, 0x9d4de5u); return;
}
__attribute__((noinline)) void fn_009d4de5(X86 *RECOMP_CTX c) {
    wr32(0xb4c384u, (uint32_t)(c->r[0]));  /* 009d4de5 MOV dword ptr [0xb4c384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4dea RET */
}
__attribute__((noinline)) void fn_009d4df0(X86 *RECOMP_CTX c) {
    {   /* 009d4df0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4df5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4df0u; recomp_jump(c, 0x9d4df5u); return;
}
__attribute__((noinline)) void fn_009d4df5(X86 *RECOMP_CTX c) {
    wr32(0xb4c3ccu, (uint32_t)(c->r[0]));  /* 009d4df5 MOV dword ptr [0xb4c3cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4dfa RET */
}
__attribute__((noinline)) void fn_009d4e00(X86 *RECOMP_CTX c) {
    {   /* 009d4e00 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e05u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d4e00u; recomp_jump(c, 0x9d4e05u); return;
}
__attribute__((noinline)) void fn_009d4e05(X86 *RECOMP_CTX c) {
    wr32(0xb4c3acu, (uint32_t)(c->r[0]));  /* 009d4e05 MOV dword ptr [0xb4c3ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e0a RET */
}
__attribute__((noinline)) void fn_009d4e10(X86 *RECOMP_CTX c) {
    {   /* 009d4e10 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e15u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4e10u; recomp_jump(c, 0x9d4e15u); return;
}
__attribute__((noinline)) void fn_009d4e15(X86 *RECOMP_CTX c) {
    wr32(0xb4c380u, (uint32_t)(c->r[0]));  /* 009d4e15 MOV dword ptr [0xb4c380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e1a RET */
}
__attribute__((noinline)) void fn_009d4e20(X86 *RECOMP_CTX c) {
    {   /* 009d4e20 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e25u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d4e20u; recomp_jump(c, 0x9d4e25u); return;
}
__attribute__((noinline)) void fn_009d4e25(X86 *RECOMP_CTX c) {
    wr32(0xb4c3c4u, (uint32_t)(c->r[0]));  /* 009d4e25 MOV dword ptr [0xb4c3c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e2a RET */
}
__attribute__((noinline)) void fn_009d4e30(X86 *RECOMP_CTX c) {
    {   /* 009d4e30 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e35u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d4e30u; recomp_jump(c, 0x9d4e35u); return;
}
__attribute__((noinline)) void fn_009d4e35(X86 *RECOMP_CTX c) {
    wr32(0xb4c378u, (uint32_t)(c->r[0]));  /* 009d4e35 MOV dword ptr [0xb4c378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e3a RET */
}
__attribute__((noinline)) void fn_009d4e40(X86 *RECOMP_CTX c) {
    {   /* 009d4e40 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e45u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4e40u; recomp_jump(c, 0x9d4e45u); return;
}
__attribute__((noinline)) void fn_009d4e45(X86 *RECOMP_CTX c) {
    wr32(0xb4c394u, (uint32_t)(c->r[0]));  /* 009d4e45 MOV dword ptr [0xb4c394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e4a RET */
}
__attribute__((noinline)) void fn_009d4e50(X86 *RECOMP_CTX c) {
    {   /* 009d4e50 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e55u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d4e50u; recomp_jump(c, 0x9d4e55u); return;
}
__attribute__((noinline)) void fn_009d4e55(X86 *RECOMP_CTX c) {
    wr32(0xb4c3a4u, (uint32_t)(c->r[0]));  /* 009d4e55 MOV dword ptr [0xb4c3a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e5a RET */
}
__attribute__((noinline)) void fn_009d4e60(X86 *RECOMP_CTX c) {
    {   /* 009d4e60 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e65u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4e60u; recomp_jump(c, 0x9d4e65u); return;
}
__attribute__((noinline)) void fn_009d4e65(X86 *RECOMP_CTX c) {
    wr32(0xb4c3a0u, (uint32_t)(c->r[0]));  /* 009d4e65 MOV dword ptr [0xb4c3a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e6a RET */
}
__attribute__((noinline)) void fn_009d4e70(X86 *RECOMP_CTX c) {
    {   /* 009d4e70 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e75u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d4e70u; recomp_jump(c, 0x9d4e75u); return;
}
__attribute__((noinline)) void fn_009d4e75(X86 *RECOMP_CTX c) {
    wr32(0xb4c3a8u, (uint32_t)(c->r[0]));  /* 009d4e75 MOV dword ptr [0xb4c3a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e7a RET */
}
__attribute__((noinline)) void fn_009d4e80(X86 *RECOMP_CTX c) {
    {   /* 009d4e80 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e85u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d4e80u; recomp_jump(c, 0x9d4e85u); return;
}
__attribute__((noinline)) void fn_009d4e85(X86 *RECOMP_CTX c) {
    wr32(0xb4c39cu, (uint32_t)(c->r[0]));  /* 009d4e85 MOV dword ptr [0xb4c39c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e8a RET */
}
__attribute__((noinline)) void fn_009d4e90(X86 *RECOMP_CTX c) {
    {   /* 009d4e90 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4e95u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d4e90u; recomp_jump(c, 0x9d4e95u); return;
}
__attribute__((noinline)) void fn_009d4e95(X86 *RECOMP_CTX c) {
    wr32(0xb4c388u, (uint32_t)(c->r[0]));  /* 009d4e95 MOV dword ptr [0xb4c388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4e9a RET */
}
__attribute__((noinline)) void fn_009d4ea0(X86 *RECOMP_CTX c) {
    {   /* 009d4ea0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ea5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d4ea0u; recomp_jump(c, 0x9d4ea5u); return;
}
__attribute__((noinline)) void fn_009d4ea5(X86 *RECOMP_CTX c) {
    wr32(0xb4c3b0u, (uint32_t)(c->r[0]));  /* 009d4ea5 MOV dword ptr [0xb4c3b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4eaa RET */
}
__attribute__((noinline)) void fn_009d4eb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c3c0u;  /* 009d4eb0 MOV ECX,0xb4c3c0 */
    c->eip = 0x9d4eb5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d4eb5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d4ec0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c36cu;  /* 009d4ec0 MOV ECX,0xb4c36c */
    c->eip = 0x9d4ec5u; recomp_jump(c, 0x721d00u); return;  /* 009d4ec5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d4ed0(X86 *RECOMP_CTX c) {
    {   /* 009d4ed0 PUSH 0xb4d93c */
        uint32_t v_ = 0xb4d93cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d4ed5 PUSH 0xa3d4a0 */
        uint32_t v_ = 0xa3d4a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c3b4u;  /* 009d4eda MOV ECX,0xb4c3b4 */
    {   /* 009d4edf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ee4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d4edfu; recomp_jump(c, 0x9d4ee4u); return;
}
__attribute__((noinline)) void fn_009d4ee4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4ee4 RET */
}
__attribute__((noinline)) void fn_009d4ef0(X86 *RECOMP_CTX c) {
    {   /* 009d4ef0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ef5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d4ef0u; recomp_jump(c, 0x9d4ef5u); return;
}
__attribute__((noinline)) void fn_009d4ef5(X86 *RECOMP_CTX c) {
    wr32(0xb4c3f4u, (uint32_t)(c->r[0]));  /* 009d4ef5 MOV dword ptr [0xb4c3f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4efa RET */
}
__attribute__((noinline)) void fn_009d4f00(X86 *RECOMP_CTX c) {
    {   /* 009d4f00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d4f00u; recomp_jump(c, 0x9d4f05u); return;
}
__attribute__((noinline)) void fn_009d4f05(X86 *RECOMP_CTX c) {
    wr32(0xb4c3d8u, (uint32_t)(c->r[0]));  /* 009d4f05 MOV dword ptr [0xb4c3d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f0a RET */
}
__attribute__((noinline)) void fn_009d4f10(X86 *RECOMP_CTX c) {
    {   /* 009d4f10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d4f10u; recomp_jump(c, 0x9d4f15u); return;
}
__attribute__((noinline)) void fn_009d4f15(X86 *RECOMP_CTX c) {
    wr32(0xb4c3f0u, (uint32_t)(c->r[0]));  /* 009d4f15 MOV dword ptr [0xb4c3f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f1a RET */
}
__attribute__((noinline)) void fn_009d4f20(X86 *RECOMP_CTX c) {
    {   /* 009d4f20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d4f20u; recomp_jump(c, 0x9d4f25u); return;
}
__attribute__((noinline)) void fn_009d4f25(X86 *RECOMP_CTX c) {
    wr32(0xb4c418u, (uint32_t)(c->r[0]));  /* 009d4f25 MOV dword ptr [0xb4c418],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f2a RET */
}
__attribute__((noinline)) void fn_009d4f30(X86 *RECOMP_CTX c) {
    {   /* 009d4f30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d4f30u; recomp_jump(c, 0x9d4f35u); return;
}
__attribute__((noinline)) void fn_009d4f35(X86 *RECOMP_CTX c) {
    wr32(0xb4c3fcu, (uint32_t)(c->r[0]));  /* 009d4f35 MOV dword ptr [0xb4c3fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f3a RET */
}
__attribute__((noinline)) void fn_009d4f40(X86 *RECOMP_CTX c) {
    {   /* 009d4f40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d4f40u; recomp_jump(c, 0x9d4f45u); return;
}
__attribute__((noinline)) void fn_009d4f45(X86 *RECOMP_CTX c) {
    wr32(0xb4c3d4u, (uint32_t)(c->r[0]));  /* 009d4f45 MOV dword ptr [0xb4c3d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f4a RET */
}
__attribute__((noinline)) void fn_009d4f50(X86 *RECOMP_CTX c) {
    {   /* 009d4f50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d4f50u; recomp_jump(c, 0x9d4f55u); return;
}
__attribute__((noinline)) void fn_009d4f55(X86 *RECOMP_CTX c) {
    wr32(0xb4c42cu, (uint32_t)(c->r[0]));  /* 009d4f55 MOV dword ptr [0xb4c42c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f5a RET */
}
__attribute__((noinline)) void fn_009d4f60(X86 *RECOMP_CTX c) {
    {   /* 009d4f60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4f60u; recomp_jump(c, 0x9d4f65u); return;
}
__attribute__((noinline)) void fn_009d4f65(X86 *RECOMP_CTX c) {
    wr32(0xb4c3e0u, (uint32_t)(c->r[0]));  /* 009d4f65 MOV dword ptr [0xb4c3e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f6a RET */
}
__attribute__((noinline)) void fn_009d4f70(X86 *RECOMP_CTX c) {
    {   /* 009d4f70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d4f70u; recomp_jump(c, 0x9d4f75u); return;
}
__attribute__((noinline)) void fn_009d4f75(X86 *RECOMP_CTX c) {
    wr32(0xb4c3e8u, (uint32_t)(c->r[0]));  /* 009d4f75 MOV dword ptr [0xb4c3e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f7a RET */
}
__attribute__((noinline)) void fn_009d4f80(X86 *RECOMP_CTX c) {
    {   /* 009d4f80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4f80u; recomp_jump(c, 0x9d4f85u); return;
}
__attribute__((noinline)) void fn_009d4f85(X86 *RECOMP_CTX c) {
    wr32(0xb4c430u, (uint32_t)(c->r[0]));  /* 009d4f85 MOV dword ptr [0xb4c430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f8a RET */
}
__attribute__((noinline)) void fn_009d4f90(X86 *RECOMP_CTX c) {
    {   /* 009d4f90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4f95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d4f90u; recomp_jump(c, 0x9d4f95u); return;
}
__attribute__((noinline)) void fn_009d4f95(X86 *RECOMP_CTX c) {
    wr32(0xb4c410u, (uint32_t)(c->r[0]));  /* 009d4f95 MOV dword ptr [0xb4c410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4f9a RET */
}
__attribute__((noinline)) void fn_009d4fa0(X86 *RECOMP_CTX c) {
    {   /* 009d4fa0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4fa5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4fa0u; recomp_jump(c, 0x9d4fa5u); return;
}
__attribute__((noinline)) void fn_009d4fa5(X86 *RECOMP_CTX c) {
    wr32(0xb4c3e4u, (uint32_t)(c->r[0]));  /* 009d4fa5 MOV dword ptr [0xb4c3e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4faa RET */
}
__attribute__((noinline)) void fn_009d4fb0(X86 *RECOMP_CTX c) {
    {   /* 009d4fb0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4fb5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d4fb0u; recomp_jump(c, 0x9d4fb5u); return;
}
__attribute__((noinline)) void fn_009d4fb5(X86 *RECOMP_CTX c) {
    wr32(0xb4c428u, (uint32_t)(c->r[0]));  /* 009d4fb5 MOV dword ptr [0xb4c428],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4fba RET */
}
__attribute__((noinline)) void fn_009d4fc0(X86 *RECOMP_CTX c) {
    {   /* 009d4fc0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4fc5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d4fc0u; recomp_jump(c, 0x9d4fc5u); return;
}
__attribute__((noinline)) void fn_009d4fc5(X86 *RECOMP_CTX c) {
    wr32(0xb4c3dcu, (uint32_t)(c->r[0]));  /* 009d4fc5 MOV dword ptr [0xb4c3dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4fca RET */
}
__attribute__((noinline)) void fn_009d4fd0(X86 *RECOMP_CTX c) {
    {   /* 009d4fd0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4fd5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4fd0u; recomp_jump(c, 0x9d4fd5u); return;
}
__attribute__((noinline)) void fn_009d4fd5(X86 *RECOMP_CTX c) {
    wr32(0xb4c3f8u, (uint32_t)(c->r[0]));  /* 009d4fd5 MOV dword ptr [0xb4c3f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4fda RET */
}
__attribute__((noinline)) void fn_009d4fe0(X86 *RECOMP_CTX c) {
    {   /* 009d4fe0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4fe5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d4fe0u; recomp_jump(c, 0x9d4fe5u); return;
}
__attribute__((noinline)) void fn_009d4fe5(X86 *RECOMP_CTX c) {
    wr32(0xb4c408u, (uint32_t)(c->r[0]));  /* 009d4fe5 MOV dword ptr [0xb4c408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4fea RET */
}
__attribute__((noinline)) void fn_009d4ff0(X86 *RECOMP_CTX c) {
    {   /* 009d4ff0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4ff5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4ff0u; recomp_jump(c, 0x9d4ff5u); return;
}
__attribute__((noinline)) void fn_009d4ff5(X86 *RECOMP_CTX c) {
    wr32(0xb4c404u, (uint32_t)(c->r[0]));  /* 009d4ff5 MOV dword ptr [0xb4c404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4ffa RET */
}
__attribute__((noinline)) void fn_009d5000(X86 *RECOMP_CTX c) {
    {   /* 009d5000 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5005u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5000u; recomp_jump(c, 0x9d5005u); return;
}
__attribute__((noinline)) void fn_009d5005(X86 *RECOMP_CTX c) {
    wr32(0xb4c40cu, (uint32_t)(c->r[0]));  /* 009d5005 MOV dword ptr [0xb4c40c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d500a RET */
}
__attribute__((noinline)) void fn_009d5010(X86 *RECOMP_CTX c) {
    {   /* 009d5010 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5015u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d5010u; recomp_jump(c, 0x9d5015u); return;
}
__attribute__((noinline)) void fn_009d5015(X86 *RECOMP_CTX c) {
    wr32(0xb4c400u, (uint32_t)(c->r[0]));  /* 009d5015 MOV dword ptr [0xb4c400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d501a RET */
}
__attribute__((noinline)) void fn_009d5020(X86 *RECOMP_CTX c) {
    {   /* 009d5020 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5025u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d5020u; recomp_jump(c, 0x9d5025u); return;
}
__attribute__((noinline)) void fn_009d5025(X86 *RECOMP_CTX c) {
    wr32(0xb4c3ecu, (uint32_t)(c->r[0]));  /* 009d5025 MOV dword ptr [0xb4c3ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d502a RET */
}
__attribute__((noinline)) void fn_009d5030(X86 *RECOMP_CTX c) {
    {   /* 009d5030 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5035u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5030u; recomp_jump(c, 0x9d5035u); return;
}
__attribute__((noinline)) void fn_009d5035(X86 *RECOMP_CTX c) {
    wr32(0xb4c414u, (uint32_t)(c->r[0]));  /* 009d5035 MOV dword ptr [0xb4c414],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d503a RET */
}
__attribute__((noinline)) void fn_009d5040(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c41cu;  /* 009d5040 MOV ECX,0xb4c41c */
    c->eip = 0x9d5045u; recomp_jump(c, 0x6f0c20u); return;  /* 009d5045 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5050(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c3d0u;  /* 009d5050 MOV ECX,0xb4c3d0 */
    c->eip = 0x9d5055u; recomp_jump(c, 0x721d00u); return;  /* 009d5055 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d5060(X86 *RECOMP_CTX c) {
    {   /* 009d5060 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d5065 PUSH 0xa3d4d4 */
        uint32_t v_ = 0xa3d4d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c420u;  /* 009d506a MOV ECX,0xb4c420 */
    {   /* 009d506f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5074u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d506fu; recomp_jump(c, 0x9d5074u); return;
}
__attribute__((noinline)) void fn_009d5074(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5074 RET */
}
__attribute__((noinline)) void fn_009d5080(X86 *RECOMP_CTX c) {
    {   /* 009d5080 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5085u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d5080u; recomp_jump(c, 0x9d5085u); return;
}
__attribute__((noinline)) void fn_009d5085(X86 *RECOMP_CTX c) {
    wr32(0xb4c458u, (uint32_t)(c->r[0]));  /* 009d5085 MOV dword ptr [0xb4c458],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d508a RET */
}
__attribute__((noinline)) void fn_009d5090(X86 *RECOMP_CTX c) {
    {   /* 009d5090 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5095u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d5090u; recomp_jump(c, 0x9d5095u); return;
}
__attribute__((noinline)) void fn_009d5095(X86 *RECOMP_CTX c) {
    wr32(0xb4c43cu, (uint32_t)(c->r[0]));  /* 009d5095 MOV dword ptr [0xb4c43c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d509a RET */
}
__attribute__((noinline)) void fn_009d50a0(X86 *RECOMP_CTX c) {
    {   /* 009d50a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d50a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d50a0u; recomp_jump(c, 0x9d50a5u); return;
}
__attribute__((noinline)) void fn_009d50a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c454u, (uint32_t)(c->r[0]));  /* 009d50a5 MOV dword ptr [0xb4c454],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d50aa RET */
}
__attribute__((noinline)) void fn_009d50b0(X86 *RECOMP_CTX c) {
    {   /* 009d50b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d50b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d50b0u; recomp_jump(c, 0x9d50b5u); return;
}
__attribute__((noinline)) void fn_009d50b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c484u, (uint32_t)(c->r[0]));  /* 009d50b5 MOV dword ptr [0xb4c484],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d50ba RET */
}
__attribute__((noinline)) void fn_009d50c0(X86 *RECOMP_CTX c) {
    {   /* 009d50c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d50c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d50c0u; recomp_jump(c, 0x9d50c5u); return;
}
__attribute__((noinline)) void fn_009d50c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c460u, (uint32_t)(c->r[0]));  /* 009d50c5 MOV dword ptr [0xb4c460],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d50ca RET */
}
__attribute__((noinline)) void fn_009d50d0(X86 *RECOMP_CTX c) {
    {   /* 009d50d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d50d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d50d0u; recomp_jump(c, 0x9d50d5u); return;
}
__attribute__((noinline)) void fn_009d50d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c438u, (uint32_t)(c->r[0]));  /* 009d50d5 MOV dword ptr [0xb4c438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d50da RET */
}
__attribute__((noinline)) void fn_009d50e0(X86 *RECOMP_CTX c) {
    {   /* 009d50e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d50e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d50e0u; recomp_jump(c, 0x9d50e5u); return;
}
__attribute__((noinline)) void fn_009d50e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c490u, (uint32_t)(c->r[0]));  /* 009d50e5 MOV dword ptr [0xb4c490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d50ea RET */
}
__attribute__((noinline)) void fn_009d50f0(X86 *RECOMP_CTX c) {
    {   /* 009d50f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d50f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d50f0u; recomp_jump(c, 0x9d50f5u); return;
}
__attribute__((noinline)) void fn_009d50f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c444u, (uint32_t)(c->r[0]));  /* 009d50f5 MOV dword ptr [0xb4c444],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d50fa RET */
}
__attribute__((noinline)) void fn_009d5100(X86 *RECOMP_CTX c) {
    {   /* 009d5100 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5105u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d5100u; recomp_jump(c, 0x9d5105u); return;
}
__attribute__((noinline)) void fn_009d5105(X86 *RECOMP_CTX c) {
    wr32(0xb4c44cu, (uint32_t)(c->r[0]));  /* 009d5105 MOV dword ptr [0xb4c44c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d510a RET */
}
__attribute__((noinline)) void fn_009d5110(X86 *RECOMP_CTX c) {
    {   /* 009d5110 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5115u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d5110u; recomp_jump(c, 0x9d5115u); return;
}
__attribute__((noinline)) void fn_009d5115(X86 *RECOMP_CTX c) {
    wr32(0xb4c494u, (uint32_t)(c->r[0]));  /* 009d5115 MOV dword ptr [0xb4c494],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d511a RET */
}
__attribute__((noinline)) void fn_009d5120(X86 *RECOMP_CTX c) {
    {   /* 009d5120 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5125u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d5120u; recomp_jump(c, 0x9d5125u); return;
}
__attribute__((noinline)) void fn_009d5125(X86 *RECOMP_CTX c) {
    wr32(0xb4c474u, (uint32_t)(c->r[0]));  /* 009d5125 MOV dword ptr [0xb4c474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d512a RET */
}
__attribute__((noinline)) void fn_009d5130(X86 *RECOMP_CTX c) {
    {   /* 009d5130 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5135u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d5130u; recomp_jump(c, 0x9d5135u); return;
}
__attribute__((noinline)) void fn_009d5135(X86 *RECOMP_CTX c) {
    wr32(0xb4c448u, (uint32_t)(c->r[0]));  /* 009d5135 MOV dword ptr [0xb4c448],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d513a RET */
}
__attribute__((noinline)) void fn_009d5140(X86 *RECOMP_CTX c) {
    {   /* 009d5140 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5145u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d5140u; recomp_jump(c, 0x9d5145u); return;
}
__attribute__((noinline)) void fn_009d5145(X86 *RECOMP_CTX c) {
    wr32(0xb4c48cu, (uint32_t)(c->r[0]));  /* 009d5145 MOV dword ptr [0xb4c48c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d514a RET */
}
__attribute__((noinline)) void fn_009d5150(X86 *RECOMP_CTX c) {
    {   /* 009d5150 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5155u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5150u; recomp_jump(c, 0x9d5155u); return;
}
__attribute__((noinline)) void fn_009d5155(X86 *RECOMP_CTX c) {
    wr32(0xb4c440u, (uint32_t)(c->r[0]));  /* 009d5155 MOV dword ptr [0xb4c440],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d515a RET */
}
__attribute__((noinline)) void fn_009d5160(X86 *RECOMP_CTX c) {
    {   /* 009d5160 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5165u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d5160u; recomp_jump(c, 0x9d5165u); return;
}
__attribute__((noinline)) void fn_009d5165(X86 *RECOMP_CTX c) {
    wr32(0xb4c45cu, (uint32_t)(c->r[0]));  /* 009d5165 MOV dword ptr [0xb4c45c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d516a RET */
}
__attribute__((noinline)) void fn_009d5170(X86 *RECOMP_CTX c) {
    {   /* 009d5170 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5175u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5170u; recomp_jump(c, 0x9d5175u); return;
}
__attribute__((noinline)) void fn_009d5175(X86 *RECOMP_CTX c) {
    wr32(0xb4c46cu, (uint32_t)(c->r[0]));  /* 009d5175 MOV dword ptr [0xb4c46c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d517a RET */
}
__attribute__((noinline)) void fn_009d5180(X86 *RECOMP_CTX c) {
    {   /* 009d5180 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5185u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d5180u; recomp_jump(c, 0x9d5185u); return;
}
__attribute__((noinline)) void fn_009d5185(X86 *RECOMP_CTX c) {
    wr32(0xb4c468u, (uint32_t)(c->r[0]));  /* 009d5185 MOV dword ptr [0xb4c468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d518a RET */
}
__attribute__((noinline)) void fn_009d5190(X86 *RECOMP_CTX c) {
    {   /* 009d5190 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5195u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5190u; recomp_jump(c, 0x9d5195u); return;
}
__attribute__((noinline)) void fn_009d5195(X86 *RECOMP_CTX c) {
    wr32(0xb4c470u, (uint32_t)(c->r[0]));  /* 009d5195 MOV dword ptr [0xb4c470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d519a RET */
}
__attribute__((noinline)) void fn_009d51a0(X86 *RECOMP_CTX c) {
    {   /* 009d51a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d51a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d51a0u; recomp_jump(c, 0x9d51a5u); return;
}
__attribute__((noinline)) void fn_009d51a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c464u, (uint32_t)(c->r[0]));  /* 009d51a5 MOV dword ptr [0xb4c464],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d51aa RET */
}
__attribute__((noinline)) void fn_009d51b0(X86 *RECOMP_CTX c) {
    {   /* 009d51b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d51b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d51b0u; recomp_jump(c, 0x9d51b5u); return;
}
__attribute__((noinline)) void fn_009d51b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c450u, (uint32_t)(c->r[0]));  /* 009d51b5 MOV dword ptr [0xb4c450],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d51ba RET */
}
__attribute__((noinline)) void fn_009d51c0(X86 *RECOMP_CTX c) {
    {   /* 009d51c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d51c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d51c0u; recomp_jump(c, 0x9d51c5u); return;
}
__attribute__((noinline)) void fn_009d51c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c478u, (uint32_t)(c->r[0]));  /* 009d51c5 MOV dword ptr [0xb4c478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d51ca RET */
}
__attribute__((noinline)) void fn_009d51d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c488u;  /* 009d51d0 MOV ECX,0xb4c488 */
    c->eip = 0x9d51d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d51d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d51e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c434u;  /* 009d51e0 MOV ECX,0xb4c434 */
    c->eip = 0x9d51e5u; recomp_jump(c, 0x721d00u); return;  /* 009d51e5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d51f0(X86 *RECOMP_CTX c) {
    {   /* 009d51f0 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d51f5 PUSH 0xa3d4f0 */
        uint32_t v_ = 0xa3d4f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c47cu;  /* 009d51fa MOV ECX,0xb4c47c */
    {   /* 009d51ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5204u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d51ffu; recomp_jump(c, 0x9d5204u); return;
}
__attribute__((noinline)) void fn_009d5204(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5204 RET */
}
__attribute__((noinline)) void fn_009d5210(X86 *RECOMP_CTX c) {
    {   /* 009d5210 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5215u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d5210u; recomp_jump(c, 0x9d5215u); return;
}
__attribute__((noinline)) void fn_009d5215(X86 *RECOMP_CTX c) {
    wr32(0xb4c4bcu, (uint32_t)(c->r[0]));  /* 009d5215 MOV dword ptr [0xb4c4bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d521a RET */
}
__attribute__((noinline)) void fn_009d5220(X86 *RECOMP_CTX c) {
    {   /* 009d5220 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5225u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d5220u; recomp_jump(c, 0x9d5225u); return;
}
__attribute__((noinline)) void fn_009d5225(X86 *RECOMP_CTX c) {
    wr32(0xb4c4a0u, (uint32_t)(c->r[0]));  /* 009d5225 MOV dword ptr [0xb4c4a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d522a RET */
}
__attribute__((noinline)) void fn_009d5230(X86 *RECOMP_CTX c) {
    {   /* 009d5230 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5235u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d5230u; recomp_jump(c, 0x9d5235u); return;
}
__attribute__((noinline)) void fn_009d5235(X86 *RECOMP_CTX c) {
    wr32(0xb4c4b8u, (uint32_t)(c->r[0]));  /* 009d5235 MOV dword ptr [0xb4c4b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d523a RET */
}
__attribute__((noinline)) void fn_009d5240(X86 *RECOMP_CTX c) {
    {   /* 009d5240 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5245u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d5240u; recomp_jump(c, 0x9d5245u); return;
}
__attribute__((noinline)) void fn_009d5245(X86 *RECOMP_CTX c) {
    wr32(0xb4c4e8u, (uint32_t)(c->r[0]));  /* 009d5245 MOV dword ptr [0xb4c4e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d524a RET */
}
__attribute__((noinline)) void fn_009d5250(X86 *RECOMP_CTX c) {
    {   /* 009d5250 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5255u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d5250u; recomp_jump(c, 0x9d5255u); return;
}
__attribute__((noinline)) void fn_009d5255(X86 *RECOMP_CTX c) {
    wr32(0xb4c4c4u, (uint32_t)(c->r[0]));  /* 009d5255 MOV dword ptr [0xb4c4c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d525a RET */
}
__attribute__((noinline)) void fn_009d5260(X86 *RECOMP_CTX c) {
    {   /* 009d5260 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5265u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d5260u; recomp_jump(c, 0x9d5265u); return;
}
__attribute__((noinline)) void fn_009d5265(X86 *RECOMP_CTX c) {
    wr32(0xb4c49cu, (uint32_t)(c->r[0]));  /* 009d5265 MOV dword ptr [0xb4c49c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d526a RET */
}
__attribute__((noinline)) void fn_009d5270(X86 *RECOMP_CTX c) {
    {   /* 009d5270 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5275u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d5270u; recomp_jump(c, 0x9d5275u); return;
}
__attribute__((noinline)) void fn_009d5275(X86 *RECOMP_CTX c) {
    wr32(0xb4c4f4u, (uint32_t)(c->r[0]));  /* 009d5275 MOV dword ptr [0xb4c4f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d527a RET */
}
__attribute__((noinline)) void fn_009d5280(X86 *RECOMP_CTX c) {
    {   /* 009d5280 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5285u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d5280u; recomp_jump(c, 0x9d5285u); return;
}
__attribute__((noinline)) void fn_009d5285(X86 *RECOMP_CTX c) {
    wr32(0xb4c4a8u, (uint32_t)(c->r[0]));  /* 009d5285 MOV dword ptr [0xb4c4a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d528a RET */
}
__attribute__((noinline)) void fn_009d5290(X86 *RECOMP_CTX c) {
    {   /* 009d5290 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5295u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d5290u; recomp_jump(c, 0x9d5295u); return;
}
__attribute__((noinline)) void fn_009d5295(X86 *RECOMP_CTX c) {
    wr32(0xb4c4b0u, (uint32_t)(c->r[0]));  /* 009d5295 MOV dword ptr [0xb4c4b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d529a RET */
}
__attribute__((noinline)) void fn_009d52a0(X86 *RECOMP_CTX c) {
    {   /* 009d52a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d52a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d52a0u; recomp_jump(c, 0x9d52a5u); return;
}
__attribute__((noinline)) void fn_009d52a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c4f8u, (uint32_t)(c->r[0]));  /* 009d52a5 MOV dword ptr [0xb4c4f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d52aa RET */
}
__attribute__((noinline)) void fn_009d52b0(X86 *RECOMP_CTX c) {
    {   /* 009d52b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d52b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d52b0u; recomp_jump(c, 0x9d52b5u); return;
}
__attribute__((noinline)) void fn_009d52b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c4d8u, (uint32_t)(c->r[0]));  /* 009d52b5 MOV dword ptr [0xb4c4d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d52ba RET */
}
__attribute__((noinline)) void fn_009d52c0(X86 *RECOMP_CTX c) {
    {   /* 009d52c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d52c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d52c0u; recomp_jump(c, 0x9d52c5u); return;
}
__attribute__((noinline)) void fn_009d52c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c4acu, (uint32_t)(c->r[0]));  /* 009d52c5 MOV dword ptr [0xb4c4ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d52ca RET */
}
__attribute__((noinline)) void fn_009d52d0(X86 *RECOMP_CTX c) {
    {   /* 009d52d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d52d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d52d0u; recomp_jump(c, 0x9d52d5u); return;
}
__attribute__((noinline)) void fn_009d52d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c4f0u, (uint32_t)(c->r[0]));  /* 009d52d5 MOV dword ptr [0xb4c4f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d52da RET */
}
__attribute__((noinline)) void fn_009d52e0(X86 *RECOMP_CTX c) {
    {   /* 009d52e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d52e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d52e0u; recomp_jump(c, 0x9d52e5u); return;
}
__attribute__((noinline)) void fn_009d52e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c4a4u, (uint32_t)(c->r[0]));  /* 009d52e5 MOV dword ptr [0xb4c4a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d52ea RET */
}
__attribute__((noinline)) void fn_009d52f0(X86 *RECOMP_CTX c) {
    {   /* 009d52f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d52f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d52f0u; recomp_jump(c, 0x9d52f5u); return;
}
__attribute__((noinline)) void fn_009d52f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c4c0u, (uint32_t)(c->r[0]));  /* 009d52f5 MOV dword ptr [0xb4c4c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d52fa RET */
}
__attribute__((noinline)) void fn_009d5300(X86 *RECOMP_CTX c) {
    {   /* 009d5300 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5305u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5300u; recomp_jump(c, 0x9d5305u); return;
}
__attribute__((noinline)) void fn_009d5305(X86 *RECOMP_CTX c) {
    wr32(0xb4c4d0u, (uint32_t)(c->r[0]));  /* 009d5305 MOV dword ptr [0xb4c4d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d530a RET */
}
__attribute__((noinline)) void fn_009d5310(X86 *RECOMP_CTX c) {
    {   /* 009d5310 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5315u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d5310u; recomp_jump(c, 0x9d5315u); return;
}
__attribute__((noinline)) void fn_009d5315(X86 *RECOMP_CTX c) {
    wr32(0xb4c4ccu, (uint32_t)(c->r[0]));  /* 009d5315 MOV dword ptr [0xb4c4cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d531a RET */
}
__attribute__((noinline)) void fn_009d5320(X86 *RECOMP_CTX c) {
    {   /* 009d5320 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5325u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5320u; recomp_jump(c, 0x9d5325u); return;
}
__attribute__((noinline)) void fn_009d5325(X86 *RECOMP_CTX c) {
    wr32(0xb4c4d4u, (uint32_t)(c->r[0]));  /* 009d5325 MOV dword ptr [0xb4c4d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d532a RET */
}
__attribute__((noinline)) void fn_009d5330(X86 *RECOMP_CTX c) {
    {   /* 009d5330 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5335u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d5330u; recomp_jump(c, 0x9d5335u); return;
}
__attribute__((noinline)) void fn_009d5335(X86 *RECOMP_CTX c) {
    wr32(0xb4c4c8u, (uint32_t)(c->r[0]));  /* 009d5335 MOV dword ptr [0xb4c4c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d533a RET */
}
__attribute__((noinline)) void fn_009d5340(X86 *RECOMP_CTX c) {
    {   /* 009d5340 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5345u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d5340u; recomp_jump(c, 0x9d5345u); return;
}
__attribute__((noinline)) void fn_009d5345(X86 *RECOMP_CTX c) {
    wr32(0xb4c4b4u, (uint32_t)(c->r[0]));  /* 009d5345 MOV dword ptr [0xb4c4b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d534a RET */
}
__attribute__((noinline)) void fn_009d5350(X86 *RECOMP_CTX c) {
    {   /* 009d5350 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5355u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5350u; recomp_jump(c, 0x9d5355u); return;
}
__attribute__((noinline)) void fn_009d5355(X86 *RECOMP_CTX c) {
    wr32(0xb4c4dcu, (uint32_t)(c->r[0]));  /* 009d5355 MOV dword ptr [0xb4c4dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d535a RET */
}
__attribute__((noinline)) void fn_009d5360(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c4ecu;  /* 009d5360 MOV ECX,0xb4c4ec */
    c->eip = 0x9d5365u; recomp_jump(c, 0x6f0c20u); return;  /* 009d5365 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5370(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c498u;  /* 009d5370 MOV ECX,0xb4c498 */
    c->eip = 0x9d5375u; recomp_jump(c, 0x721d00u); return;  /* 009d5375 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d5380(X86 *RECOMP_CTX c) {
    {   /* 009d5380 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d5385 PUSH 0xa3d50c */
        uint32_t v_ = 0xa3d50cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c4e0u;  /* 009d538a MOV ECX,0xb4c4e0 */
    {   /* 009d538f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5394u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d538fu; recomp_jump(c, 0x9d5394u); return;
}
__attribute__((noinline)) void fn_009d5394(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5394 RET */
}
__attribute__((noinline)) void fn_009d53a0(X86 *RECOMP_CTX c) {
    {   /* 009d53a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d53a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d53a0u; recomp_jump(c, 0x9d53a5u); return;
}
__attribute__((noinline)) void fn_009d53a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c520u, (uint32_t)(c->r[0]));  /* 009d53a5 MOV dword ptr [0xb4c520],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d53aa RET */
}
__attribute__((noinline)) void fn_009d53b0(X86 *RECOMP_CTX c) {
    {   /* 009d53b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d53b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d53b0u; recomp_jump(c, 0x9d53b5u); return;
}
__attribute__((noinline)) void fn_009d53b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c504u, (uint32_t)(c->r[0]));  /* 009d53b5 MOV dword ptr [0xb4c504],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d53ba RET */
}
__attribute__((noinline)) void fn_009d53c0(X86 *RECOMP_CTX c) {
    {   /* 009d53c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d53c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d53c0u; recomp_jump(c, 0x9d53c5u); return;
}
__attribute__((noinline)) void fn_009d53c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c51cu, (uint32_t)(c->r[0]));  /* 009d53c5 MOV dword ptr [0xb4c51c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d53ca RET */
}
__attribute__((noinline)) void fn_009d53d0(X86 *RECOMP_CTX c) {
    {   /* 009d53d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d53d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d53d0u; recomp_jump(c, 0x9d53d5u); return;
}
__attribute__((noinline)) void fn_009d53d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c54cu, (uint32_t)(c->r[0]));  /* 009d53d5 MOV dword ptr [0xb4c54c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d53da RET */
}
__attribute__((noinline)) void fn_009d53e0(X86 *RECOMP_CTX c) {
    {   /* 009d53e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d53e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d53e0u; recomp_jump(c, 0x9d53e5u); return;
}
__attribute__((noinline)) void fn_009d53e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c528u, (uint32_t)(c->r[0]));  /* 009d53e5 MOV dword ptr [0xb4c528],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d53ea RET */
}
__attribute__((noinline)) void fn_009d53f0(X86 *RECOMP_CTX c) {
    {   /* 009d53f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d53f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d53f0u; recomp_jump(c, 0x9d53f5u); return;
}
__attribute__((noinline)) void fn_009d53f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c500u, (uint32_t)(c->r[0]));  /* 009d53f5 MOV dword ptr [0xb4c500],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d53fa RET */
}
__attribute__((noinline)) void fn_009d5400(X86 *RECOMP_CTX c) {
    {   /* 009d5400 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5405u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d5400u; recomp_jump(c, 0x9d5405u); return;
}
__attribute__((noinline)) void fn_009d5405(X86 *RECOMP_CTX c) {
    wr32(0xb4c558u, (uint32_t)(c->r[0]));  /* 009d5405 MOV dword ptr [0xb4c558],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d540a RET */
}
__attribute__((noinline)) void fn_009d5410(X86 *RECOMP_CTX c) {
    {   /* 009d5410 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5415u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d5410u; recomp_jump(c, 0x9d5415u); return;
}
__attribute__((noinline)) void fn_009d5415(X86 *RECOMP_CTX c) {
    wr32(0xb4c50cu, (uint32_t)(c->r[0]));  /* 009d5415 MOV dword ptr [0xb4c50c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d541a RET */
}
__attribute__((noinline)) void fn_009d5420(X86 *RECOMP_CTX c) {
    {   /* 009d5420 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5425u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d5420u; recomp_jump(c, 0x9d5425u); return;
}
__attribute__((noinline)) void fn_009d5425(X86 *RECOMP_CTX c) {
    wr32(0xb4c514u, (uint32_t)(c->r[0]));  /* 009d5425 MOV dword ptr [0xb4c514],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d542a RET */
}
__attribute__((noinline)) void fn_009d5430(X86 *RECOMP_CTX c) {
    {   /* 009d5430 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5435u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d5430u; recomp_jump(c, 0x9d5435u); return;
}
__attribute__((noinline)) void fn_009d5435(X86 *RECOMP_CTX c) {
    wr32(0xb4c55cu, (uint32_t)(c->r[0]));  /* 009d5435 MOV dword ptr [0xb4c55c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d543a RET */
}
__attribute__((noinline)) void fn_009d5440(X86 *RECOMP_CTX c) {
    {   /* 009d5440 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5445u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d5440u; recomp_jump(c, 0x9d5445u); return;
}
__attribute__((noinline)) void fn_009d5445(X86 *RECOMP_CTX c) {
    wr32(0xb4c53cu, (uint32_t)(c->r[0]));  /* 009d5445 MOV dword ptr [0xb4c53c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d544a RET */
}
__attribute__((noinline)) void fn_009d5450(X86 *RECOMP_CTX c) {
    {   /* 009d5450 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5455u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d5450u; recomp_jump(c, 0x9d5455u); return;
}
__attribute__((noinline)) void fn_009d5455(X86 *RECOMP_CTX c) {
    wr32(0xb4c510u, (uint32_t)(c->r[0]));  /* 009d5455 MOV dword ptr [0xb4c510],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d545a RET */
}
__attribute__((noinline)) void fn_009d5460(X86 *RECOMP_CTX c) {
    {   /* 009d5460 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5465u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d5460u; recomp_jump(c, 0x9d5465u); return;
}
__attribute__((noinline)) void fn_009d5465(X86 *RECOMP_CTX c) {
    wr32(0xb4c554u, (uint32_t)(c->r[0]));  /* 009d5465 MOV dword ptr [0xb4c554],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d546a RET */
}
__attribute__((noinline)) void fn_009d5470(X86 *RECOMP_CTX c) {
    {   /* 009d5470 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5475u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5470u; recomp_jump(c, 0x9d5475u); return;
}
__attribute__((noinline)) void fn_009d5475(X86 *RECOMP_CTX c) {
    wr32(0xb4c508u, (uint32_t)(c->r[0]));  /* 009d5475 MOV dword ptr [0xb4c508],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d547a RET */
}
__attribute__((noinline)) void fn_009d5480(X86 *RECOMP_CTX c) {
    {   /* 009d5480 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5485u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d5480u; recomp_jump(c, 0x9d5485u); return;
}
__attribute__((noinline)) void fn_009d5485(X86 *RECOMP_CTX c) {
    wr32(0xb4c524u, (uint32_t)(c->r[0]));  /* 009d5485 MOV dword ptr [0xb4c524],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d548a RET */
}
__attribute__((noinline)) void fn_009d5490(X86 *RECOMP_CTX c) {
    {   /* 009d5490 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5495u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5490u; recomp_jump(c, 0x9d5495u); return;
}
__attribute__((noinline)) void fn_009d5495(X86 *RECOMP_CTX c) {
    wr32(0xb4c534u, (uint32_t)(c->r[0]));  /* 009d5495 MOV dword ptr [0xb4c534],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d549a RET */
}
__attribute__((noinline)) void fn_009d54a0(X86 *RECOMP_CTX c) {
    {   /* 009d54a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d54a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d54a0u; recomp_jump(c, 0x9d54a5u); return;
}
__attribute__((noinline)) void fn_009d54a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c530u, (uint32_t)(c->r[0]));  /* 009d54a5 MOV dword ptr [0xb4c530],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d54aa RET */
}
__attribute__((noinline)) void fn_009d54b0(X86 *RECOMP_CTX c) {
    {   /* 009d54b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d54b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d54b0u; recomp_jump(c, 0x9d54b5u); return;
}
__attribute__((noinline)) void fn_009d54b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c538u, (uint32_t)(c->r[0]));  /* 009d54b5 MOV dword ptr [0xb4c538],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d54ba RET */
}
__attribute__((noinline)) void fn_009d54c0(X86 *RECOMP_CTX c) {
    {   /* 009d54c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d54c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d54c0u; recomp_jump(c, 0x9d54c5u); return;
}
__attribute__((noinline)) void fn_009d54c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c52cu, (uint32_t)(c->r[0]));  /* 009d54c5 MOV dword ptr [0xb4c52c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d54ca RET */
}
__attribute__((noinline)) void fn_009d54d0(X86 *RECOMP_CTX c) {
    {   /* 009d54d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d54d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d54d0u; recomp_jump(c, 0x9d54d5u); return;
}
__attribute__((noinline)) void fn_009d54d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c518u, (uint32_t)(c->r[0]));  /* 009d54d5 MOV dword ptr [0xb4c518],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d54da RET */
}
__attribute__((noinline)) void fn_009d54e0(X86 *RECOMP_CTX c) {
    {   /* 009d54e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d54e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d54e0u; recomp_jump(c, 0x9d54e5u); return;
}
__attribute__((noinline)) void fn_009d54e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c540u, (uint32_t)(c->r[0]));  /* 009d54e5 MOV dword ptr [0xb4c540],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d54ea RET */
}
__attribute__((noinline)) void fn_009d54f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c550u;  /* 009d54f0 MOV ECX,0xb4c550 */
    c->eip = 0x9d54f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d54f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5500(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c4fcu;  /* 009d5500 MOV ECX,0xb4c4fc */
    c->eip = 0x9d5505u; recomp_jump(c, 0x721d00u); return;  /* 009d5505 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d5510(X86 *RECOMP_CTX c) {
    {   /* 009d5510 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d5515 PUSH 0xa3d528 */
        uint32_t v_ = 0xa3d528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c544u;  /* 009d551a MOV ECX,0xb4c544 */
    {   /* 009d551f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5524u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d551fu; recomp_jump(c, 0x9d5524u); return;
}
__attribute__((noinline)) void fn_009d5524(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5524 RET */
}
__attribute__((noinline)) void fn_009d5530(X86 *RECOMP_CTX c) {
    {   /* 009d5530 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5535u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d5530u; recomp_jump(c, 0x9d5535u); return;
}
__attribute__((noinline)) void fn_009d5535(X86 *RECOMP_CTX c) {
    wr32(0xb4c584u, (uint32_t)(c->r[0]));  /* 009d5535 MOV dword ptr [0xb4c584],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d553a RET */
}
__attribute__((noinline)) void fn_009d5540(X86 *RECOMP_CTX c) {
    {   /* 009d5540 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5545u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d5540u; recomp_jump(c, 0x9d5545u); return;
}
__attribute__((noinline)) void fn_009d5545(X86 *RECOMP_CTX c) {
    wr32(0xb4c568u, (uint32_t)(c->r[0]));  /* 009d5545 MOV dword ptr [0xb4c568],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d554a RET */
}
__attribute__((noinline)) void fn_009d5550(X86 *RECOMP_CTX c) {
    {   /* 009d5550 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5555u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d5550u; recomp_jump(c, 0x9d5555u); return;
}
__attribute__((noinline)) void fn_009d5555(X86 *RECOMP_CTX c) {
    wr32(0xb4c580u, (uint32_t)(c->r[0]));  /* 009d5555 MOV dword ptr [0xb4c580],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d555a RET */
}
__attribute__((noinline)) void fn_009d5560(X86 *RECOMP_CTX c) {
    {   /* 009d5560 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5565u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d5560u; recomp_jump(c, 0x9d5565u); return;
}
__attribute__((noinline)) void fn_009d5565(X86 *RECOMP_CTX c) {
    wr32(0xb4c5b0u, (uint32_t)(c->r[0]));  /* 009d5565 MOV dword ptr [0xb4c5b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d556a RET */
}
__attribute__((noinline)) void fn_009d5570(X86 *RECOMP_CTX c) {
    {   /* 009d5570 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5575u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d5570u; recomp_jump(c, 0x9d5575u); return;
}
__attribute__((noinline)) void fn_009d5575(X86 *RECOMP_CTX c) {
    wr32(0xb4c58cu, (uint32_t)(c->r[0]));  /* 009d5575 MOV dword ptr [0xb4c58c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d557a RET */
}
__attribute__((noinline)) void fn_009d5580(X86 *RECOMP_CTX c) {
    {   /* 009d5580 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5585u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d5580u; recomp_jump(c, 0x9d5585u); return;
}
__attribute__((noinline)) void fn_009d5585(X86 *RECOMP_CTX c) {
    wr32(0xb4c564u, (uint32_t)(c->r[0]));  /* 009d5585 MOV dword ptr [0xb4c564],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d558a RET */
}
__attribute__((noinline)) void fn_009d5590(X86 *RECOMP_CTX c) {
    {   /* 009d5590 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5595u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d5590u; recomp_jump(c, 0x9d5595u); return;
}
__attribute__((noinline)) void fn_009d5595(X86 *RECOMP_CTX c) {
    wr32(0xb4c5bcu, (uint32_t)(c->r[0]));  /* 009d5595 MOV dword ptr [0xb4c5bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d559a RET */
}
__attribute__((noinline)) void fn_009d55a0(X86 *RECOMP_CTX c) {
    {   /* 009d55a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d55a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d55a0u; recomp_jump(c, 0x9d55a5u); return;
}
__attribute__((noinline)) void fn_009d55a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c570u, (uint32_t)(c->r[0]));  /* 009d55a5 MOV dword ptr [0xb4c570],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d55aa RET */
}
__attribute__((noinline)) void fn_009d55b0(X86 *RECOMP_CTX c) {
    {   /* 009d55b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d55b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d55b0u; recomp_jump(c, 0x9d55b5u); return;
}
__attribute__((noinline)) void fn_009d55b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c578u, (uint32_t)(c->r[0]));  /* 009d55b5 MOV dword ptr [0xb4c578],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d55ba RET */
}
__attribute__((noinline)) void fn_009d55c0(X86 *RECOMP_CTX c) {
    {   /* 009d55c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d55c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d55c0u; recomp_jump(c, 0x9d55c5u); return;
}
__attribute__((noinline)) void fn_009d55c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5c0u, (uint32_t)(c->r[0]));  /* 009d55c5 MOV dword ptr [0xb4c5c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d55ca RET */
}
__attribute__((noinline)) void fn_009d55d0(X86 *RECOMP_CTX c) {
    {   /* 009d55d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d55d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d55d0u; recomp_jump(c, 0x9d55d5u); return;
}
__attribute__((noinline)) void fn_009d55d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5a0u, (uint32_t)(c->r[0]));  /* 009d55d5 MOV dword ptr [0xb4c5a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d55da RET */
}
__attribute__((noinline)) void fn_009d55e0(X86 *RECOMP_CTX c) {
    {   /* 009d55e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d55e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d55e0u; recomp_jump(c, 0x9d55e5u); return;
}
__attribute__((noinline)) void fn_009d55e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c574u, (uint32_t)(c->r[0]));  /* 009d55e5 MOV dword ptr [0xb4c574],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d55ea RET */
}
__attribute__((noinline)) void fn_009d55f0(X86 *RECOMP_CTX c) {
    {   /* 009d55f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d55f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d55f0u; recomp_jump(c, 0x9d55f5u); return;
}
__attribute__((noinline)) void fn_009d55f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5b8u, (uint32_t)(c->r[0]));  /* 009d55f5 MOV dword ptr [0xb4c5b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d55fa RET */
}
__attribute__((noinline)) void fn_009d5600(X86 *RECOMP_CTX c) {
    {   /* 009d5600 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5605u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5600u; recomp_jump(c, 0x9d5605u); return;
}
__attribute__((noinline)) void fn_009d5605(X86 *RECOMP_CTX c) {
    wr32(0xb4c56cu, (uint32_t)(c->r[0]));  /* 009d5605 MOV dword ptr [0xb4c56c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d560a RET */
}
__attribute__((noinline)) void fn_009d5610(X86 *RECOMP_CTX c) {
    {   /* 009d5610 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5615u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d5610u; recomp_jump(c, 0x9d5615u); return;
}
__attribute__((noinline)) void fn_009d5615(X86 *RECOMP_CTX c) {
    wr32(0xb4c588u, (uint32_t)(c->r[0]));  /* 009d5615 MOV dword ptr [0xb4c588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d561a RET */
}
__attribute__((noinline)) void fn_009d5620(X86 *RECOMP_CTX c) {
    {   /* 009d5620 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5625u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5620u; recomp_jump(c, 0x9d5625u); return;
}
__attribute__((noinline)) void fn_009d5625(X86 *RECOMP_CTX c) {
    wr32(0xb4c598u, (uint32_t)(c->r[0]));  /* 009d5625 MOV dword ptr [0xb4c598],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d562a RET */
}
__attribute__((noinline)) void fn_009d5630(X86 *RECOMP_CTX c) {
    {   /* 009d5630 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5635u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d5630u; recomp_jump(c, 0x9d5635u); return;
}
__attribute__((noinline)) void fn_009d5635(X86 *RECOMP_CTX c) {
    wr32(0xb4c594u, (uint32_t)(c->r[0]));  /* 009d5635 MOV dword ptr [0xb4c594],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d563a RET */
}
__attribute__((noinline)) void fn_009d5640(X86 *RECOMP_CTX c) {
    {   /* 009d5640 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5645u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5640u; recomp_jump(c, 0x9d5645u); return;
}
__attribute__((noinline)) void fn_009d5645(X86 *RECOMP_CTX c) {
    wr32(0xb4c59cu, (uint32_t)(c->r[0]));  /* 009d5645 MOV dword ptr [0xb4c59c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d564a RET */
}
__attribute__((noinline)) void fn_009d5650(X86 *RECOMP_CTX c) {
    {   /* 009d5650 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5655u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d5650u; recomp_jump(c, 0x9d5655u); return;
}
__attribute__((noinline)) void fn_009d5655(X86 *RECOMP_CTX c) {
    wr32(0xb4c590u, (uint32_t)(c->r[0]));  /* 009d5655 MOV dword ptr [0xb4c590],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d565a RET */
}
__attribute__((noinline)) void fn_009d5660(X86 *RECOMP_CTX c) {
    {   /* 009d5660 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5665u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d5660u; recomp_jump(c, 0x9d5665u); return;
}
__attribute__((noinline)) void fn_009d5665(X86 *RECOMP_CTX c) {
    wr32(0xb4c57cu, (uint32_t)(c->r[0]));  /* 009d5665 MOV dword ptr [0xb4c57c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d566a RET */
}
__attribute__((noinline)) void fn_009d5670(X86 *RECOMP_CTX c) {
    {   /* 009d5670 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5675u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5670u; recomp_jump(c, 0x9d5675u); return;
}
__attribute__((noinline)) void fn_009d5675(X86 *RECOMP_CTX c) {
    wr32(0xb4c5a4u, (uint32_t)(c->r[0]));  /* 009d5675 MOV dword ptr [0xb4c5a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d567a RET */
}
__attribute__((noinline)) void fn_009d5680(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c5b4u;  /* 009d5680 MOV ECX,0xb4c5b4 */
    c->eip = 0x9d5685u; recomp_jump(c, 0x6f0c20u); return;  /* 009d5685 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5690(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c560u;  /* 009d5690 MOV ECX,0xb4c560 */
    c->eip = 0x9d5695u; recomp_jump(c, 0x721d00u); return;  /* 009d5695 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d56a0(X86 *RECOMP_CTX c) {
    {   /* 009d56a0 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d56a5 PUSH 0xa3d540 */
        uint32_t v_ = 0xa3d540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c5a8u;  /* 009d56aa MOV ECX,0xb4c5a8 */
    {   /* 009d56af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d56b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d56afu; recomp_jump(c, 0x9d56b4u); return;
}
__attribute__((noinline)) void fn_009d56b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d56b4 RET */
}
__attribute__((noinline)) void fn_009d56c0(X86 *RECOMP_CTX c) {
    {   /* 009d56c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d56c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d56c0u; recomp_jump(c, 0x9d56c5u); return;
}
__attribute__((noinline)) void fn_009d56c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5e8u, (uint32_t)(c->r[0]));  /* 009d56c5 MOV dword ptr [0xb4c5e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d56ca RET */
}
__attribute__((noinline)) void fn_009d56d0(X86 *RECOMP_CTX c) {
    {   /* 009d56d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d56d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d56d0u; recomp_jump(c, 0x9d56d5u); return;
}
__attribute__((noinline)) void fn_009d56d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5ccu, (uint32_t)(c->r[0]));  /* 009d56d5 MOV dword ptr [0xb4c5cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d56da RET */
}
__attribute__((noinline)) void fn_009d56e0(X86 *RECOMP_CTX c) {
    {   /* 009d56e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d56e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d56e0u; recomp_jump(c, 0x9d56e5u); return;
}
__attribute__((noinline)) void fn_009d56e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5e4u, (uint32_t)(c->r[0]));  /* 009d56e5 MOV dword ptr [0xb4c5e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d56ea RET */
}
__attribute__((noinline)) void fn_009d56f0(X86 *RECOMP_CTX c) {
    {   /* 009d56f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d56f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d56f0u; recomp_jump(c, 0x9d56f5u); return;
}
__attribute__((noinline)) void fn_009d56f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c614u, (uint32_t)(c->r[0]));  /* 009d56f5 MOV dword ptr [0xb4c614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d56fa RET */
}
__attribute__((noinline)) void fn_009d5700(X86 *RECOMP_CTX c) {
    {   /* 009d5700 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5705u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d5700u; recomp_jump(c, 0x9d5705u); return;
}
__attribute__((noinline)) void fn_009d5705(X86 *RECOMP_CTX c) {
    wr32(0xb4c5f0u, (uint32_t)(c->r[0]));  /* 009d5705 MOV dword ptr [0xb4c5f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d570a RET */
}
__attribute__((noinline)) void fn_009d5710(X86 *RECOMP_CTX c) {
    {   /* 009d5710 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5715u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d5710u; recomp_jump(c, 0x9d5715u); return;
}
__attribute__((noinline)) void fn_009d5715(X86 *RECOMP_CTX c) {
    wr32(0xb4c5c8u, (uint32_t)(c->r[0]));  /* 009d5715 MOV dword ptr [0xb4c5c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d571a RET */
}
__attribute__((noinline)) void fn_009d5720(X86 *RECOMP_CTX c) {
    {   /* 009d5720 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5725u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d5720u; recomp_jump(c, 0x9d5725u); return;
}
__attribute__((noinline)) void fn_009d5725(X86 *RECOMP_CTX c) {
    wr32(0xb4c620u, (uint32_t)(c->r[0]));  /* 009d5725 MOV dword ptr [0xb4c620],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d572a RET */
}
__attribute__((noinline)) void fn_009d5730(X86 *RECOMP_CTX c) {
    {   /* 009d5730 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5735u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d5730u; recomp_jump(c, 0x9d5735u); return;
}
__attribute__((noinline)) void fn_009d5735(X86 *RECOMP_CTX c) {
    wr32(0xb4c5d4u, (uint32_t)(c->r[0]));  /* 009d5735 MOV dword ptr [0xb4c5d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d573a RET */
}
__attribute__((noinline)) void fn_009d5740(X86 *RECOMP_CTX c) {
    {   /* 009d5740 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5745u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d5740u; recomp_jump(c, 0x9d5745u); return;
}
__attribute__((noinline)) void fn_009d5745(X86 *RECOMP_CTX c) {
    wr32(0xb4c5dcu, (uint32_t)(c->r[0]));  /* 009d5745 MOV dword ptr [0xb4c5dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d574a RET */
}
__attribute__((noinline)) void fn_009d5750(X86 *RECOMP_CTX c) {
    {   /* 009d5750 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5755u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d5750u; recomp_jump(c, 0x9d5755u); return;
}
__attribute__((noinline)) void fn_009d5755(X86 *RECOMP_CTX c) {
    wr32(0xb4c624u, (uint32_t)(c->r[0]));  /* 009d5755 MOV dword ptr [0xb4c624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d575a RET */
}
__attribute__((noinline)) void fn_009d5760(X86 *RECOMP_CTX c) {
    {   /* 009d5760 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5765u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d5760u; recomp_jump(c, 0x9d5765u); return;
}
__attribute__((noinline)) void fn_009d5765(X86 *RECOMP_CTX c) {
    wr32(0xb4c604u, (uint32_t)(c->r[0]));  /* 009d5765 MOV dword ptr [0xb4c604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d576a RET */
}
__attribute__((noinline)) void fn_009d5770(X86 *RECOMP_CTX c) {
    {   /* 009d5770 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5775u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d5770u; recomp_jump(c, 0x9d5775u); return;
}
__attribute__((noinline)) void fn_009d5775(X86 *RECOMP_CTX c) {
    wr32(0xb4c5d8u, (uint32_t)(c->r[0]));  /* 009d5775 MOV dword ptr [0xb4c5d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d577a RET */
}
__attribute__((noinline)) void fn_009d5780(X86 *RECOMP_CTX c) {
    {   /* 009d5780 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5785u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d5780u; recomp_jump(c, 0x9d5785u); return;
}
__attribute__((noinline)) void fn_009d5785(X86 *RECOMP_CTX c) {
    wr32(0xb4c61cu, (uint32_t)(c->r[0]));  /* 009d5785 MOV dword ptr [0xb4c61c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d578a RET */
}
__attribute__((noinline)) void fn_009d5790(X86 *RECOMP_CTX c) {
    {   /* 009d5790 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5795u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5790u; recomp_jump(c, 0x9d5795u); return;
}
__attribute__((noinline)) void fn_009d5795(X86 *RECOMP_CTX c) {
    wr32(0xb4c5d0u, (uint32_t)(c->r[0]));  /* 009d5795 MOV dword ptr [0xb4c5d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d579a RET */
}
__attribute__((noinline)) void fn_009d57a0(X86 *RECOMP_CTX c) {
    {   /* 009d57a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d57a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d57a0u; recomp_jump(c, 0x9d57a5u); return;
}
__attribute__((noinline)) void fn_009d57a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5ecu, (uint32_t)(c->r[0]));  /* 009d57a5 MOV dword ptr [0xb4c5ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d57aa RET */
}
__attribute__((noinline)) void fn_009d57b0(X86 *RECOMP_CTX c) {
    {   /* 009d57b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d57b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d57b0u; recomp_jump(c, 0x9d57b5u); return;
}
__attribute__((noinline)) void fn_009d57b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5fcu, (uint32_t)(c->r[0]));  /* 009d57b5 MOV dword ptr [0xb4c5fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d57ba RET */
}
__attribute__((noinline)) void fn_009d57c0(X86 *RECOMP_CTX c) {
    {   /* 009d57c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d57c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d57c0u; recomp_jump(c, 0x9d57c5u); return;
}
__attribute__((noinline)) void fn_009d57c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5f8u, (uint32_t)(c->r[0]));  /* 009d57c5 MOV dword ptr [0xb4c5f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d57ca RET */
}
__attribute__((noinline)) void fn_009d57d0(X86 *RECOMP_CTX c) {
    {   /* 009d57d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d57d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d57d0u; recomp_jump(c, 0x9d57d5u); return;
}
__attribute__((noinline)) void fn_009d57d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c600u, (uint32_t)(c->r[0]));  /* 009d57d5 MOV dword ptr [0xb4c600],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d57da RET */
}
__attribute__((noinline)) void fn_009d57e0(X86 *RECOMP_CTX c) {
    {   /* 009d57e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d57e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d57e0u; recomp_jump(c, 0x9d57e5u); return;
}
__attribute__((noinline)) void fn_009d57e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5f4u, (uint32_t)(c->r[0]));  /* 009d57e5 MOV dword ptr [0xb4c5f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d57ea RET */
}
__attribute__((noinline)) void fn_009d57f0(X86 *RECOMP_CTX c) {
    {   /* 009d57f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d57f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d57f0u; recomp_jump(c, 0x9d57f5u); return;
}
__attribute__((noinline)) void fn_009d57f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c5e0u, (uint32_t)(c->r[0]));  /* 009d57f5 MOV dword ptr [0xb4c5e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d57fa RET */
}
__attribute__((noinline)) void fn_009d5800(X86 *RECOMP_CTX c) {
    {   /* 009d5800 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5805u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5800u; recomp_jump(c, 0x9d5805u); return;
}
__attribute__((noinline)) void fn_009d5805(X86 *RECOMP_CTX c) {
    wr32(0xb4c608u, (uint32_t)(c->r[0]));  /* 009d5805 MOV dword ptr [0xb4c608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d580a RET */
}
__attribute__((noinline)) void fn_009d5810(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c618u;  /* 009d5810 MOV ECX,0xb4c618 */
    c->eip = 0x9d5815u; recomp_jump(c, 0x6f0c20u); return;  /* 009d5815 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5820(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c5c4u;  /* 009d5820 MOV ECX,0xb4c5c4 */
    c->eip = 0x9d5825u; recomp_jump(c, 0x721d00u); return;  /* 009d5825 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d5830(X86 *RECOMP_CTX c) {
    {   /* 009d5830 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d5835 PUSH 0xa3d560 */
        uint32_t v_ = 0xa3d560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c60cu;  /* 009d583a MOV ECX,0xb4c60c */
    {   /* 009d583f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5844u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d583fu; recomp_jump(c, 0x9d5844u); return;
}
__attribute__((noinline)) void fn_009d5844(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5844 RET */
}
__attribute__((noinline)) void fn_009d5850(X86 *RECOMP_CTX c) {
    {   /* 009d5850 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5855u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d5850u; recomp_jump(c, 0x9d5855u); return;
}
__attribute__((noinline)) void fn_009d5855(X86 *RECOMP_CTX c) {
    wr32(0xb4c64cu, (uint32_t)(c->r[0]));  /* 009d5855 MOV dword ptr [0xb4c64c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d585a RET */
}
__attribute__((noinline)) void fn_009d5860(X86 *RECOMP_CTX c) {
    {   /* 009d5860 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5865u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d5860u; recomp_jump(c, 0x9d5865u); return;
}
__attribute__((noinline)) void fn_009d5865(X86 *RECOMP_CTX c) {
    wr32(0xb4c630u, (uint32_t)(c->r[0]));  /* 009d5865 MOV dword ptr [0xb4c630],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d586a RET */
}
__attribute__((noinline)) void fn_009d5870(X86 *RECOMP_CTX c) {
    {   /* 009d5870 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5875u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d5870u; recomp_jump(c, 0x9d5875u); return;
}
__attribute__((noinline)) void fn_009d5875(X86 *RECOMP_CTX c) {
    wr32(0xb4c648u, (uint32_t)(c->r[0]));  /* 009d5875 MOV dword ptr [0xb4c648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d587a RET */
}
__attribute__((noinline)) void fn_009d5880(X86 *RECOMP_CTX c) {
    {   /* 009d5880 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5885u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d5880u; recomp_jump(c, 0x9d5885u); return;
}
__attribute__((noinline)) void fn_009d5885(X86 *RECOMP_CTX c) {
    wr32(0xb4c678u, (uint32_t)(c->r[0]));  /* 009d5885 MOV dword ptr [0xb4c678],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d588a RET */
}
__attribute__((noinline)) void fn_009d5890(X86 *RECOMP_CTX c) {
    {   /* 009d5890 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5895u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d5890u; recomp_jump(c, 0x9d5895u); return;
}
__attribute__((noinline)) void fn_009d5895(X86 *RECOMP_CTX c) {
    wr32(0xb4c654u, (uint32_t)(c->r[0]));  /* 009d5895 MOV dword ptr [0xb4c654],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d589a RET */
}
__attribute__((noinline)) void fn_009d58a0(X86 *RECOMP_CTX c) {
    {   /* 009d58a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d58a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d58a0u; recomp_jump(c, 0x9d58a5u); return;
}
__attribute__((noinline)) void fn_009d58a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c62cu, (uint32_t)(c->r[0]));  /* 009d58a5 MOV dword ptr [0xb4c62c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d58aa RET */
}
__attribute__((noinline)) void fn_009d58b0(X86 *RECOMP_CTX c) {
    {   /* 009d58b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d58b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d58b0u; recomp_jump(c, 0x9d58b5u); return;
}
__attribute__((noinline)) void fn_009d58b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c684u, (uint32_t)(c->r[0]));  /* 009d58b5 MOV dword ptr [0xb4c684],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d58ba RET */
}
__attribute__((noinline)) void fn_009d58c0(X86 *RECOMP_CTX c) {
    {   /* 009d58c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d58c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d58c0u; recomp_jump(c, 0x9d58c5u); return;
}
__attribute__((noinline)) void fn_009d58c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c638u, (uint32_t)(c->r[0]));  /* 009d58c5 MOV dword ptr [0xb4c638],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d58ca RET */
}
__attribute__((noinline)) void fn_009d58d0(X86 *RECOMP_CTX c) {
    {   /* 009d58d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d58d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d58d0u; recomp_jump(c, 0x9d58d5u); return;
}
__attribute__((noinline)) void fn_009d58d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c640u, (uint32_t)(c->r[0]));  /* 009d58d5 MOV dword ptr [0xb4c640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d58da RET */
}
__attribute__((noinline)) void fn_009d58e0(X86 *RECOMP_CTX c) {
    {   /* 009d58e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d58e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d58e0u; recomp_jump(c, 0x9d58e5u); return;
}
__attribute__((noinline)) void fn_009d58e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c688u, (uint32_t)(c->r[0]));  /* 009d58e5 MOV dword ptr [0xb4c688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d58ea RET */
}
__attribute__((noinline)) void fn_009d58f0(X86 *RECOMP_CTX c) {
    {   /* 009d58f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d58f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d58f0u; recomp_jump(c, 0x9d58f5u); return;
}
__attribute__((noinline)) void fn_009d58f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c668u, (uint32_t)(c->r[0]));  /* 009d58f5 MOV dword ptr [0xb4c668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d58fa RET */
}
__attribute__((noinline)) void fn_009d5900(X86 *RECOMP_CTX c) {
    {   /* 009d5900 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5905u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d5900u; recomp_jump(c, 0x9d5905u); return;
}
__attribute__((noinline)) void fn_009d5905(X86 *RECOMP_CTX c) {
    wr32(0xb4c63cu, (uint32_t)(c->r[0]));  /* 009d5905 MOV dword ptr [0xb4c63c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d590a RET */
}
__attribute__((noinline)) void fn_009d5910(X86 *RECOMP_CTX c) {
    {   /* 009d5910 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5915u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d5910u; recomp_jump(c, 0x9d5915u); return;
}
__attribute__((noinline)) void fn_009d5915(X86 *RECOMP_CTX c) {
    wr32(0xb4c680u, (uint32_t)(c->r[0]));  /* 009d5915 MOV dword ptr [0xb4c680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d591a RET */
}
__attribute__((noinline)) void fn_009d5920(X86 *RECOMP_CTX c) {
    {   /* 009d5920 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5925u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5920u; recomp_jump(c, 0x9d5925u); return;
}
__attribute__((noinline)) void fn_009d5925(X86 *RECOMP_CTX c) {
    wr32(0xb4c634u, (uint32_t)(c->r[0]));  /* 009d5925 MOV dword ptr [0xb4c634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d592a RET */
}
__attribute__((noinline)) void fn_009d5930(X86 *RECOMP_CTX c) {
    {   /* 009d5930 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5935u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d5930u; recomp_jump(c, 0x9d5935u); return;
}
__attribute__((noinline)) void fn_009d5935(X86 *RECOMP_CTX c) {
    wr32(0xb4c650u, (uint32_t)(c->r[0]));  /* 009d5935 MOV dword ptr [0xb4c650],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d593a RET */
}
__attribute__((noinline)) void fn_009d5940(X86 *RECOMP_CTX c) {
    {   /* 009d5940 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5945u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5940u; recomp_jump(c, 0x9d5945u); return;
}
__attribute__((noinline)) void fn_009d5945(X86 *RECOMP_CTX c) {
    wr32(0xb4c660u, (uint32_t)(c->r[0]));  /* 009d5945 MOV dword ptr [0xb4c660],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d594a RET */
}
__attribute__((noinline)) void fn_009d5950(X86 *RECOMP_CTX c) {
    {   /* 009d5950 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5955u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d5950u; recomp_jump(c, 0x9d5955u); return;
}
__attribute__((noinline)) void fn_009d5955(X86 *RECOMP_CTX c) {
    wr32(0xb4c65cu, (uint32_t)(c->r[0]));  /* 009d5955 MOV dword ptr [0xb4c65c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d595a RET */
}
__attribute__((noinline)) void fn_009d5960(X86 *RECOMP_CTX c) {
    {   /* 009d5960 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5965u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5960u; recomp_jump(c, 0x9d5965u); return;
}
__attribute__((noinline)) void fn_009d5965(X86 *RECOMP_CTX c) {
    wr32(0xb4c664u, (uint32_t)(c->r[0]));  /* 009d5965 MOV dword ptr [0xb4c664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d596a RET */
}
__attribute__((noinline)) void fn_009d5970(X86 *RECOMP_CTX c) {
    {   /* 009d5970 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5975u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d5970u; recomp_jump(c, 0x9d5975u); return;
}
__attribute__((noinline)) void fn_009d5975(X86 *RECOMP_CTX c) {
    wr32(0xb4c658u, (uint32_t)(c->r[0]));  /* 009d5975 MOV dword ptr [0xb4c658],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d597a RET */
}
__attribute__((noinline)) void fn_009d5980(X86 *RECOMP_CTX c) {
    {   /* 009d5980 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5985u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d5980u; recomp_jump(c, 0x9d5985u); return;
}
__attribute__((noinline)) void fn_009d5985(X86 *RECOMP_CTX c) {
    wr32(0xb4c644u, (uint32_t)(c->r[0]));  /* 009d5985 MOV dword ptr [0xb4c644],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d598a RET */
}
__attribute__((noinline)) void fn_009d5990(X86 *RECOMP_CTX c) {
    {   /* 009d5990 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5995u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5990u; recomp_jump(c, 0x9d5995u); return;
}
__attribute__((noinline)) void fn_009d5995(X86 *RECOMP_CTX c) {
    wr32(0xb4c66cu, (uint32_t)(c->r[0]));  /* 009d5995 MOV dword ptr [0xb4c66c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d599a RET */
}
__attribute__((noinline)) void fn_009d59a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c67cu;  /* 009d59a0 MOV ECX,0xb4c67c */
    c->eip = 0x9d59a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d59a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d59b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c628u;  /* 009d59b0 MOV ECX,0xb4c628 */
    c->eip = 0x9d59b5u; recomp_jump(c, 0x721d00u); return;  /* 009d59b5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d59c0(X86 *RECOMP_CTX c) {
    {   /* 009d59c0 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d59c5 PUSH 0xa3d580 */
        uint32_t v_ = 0xa3d580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c670u;  /* 009d59ca MOV ECX,0xb4c670 */
    {   /* 009d59cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d59d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d59cfu; recomp_jump(c, 0x9d59d4u); return;
}
__attribute__((noinline)) void fn_009d59d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d59d4 RET */
}
__attribute__((noinline)) void fn_009d59e0(X86 *RECOMP_CTX c) {
    {   /* 009d59e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d59e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d59e0u; recomp_jump(c, 0x9d59e5u); return;
}
__attribute__((noinline)) void fn_009d59e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c6b0u, (uint32_t)(c->r[0]));  /* 009d59e5 MOV dword ptr [0xb4c6b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d59ea RET */
}
__attribute__((noinline)) void fn_009d59f0(X86 *RECOMP_CTX c) {
    {   /* 009d59f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d59f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d59f0u; recomp_jump(c, 0x9d59f5u); return;
}
__attribute__((noinline)) void fn_009d59f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c694u, (uint32_t)(c->r[0]));  /* 009d59f5 MOV dword ptr [0xb4c694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d59fa RET */
}
__attribute__((noinline)) void fn_009d5a00(X86 *RECOMP_CTX c) {
    {   /* 009d5a00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d5a00u; recomp_jump(c, 0x9d5a05u); return;
}
__attribute__((noinline)) void fn_009d5a05(X86 *RECOMP_CTX c) {
    wr32(0xb4c6acu, (uint32_t)(c->r[0]));  /* 009d5a05 MOV dword ptr [0xb4c6ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a0a RET */
}
__attribute__((noinline)) void fn_009d5a10(X86 *RECOMP_CTX c) {
    {   /* 009d5a10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d5a10u; recomp_jump(c, 0x9d5a15u); return;
}
__attribute__((noinline)) void fn_009d5a15(X86 *RECOMP_CTX c) {
    wr32(0xb4c6dcu, (uint32_t)(c->r[0]));  /* 009d5a15 MOV dword ptr [0xb4c6dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a1a RET */
}
__attribute__((noinline)) void fn_009d5a20(X86 *RECOMP_CTX c) {
    {   /* 009d5a20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d5a20u; recomp_jump(c, 0x9d5a25u); return;
}
__attribute__((noinline)) void fn_009d5a25(X86 *RECOMP_CTX c) {
    wr32(0xb4c6b8u, (uint32_t)(c->r[0]));  /* 009d5a25 MOV dword ptr [0xb4c6b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a2a RET */
}
__attribute__((noinline)) void fn_009d5a30(X86 *RECOMP_CTX c) {
    {   /* 009d5a30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d5a30u; recomp_jump(c, 0x9d5a35u); return;
}
__attribute__((noinline)) void fn_009d5a35(X86 *RECOMP_CTX c) {
    wr32(0xb4c690u, (uint32_t)(c->r[0]));  /* 009d5a35 MOV dword ptr [0xb4c690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a3a RET */
}
__attribute__((noinline)) void fn_009d5a40(X86 *RECOMP_CTX c) {
    {   /* 009d5a40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d5a40u; recomp_jump(c, 0x9d5a45u); return;
}
__attribute__((noinline)) void fn_009d5a45(X86 *RECOMP_CTX c) {
    wr32(0xb4c6e8u, (uint32_t)(c->r[0]));  /* 009d5a45 MOV dword ptr [0xb4c6e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a4a RET */
}
__attribute__((noinline)) void fn_009d5a50(X86 *RECOMP_CTX c) {
    {   /* 009d5a50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d5a50u; recomp_jump(c, 0x9d5a55u); return;
}
__attribute__((noinline)) void fn_009d5a55(X86 *RECOMP_CTX c) {
    wr32(0xb4c69cu, (uint32_t)(c->r[0]));  /* 009d5a55 MOV dword ptr [0xb4c69c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a5a RET */
}
__attribute__((noinline)) void fn_009d5a60(X86 *RECOMP_CTX c) {
    {   /* 009d5a60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d5a60u; recomp_jump(c, 0x9d5a65u); return;
}
__attribute__((noinline)) void fn_009d5a65(X86 *RECOMP_CTX c) {
    wr32(0xb4c6a4u, (uint32_t)(c->r[0]));  /* 009d5a65 MOV dword ptr [0xb4c6a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a6a RET */
}
__attribute__((noinline)) void fn_009d5a70(X86 *RECOMP_CTX c) {
    {   /* 009d5a70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d5a70u; recomp_jump(c, 0x9d5a75u); return;
}
__attribute__((noinline)) void fn_009d5a75(X86 *RECOMP_CTX c) {
    wr32(0xb4c6ecu, (uint32_t)(c->r[0]));  /* 009d5a75 MOV dword ptr [0xb4c6ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a7a RET */
}
__attribute__((noinline)) void fn_009d5a80(X86 *RECOMP_CTX c) {
    {   /* 009d5a80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d5a80u; recomp_jump(c, 0x9d5a85u); return;
}
__attribute__((noinline)) void fn_009d5a85(X86 *RECOMP_CTX c) {
    wr32(0xb4c6ccu, (uint32_t)(c->r[0]));  /* 009d5a85 MOV dword ptr [0xb4c6cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a8a RET */
}
__attribute__((noinline)) void fn_009d5a90(X86 *RECOMP_CTX c) {
    {   /* 009d5a90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5a95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d5a90u; recomp_jump(c, 0x9d5a95u); return;
}
__attribute__((noinline)) void fn_009d5a95(X86 *RECOMP_CTX c) {
    wr32(0xb4c6a0u, (uint32_t)(c->r[0]));  /* 009d5a95 MOV dword ptr [0xb4c6a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5a9a RET */
}
__attribute__((noinline)) void fn_009d5aa0(X86 *RECOMP_CTX c) {
    {   /* 009d5aa0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5aa5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d5aa0u; recomp_jump(c, 0x9d5aa5u); return;
}
__attribute__((noinline)) void fn_009d5aa5(X86 *RECOMP_CTX c) {
    wr32(0xb4c6e4u, (uint32_t)(c->r[0]));  /* 009d5aa5 MOV dword ptr [0xb4c6e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5aaa RET */
}
__attribute__((noinline)) void fn_009d5ab0(X86 *RECOMP_CTX c) {
    {   /* 009d5ab0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ab5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5ab0u; recomp_jump(c, 0x9d5ab5u); return;
}
__attribute__((noinline)) void fn_009d5ab5(X86 *RECOMP_CTX c) {
    wr32(0xb4c698u, (uint32_t)(c->r[0]));  /* 009d5ab5 MOV dword ptr [0xb4c698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5aba RET */
}
__attribute__((noinline)) void fn_009d5ac0(X86 *RECOMP_CTX c) {
    {   /* 009d5ac0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ac5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d5ac0u; recomp_jump(c, 0x9d5ac5u); return;
}
__attribute__((noinline)) void fn_009d5ac5(X86 *RECOMP_CTX c) {
    wr32(0xb4c6b4u, (uint32_t)(c->r[0]));  /* 009d5ac5 MOV dword ptr [0xb4c6b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5aca RET */
}
__attribute__((noinline)) void fn_009d5ad0(X86 *RECOMP_CTX c) {
    {   /* 009d5ad0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ad5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5ad0u; recomp_jump(c, 0x9d5ad5u); return;
}
__attribute__((noinline)) void fn_009d5ad5(X86 *RECOMP_CTX c) {
    wr32(0xb4c6c4u, (uint32_t)(c->r[0]));  /* 009d5ad5 MOV dword ptr [0xb4c6c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5ada RET */
}
__attribute__((noinline)) void fn_009d5ae0(X86 *RECOMP_CTX c) {
    {   /* 009d5ae0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ae5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d5ae0u; recomp_jump(c, 0x9d5ae5u); return;
}
__attribute__((noinline)) void fn_009d5ae5(X86 *RECOMP_CTX c) {
    wr32(0xb4c6c0u, (uint32_t)(c->r[0]));  /* 009d5ae5 MOV dword ptr [0xb4c6c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5aea RET */
}
__attribute__((noinline)) void fn_009d5af0(X86 *RECOMP_CTX c) {
    {   /* 009d5af0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5af5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5af0u; recomp_jump(c, 0x9d5af5u); return;
}
__attribute__((noinline)) void fn_009d5af5(X86 *RECOMP_CTX c) {
    wr32(0xb4c6c8u, (uint32_t)(c->r[0]));  /* 009d5af5 MOV dword ptr [0xb4c6c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5afa RET */
}
__attribute__((noinline)) void fn_009d5b00(X86 *RECOMP_CTX c) {
    {   /* 009d5b00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5b05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d5b00u; recomp_jump(c, 0x9d5b05u); return;
}
__attribute__((noinline)) void fn_009d5b05(X86 *RECOMP_CTX c) {
    wr32(0xb4c6bcu, (uint32_t)(c->r[0]));  /* 009d5b05 MOV dword ptr [0xb4c6bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5b0a RET */
}
__attribute__((noinline)) void fn_009d5b10(X86 *RECOMP_CTX c) {
    {   /* 009d5b10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5b15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d5b10u; recomp_jump(c, 0x9d5b15u); return;
}
__attribute__((noinline)) void fn_009d5b15(X86 *RECOMP_CTX c) {
    wr32(0xb4c6a8u, (uint32_t)(c->r[0]));  /* 009d5b15 MOV dword ptr [0xb4c6a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5b1a RET */
}
__attribute__((noinline)) void fn_009d5b20(X86 *RECOMP_CTX c) {
    {   /* 009d5b20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5b25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5b20u; recomp_jump(c, 0x9d5b25u); return;
}
__attribute__((noinline)) void fn_009d5b25(X86 *RECOMP_CTX c) {
    wr32(0xb4c6d0u, (uint32_t)(c->r[0]));  /* 009d5b25 MOV dword ptr [0xb4c6d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5b2a RET */
}
__attribute__((noinline)) void fn_009d5b30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c6e0u;  /* 009d5b30 MOV ECX,0xb4c6e0 */
    c->eip = 0x9d5b35u; recomp_jump(c, 0x6f0c20u); return;  /* 009d5b35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5b40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c68cu;  /* 009d5b40 MOV ECX,0xb4c68c */
    c->eip = 0x9d5b45u; recomp_jump(c, 0x721d00u); return;  /* 009d5b45 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d5b50(X86 *RECOMP_CTX c) {
    {   /* 009d5b50 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d5b55 PUSH 0xa3d59c */
        uint32_t v_ = 0xa3d59cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c6d4u;  /* 009d5b5a MOV ECX,0xb4c6d4 */
    {   /* 009d5b5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5b64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d5b5fu; recomp_jump(c, 0x9d5b64u); return;
}
__attribute__((noinline)) void fn_009d5b64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5b64 RET */
}
__attribute__((noinline)) void fn_009d5b70(X86 *RECOMP_CTX c) {
    {   /* 009d5b70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5b75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d5b70u; recomp_jump(c, 0x9d5b75u); return;
}
__attribute__((noinline)) void fn_009d5b75(X86 *RECOMP_CTX c) {
    wr32(0xb4c714u, (uint32_t)(c->r[0]));  /* 009d5b75 MOV dword ptr [0xb4c714],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5b7a RET */
}
__attribute__((noinline)) void fn_009d5b80(X86 *RECOMP_CTX c) {
    {   /* 009d5b80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5b85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d5b80u; recomp_jump(c, 0x9d5b85u); return;
}
__attribute__((noinline)) void fn_009d5b85(X86 *RECOMP_CTX c) {
    wr32(0xb4c6f8u, (uint32_t)(c->r[0]));  /* 009d5b85 MOV dword ptr [0xb4c6f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5b8a RET */
}
__attribute__((noinline)) void fn_009d5b90(X86 *RECOMP_CTX c) {
    {   /* 009d5b90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5b95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d5b90u; recomp_jump(c, 0x9d5b95u); return;
}
__attribute__((noinline)) void fn_009d5b95(X86 *RECOMP_CTX c) {
    wr32(0xb4c710u, (uint32_t)(c->r[0]));  /* 009d5b95 MOV dword ptr [0xb4c710],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5b9a RET */
}
__attribute__((noinline)) void fn_009d5ba0(X86 *RECOMP_CTX c) {
    {   /* 009d5ba0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ba5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d5ba0u; recomp_jump(c, 0x9d5ba5u); return;
}
__attribute__((noinline)) void fn_009d5ba5(X86 *RECOMP_CTX c) {
    wr32(0xb4c740u, (uint32_t)(c->r[0]));  /* 009d5ba5 MOV dword ptr [0xb4c740],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5baa RET */
}
__attribute__((noinline)) void fn_009d5bb0(X86 *RECOMP_CTX c) {
    {   /* 009d5bb0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5bb5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d5bb0u; recomp_jump(c, 0x9d5bb5u); return;
}
__attribute__((noinline)) void fn_009d5bb5(X86 *RECOMP_CTX c) {
    wr32(0xb4c71cu, (uint32_t)(c->r[0]));  /* 009d5bb5 MOV dword ptr [0xb4c71c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5bba RET */
}
__attribute__((noinline)) void fn_009d5bc0(X86 *RECOMP_CTX c) {
    {   /* 009d5bc0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5bc5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d5bc0u; recomp_jump(c, 0x9d5bc5u); return;
}
__attribute__((noinline)) void fn_009d5bc5(X86 *RECOMP_CTX c) {
    wr32(0xb4c6f4u, (uint32_t)(c->r[0]));  /* 009d5bc5 MOV dword ptr [0xb4c6f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5bca RET */
}
__attribute__((noinline)) void fn_009d5bd0(X86 *RECOMP_CTX c) {
    {   /* 009d5bd0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5bd5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d5bd0u; recomp_jump(c, 0x9d5bd5u); return;
}
__attribute__((noinline)) void fn_009d5bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4c74cu, (uint32_t)(c->r[0]));  /* 009d5bd5 MOV dword ptr [0xb4c74c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5bda RET */
}
__attribute__((noinline)) void fn_009d5be0(X86 *RECOMP_CTX c) {
    {   /* 009d5be0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5be5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d5be0u; recomp_jump(c, 0x9d5be5u); return;
}
__attribute__((noinline)) void fn_009d5be5(X86 *RECOMP_CTX c) {
    wr32(0xb4c700u, (uint32_t)(c->r[0]));  /* 009d5be5 MOV dword ptr [0xb4c700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5bea RET */
}
__attribute__((noinline)) void fn_009d5bf0(X86 *RECOMP_CTX c) {
    {   /* 009d5bf0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5bf5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d5bf0u; recomp_jump(c, 0x9d5bf5u); return;
}
__attribute__((noinline)) void fn_009d5bf5(X86 *RECOMP_CTX c) {
    wr32(0xb4c708u, (uint32_t)(c->r[0]));  /* 009d5bf5 MOV dword ptr [0xb4c708],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5bfa RET */
}
__attribute__((noinline)) void fn_009d5c00(X86 *RECOMP_CTX c) {
    {   /* 009d5c00 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c05u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d5c00u; recomp_jump(c, 0x9d5c05u); return;
}
__attribute__((noinline)) void fn_009d5c05(X86 *RECOMP_CTX c) {
    wr32(0xb4c750u, (uint32_t)(c->r[0]));  /* 009d5c05 MOV dword ptr [0xb4c750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c0a RET */
}
__attribute__((noinline)) void fn_009d5c10(X86 *RECOMP_CTX c) {
    {   /* 009d5c10 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c15u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d5c10u; recomp_jump(c, 0x9d5c15u); return;
}
__attribute__((noinline)) void fn_009d5c15(X86 *RECOMP_CTX c) {
    wr32(0xb4c730u, (uint32_t)(c->r[0]));  /* 009d5c15 MOV dword ptr [0xb4c730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c1a RET */
}
__attribute__((noinline)) void fn_009d5c20(X86 *RECOMP_CTX c) {
    {   /* 009d5c20 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c25u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d5c20u; recomp_jump(c, 0x9d5c25u); return;
}
__attribute__((noinline)) void fn_009d5c25(X86 *RECOMP_CTX c) {
    wr32(0xb4c704u, (uint32_t)(c->r[0]));  /* 009d5c25 MOV dword ptr [0xb4c704],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c2a RET */
}
__attribute__((noinline)) void fn_009d5c30(X86 *RECOMP_CTX c) {
    {   /* 009d5c30 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c35u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d5c30u; recomp_jump(c, 0x9d5c35u); return;
}
__attribute__((noinline)) void fn_009d5c35(X86 *RECOMP_CTX c) {
    wr32(0xb4c748u, (uint32_t)(c->r[0]));  /* 009d5c35 MOV dword ptr [0xb4c748],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c3a RET */
}
__attribute__((noinline)) void fn_009d5c40(X86 *RECOMP_CTX c) {
    {   /* 009d5c40 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c45u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5c40u; recomp_jump(c, 0x9d5c45u); return;
}
__attribute__((noinline)) void fn_009d5c45(X86 *RECOMP_CTX c) {
    wr32(0xb4c6fcu, (uint32_t)(c->r[0]));  /* 009d5c45 MOV dword ptr [0xb4c6fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c4a RET */
}
__attribute__((noinline)) void fn_009d5c50(X86 *RECOMP_CTX c) {
    {   /* 009d5c50 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c55u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d5c50u; recomp_jump(c, 0x9d5c55u); return;
}
__attribute__((noinline)) void fn_009d5c55(X86 *RECOMP_CTX c) {
    wr32(0xb4c718u, (uint32_t)(c->r[0]));  /* 009d5c55 MOV dword ptr [0xb4c718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c5a RET */
}
__attribute__((noinline)) void fn_009d5c60(X86 *RECOMP_CTX c) {
    {   /* 009d5c60 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c65u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5c60u; recomp_jump(c, 0x9d5c65u); return;
}
__attribute__((noinline)) void fn_009d5c65(X86 *RECOMP_CTX c) {
    wr32(0xb4c728u, (uint32_t)(c->r[0]));  /* 009d5c65 MOV dword ptr [0xb4c728],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c6a RET */
}
__attribute__((noinline)) void fn_009d5c70(X86 *RECOMP_CTX c) {
    {   /* 009d5c70 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c75u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d5c70u; recomp_jump(c, 0x9d5c75u); return;
}
__attribute__((noinline)) void fn_009d5c75(X86 *RECOMP_CTX c) {
    wr32(0xb4c724u, (uint32_t)(c->r[0]));  /* 009d5c75 MOV dword ptr [0xb4c724],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c7a RET */
}
__attribute__((noinline)) void fn_009d5c80(X86 *RECOMP_CTX c) {
    {   /* 009d5c80 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c85u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5c80u; recomp_jump(c, 0x9d5c85u); return;
}
__attribute__((noinline)) void fn_009d5c85(X86 *RECOMP_CTX c) {
    wr32(0xb4c72cu, (uint32_t)(c->r[0]));  /* 009d5c85 MOV dword ptr [0xb4c72c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c8a RET */
}
__attribute__((noinline)) void fn_009d5c90(X86 *RECOMP_CTX c) {
    {   /* 009d5c90 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5c95u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d5c90u; recomp_jump(c, 0x9d5c95u); return;
}
__attribute__((noinline)) void fn_009d5c95(X86 *RECOMP_CTX c) {
    wr32(0xb4c720u, (uint32_t)(c->r[0]));  /* 009d5c95 MOV dword ptr [0xb4c720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5c9a RET */
}
__attribute__((noinline)) void fn_009d5ca0(X86 *RECOMP_CTX c) {
    {   /* 009d5ca0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ca5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d5ca0u; recomp_jump(c, 0x9d5ca5u); return;
}
__attribute__((noinline)) void fn_009d5ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4c70cu, (uint32_t)(c->r[0]));  /* 009d5ca5 MOV dword ptr [0xb4c70c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5caa RET */
}
__attribute__((noinline)) void fn_009d5cb0(X86 *RECOMP_CTX c) {
    {   /* 009d5cb0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5cb5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5cb0u; recomp_jump(c, 0x9d5cb5u); return;
}
__attribute__((noinline)) void fn_009d5cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4c734u, (uint32_t)(c->r[0]));  /* 009d5cb5 MOV dword ptr [0xb4c734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5cba RET */
}
__attribute__((noinline)) void fn_009d5cc0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c744u;  /* 009d5cc0 MOV ECX,0xb4c744 */
    c->eip = 0x9d5cc5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d5cc5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5cd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c6f0u;  /* 009d5cd0 MOV ECX,0xb4c6f0 */
    c->eip = 0x9d5cd5u; recomp_jump(c, 0x721d00u); return;  /* 009d5cd5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d5ce0(X86 *RECOMP_CTX c) {
    {   /* 009d5ce0 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d5ce5 PUSH 0xa3d5bc */
        uint32_t v_ = 0xa3d5bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c738u;  /* 009d5cea MOV ECX,0xb4c738 */
    {   /* 009d5cef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5cf4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d5cefu; recomp_jump(c, 0x9d5cf4u); return;
}
__attribute__((noinline)) void fn_009d5cf4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5cf4 RET */
}
__attribute__((noinline)) void fn_009d5d00(X86 *RECOMP_CTX c) {
    {   /* 009d5d00 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d05u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d5d00u; recomp_jump(c, 0x9d5d05u); return;
}
__attribute__((noinline)) void fn_009d5d05(X86 *RECOMP_CTX c) {
    wr32(0xb4c778u, (uint32_t)(c->r[0]));  /* 009d5d05 MOV dword ptr [0xb4c778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d0a RET */
}
__attribute__((noinline)) void fn_009d5d10(X86 *RECOMP_CTX c) {
    {   /* 009d5d10 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d15u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d5d10u; recomp_jump(c, 0x9d5d15u); return;
}
__attribute__((noinline)) void fn_009d5d15(X86 *RECOMP_CTX c) {
    wr32(0xb4c75cu, (uint32_t)(c->r[0]));  /* 009d5d15 MOV dword ptr [0xb4c75c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d1a RET */
}
__attribute__((noinline)) void fn_009d5d20(X86 *RECOMP_CTX c) {
    {   /* 009d5d20 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d25u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d5d20u; recomp_jump(c, 0x9d5d25u); return;
}
__attribute__((noinline)) void fn_009d5d25(X86 *RECOMP_CTX c) {
    wr32(0xb4c774u, (uint32_t)(c->r[0]));  /* 009d5d25 MOV dword ptr [0xb4c774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d2a RET */
}
__attribute__((noinline)) void fn_009d5d30(X86 *RECOMP_CTX c) {
    {   /* 009d5d30 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d35u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d5d30u; recomp_jump(c, 0x9d5d35u); return;
}
__attribute__((noinline)) void fn_009d5d35(X86 *RECOMP_CTX c) {
    wr32(0xb4c7a4u, (uint32_t)(c->r[0]));  /* 009d5d35 MOV dword ptr [0xb4c7a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d3a RET */
}
__attribute__((noinline)) void fn_009d5d40(X86 *RECOMP_CTX c) {
    {   /* 009d5d40 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d45u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d5d40u; recomp_jump(c, 0x9d5d45u); return;
}
__attribute__((noinline)) void fn_009d5d45(X86 *RECOMP_CTX c) {
    wr32(0xb4c780u, (uint32_t)(c->r[0]));  /* 009d5d45 MOV dword ptr [0xb4c780],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d4a RET */
}
__attribute__((noinline)) void fn_009d5d50(X86 *RECOMP_CTX c) {
    {   /* 009d5d50 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d55u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d5d50u; recomp_jump(c, 0x9d5d55u); return;
}
__attribute__((noinline)) void fn_009d5d55(X86 *RECOMP_CTX c) {
    wr32(0xb4c758u, (uint32_t)(c->r[0]));  /* 009d5d55 MOV dword ptr [0xb4c758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d5a RET */
}
__attribute__((noinline)) void fn_009d5d60(X86 *RECOMP_CTX c) {
    {   /* 009d5d60 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d65u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d5d60u; recomp_jump(c, 0x9d5d65u); return;
}
__attribute__((noinline)) void fn_009d5d65(X86 *RECOMP_CTX c) {
    wr32(0xb4c7b0u, (uint32_t)(c->r[0]));  /* 009d5d65 MOV dword ptr [0xb4c7b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d6a RET */
}
__attribute__((noinline)) void fn_009d5d70(X86 *RECOMP_CTX c) {
    {   /* 009d5d70 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d75u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d5d70u; recomp_jump(c, 0x9d5d75u); return;
}
__attribute__((noinline)) void fn_009d5d75(X86 *RECOMP_CTX c) {
    wr32(0xb4c764u, (uint32_t)(c->r[0]));  /* 009d5d75 MOV dword ptr [0xb4c764],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d7a RET */
}
__attribute__((noinline)) void fn_009d5d80(X86 *RECOMP_CTX c) {
    {   /* 009d5d80 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d85u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d5d80u; recomp_jump(c, 0x9d5d85u); return;
}
__attribute__((noinline)) void fn_009d5d85(X86 *RECOMP_CTX c) {
    wr32(0xb4c76cu, (uint32_t)(c->r[0]));  /* 009d5d85 MOV dword ptr [0xb4c76c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d8a RET */
}
__attribute__((noinline)) void fn_009d5d90(X86 *RECOMP_CTX c) {
    {   /* 009d5d90 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5d95u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d5d90u; recomp_jump(c, 0x9d5d95u); return;
}
__attribute__((noinline)) void fn_009d5d95(X86 *RECOMP_CTX c) {
    wr32(0xb4c7b4u, (uint32_t)(c->r[0]));  /* 009d5d95 MOV dword ptr [0xb4c7b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5d9a RET */
}
__attribute__((noinline)) void fn_009d5da0(X86 *RECOMP_CTX c) {
    {   /* 009d5da0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5da5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d5da0u; recomp_jump(c, 0x9d5da5u); return;
}
__attribute__((noinline)) void fn_009d5da5(X86 *RECOMP_CTX c) {
    wr32(0xb4c794u, (uint32_t)(c->r[0]));  /* 009d5da5 MOV dword ptr [0xb4c794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5daa RET */
}
__attribute__((noinline)) void fn_009d5db0(X86 *RECOMP_CTX c) {
    {   /* 009d5db0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5db5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d5db0u; recomp_jump(c, 0x9d5db5u); return;
}
__attribute__((noinline)) void fn_009d5db5(X86 *RECOMP_CTX c) {
    wr32(0xb4c768u, (uint32_t)(c->r[0]));  /* 009d5db5 MOV dword ptr [0xb4c768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5dba RET */
}
__attribute__((noinline)) void fn_009d5dc0(X86 *RECOMP_CTX c) {
    {   /* 009d5dc0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5dc5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d5dc0u; recomp_jump(c, 0x9d5dc5u); return;
}
__attribute__((noinline)) void fn_009d5dc5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7acu, (uint32_t)(c->r[0]));  /* 009d5dc5 MOV dword ptr [0xb4c7ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5dca RET */
}
__attribute__((noinline)) void fn_009d5dd0(X86 *RECOMP_CTX c) {
    {   /* 009d5dd0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5dd5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5dd0u; recomp_jump(c, 0x9d5dd5u); return;
}
__attribute__((noinline)) void fn_009d5dd5(X86 *RECOMP_CTX c) {
    wr32(0xb4c760u, (uint32_t)(c->r[0]));  /* 009d5dd5 MOV dword ptr [0xb4c760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5dda RET */
}
__attribute__((noinline)) void fn_009d5de0(X86 *RECOMP_CTX c) {
    {   /* 009d5de0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5de5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d5de0u; recomp_jump(c, 0x9d5de5u); return;
}
__attribute__((noinline)) void fn_009d5de5(X86 *RECOMP_CTX c) {
    wr32(0xb4c77cu, (uint32_t)(c->r[0]));  /* 009d5de5 MOV dword ptr [0xb4c77c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5dea RET */
}
__attribute__((noinline)) void fn_009d5df0(X86 *RECOMP_CTX c) {
    {   /* 009d5df0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5df5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5df0u; recomp_jump(c, 0x9d5df5u); return;
}
__attribute__((noinline)) void fn_009d5df5(X86 *RECOMP_CTX c) {
    wr32(0xb4c78cu, (uint32_t)(c->r[0]));  /* 009d5df5 MOV dword ptr [0xb4c78c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5dfa RET */
}
__attribute__((noinline)) void fn_009d5e00(X86 *RECOMP_CTX c) {
    {   /* 009d5e00 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5e05u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d5e00u; recomp_jump(c, 0x9d5e05u); return;
}
__attribute__((noinline)) void fn_009d5e05(X86 *RECOMP_CTX c) {
    wr32(0xb4c788u, (uint32_t)(c->r[0]));  /* 009d5e05 MOV dword ptr [0xb4c788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5e0a RET */
}
__attribute__((noinline)) void fn_009d5e10(X86 *RECOMP_CTX c) {
    {   /* 009d5e10 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5e15u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5e10u; recomp_jump(c, 0x9d5e15u); return;
}
__attribute__((noinline)) void fn_009d5e15(X86 *RECOMP_CTX c) {
    wr32(0xb4c790u, (uint32_t)(c->r[0]));  /* 009d5e15 MOV dword ptr [0xb4c790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5e1a RET */
}
__attribute__((noinline)) void fn_009d5e20(X86 *RECOMP_CTX c) {
    {   /* 009d5e20 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5e25u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d5e20u; recomp_jump(c, 0x9d5e25u); return;
}
__attribute__((noinline)) void fn_009d5e25(X86 *RECOMP_CTX c) {
    wr32(0xb4c784u, (uint32_t)(c->r[0]));  /* 009d5e25 MOV dword ptr [0xb4c784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5e2a RET */
}
__attribute__((noinline)) void fn_009d5e30(X86 *RECOMP_CTX c) {
    {   /* 009d5e30 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5e35u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d5e30u; recomp_jump(c, 0x9d5e35u); return;
}
__attribute__((noinline)) void fn_009d5e35(X86 *RECOMP_CTX c) {
    wr32(0xb4c770u, (uint32_t)(c->r[0]));  /* 009d5e35 MOV dword ptr [0xb4c770],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5e3a RET */
}
__attribute__((noinline)) void fn_009d5e40(X86 *RECOMP_CTX c) {
    {   /* 009d5e40 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5e45u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5e40u; recomp_jump(c, 0x9d5e45u); return;
}
__attribute__((noinline)) void fn_009d5e45(X86 *RECOMP_CTX c) {
    wr32(0xb4c798u, (uint32_t)(c->r[0]));  /* 009d5e45 MOV dword ptr [0xb4c798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5e4a RET */
}
__attribute__((noinline)) void fn_009d5e50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c7a8u;  /* 009d5e50 MOV ECX,0xb4c7a8 */
    c->eip = 0x9d5e55u; recomp_jump(c, 0x6f0c20u); return;  /* 009d5e55 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5e60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c754u;  /* 009d5e60 MOV ECX,0xb4c754 */
    c->eip = 0x9d5e65u; recomp_jump(c, 0x721d00u); return;  /* 009d5e65 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d5e70(X86 *RECOMP_CTX c) {
    {   /* 009d5e70 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d5e75 PUSH 0xa3d5dc */
        uint32_t v_ = 0xa3d5dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c79cu;  /* 009d5e7a MOV ECX,0xb4c79c */
    {   /* 009d5e7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5e84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d5e7fu; recomp_jump(c, 0x9d5e84u); return;
}
__attribute__((noinline)) void fn_009d5e84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5e84 RET */
}
__attribute__((noinline)) void fn_009d5e90(X86 *RECOMP_CTX c) {
    {   /* 009d5e90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5e95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d5e90u; recomp_jump(c, 0x9d5e95u); return;
}
__attribute__((noinline)) void fn_009d5e95(X86 *RECOMP_CTX c) {
    wr32(0xb4c7dcu, (uint32_t)(c->r[0]));  /* 009d5e95 MOV dword ptr [0xb4c7dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5e9a RET */
}
__attribute__((noinline)) void fn_009d5ea0(X86 *RECOMP_CTX c) {
    {   /* 009d5ea0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ea5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d5ea0u; recomp_jump(c, 0x9d5ea5u); return;
}
__attribute__((noinline)) void fn_009d5ea5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7c0u, (uint32_t)(c->r[0]));  /* 009d5ea5 MOV dword ptr [0xb4c7c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5eaa RET */
}
__attribute__((noinline)) void fn_009d5eb0(X86 *RECOMP_CTX c) {
    {   /* 009d5eb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5eb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d5eb0u; recomp_jump(c, 0x9d5eb5u); return;
}
__attribute__((noinline)) void fn_009d5eb5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7d8u, (uint32_t)(c->r[0]));  /* 009d5eb5 MOV dword ptr [0xb4c7d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5eba RET */
}
__attribute__((noinline)) void fn_009d5ec0(X86 *RECOMP_CTX c) {
    {   /* 009d5ec0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ec5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d5ec0u; recomp_jump(c, 0x9d5ec5u); return;
}
__attribute__((noinline)) void fn_009d5ec5(X86 *RECOMP_CTX c) {
    wr32(0xb4c808u, (uint32_t)(c->r[0]));  /* 009d5ec5 MOV dword ptr [0xb4c808],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5eca RET */
}
__attribute__((noinline)) void fn_009d5ed0(X86 *RECOMP_CTX c) {
    {   /* 009d5ed0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ed5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d5ed0u; recomp_jump(c, 0x9d5ed5u); return;
}
__attribute__((noinline)) void fn_009d5ed5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7e4u, (uint32_t)(c->r[0]));  /* 009d5ed5 MOV dword ptr [0xb4c7e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5eda RET */
}
__attribute__((noinline)) void fn_009d5ee0(X86 *RECOMP_CTX c) {
    {   /* 009d5ee0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ee5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d5ee0u; recomp_jump(c, 0x9d5ee5u); return;
}
__attribute__((noinline)) void fn_009d5ee5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7bcu, (uint32_t)(c->r[0]));  /* 009d5ee5 MOV dword ptr [0xb4c7bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5eea RET */
}
__attribute__((noinline)) void fn_009d5ef0(X86 *RECOMP_CTX c) {
    {   /* 009d5ef0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5ef5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d5ef0u; recomp_jump(c, 0x9d5ef5u); return;
}
__attribute__((noinline)) void fn_009d5ef5(X86 *RECOMP_CTX c) {
    wr32(0xb4c814u, (uint32_t)(c->r[0]));  /* 009d5ef5 MOV dword ptr [0xb4c814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5efa RET */
}
__attribute__((noinline)) void fn_009d5f00(X86 *RECOMP_CTX c) {
    {   /* 009d5f00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d5f00u; recomp_jump(c, 0x9d5f05u); return;
}
__attribute__((noinline)) void fn_009d5f05(X86 *RECOMP_CTX c) {
    wr32(0xb4c7c8u, (uint32_t)(c->r[0]));  /* 009d5f05 MOV dword ptr [0xb4c7c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f0a RET */
}
__attribute__((noinline)) void fn_009d5f10(X86 *RECOMP_CTX c) {
    {   /* 009d5f10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d5f10u; recomp_jump(c, 0x9d5f15u); return;
}
__attribute__((noinline)) void fn_009d5f15(X86 *RECOMP_CTX c) {
    wr32(0xb4c7d0u, (uint32_t)(c->r[0]));  /* 009d5f15 MOV dword ptr [0xb4c7d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f1a RET */
}
__attribute__((noinline)) void fn_009d5f20(X86 *RECOMP_CTX c) {
    {   /* 009d5f20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d5f20u; recomp_jump(c, 0x9d5f25u); return;
}
__attribute__((noinline)) void fn_009d5f25(X86 *RECOMP_CTX c) {
    wr32(0xb4c818u, (uint32_t)(c->r[0]));  /* 009d5f25 MOV dword ptr [0xb4c818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f2a RET */
}
__attribute__((noinline)) void fn_009d5f30(X86 *RECOMP_CTX c) {
    {   /* 009d5f30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d5f30u; recomp_jump(c, 0x9d5f35u); return;
}
__attribute__((noinline)) void fn_009d5f35(X86 *RECOMP_CTX c) {
    wr32(0xb4c7f8u, (uint32_t)(c->r[0]));  /* 009d5f35 MOV dword ptr [0xb4c7f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f3a RET */
}
__attribute__((noinline)) void fn_009d5f40(X86 *RECOMP_CTX c) {
    {   /* 009d5f40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d5f40u; recomp_jump(c, 0x9d5f45u); return;
}
__attribute__((noinline)) void fn_009d5f45(X86 *RECOMP_CTX c) {
    wr32(0xb4c7ccu, (uint32_t)(c->r[0]));  /* 009d5f45 MOV dword ptr [0xb4c7cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f4a RET */
}
__attribute__((noinline)) void fn_009d5f50(X86 *RECOMP_CTX c) {
    {   /* 009d5f50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d5f50u; recomp_jump(c, 0x9d5f55u); return;
}
__attribute__((noinline)) void fn_009d5f55(X86 *RECOMP_CTX c) {
    wr32(0xb4c810u, (uint32_t)(c->r[0]));  /* 009d5f55 MOV dword ptr [0xb4c810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f5a RET */
}
__attribute__((noinline)) void fn_009d5f60(X86 *RECOMP_CTX c) {
    {   /* 009d5f60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d5f60u; recomp_jump(c, 0x9d5f65u); return;
}
__attribute__((noinline)) void fn_009d5f65(X86 *RECOMP_CTX c) {
    wr32(0xb4c7c4u, (uint32_t)(c->r[0]));  /* 009d5f65 MOV dword ptr [0xb4c7c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f6a RET */
}
__attribute__((noinline)) void fn_009d5f70(X86 *RECOMP_CTX c) {
    {   /* 009d5f70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d5f70u; recomp_jump(c, 0x9d5f75u); return;
}
__attribute__((noinline)) void fn_009d5f75(X86 *RECOMP_CTX c) {
    wr32(0xb4c7e0u, (uint32_t)(c->r[0]));  /* 009d5f75 MOV dword ptr [0xb4c7e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f7a RET */
}
__attribute__((noinline)) void fn_009d5f80(X86 *RECOMP_CTX c) {
    {   /* 009d5f80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d5f80u; recomp_jump(c, 0x9d5f85u); return;
}
__attribute__((noinline)) void fn_009d5f85(X86 *RECOMP_CTX c) {
    wr32(0xb4c7f0u, (uint32_t)(c->r[0]));  /* 009d5f85 MOV dword ptr [0xb4c7f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f8a RET */
}
__attribute__((noinline)) void fn_009d5f90(X86 *RECOMP_CTX c) {
    {   /* 009d5f90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5f95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d5f90u; recomp_jump(c, 0x9d5f95u); return;
}
__attribute__((noinline)) void fn_009d5f95(X86 *RECOMP_CTX c) {
    wr32(0xb4c7ecu, (uint32_t)(c->r[0]));  /* 009d5f95 MOV dword ptr [0xb4c7ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5f9a RET */
}
__attribute__((noinline)) void fn_009d5fa0(X86 *RECOMP_CTX c) {
    {   /* 009d5fa0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5fa5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d5fa0u; recomp_jump(c, 0x9d5fa5u); return;
}
__attribute__((noinline)) void fn_009d5fa5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7f4u, (uint32_t)(c->r[0]));  /* 009d5fa5 MOV dword ptr [0xb4c7f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5faa RET */
}
__attribute__((noinline)) void fn_009d5fb0(X86 *RECOMP_CTX c) {
    {   /* 009d5fb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5fb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d5fb0u; recomp_jump(c, 0x9d5fb5u); return;
}
__attribute__((noinline)) void fn_009d5fb5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7e8u, (uint32_t)(c->r[0]));  /* 009d5fb5 MOV dword ptr [0xb4c7e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5fba RET */
}
__attribute__((noinline)) void fn_009d5fc0(X86 *RECOMP_CTX c) {
    {   /* 009d5fc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5fc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d5fc0u; recomp_jump(c, 0x9d5fc5u); return;
}
__attribute__((noinline)) void fn_009d5fc5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7d4u, (uint32_t)(c->r[0]));  /* 009d5fc5 MOV dword ptr [0xb4c7d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5fca RET */
}
__attribute__((noinline)) void fn_009d5fd0(X86 *RECOMP_CTX c) {
    {   /* 009d5fd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d5fd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d5fd0u; recomp_jump(c, 0x9d5fd5u); return;
}
__attribute__((noinline)) void fn_009d5fd5(X86 *RECOMP_CTX c) {
    wr32(0xb4c7fcu, (uint32_t)(c->r[0]));  /* 009d5fd5 MOV dword ptr [0xb4c7fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d5fda RET */
}
__attribute__((noinline)) void fn_009d5fe0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c80cu;  /* 009d5fe0 MOV ECX,0xb4c80c */
    c->eip = 0x9d5fe5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d5fe5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d5ff0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c7b8u;  /* 009d5ff0 MOV ECX,0xb4c7b8 */
    c->eip = 0x9d5ff5u; recomp_jump(c, 0x721d00u); return;  /* 009d5ff5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6000(X86 *RECOMP_CTX c) {
    {   /* 009d6000 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6005 PUSH 0xa3d5fc */
        uint32_t v_ = 0xa3d5fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c800u;  /* 009d600a MOV ECX,0xb4c800 */
    {   /* 009d600f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6014u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d600fu; recomp_jump(c, 0x9d6014u); return;
}
__attribute__((noinline)) void fn_009d6014(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6014 RET */
}
__attribute__((noinline)) void fn_009d6020(X86 *RECOMP_CTX c) {
    {   /* 009d6020 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6025u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d6020u; recomp_jump(c, 0x9d6025u); return;
}
__attribute__((noinline)) void fn_009d6025(X86 *RECOMP_CTX c) {
    wr32(0xb4c840u, (uint32_t)(c->r[0]));  /* 009d6025 MOV dword ptr [0xb4c840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d602a RET */
}
__attribute__((noinline)) void fn_009d6030(X86 *RECOMP_CTX c) {
    {   /* 009d6030 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6035u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6030u; recomp_jump(c, 0x9d6035u); return;
}
__attribute__((noinline)) void fn_009d6035(X86 *RECOMP_CTX c) {
    wr32(0xb4c824u, (uint32_t)(c->r[0]));  /* 009d6035 MOV dword ptr [0xb4c824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d603a RET */
}
__attribute__((noinline)) void fn_009d6040(X86 *RECOMP_CTX c) {
    {   /* 009d6040 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6045u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d6040u; recomp_jump(c, 0x9d6045u); return;
}
__attribute__((noinline)) void fn_009d6045(X86 *RECOMP_CTX c) {
    wr32(0xb4c83cu, (uint32_t)(c->r[0]));  /* 009d6045 MOV dword ptr [0xb4c83c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d604a RET */
}
__attribute__((noinline)) void fn_009d6050(X86 *RECOMP_CTX c) {
    {   /* 009d6050 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6055u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6050u; recomp_jump(c, 0x9d6055u); return;
}
__attribute__((noinline)) void fn_009d6055(X86 *RECOMP_CTX c) {
    wr32(0xb4c86cu, (uint32_t)(c->r[0]));  /* 009d6055 MOV dword ptr [0xb4c86c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d605a RET */
}
__attribute__((noinline)) void fn_009d6060(X86 *RECOMP_CTX c) {
    {   /* 009d6060 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6065u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d6060u; recomp_jump(c, 0x9d6065u); return;
}
__attribute__((noinline)) void fn_009d6065(X86 *RECOMP_CTX c) {
    wr32(0xb4c848u, (uint32_t)(c->r[0]));  /* 009d6065 MOV dword ptr [0xb4c848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d606a RET */
}
__attribute__((noinline)) void fn_009d6070(X86 *RECOMP_CTX c) {
    {   /* 009d6070 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6075u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d6070u; recomp_jump(c, 0x9d6075u); return;
}
__attribute__((noinline)) void fn_009d6075(X86 *RECOMP_CTX c) {
    wr32(0xb4c820u, (uint32_t)(c->r[0]));  /* 009d6075 MOV dword ptr [0xb4c820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d607a RET */
}
__attribute__((noinline)) void fn_009d6080(X86 *RECOMP_CTX c) {
    {   /* 009d6080 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6085u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d6080u; recomp_jump(c, 0x9d6085u); return;
}
__attribute__((noinline)) void fn_009d6085(X86 *RECOMP_CTX c) {
    wr32(0xb4c878u, (uint32_t)(c->r[0]));  /* 009d6085 MOV dword ptr [0xb4c878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d608a RET */
}
__attribute__((noinline)) void fn_009d6090(X86 *RECOMP_CTX c) {
    {   /* 009d6090 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6095u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d6090u; recomp_jump(c, 0x9d6095u); return;
}
__attribute__((noinline)) void fn_009d6095(X86 *RECOMP_CTX c) {
    wr32(0xb4c82cu, (uint32_t)(c->r[0]));  /* 009d6095 MOV dword ptr [0xb4c82c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d609a RET */
}
__attribute__((noinline)) void fn_009d60a0(X86 *RECOMP_CTX c) {
    {   /* 009d60a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d60a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d60a0u; recomp_jump(c, 0x9d60a5u); return;
}
__attribute__((noinline)) void fn_009d60a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c834u, (uint32_t)(c->r[0]));  /* 009d60a5 MOV dword ptr [0xb4c834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d60aa RET */
}
__attribute__((noinline)) void fn_009d60b0(X86 *RECOMP_CTX c) {
    {   /* 009d60b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d60b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d60b0u; recomp_jump(c, 0x9d60b5u); return;
}
__attribute__((noinline)) void fn_009d60b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c87cu, (uint32_t)(c->r[0]));  /* 009d60b5 MOV dword ptr [0xb4c87c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d60ba RET */
}
__attribute__((noinline)) void fn_009d60c0(X86 *RECOMP_CTX c) {
    {   /* 009d60c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d60c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d60c0u; recomp_jump(c, 0x9d60c5u); return;
}
__attribute__((noinline)) void fn_009d60c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c85cu, (uint32_t)(c->r[0]));  /* 009d60c5 MOV dword ptr [0xb4c85c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d60ca RET */
}
__attribute__((noinline)) void fn_009d60d0(X86 *RECOMP_CTX c) {
    {   /* 009d60d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d60d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d60d0u; recomp_jump(c, 0x9d60d5u); return;
}
__attribute__((noinline)) void fn_009d60d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c830u, (uint32_t)(c->r[0]));  /* 009d60d5 MOV dword ptr [0xb4c830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d60da RET */
}
__attribute__((noinline)) void fn_009d60e0(X86 *RECOMP_CTX c) {
    {   /* 009d60e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d60e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d60e0u; recomp_jump(c, 0x9d60e5u); return;
}
__attribute__((noinline)) void fn_009d60e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c874u, (uint32_t)(c->r[0]));  /* 009d60e5 MOV dword ptr [0xb4c874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d60ea RET */
}
__attribute__((noinline)) void fn_009d60f0(X86 *RECOMP_CTX c) {
    {   /* 009d60f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d60f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d60f0u; recomp_jump(c, 0x9d60f5u); return;
}
__attribute__((noinline)) void fn_009d60f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c828u, (uint32_t)(c->r[0]));  /* 009d60f5 MOV dword ptr [0xb4c828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d60fa RET */
}
__attribute__((noinline)) void fn_009d6100(X86 *RECOMP_CTX c) {
    {   /* 009d6100 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6105u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d6100u; recomp_jump(c, 0x9d6105u); return;
}
__attribute__((noinline)) void fn_009d6105(X86 *RECOMP_CTX c) {
    wr32(0xb4c844u, (uint32_t)(c->r[0]));  /* 009d6105 MOV dword ptr [0xb4c844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d610a RET */
}
__attribute__((noinline)) void fn_009d6110(X86 *RECOMP_CTX c) {
    {   /* 009d6110 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6115u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d6110u; recomp_jump(c, 0x9d6115u); return;
}
__attribute__((noinline)) void fn_009d6115(X86 *RECOMP_CTX c) {
    wr32(0xb4c854u, (uint32_t)(c->r[0]));  /* 009d6115 MOV dword ptr [0xb4c854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d611a RET */
}
__attribute__((noinline)) void fn_009d6120(X86 *RECOMP_CTX c) {
    {   /* 009d6120 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6125u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d6120u; recomp_jump(c, 0x9d6125u); return;
}
__attribute__((noinline)) void fn_009d6125(X86 *RECOMP_CTX c) {
    wr32(0xb4c850u, (uint32_t)(c->r[0]));  /* 009d6125 MOV dword ptr [0xb4c850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d612a RET */
}
__attribute__((noinline)) void fn_009d6130(X86 *RECOMP_CTX c) {
    {   /* 009d6130 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6135u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d6130u; recomp_jump(c, 0x9d6135u); return;
}
__attribute__((noinline)) void fn_009d6135(X86 *RECOMP_CTX c) {
    wr32(0xb4c858u, (uint32_t)(c->r[0]));  /* 009d6135 MOV dword ptr [0xb4c858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d613a RET */
}
__attribute__((noinline)) void fn_009d6140(X86 *RECOMP_CTX c) {
    {   /* 009d6140 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6145u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d6140u; recomp_jump(c, 0x9d6145u); return;
}
__attribute__((noinline)) void fn_009d6145(X86 *RECOMP_CTX c) {
    wr32(0xb4c84cu, (uint32_t)(c->r[0]));  /* 009d6145 MOV dword ptr [0xb4c84c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d614a RET */
}
__attribute__((noinline)) void fn_009d6150(X86 *RECOMP_CTX c) {
    {   /* 009d6150 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6155u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6150u; recomp_jump(c, 0x9d6155u); return;
}
__attribute__((noinline)) void fn_009d6155(X86 *RECOMP_CTX c) {
    wr32(0xb4c838u, (uint32_t)(c->r[0]));  /* 009d6155 MOV dword ptr [0xb4c838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d615a RET */
}
__attribute__((noinline)) void fn_009d6160(X86 *RECOMP_CTX c) {
    {   /* 009d6160 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6165u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d6160u; recomp_jump(c, 0x9d6165u); return;
}
__attribute__((noinline)) void fn_009d6165(X86 *RECOMP_CTX c) {
    wr32(0xb4c860u, (uint32_t)(c->r[0]));  /* 009d6165 MOV dword ptr [0xb4c860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d616a RET */
}
__attribute__((noinline)) void fn_009d6170(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c870u;  /* 009d6170 MOV ECX,0xb4c870 */
    c->eip = 0x9d6175u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6175 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d6180(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c81cu;  /* 009d6180 MOV ECX,0xb4c81c */
    c->eip = 0x9d6185u; recomp_jump(c, 0x721d00u); return;  /* 009d6185 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6190(X86 *RECOMP_CTX c) {
    {   /* 009d6190 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6195 PUSH 0xa3d628 */
        uint32_t v_ = 0xa3d628u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c864u;  /* 009d619a MOV ECX,0xb4c864 */
    {   /* 009d619f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d61a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d619fu; recomp_jump(c, 0x9d61a4u); return;
}
__attribute__((noinline)) void fn_009d61a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d61a4 RET */
}
__attribute__((noinline)) void fn_009d61b0(X86 *RECOMP_CTX c) {
    {   /* 009d61b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d61b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d61b0u; recomp_jump(c, 0x9d61b5u); return;
}
__attribute__((noinline)) void fn_009d61b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8a4u, (uint32_t)(c->r[0]));  /* 009d61b5 MOV dword ptr [0xb4c8a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d61ba RET */
}
__attribute__((noinline)) void fn_009d61c0(X86 *RECOMP_CTX c) {
    {   /* 009d61c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d61c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d61c0u; recomp_jump(c, 0x9d61c5u); return;
}
__attribute__((noinline)) void fn_009d61c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c888u, (uint32_t)(c->r[0]));  /* 009d61c5 MOV dword ptr [0xb4c888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d61ca RET */
}
__attribute__((noinline)) void fn_009d61d0(X86 *RECOMP_CTX c) {
    {   /* 009d61d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d61d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d61d0u; recomp_jump(c, 0x9d61d5u); return;
}
__attribute__((noinline)) void fn_009d61d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8a0u, (uint32_t)(c->r[0]));  /* 009d61d5 MOV dword ptr [0xb4c8a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d61da RET */
}
__attribute__((noinline)) void fn_009d61e0(X86 *RECOMP_CTX c) {
    {   /* 009d61e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d61e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d61e0u; recomp_jump(c, 0x9d61e5u); return;
}
__attribute__((noinline)) void fn_009d61e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8d0u, (uint32_t)(c->r[0]));  /* 009d61e5 MOV dword ptr [0xb4c8d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d61ea RET */
}
__attribute__((noinline)) void fn_009d61f0(X86 *RECOMP_CTX c) {
    {   /* 009d61f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d61f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d61f0u; recomp_jump(c, 0x9d61f5u); return;
}
__attribute__((noinline)) void fn_009d61f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8acu, (uint32_t)(c->r[0]));  /* 009d61f5 MOV dword ptr [0xb4c8ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d61fa RET */
}
__attribute__((noinline)) void fn_009d6200(X86 *RECOMP_CTX c) {
    {   /* 009d6200 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6205u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d6200u; recomp_jump(c, 0x9d6205u); return;
}
__attribute__((noinline)) void fn_009d6205(X86 *RECOMP_CTX c) {
    wr32(0xb4c884u, (uint32_t)(c->r[0]));  /* 009d6205 MOV dword ptr [0xb4c884],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d620a RET */
}
__attribute__((noinline)) void fn_009d6210(X86 *RECOMP_CTX c) {
    {   /* 009d6210 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6215u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d6210u; recomp_jump(c, 0x9d6215u); return;
}
__attribute__((noinline)) void fn_009d6215(X86 *RECOMP_CTX c) {
    wr32(0xb4c8dcu, (uint32_t)(c->r[0]));  /* 009d6215 MOV dword ptr [0xb4c8dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d621a RET */
}
__attribute__((noinline)) void fn_009d6220(X86 *RECOMP_CTX c) {
    {   /* 009d6220 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6225u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d6220u; recomp_jump(c, 0x9d6225u); return;
}
__attribute__((noinline)) void fn_009d6225(X86 *RECOMP_CTX c) {
    wr32(0xb4c890u, (uint32_t)(c->r[0]));  /* 009d6225 MOV dword ptr [0xb4c890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d622a RET */
}
__attribute__((noinline)) void fn_009d6230(X86 *RECOMP_CTX c) {
    {   /* 009d6230 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6235u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d6230u; recomp_jump(c, 0x9d6235u); return;
}
__attribute__((noinline)) void fn_009d6235(X86 *RECOMP_CTX c) {
    wr32(0xb4c898u, (uint32_t)(c->r[0]));  /* 009d6235 MOV dword ptr [0xb4c898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d623a RET */
}
__attribute__((noinline)) void fn_009d6240(X86 *RECOMP_CTX c) {
    {   /* 009d6240 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6245u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d6240u; recomp_jump(c, 0x9d6245u); return;
}
__attribute__((noinline)) void fn_009d6245(X86 *RECOMP_CTX c) {
    wr32(0xb4c8e0u, (uint32_t)(c->r[0]));  /* 009d6245 MOV dword ptr [0xb4c8e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d624a RET */
}
__attribute__((noinline)) void fn_009d6250(X86 *RECOMP_CTX c) {
    {   /* 009d6250 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6255u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d6250u; recomp_jump(c, 0x9d6255u); return;
}
__attribute__((noinline)) void fn_009d6255(X86 *RECOMP_CTX c) {
    wr32(0xb4c8c0u, (uint32_t)(c->r[0]));  /* 009d6255 MOV dword ptr [0xb4c8c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d625a RET */
}
__attribute__((noinline)) void fn_009d6260(X86 *RECOMP_CTX c) {
    {   /* 009d6260 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6265u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d6260u; recomp_jump(c, 0x9d6265u); return;
}
__attribute__((noinline)) void fn_009d6265(X86 *RECOMP_CTX c) {
    wr32(0xb4c894u, (uint32_t)(c->r[0]));  /* 009d6265 MOV dword ptr [0xb4c894],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d626a RET */
}
__attribute__((noinline)) void fn_009d6270(X86 *RECOMP_CTX c) {
    {   /* 009d6270 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6275u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d6270u; recomp_jump(c, 0x9d6275u); return;
}
__attribute__((noinline)) void fn_009d6275(X86 *RECOMP_CTX c) {
    wr32(0xb4c8d8u, (uint32_t)(c->r[0]));  /* 009d6275 MOV dword ptr [0xb4c8d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d627a RET */
}
__attribute__((noinline)) void fn_009d6280(X86 *RECOMP_CTX c) {
    {   /* 009d6280 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6285u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d6280u; recomp_jump(c, 0x9d6285u); return;
}
__attribute__((noinline)) void fn_009d6285(X86 *RECOMP_CTX c) {
    wr32(0xb4c88cu, (uint32_t)(c->r[0]));  /* 009d6285 MOV dword ptr [0xb4c88c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d628a RET */
}
__attribute__((noinline)) void fn_009d6290(X86 *RECOMP_CTX c) {
    {   /* 009d6290 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6295u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d6290u; recomp_jump(c, 0x9d6295u); return;
}
__attribute__((noinline)) void fn_009d6295(X86 *RECOMP_CTX c) {
    wr32(0xb4c8a8u, (uint32_t)(c->r[0]));  /* 009d6295 MOV dword ptr [0xb4c8a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d629a RET */
}
__attribute__((noinline)) void fn_009d62a0(X86 *RECOMP_CTX c) {
    {   /* 009d62a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d62a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d62a0u; recomp_jump(c, 0x9d62a5u); return;
}
__attribute__((noinline)) void fn_009d62a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8b8u, (uint32_t)(c->r[0]));  /* 009d62a5 MOV dword ptr [0xb4c8b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d62aa RET */
}
__attribute__((noinline)) void fn_009d62b0(X86 *RECOMP_CTX c) {
    {   /* 009d62b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d62b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d62b0u; recomp_jump(c, 0x9d62b5u); return;
}
__attribute__((noinline)) void fn_009d62b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8b4u, (uint32_t)(c->r[0]));  /* 009d62b5 MOV dword ptr [0xb4c8b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d62ba RET */
}
__attribute__((noinline)) void fn_009d62c0(X86 *RECOMP_CTX c) {
    {   /* 009d62c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d62c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d62c0u; recomp_jump(c, 0x9d62c5u); return;
}
__attribute__((noinline)) void fn_009d62c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8bcu, (uint32_t)(c->r[0]));  /* 009d62c5 MOV dword ptr [0xb4c8bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d62ca RET */
}
__attribute__((noinline)) void fn_009d62d0(X86 *RECOMP_CTX c) {
    {   /* 009d62d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d62d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d62d0u; recomp_jump(c, 0x9d62d5u); return;
}
__attribute__((noinline)) void fn_009d62d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8b0u, (uint32_t)(c->r[0]));  /* 009d62d5 MOV dword ptr [0xb4c8b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d62da RET */
}
__attribute__((noinline)) void fn_009d62e0(X86 *RECOMP_CTX c) {
    {   /* 009d62e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d62e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d62e0u; recomp_jump(c, 0x9d62e5u); return;
}
__attribute__((noinline)) void fn_009d62e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c89cu, (uint32_t)(c->r[0]));  /* 009d62e5 MOV dword ptr [0xb4c89c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d62ea RET */
}
__attribute__((noinline)) void fn_009d62f0(X86 *RECOMP_CTX c) {
    {   /* 009d62f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d62f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d62f0u; recomp_jump(c, 0x9d62f5u); return;
}
__attribute__((noinline)) void fn_009d62f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8c4u, (uint32_t)(c->r[0]));  /* 009d62f5 MOV dword ptr [0xb4c8c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d62fa RET */
}
__attribute__((noinline)) void fn_009d6300(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c8d4u;  /* 009d6300 MOV ECX,0xb4c8d4 */
    c->eip = 0x9d6305u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6305 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d6310(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c880u;  /* 009d6310 MOV ECX,0xb4c880 */
    c->eip = 0x9d6315u; recomp_jump(c, 0x721d00u); return;  /* 009d6315 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6320(X86 *RECOMP_CTX c) {
    {   /* 009d6320 PUSH 0xb4d93c */
        uint32_t v_ = 0xb4d93cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6325 PUSH 0xa3d63c */
        uint32_t v_ = 0xa3d63cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c8c8u;  /* 009d632a MOV ECX,0xb4c8c8 */
    {   /* 009d632f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6334u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d632fu; recomp_jump(c, 0x9d6334u); return;
}
__attribute__((noinline)) void fn_009d6334(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6334 RET */
}
__attribute__((noinline)) void fn_009d6340(X86 *RECOMP_CTX c) {
    {   /* 009d6340 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6345u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d6340u; recomp_jump(c, 0x9d6345u); return;
}
__attribute__((noinline)) void fn_009d6345(X86 *RECOMP_CTX c) {
    wr32(0xb4c908u, (uint32_t)(c->r[0]));  /* 009d6345 MOV dword ptr [0xb4c908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d634a RET */
}
__attribute__((noinline)) void fn_009d6350(X86 *RECOMP_CTX c) {
    {   /* 009d6350 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6355u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6350u; recomp_jump(c, 0x9d6355u); return;
}
__attribute__((noinline)) void fn_009d6355(X86 *RECOMP_CTX c) {
    wr32(0xb4c8ecu, (uint32_t)(c->r[0]));  /* 009d6355 MOV dword ptr [0xb4c8ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d635a RET */
}
__attribute__((noinline)) void fn_009d6360(X86 *RECOMP_CTX c) {
    {   /* 009d6360 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6365u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d6360u; recomp_jump(c, 0x9d6365u); return;
}
__attribute__((noinline)) void fn_009d6365(X86 *RECOMP_CTX c) {
    wr32(0xb4c904u, (uint32_t)(c->r[0]));  /* 009d6365 MOV dword ptr [0xb4c904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d636a RET */
}
__attribute__((noinline)) void fn_009d6370(X86 *RECOMP_CTX c) {
    {   /* 009d6370 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6375u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6370u; recomp_jump(c, 0x9d6375u); return;
}
__attribute__((noinline)) void fn_009d6375(X86 *RECOMP_CTX c) {
    wr32(0xb4c934u, (uint32_t)(c->r[0]));  /* 009d6375 MOV dword ptr [0xb4c934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d637a RET */
}
__attribute__((noinline)) void fn_009d6380(X86 *RECOMP_CTX c) {
    {   /* 009d6380 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6385u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d6380u; recomp_jump(c, 0x9d6385u); return;
}
__attribute__((noinline)) void fn_009d6385(X86 *RECOMP_CTX c) {
    wr32(0xb4c910u, (uint32_t)(c->r[0]));  /* 009d6385 MOV dword ptr [0xb4c910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d638a RET */
}
__attribute__((noinline)) void fn_009d6390(X86 *RECOMP_CTX c) {
    {   /* 009d6390 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6395u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d6390u; recomp_jump(c, 0x9d6395u); return;
}
__attribute__((noinline)) void fn_009d6395(X86 *RECOMP_CTX c) {
    wr32(0xb4c8e8u, (uint32_t)(c->r[0]));  /* 009d6395 MOV dword ptr [0xb4c8e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d639a RET */
}
__attribute__((noinline)) void fn_009d63a0(X86 *RECOMP_CTX c) {
    {   /* 009d63a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d63a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d63a0u; recomp_jump(c, 0x9d63a5u); return;
}
__attribute__((noinline)) void fn_009d63a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c940u, (uint32_t)(c->r[0]));  /* 009d63a5 MOV dword ptr [0xb4c940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d63aa RET */
}
__attribute__((noinline)) void fn_009d63b0(X86 *RECOMP_CTX c) {
    {   /* 009d63b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d63b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d63b0u; recomp_jump(c, 0x9d63b5u); return;
}
__attribute__((noinline)) void fn_009d63b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8f4u, (uint32_t)(c->r[0]));  /* 009d63b5 MOV dword ptr [0xb4c8f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d63ba RET */
}
__attribute__((noinline)) void fn_009d63c0(X86 *RECOMP_CTX c) {
    {   /* 009d63c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d63c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d63c0u; recomp_jump(c, 0x9d63c5u); return;
}
__attribute__((noinline)) void fn_009d63c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8fcu, (uint32_t)(c->r[0]));  /* 009d63c5 MOV dword ptr [0xb4c8fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d63ca RET */
}
__attribute__((noinline)) void fn_009d63d0(X86 *RECOMP_CTX c) {
    {   /* 009d63d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d63d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d63d0u; recomp_jump(c, 0x9d63d5u); return;
}
__attribute__((noinline)) void fn_009d63d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c944u, (uint32_t)(c->r[0]));  /* 009d63d5 MOV dword ptr [0xb4c944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d63da RET */
}
__attribute__((noinline)) void fn_009d63e0(X86 *RECOMP_CTX c) {
    {   /* 009d63e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d63e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d63e0u; recomp_jump(c, 0x9d63e5u); return;
}
__attribute__((noinline)) void fn_009d63e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c924u, (uint32_t)(c->r[0]));  /* 009d63e5 MOV dword ptr [0xb4c924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d63ea RET */
}
__attribute__((noinline)) void fn_009d63f0(X86 *RECOMP_CTX c) {
    {   /* 009d63f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d63f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d63f0u; recomp_jump(c, 0x9d63f5u); return;
}
__attribute__((noinline)) void fn_009d63f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c8f8u, (uint32_t)(c->r[0]));  /* 009d63f5 MOV dword ptr [0xb4c8f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d63fa RET */
}
__attribute__((noinline)) void fn_009d6400(X86 *RECOMP_CTX c) {
    {   /* 009d6400 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6405u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d6400u; recomp_jump(c, 0x9d6405u); return;
}
__attribute__((noinline)) void fn_009d6405(X86 *RECOMP_CTX c) {
    wr32(0xb4c93cu, (uint32_t)(c->r[0]));  /* 009d6405 MOV dword ptr [0xb4c93c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d640a RET */
}
__attribute__((noinline)) void fn_009d6410(X86 *RECOMP_CTX c) {
    {   /* 009d6410 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6415u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d6410u; recomp_jump(c, 0x9d6415u); return;
}
__attribute__((noinline)) void fn_009d6415(X86 *RECOMP_CTX c) {
    wr32(0xb4c8f0u, (uint32_t)(c->r[0]));  /* 009d6415 MOV dword ptr [0xb4c8f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d641a RET */
}
__attribute__((noinline)) void fn_009d6420(X86 *RECOMP_CTX c) {
    {   /* 009d6420 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6425u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d6420u; recomp_jump(c, 0x9d6425u); return;
}
__attribute__((noinline)) void fn_009d6425(X86 *RECOMP_CTX c) {
    wr32(0xb4c90cu, (uint32_t)(c->r[0]));  /* 009d6425 MOV dword ptr [0xb4c90c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d642a RET */
}
__attribute__((noinline)) void fn_009d6430(X86 *RECOMP_CTX c) {
    {   /* 009d6430 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6435u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d6430u; recomp_jump(c, 0x9d6435u); return;
}
__attribute__((noinline)) void fn_009d6435(X86 *RECOMP_CTX c) {
    wr32(0xb4c91cu, (uint32_t)(c->r[0]));  /* 009d6435 MOV dword ptr [0xb4c91c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d643a RET */
}
__attribute__((noinline)) void fn_009d6440(X86 *RECOMP_CTX c) {
    {   /* 009d6440 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6445u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d6440u; recomp_jump(c, 0x9d6445u); return;
}
__attribute__((noinline)) void fn_009d6445(X86 *RECOMP_CTX c) {
    wr32(0xb4c918u, (uint32_t)(c->r[0]));  /* 009d6445 MOV dword ptr [0xb4c918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d644a RET */
}
__attribute__((noinline)) void fn_009d6450(X86 *RECOMP_CTX c) {
    {   /* 009d6450 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6455u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d6450u; recomp_jump(c, 0x9d6455u); return;
}
__attribute__((noinline)) void fn_009d6455(X86 *RECOMP_CTX c) {
    wr32(0xb4c920u, (uint32_t)(c->r[0]));  /* 009d6455 MOV dword ptr [0xb4c920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d645a RET */
}
__attribute__((noinline)) void fn_009d6460(X86 *RECOMP_CTX c) {
    {   /* 009d6460 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6465u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d6460u; recomp_jump(c, 0x9d6465u); return;
}
__attribute__((noinline)) void fn_009d6465(X86 *RECOMP_CTX c) {
    wr32(0xb4c914u, (uint32_t)(c->r[0]));  /* 009d6465 MOV dword ptr [0xb4c914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d646a RET */
}
__attribute__((noinline)) void fn_009d6470(X86 *RECOMP_CTX c) {
    {   /* 009d6470 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6475u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6470u; recomp_jump(c, 0x9d6475u); return;
}
__attribute__((noinline)) void fn_009d6475(X86 *RECOMP_CTX c) {
    wr32(0xb4c900u, (uint32_t)(c->r[0]));  /* 009d6475 MOV dword ptr [0xb4c900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d647a RET */
}
__attribute__((noinline)) void fn_009d6480(X86 *RECOMP_CTX c) {
    {   /* 009d6480 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6485u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d6480u; recomp_jump(c, 0x9d6485u); return;
}
__attribute__((noinline)) void fn_009d6485(X86 *RECOMP_CTX c) {
    wr32(0xb4c928u, (uint32_t)(c->r[0]));  /* 009d6485 MOV dword ptr [0xb4c928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d648a RET */
}
__attribute__((noinline)) void fn_009d6490(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c938u;  /* 009d6490 MOV ECX,0xb4c938 */
    c->eip = 0x9d6495u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6495 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d64a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c8e4u;  /* 009d64a0 MOV ECX,0xb4c8e4 */
    c->eip = 0x9d64a5u; recomp_jump(c, 0x721d00u); return;  /* 009d64a5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d64b0(X86 *RECOMP_CTX c) {
    {   /* 009d64b0 PUSH 0xb4d1e4 */
        uint32_t v_ = 0xb4d1e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d64b5 PUSH 0xa3d654 */
        uint32_t v_ = 0xa3d654u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c92cu;  /* 009d64ba MOV ECX,0xb4c92c */
    {   /* 009d64bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d64c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d64bfu; recomp_jump(c, 0x9d64c4u); return;
}
__attribute__((noinline)) void fn_009d64c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d64c4 RET */
}
__attribute__((noinline)) void fn_009d64d0(X86 *RECOMP_CTX c) {
    {   /* 009d64d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d64d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d64d0u; recomp_jump(c, 0x9d64d5u); return;
}
__attribute__((noinline)) void fn_009d64d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c96cu, (uint32_t)(c->r[0]));  /* 009d64d5 MOV dword ptr [0xb4c96c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d64da RET */
}
__attribute__((noinline)) void fn_009d64e0(X86 *RECOMP_CTX c) {
    {   /* 009d64e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d64e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d64e0u; recomp_jump(c, 0x9d64e5u); return;
}
__attribute__((noinline)) void fn_009d64e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c950u, (uint32_t)(c->r[0]));  /* 009d64e5 MOV dword ptr [0xb4c950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d64ea RET */
}
__attribute__((noinline)) void fn_009d64f0(X86 *RECOMP_CTX c) {
    {   /* 009d64f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d64f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d64f0u; recomp_jump(c, 0x9d64f5u); return;
}
__attribute__((noinline)) void fn_009d64f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c968u, (uint32_t)(c->r[0]));  /* 009d64f5 MOV dword ptr [0xb4c968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d64fa RET */
}
__attribute__((noinline)) void fn_009d6500(X86 *RECOMP_CTX c) {
    {   /* 009d6500 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6505u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6500u; recomp_jump(c, 0x9d6505u); return;
}
__attribute__((noinline)) void fn_009d6505(X86 *RECOMP_CTX c) {
    wr32(0xb4c998u, (uint32_t)(c->r[0]));  /* 009d6505 MOV dword ptr [0xb4c998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d650a RET */
}
__attribute__((noinline)) void fn_009d6510(X86 *RECOMP_CTX c) {
    {   /* 009d6510 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6515u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d6510u; recomp_jump(c, 0x9d6515u); return;
}
__attribute__((noinline)) void fn_009d6515(X86 *RECOMP_CTX c) {
    wr32(0xb4c974u, (uint32_t)(c->r[0]));  /* 009d6515 MOV dword ptr [0xb4c974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d651a RET */
}
__attribute__((noinline)) void fn_009d6520(X86 *RECOMP_CTX c) {
    {   /* 009d6520 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6525u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d6520u; recomp_jump(c, 0x9d6525u); return;
}
__attribute__((noinline)) void fn_009d6525(X86 *RECOMP_CTX c) {
    wr32(0xb4c94cu, (uint32_t)(c->r[0]));  /* 009d6525 MOV dword ptr [0xb4c94c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d652a RET */
}
__attribute__((noinline)) void fn_009d6530(X86 *RECOMP_CTX c) {
    {   /* 009d6530 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6535u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d6530u; recomp_jump(c, 0x9d6535u); return;
}
__attribute__((noinline)) void fn_009d6535(X86 *RECOMP_CTX c) {
    wr32(0xb4c9a4u, (uint32_t)(c->r[0]));  /* 009d6535 MOV dword ptr [0xb4c9a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d653a RET */
}
__attribute__((noinline)) void fn_009d6540(X86 *RECOMP_CTX c) {
    {   /* 009d6540 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6545u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d6540u; recomp_jump(c, 0x9d6545u); return;
}
__attribute__((noinline)) void fn_009d6545(X86 *RECOMP_CTX c) {
    wr32(0xb4c958u, (uint32_t)(c->r[0]));  /* 009d6545 MOV dword ptr [0xb4c958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d654a RET */
}
__attribute__((noinline)) void fn_009d6550(X86 *RECOMP_CTX c) {
    {   /* 009d6550 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6555u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d6550u; recomp_jump(c, 0x9d6555u); return;
}
__attribute__((noinline)) void fn_009d6555(X86 *RECOMP_CTX c) {
    wr32(0xb4c960u, (uint32_t)(c->r[0]));  /* 009d6555 MOV dword ptr [0xb4c960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d655a RET */
}
__attribute__((noinline)) void fn_009d6560(X86 *RECOMP_CTX c) {
    {   /* 009d6560 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6565u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d6560u; recomp_jump(c, 0x9d6565u); return;
}
__attribute__((noinline)) void fn_009d6565(X86 *RECOMP_CTX c) {
    wr32(0xb4c9a8u, (uint32_t)(c->r[0]));  /* 009d6565 MOV dword ptr [0xb4c9a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d656a RET */
}
__attribute__((noinline)) void fn_009d6570(X86 *RECOMP_CTX c) {
    {   /* 009d6570 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6575u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d6570u; recomp_jump(c, 0x9d6575u); return;
}
__attribute__((noinline)) void fn_009d6575(X86 *RECOMP_CTX c) {
    wr32(0xb4c988u, (uint32_t)(c->r[0]));  /* 009d6575 MOV dword ptr [0xb4c988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d657a RET */
}
__attribute__((noinline)) void fn_009d6580(X86 *RECOMP_CTX c) {
    {   /* 009d6580 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6585u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d6580u; recomp_jump(c, 0x9d6585u); return;
}
__attribute__((noinline)) void fn_009d6585(X86 *RECOMP_CTX c) {
    wr32(0xb4c95cu, (uint32_t)(c->r[0]));  /* 009d6585 MOV dword ptr [0xb4c95c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d658a RET */
}
__attribute__((noinline)) void fn_009d6590(X86 *RECOMP_CTX c) {
    {   /* 009d6590 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6595u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d6590u; recomp_jump(c, 0x9d6595u); return;
}
__attribute__((noinline)) void fn_009d6595(X86 *RECOMP_CTX c) {
    wr32(0xb4c9a0u, (uint32_t)(c->r[0]));  /* 009d6595 MOV dword ptr [0xb4c9a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d659a RET */
}
__attribute__((noinline)) void fn_009d65a0(X86 *RECOMP_CTX c) {
    {   /* 009d65a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d65a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d65a0u; recomp_jump(c, 0x9d65a5u); return;
}
__attribute__((noinline)) void fn_009d65a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c954u, (uint32_t)(c->r[0]));  /* 009d65a5 MOV dword ptr [0xb4c954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d65aa RET */
}
__attribute__((noinline)) void fn_009d65b0(X86 *RECOMP_CTX c) {
    {   /* 009d65b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d65b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d65b0u; recomp_jump(c, 0x9d65b5u); return;
}
__attribute__((noinline)) void fn_009d65b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c970u, (uint32_t)(c->r[0]));  /* 009d65b5 MOV dword ptr [0xb4c970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d65ba RET */
}
__attribute__((noinline)) void fn_009d65c0(X86 *RECOMP_CTX c) {
    {   /* 009d65c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d65c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d65c0u; recomp_jump(c, 0x9d65c5u); return;
}
__attribute__((noinline)) void fn_009d65c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c980u, (uint32_t)(c->r[0]));  /* 009d65c5 MOV dword ptr [0xb4c980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d65ca RET */
}
__attribute__((noinline)) void fn_009d65d0(X86 *RECOMP_CTX c) {
    {   /* 009d65d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d65d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d65d0u; recomp_jump(c, 0x9d65d5u); return;
}
__attribute__((noinline)) void fn_009d65d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c97cu, (uint32_t)(c->r[0]));  /* 009d65d5 MOV dword ptr [0xb4c97c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d65da RET */
}
__attribute__((noinline)) void fn_009d65e0(X86 *RECOMP_CTX c) {
    {   /* 009d65e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d65e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d65e0u; recomp_jump(c, 0x9d65e5u); return;
}
__attribute__((noinline)) void fn_009d65e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c984u, (uint32_t)(c->r[0]));  /* 009d65e5 MOV dword ptr [0xb4c984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d65ea RET */
}
__attribute__((noinline)) void fn_009d65f0(X86 *RECOMP_CTX c) {
    {   /* 009d65f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d65f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d65f0u; recomp_jump(c, 0x9d65f5u); return;
}
__attribute__((noinline)) void fn_009d65f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c978u, (uint32_t)(c->r[0]));  /* 009d65f5 MOV dword ptr [0xb4c978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d65fa RET */
}
__attribute__((noinline)) void fn_009d6600(X86 *RECOMP_CTX c) {
    {   /* 009d6600 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6605u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6600u; recomp_jump(c, 0x9d6605u); return;
}
__attribute__((noinline)) void fn_009d6605(X86 *RECOMP_CTX c) {
    wr32(0xb4c964u, (uint32_t)(c->r[0]));  /* 009d6605 MOV dword ptr [0xb4c964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d660a RET */
}
__attribute__((noinline)) void fn_009d6610(X86 *RECOMP_CTX c) {
    {   /* 009d6610 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6615u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d6610u; recomp_jump(c, 0x9d6615u); return;
}
__attribute__((noinline)) void fn_009d6615(X86 *RECOMP_CTX c) {
    wr32(0xb4c98cu, (uint32_t)(c->r[0]));  /* 009d6615 MOV dword ptr [0xb4c98c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d661a RET */
}
__attribute__((noinline)) void fn_009d6620(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c99cu;  /* 009d6620 MOV ECX,0xb4c99c */
    c->eip = 0x9d6625u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6625 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d6630(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c948u;  /* 009d6630 MOV ECX,0xb4c948 */
    c->eip = 0x9d6635u; recomp_jump(c, 0x721d00u); return;  /* 009d6635 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6640(X86 *RECOMP_CTX c) {
    {   /* 009d6640 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6645 PUSH 0xa3d678 */
        uint32_t v_ = 0xa3d678u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c990u;  /* 009d664a MOV ECX,0xb4c990 */
    {   /* 009d664f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6654u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d664fu; recomp_jump(c, 0x9d6654u); return;
}
__attribute__((noinline)) void fn_009d6654(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6654 RET */
}
__attribute__((noinline)) void fn_009d6660(X86 *RECOMP_CTX c) {
    {   /* 009d6660 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6665u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d6660u; recomp_jump(c, 0x9d6665u); return;
}
__attribute__((noinline)) void fn_009d6665(X86 *RECOMP_CTX c) {
    wr32(0xb4c9d0u, (uint32_t)(c->r[0]));  /* 009d6665 MOV dword ptr [0xb4c9d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d666a RET */
}
__attribute__((noinline)) void fn_009d6670(X86 *RECOMP_CTX c) {
    {   /* 009d6670 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6675u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6670u; recomp_jump(c, 0x9d6675u); return;
}
__attribute__((noinline)) void fn_009d6675(X86 *RECOMP_CTX c) {
    wr32(0xb4c9b4u, (uint32_t)(c->r[0]));  /* 009d6675 MOV dword ptr [0xb4c9b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d667a RET */
}
__attribute__((noinline)) void fn_009d6680(X86 *RECOMP_CTX c) {
    {   /* 009d6680 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6685u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d6680u; recomp_jump(c, 0x9d6685u); return;
}
__attribute__((noinline)) void fn_009d6685(X86 *RECOMP_CTX c) {
    wr32(0xb4c9ccu, (uint32_t)(c->r[0]));  /* 009d6685 MOV dword ptr [0xb4c9cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d668a RET */
}
__attribute__((noinline)) void fn_009d6690(X86 *RECOMP_CTX c) {
    {   /* 009d6690 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6695u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6690u; recomp_jump(c, 0x9d6695u); return;
}
__attribute__((noinline)) void fn_009d6695(X86 *RECOMP_CTX c) {
    wr32(0xb4c9fcu, (uint32_t)(c->r[0]));  /* 009d6695 MOV dword ptr [0xb4c9fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d669a RET */
}
__attribute__((noinline)) void fn_009d66a0(X86 *RECOMP_CTX c) {
    {   /* 009d66a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d66a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d66a0u; recomp_jump(c, 0x9d66a5u); return;
}
__attribute__((noinline)) void fn_009d66a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c9d8u, (uint32_t)(c->r[0]));  /* 009d66a5 MOV dword ptr [0xb4c9d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d66aa RET */
}
__attribute__((noinline)) void fn_009d66b0(X86 *RECOMP_CTX c) {
    {   /* 009d66b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d66b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d66b0u; recomp_jump(c, 0x9d66b5u); return;
}
__attribute__((noinline)) void fn_009d66b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c9b0u, (uint32_t)(c->r[0]));  /* 009d66b5 MOV dword ptr [0xb4c9b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d66ba RET */
}
__attribute__((noinline)) void fn_009d66c0(X86 *RECOMP_CTX c) {
    {   /* 009d66c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d66c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d66c0u; recomp_jump(c, 0x9d66c5u); return;
}
__attribute__((noinline)) void fn_009d66c5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca08u, (uint32_t)(c->r[0]));  /* 009d66c5 MOV dword ptr [0xb4ca08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d66ca RET */
}
__attribute__((noinline)) void fn_009d66d0(X86 *RECOMP_CTX c) {
    {   /* 009d66d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d66d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d66d0u; recomp_jump(c, 0x9d66d5u); return;
}
__attribute__((noinline)) void fn_009d66d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c9bcu, (uint32_t)(c->r[0]));  /* 009d66d5 MOV dword ptr [0xb4c9bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d66da RET */
}
__attribute__((noinline)) void fn_009d66e0(X86 *RECOMP_CTX c) {
    {   /* 009d66e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d66e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d66e0u; recomp_jump(c, 0x9d66e5u); return;
}
__attribute__((noinline)) void fn_009d66e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c9c4u, (uint32_t)(c->r[0]));  /* 009d66e5 MOV dword ptr [0xb4c9c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d66ea RET */
}
__attribute__((noinline)) void fn_009d66f0(X86 *RECOMP_CTX c) {
    {   /* 009d66f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d66f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d66f0u; recomp_jump(c, 0x9d66f5u); return;
}
__attribute__((noinline)) void fn_009d66f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca0cu, (uint32_t)(c->r[0]));  /* 009d66f5 MOV dword ptr [0xb4ca0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d66fa RET */
}
__attribute__((noinline)) void fn_009d6700(X86 *RECOMP_CTX c) {
    {   /* 009d6700 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6705u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d6700u; recomp_jump(c, 0x9d6705u); return;
}
__attribute__((noinline)) void fn_009d6705(X86 *RECOMP_CTX c) {
    wr32(0xb4c9ecu, (uint32_t)(c->r[0]));  /* 009d6705 MOV dword ptr [0xb4c9ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d670a RET */
}
__attribute__((noinline)) void fn_009d6710(X86 *RECOMP_CTX c) {
    {   /* 009d6710 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6715u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d6710u; recomp_jump(c, 0x9d6715u); return;
}
__attribute__((noinline)) void fn_009d6715(X86 *RECOMP_CTX c) {
    wr32(0xb4c9c0u, (uint32_t)(c->r[0]));  /* 009d6715 MOV dword ptr [0xb4c9c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d671a RET */
}
__attribute__((noinline)) void fn_009d6720(X86 *RECOMP_CTX c) {
    {   /* 009d6720 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6725u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d6720u; recomp_jump(c, 0x9d6725u); return;
}
__attribute__((noinline)) void fn_009d6725(X86 *RECOMP_CTX c) {
    wr32(0xb4ca04u, (uint32_t)(c->r[0]));  /* 009d6725 MOV dword ptr [0xb4ca04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d672a RET */
}
__attribute__((noinline)) void fn_009d6730(X86 *RECOMP_CTX c) {
    {   /* 009d6730 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6735u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d6730u; recomp_jump(c, 0x9d6735u); return;
}
__attribute__((noinline)) void fn_009d6735(X86 *RECOMP_CTX c) {
    wr32(0xb4c9b8u, (uint32_t)(c->r[0]));  /* 009d6735 MOV dword ptr [0xb4c9b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d673a RET */
}
__attribute__((noinline)) void fn_009d6740(X86 *RECOMP_CTX c) {
    {   /* 009d6740 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6745u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d6740u; recomp_jump(c, 0x9d6745u); return;
}
__attribute__((noinline)) void fn_009d6745(X86 *RECOMP_CTX c) {
    wr32(0xb4c9d4u, (uint32_t)(c->r[0]));  /* 009d6745 MOV dword ptr [0xb4c9d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d674a RET */
}
__attribute__((noinline)) void fn_009d6750(X86 *RECOMP_CTX c) {
    {   /* 009d6750 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6755u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d6750u; recomp_jump(c, 0x9d6755u); return;
}
__attribute__((noinline)) void fn_009d6755(X86 *RECOMP_CTX c) {
    wr32(0xb4c9e4u, (uint32_t)(c->r[0]));  /* 009d6755 MOV dword ptr [0xb4c9e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d675a RET */
}
__attribute__((noinline)) void fn_009d6760(X86 *RECOMP_CTX c) {
    {   /* 009d6760 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6765u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d6760u; recomp_jump(c, 0x9d6765u); return;
}
__attribute__((noinline)) void fn_009d6765(X86 *RECOMP_CTX c) {
    wr32(0xb4c9e0u, (uint32_t)(c->r[0]));  /* 009d6765 MOV dword ptr [0xb4c9e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d676a RET */
}
__attribute__((noinline)) void fn_009d6770(X86 *RECOMP_CTX c) {
    {   /* 009d6770 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6775u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d6770u; recomp_jump(c, 0x9d6775u); return;
}
__attribute__((noinline)) void fn_009d6775(X86 *RECOMP_CTX c) {
    wr32(0xb4c9e8u, (uint32_t)(c->r[0]));  /* 009d6775 MOV dword ptr [0xb4c9e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d677a RET */
}
__attribute__((noinline)) void fn_009d6780(X86 *RECOMP_CTX c) {
    {   /* 009d6780 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6785u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d6780u; recomp_jump(c, 0x9d6785u); return;
}
__attribute__((noinline)) void fn_009d6785(X86 *RECOMP_CTX c) {
    wr32(0xb4c9dcu, (uint32_t)(c->r[0]));  /* 009d6785 MOV dword ptr [0xb4c9dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d678a RET */
}
__attribute__((noinline)) void fn_009d6790(X86 *RECOMP_CTX c) {
    {   /* 009d6790 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6795u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6790u; recomp_jump(c, 0x9d6795u); return;
}
__attribute__((noinline)) void fn_009d6795(X86 *RECOMP_CTX c) {
    wr32(0xb4c9c8u, (uint32_t)(c->r[0]));  /* 009d6795 MOV dword ptr [0xb4c9c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d679a RET */
}
__attribute__((noinline)) void fn_009d67a0(X86 *RECOMP_CTX c) {
    {   /* 009d67a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d67a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d67a0u; recomp_jump(c, 0x9d67a5u); return;
}
__attribute__((noinline)) void fn_009d67a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c9f0u, (uint32_t)(c->r[0]));  /* 009d67a5 MOV dword ptr [0xb4c9f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d67aa RET */
}
__attribute__((noinline)) void fn_009d67b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ca00u;  /* 009d67b0 MOV ECX,0xb4ca00 */
    c->eip = 0x9d67b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d67b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d67c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c9acu;  /* 009d67c0 MOV ECX,0xb4c9ac */
    c->eip = 0x9d67c5u; recomp_jump(c, 0x721d00u); return;  /* 009d67c5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d67d0(X86 *RECOMP_CTX c) {
    {   /* 009d67d0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d67d5 PUSH 0xa3d68c */
        uint32_t v_ = 0xa3d68cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c9f4u;  /* 009d67da MOV ECX,0xb4c9f4 */
    {   /* 009d67df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d67e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d67dfu; recomp_jump(c, 0x9d67e4u); return;
}
__attribute__((noinline)) void fn_009d67e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d67e4 RET */
}
__attribute__((noinline)) void fn_009d67f0(X86 *RECOMP_CTX c) {
    {   /* 009d67f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d67f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d67f0u; recomp_jump(c, 0x9d67f5u); return;
}
__attribute__((noinline)) void fn_009d67f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca34u, (uint32_t)(c->r[0]));  /* 009d67f5 MOV dword ptr [0xb4ca34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d67fa RET */
}
__attribute__((noinline)) void fn_009d6800(X86 *RECOMP_CTX c) {
    {   /* 009d6800 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6805u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6800u; recomp_jump(c, 0x9d6805u); return;
}
__attribute__((noinline)) void fn_009d6805(X86 *RECOMP_CTX c) {
    wr32(0xb4ca18u, (uint32_t)(c->r[0]));  /* 009d6805 MOV dword ptr [0xb4ca18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d680a RET */
}
__attribute__((noinline)) void fn_009d6810(X86 *RECOMP_CTX c) {
    {   /* 009d6810 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6815u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d6810u; recomp_jump(c, 0x9d6815u); return;
}
__attribute__((noinline)) void fn_009d6815(X86 *RECOMP_CTX c) {
    wr32(0xb4ca30u, (uint32_t)(c->r[0]));  /* 009d6815 MOV dword ptr [0xb4ca30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d681a RET */
}
__attribute__((noinline)) void fn_009d6820(X86 *RECOMP_CTX c) {
    {   /* 009d6820 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6825u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6820u; recomp_jump(c, 0x9d6825u); return;
}
__attribute__((noinline)) void fn_009d6825(X86 *RECOMP_CTX c) {
    wr32(0xb4ca60u, (uint32_t)(c->r[0]));  /* 009d6825 MOV dword ptr [0xb4ca60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d682a RET */
}
__attribute__((noinline)) void fn_009d6830(X86 *RECOMP_CTX c) {
    {   /* 009d6830 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6835u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d6830u; recomp_jump(c, 0x9d6835u); return;
}
__attribute__((noinline)) void fn_009d6835(X86 *RECOMP_CTX c) {
    wr32(0xb4ca3cu, (uint32_t)(c->r[0]));  /* 009d6835 MOV dword ptr [0xb4ca3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d683a RET */
}
__attribute__((noinline)) void fn_009d6840(X86 *RECOMP_CTX c) {
    {   /* 009d6840 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6845u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d6840u; recomp_jump(c, 0x9d6845u); return;
}
__attribute__((noinline)) void fn_009d6845(X86 *RECOMP_CTX c) {
    wr32(0xb4ca14u, (uint32_t)(c->r[0]));  /* 009d6845 MOV dword ptr [0xb4ca14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d684a RET */
}
__attribute__((noinline)) void fn_009d6850(X86 *RECOMP_CTX c) {
    {   /* 009d6850 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6855u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d6850u; recomp_jump(c, 0x9d6855u); return;
}
__attribute__((noinline)) void fn_009d6855(X86 *RECOMP_CTX c) {
    wr32(0xb4ca6cu, (uint32_t)(c->r[0]));  /* 009d6855 MOV dword ptr [0xb4ca6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d685a RET */
}
__attribute__((noinline)) void fn_009d6860(X86 *RECOMP_CTX c) {
    {   /* 009d6860 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6865u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d6860u; recomp_jump(c, 0x9d6865u); return;
}
__attribute__((noinline)) void fn_009d6865(X86 *RECOMP_CTX c) {
    wr32(0xb4ca20u, (uint32_t)(c->r[0]));  /* 009d6865 MOV dword ptr [0xb4ca20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d686a RET */
}
__attribute__((noinline)) void fn_009d6870(X86 *RECOMP_CTX c) {
    {   /* 009d6870 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6875u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d6870u; recomp_jump(c, 0x9d6875u); return;
}
__attribute__((noinline)) void fn_009d6875(X86 *RECOMP_CTX c) {
    wr32(0xb4ca28u, (uint32_t)(c->r[0]));  /* 009d6875 MOV dword ptr [0xb4ca28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d687a RET */
}
__attribute__((noinline)) void fn_009d6880(X86 *RECOMP_CTX c) {
    {   /* 009d6880 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6885u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d6880u; recomp_jump(c, 0x9d6885u); return;
}
__attribute__((noinline)) void fn_009d6885(X86 *RECOMP_CTX c) {
    wr32(0xb4ca70u, (uint32_t)(c->r[0]));  /* 009d6885 MOV dword ptr [0xb4ca70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d688a RET */
}
__attribute__((noinline)) void fn_009d6890(X86 *RECOMP_CTX c) {
    {   /* 009d6890 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6895u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d6890u; recomp_jump(c, 0x9d6895u); return;
}
__attribute__((noinline)) void fn_009d6895(X86 *RECOMP_CTX c) {
    wr32(0xb4ca50u, (uint32_t)(c->r[0]));  /* 009d6895 MOV dword ptr [0xb4ca50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d689a RET */
}
__attribute__((noinline)) void fn_009d68a0(X86 *RECOMP_CTX c) {
    {   /* 009d68a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d68a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d68a0u; recomp_jump(c, 0x9d68a5u); return;
}
__attribute__((noinline)) void fn_009d68a5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca24u, (uint32_t)(c->r[0]));  /* 009d68a5 MOV dword ptr [0xb4ca24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d68aa RET */
}
__attribute__((noinline)) void fn_009d68b0(X86 *RECOMP_CTX c) {
    {   /* 009d68b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d68b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d68b0u; recomp_jump(c, 0x9d68b5u); return;
}
__attribute__((noinline)) void fn_009d68b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca68u, (uint32_t)(c->r[0]));  /* 009d68b5 MOV dword ptr [0xb4ca68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d68ba RET */
}
__attribute__((noinline)) void fn_009d68c0(X86 *RECOMP_CTX c) {
    {   /* 009d68c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d68c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d68c0u; recomp_jump(c, 0x9d68c5u); return;
}
__attribute__((noinline)) void fn_009d68c5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca1cu, (uint32_t)(c->r[0]));  /* 009d68c5 MOV dword ptr [0xb4ca1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d68ca RET */
}
__attribute__((noinline)) void fn_009d68d0(X86 *RECOMP_CTX c) {
    {   /* 009d68d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d68d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d68d0u; recomp_jump(c, 0x9d68d5u); return;
}
__attribute__((noinline)) void fn_009d68d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca38u, (uint32_t)(c->r[0]));  /* 009d68d5 MOV dword ptr [0xb4ca38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d68da RET */
}
__attribute__((noinline)) void fn_009d68e0(X86 *RECOMP_CTX c) {
    {   /* 009d68e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d68e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d68e0u; recomp_jump(c, 0x9d68e5u); return;
}
__attribute__((noinline)) void fn_009d68e5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca48u, (uint32_t)(c->r[0]));  /* 009d68e5 MOV dword ptr [0xb4ca48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d68ea RET */
}
__attribute__((noinline)) void fn_009d68f0(X86 *RECOMP_CTX c) {
    {   /* 009d68f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d68f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d68f0u; recomp_jump(c, 0x9d68f5u); return;
}
__attribute__((noinline)) void fn_009d68f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca44u, (uint32_t)(c->r[0]));  /* 009d68f5 MOV dword ptr [0xb4ca44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d68fa RET */
}
__attribute__((noinline)) void fn_009d6900(X86 *RECOMP_CTX c) {
    {   /* 009d6900 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6905u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d6900u; recomp_jump(c, 0x9d6905u); return;
}
__attribute__((noinline)) void fn_009d6905(X86 *RECOMP_CTX c) {
    wr32(0xb4ca4cu, (uint32_t)(c->r[0]));  /* 009d6905 MOV dword ptr [0xb4ca4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d690a RET */
}
__attribute__((noinline)) void fn_009d6910(X86 *RECOMP_CTX c) {
    {   /* 009d6910 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6915u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d6910u; recomp_jump(c, 0x9d6915u); return;
}
__attribute__((noinline)) void fn_009d6915(X86 *RECOMP_CTX c) {
    wr32(0xb4ca40u, (uint32_t)(c->r[0]));  /* 009d6915 MOV dword ptr [0xb4ca40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d691a RET */
}
__attribute__((noinline)) void fn_009d6920(X86 *RECOMP_CTX c) {
    {   /* 009d6920 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6925u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6920u; recomp_jump(c, 0x9d6925u); return;
}
__attribute__((noinline)) void fn_009d6925(X86 *RECOMP_CTX c) {
    wr32(0xb4ca2cu, (uint32_t)(c->r[0]));  /* 009d6925 MOV dword ptr [0xb4ca2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d692a RET */
}
__attribute__((noinline)) void fn_009d6930(X86 *RECOMP_CTX c) {
    {   /* 009d6930 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6935u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d6930u; recomp_jump(c, 0x9d6935u); return;
}
__attribute__((noinline)) void fn_009d6935(X86 *RECOMP_CTX c) {
    wr32(0xb4ca54u, (uint32_t)(c->r[0]));  /* 009d6935 MOV dword ptr [0xb4ca54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d693a RET */
}
__attribute__((noinline)) void fn_009d6940(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ca64u;  /* 009d6940 MOV ECX,0xb4ca64 */
    c->eip = 0x9d6945u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6945 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d6950(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ca10u;  /* 009d6950 MOV ECX,0xb4ca10 */
    c->eip = 0x9d6955u; recomp_jump(c, 0x721d00u); return;  /* 009d6955 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6960(X86 *RECOMP_CTX c) {
    {   /* 009d6960 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6965 PUSH 0xa3d6b8 */
        uint32_t v_ = 0xa3d6b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ca58u;  /* 009d696a MOV ECX,0xb4ca58 */
    {   /* 009d696f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6974u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d696fu; recomp_jump(c, 0x9d6974u); return;
}
__attribute__((noinline)) void fn_009d6974(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6974 RET */
}
__attribute__((noinline)) void fn_009d6980(X86 *RECOMP_CTX c) {
    {   /* 009d6980 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6985u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d6980u; recomp_jump(c, 0x9d6985u); return;
}
__attribute__((noinline)) void fn_009d6985(X86 *RECOMP_CTX c) {
    wr32(0xb4ca98u, (uint32_t)(c->r[0]));  /* 009d6985 MOV dword ptr [0xb4ca98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d698a RET */
}
__attribute__((noinline)) void fn_009d6990(X86 *RECOMP_CTX c) {
    {   /* 009d6990 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6995u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6990u; recomp_jump(c, 0x9d6995u); return;
}
__attribute__((noinline)) void fn_009d6995(X86 *RECOMP_CTX c) {
    wr32(0xb4ca7cu, (uint32_t)(c->r[0]));  /* 009d6995 MOV dword ptr [0xb4ca7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d699a RET */
}
__attribute__((noinline)) void fn_009d69a0(X86 *RECOMP_CTX c) {
    {   /* 009d69a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d69a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d69a0u; recomp_jump(c, 0x9d69a5u); return;
}
__attribute__((noinline)) void fn_009d69a5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca94u, (uint32_t)(c->r[0]));  /* 009d69a5 MOV dword ptr [0xb4ca94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d69aa RET */
}
__attribute__((noinline)) void fn_009d69b0(X86 *RECOMP_CTX c) {
    {   /* 009d69b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d69b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d69b0u; recomp_jump(c, 0x9d69b5u); return;
}
__attribute__((noinline)) void fn_009d69b5(X86 *RECOMP_CTX c) {
    wr32(0xb4cac4u, (uint32_t)(c->r[0]));  /* 009d69b5 MOV dword ptr [0xb4cac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d69ba RET */
}
__attribute__((noinline)) void fn_009d69c0(X86 *RECOMP_CTX c) {
    {   /* 009d69c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d69c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d69c0u; recomp_jump(c, 0x9d69c5u); return;
}
__attribute__((noinline)) void fn_009d69c5(X86 *RECOMP_CTX c) {
    wr32(0xb4caa0u, (uint32_t)(c->r[0]));  /* 009d69c5 MOV dword ptr [0xb4caa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d69ca RET */
}
__attribute__((noinline)) void fn_009d69d0(X86 *RECOMP_CTX c) {
    {   /* 009d69d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d69d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d69d0u; recomp_jump(c, 0x9d69d5u); return;
}
__attribute__((noinline)) void fn_009d69d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca78u, (uint32_t)(c->r[0]));  /* 009d69d5 MOV dword ptr [0xb4ca78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d69da RET */
}
__attribute__((noinline)) void fn_009d69e0(X86 *RECOMP_CTX c) {
    {   /* 009d69e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d69e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d69e0u; recomp_jump(c, 0x9d69e5u); return;
}
__attribute__((noinline)) void fn_009d69e5(X86 *RECOMP_CTX c) {
    wr32(0xb4cad0u, (uint32_t)(c->r[0]));  /* 009d69e5 MOV dword ptr [0xb4cad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d69ea RET */
}
__attribute__((noinline)) void fn_009d69f0(X86 *RECOMP_CTX c) {
    {   /* 009d69f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d69f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d69f0u; recomp_jump(c, 0x9d69f5u); return;
}
__attribute__((noinline)) void fn_009d69f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca84u, (uint32_t)(c->r[0]));  /* 009d69f5 MOV dword ptr [0xb4ca84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d69fa RET */
}
__attribute__((noinline)) void fn_009d6a00(X86 *RECOMP_CTX c) {
    {   /* 009d6a00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d6a00u; recomp_jump(c, 0x9d6a05u); return;
}
__attribute__((noinline)) void fn_009d6a05(X86 *RECOMP_CTX c) {
    wr32(0xb4ca8cu, (uint32_t)(c->r[0]));  /* 009d6a05 MOV dword ptr [0xb4ca8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a0a RET */
}
__attribute__((noinline)) void fn_009d6a10(X86 *RECOMP_CTX c) {
    {   /* 009d6a10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d6a10u; recomp_jump(c, 0x9d6a15u); return;
}
__attribute__((noinline)) void fn_009d6a15(X86 *RECOMP_CTX c) {
    wr32(0xb4cad4u, (uint32_t)(c->r[0]));  /* 009d6a15 MOV dword ptr [0xb4cad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a1a RET */
}
__attribute__((noinline)) void fn_009d6a20(X86 *RECOMP_CTX c) {
    {   /* 009d6a20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d6a20u; recomp_jump(c, 0x9d6a25u); return;
}
__attribute__((noinline)) void fn_009d6a25(X86 *RECOMP_CTX c) {
    wr32(0xb4cab4u, (uint32_t)(c->r[0]));  /* 009d6a25 MOV dword ptr [0xb4cab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a2a RET */
}
__attribute__((noinline)) void fn_009d6a30(X86 *RECOMP_CTX c) {
    {   /* 009d6a30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d6a30u; recomp_jump(c, 0x9d6a35u); return;
}
__attribute__((noinline)) void fn_009d6a35(X86 *RECOMP_CTX c) {
    wr32(0xb4ca88u, (uint32_t)(c->r[0]));  /* 009d6a35 MOV dword ptr [0xb4ca88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a3a RET */
}
__attribute__((noinline)) void fn_009d6a40(X86 *RECOMP_CTX c) {
    {   /* 009d6a40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d6a40u; recomp_jump(c, 0x9d6a45u); return;
}
__attribute__((noinline)) void fn_009d6a45(X86 *RECOMP_CTX c) {
    wr32(0xb4caccu, (uint32_t)(c->r[0]));  /* 009d6a45 MOV dword ptr [0xb4cacc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a4a RET */
}
__attribute__((noinline)) void fn_009d6a50(X86 *RECOMP_CTX c) {
    {   /* 009d6a50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d6a50u; recomp_jump(c, 0x9d6a55u); return;
}
__attribute__((noinline)) void fn_009d6a55(X86 *RECOMP_CTX c) {
    wr32(0xb4ca80u, (uint32_t)(c->r[0]));  /* 009d6a55 MOV dword ptr [0xb4ca80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a5a RET */
}
__attribute__((noinline)) void fn_009d6a60(X86 *RECOMP_CTX c) {
    {   /* 009d6a60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d6a60u; recomp_jump(c, 0x9d6a65u); return;
}
__attribute__((noinline)) void fn_009d6a65(X86 *RECOMP_CTX c) {
    wr32(0xb4ca9cu, (uint32_t)(c->r[0]));  /* 009d6a65 MOV dword ptr [0xb4ca9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a6a RET */
}
__attribute__((noinline)) void fn_009d6a70(X86 *RECOMP_CTX c) {
    {   /* 009d6a70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d6a70u; recomp_jump(c, 0x9d6a75u); return;
}
__attribute__((noinline)) void fn_009d6a75(X86 *RECOMP_CTX c) {
    wr32(0xb4caacu, (uint32_t)(c->r[0]));  /* 009d6a75 MOV dword ptr [0xb4caac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a7a RET */
}
__attribute__((noinline)) void fn_009d6a80(X86 *RECOMP_CTX c) {
    {   /* 009d6a80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d6a80u; recomp_jump(c, 0x9d6a85u); return;
}
__attribute__((noinline)) void fn_009d6a85(X86 *RECOMP_CTX c) {
    wr32(0xb4caa8u, (uint32_t)(c->r[0]));  /* 009d6a85 MOV dword ptr [0xb4caa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a8a RET */
}
__attribute__((noinline)) void fn_009d6a90(X86 *RECOMP_CTX c) {
    {   /* 009d6a90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6a95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d6a90u; recomp_jump(c, 0x9d6a95u); return;
}
__attribute__((noinline)) void fn_009d6a95(X86 *RECOMP_CTX c) {
    wr32(0xb4cab0u, (uint32_t)(c->r[0]));  /* 009d6a95 MOV dword ptr [0xb4cab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6a9a RET */
}
__attribute__((noinline)) void fn_009d6aa0(X86 *RECOMP_CTX c) {
    {   /* 009d6aa0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6aa5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d6aa0u; recomp_jump(c, 0x9d6aa5u); return;
}
__attribute__((noinline)) void fn_009d6aa5(X86 *RECOMP_CTX c) {
    wr32(0xb4caa4u, (uint32_t)(c->r[0]));  /* 009d6aa5 MOV dword ptr [0xb4caa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6aaa RET */
}
__attribute__((noinline)) void fn_009d6ab0(X86 *RECOMP_CTX c) {
    {   /* 009d6ab0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ab5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6ab0u; recomp_jump(c, 0x9d6ab5u); return;
}
__attribute__((noinline)) void fn_009d6ab5(X86 *RECOMP_CTX c) {
    wr32(0xb4ca90u, (uint32_t)(c->r[0]));  /* 009d6ab5 MOV dword ptr [0xb4ca90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6aba RET */
}
__attribute__((noinline)) void fn_009d6ac0(X86 *RECOMP_CTX c) {
    {   /* 009d6ac0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ac5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d6ac0u; recomp_jump(c, 0x9d6ac5u); return;
}
__attribute__((noinline)) void fn_009d6ac5(X86 *RECOMP_CTX c) {
    wr32(0xb4cab8u, (uint32_t)(c->r[0]));  /* 009d6ac5 MOV dword ptr [0xb4cab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6aca RET */
}
__attribute__((noinline)) void fn_009d6ad0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cac8u;  /* 009d6ad0 MOV ECX,0xb4cac8 */
    c->eip = 0x9d6ad5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6ad5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d6ae0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ca74u;  /* 009d6ae0 MOV ECX,0xb4ca74 */
    c->eip = 0x9d6ae5u; recomp_jump(c, 0x721d00u); return;  /* 009d6ae5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6af0(X86 *RECOMP_CTX c) {
    {   /* 009d6af0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6af5 PUSH 0xa3d6d4 */
        uint32_t v_ = 0xa3d6d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cabcu;  /* 009d6afa MOV ECX,0xb4cabc */
    {   /* 009d6aff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d6affu; recomp_jump(c, 0x9d6b04u); return;
}
__attribute__((noinline)) void fn_009d6b04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b04 RET */
}
__attribute__((noinline)) void fn_009d6b10(X86 *RECOMP_CTX c) {
    {   /* 009d6b10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d6b10u; recomp_jump(c, 0x9d6b15u); return;
}
__attribute__((noinline)) void fn_009d6b15(X86 *RECOMP_CTX c) {
    wr32(0xb4cafcu, (uint32_t)(c->r[0]));  /* 009d6b15 MOV dword ptr [0xb4cafc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b1a RET */
}
__attribute__((noinline)) void fn_009d6b20(X86 *RECOMP_CTX c) {
    {   /* 009d6b20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6b20u; recomp_jump(c, 0x9d6b25u); return;
}
__attribute__((noinline)) void fn_009d6b25(X86 *RECOMP_CTX c) {
    wr32(0xb4cae0u, (uint32_t)(c->r[0]));  /* 009d6b25 MOV dword ptr [0xb4cae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b2a RET */
}
__attribute__((noinline)) void fn_009d6b30(X86 *RECOMP_CTX c) {
    {   /* 009d6b30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d6b30u; recomp_jump(c, 0x9d6b35u); return;
}
__attribute__((noinline)) void fn_009d6b35(X86 *RECOMP_CTX c) {
    wr32(0xb4caf8u, (uint32_t)(c->r[0]));  /* 009d6b35 MOV dword ptr [0xb4caf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b3a RET */
}
__attribute__((noinline)) void fn_009d6b40(X86 *RECOMP_CTX c) {
    {   /* 009d6b40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6b40u; recomp_jump(c, 0x9d6b45u); return;
}
__attribute__((noinline)) void fn_009d6b45(X86 *RECOMP_CTX c) {
    wr32(0xb4cb28u, (uint32_t)(c->r[0]));  /* 009d6b45 MOV dword ptr [0xb4cb28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b4a RET */
}
__attribute__((noinline)) void fn_009d6b50(X86 *RECOMP_CTX c) {
    {   /* 009d6b50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d6b50u; recomp_jump(c, 0x9d6b55u); return;
}
__attribute__((noinline)) void fn_009d6b55(X86 *RECOMP_CTX c) {
    wr32(0xb4cb04u, (uint32_t)(c->r[0]));  /* 009d6b55 MOV dword ptr [0xb4cb04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b5a RET */
}
__attribute__((noinline)) void fn_009d6b60(X86 *RECOMP_CTX c) {
    {   /* 009d6b60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d6b60u; recomp_jump(c, 0x9d6b65u); return;
}
__attribute__((noinline)) void fn_009d6b65(X86 *RECOMP_CTX c) {
    wr32(0xb4cadcu, (uint32_t)(c->r[0]));  /* 009d6b65 MOV dword ptr [0xb4cadc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b6a RET */
}
__attribute__((noinline)) void fn_009d6b70(X86 *RECOMP_CTX c) {
    {   /* 009d6b70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d6b70u; recomp_jump(c, 0x9d6b75u); return;
}
__attribute__((noinline)) void fn_009d6b75(X86 *RECOMP_CTX c) {
    wr32(0xb4cb34u, (uint32_t)(c->r[0]));  /* 009d6b75 MOV dword ptr [0xb4cb34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b7a RET */
}
__attribute__((noinline)) void fn_009d6b80(X86 *RECOMP_CTX c) {
    {   /* 009d6b80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d6b80u; recomp_jump(c, 0x9d6b85u); return;
}
__attribute__((noinline)) void fn_009d6b85(X86 *RECOMP_CTX c) {
    wr32(0xb4cae8u, (uint32_t)(c->r[0]));  /* 009d6b85 MOV dword ptr [0xb4cae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b8a RET */
}
__attribute__((noinline)) void fn_009d6b90(X86 *RECOMP_CTX c) {
    {   /* 009d6b90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6b95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d6b90u; recomp_jump(c, 0x9d6b95u); return;
}
__attribute__((noinline)) void fn_009d6b95(X86 *RECOMP_CTX c) {
    wr32(0xb4caf0u, (uint32_t)(c->r[0]));  /* 009d6b95 MOV dword ptr [0xb4caf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6b9a RET */
}
__attribute__((noinline)) void fn_009d6ba0(X86 *RECOMP_CTX c) {
    {   /* 009d6ba0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ba5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d6ba0u; recomp_jump(c, 0x9d6ba5u); return;
}
__attribute__((noinline)) void fn_009d6ba5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb38u, (uint32_t)(c->r[0]));  /* 009d6ba5 MOV dword ptr [0xb4cb38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6baa RET */
}
__attribute__((noinline)) void fn_009d6bb0(X86 *RECOMP_CTX c) {
    {   /* 009d6bb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6bb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d6bb0u; recomp_jump(c, 0x9d6bb5u); return;
}
__attribute__((noinline)) void fn_009d6bb5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb18u, (uint32_t)(c->r[0]));  /* 009d6bb5 MOV dword ptr [0xb4cb18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6bba RET */
}
__attribute__((noinline)) void fn_009d6bc0(X86 *RECOMP_CTX c) {
    {   /* 009d6bc0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6bc5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d6bc0u; recomp_jump(c, 0x9d6bc5u); return;
}
__attribute__((noinline)) void fn_009d6bc5(X86 *RECOMP_CTX c) {
    wr32(0xb4caecu, (uint32_t)(c->r[0]));  /* 009d6bc5 MOV dword ptr [0xb4caec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6bca RET */
}
__attribute__((noinline)) void fn_009d6bd0(X86 *RECOMP_CTX c) {
    {   /* 009d6bd0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6bd5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d6bd0u; recomp_jump(c, 0x9d6bd5u); return;
}
__attribute__((noinline)) void fn_009d6bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb30u, (uint32_t)(c->r[0]));  /* 009d6bd5 MOV dword ptr [0xb4cb30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6bda RET */
}
__attribute__((noinline)) void fn_009d6be0(X86 *RECOMP_CTX c) {
    {   /* 009d6be0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6be5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d6be0u; recomp_jump(c, 0x9d6be5u); return;
}
__attribute__((noinline)) void fn_009d6be5(X86 *RECOMP_CTX c) {
    wr32(0xb4cae4u, (uint32_t)(c->r[0]));  /* 009d6be5 MOV dword ptr [0xb4cae4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6bea RET */
}
__attribute__((noinline)) void fn_009d6bf0(X86 *RECOMP_CTX c) {
    {   /* 009d6bf0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6bf5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d6bf0u; recomp_jump(c, 0x9d6bf5u); return;
}
__attribute__((noinline)) void fn_009d6bf5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb00u, (uint32_t)(c->r[0]));  /* 009d6bf5 MOV dword ptr [0xb4cb00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6bfa RET */
}
__attribute__((noinline)) void fn_009d6c00(X86 *RECOMP_CTX c) {
    {   /* 009d6c00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6c05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d6c00u; recomp_jump(c, 0x9d6c05u); return;
}
__attribute__((noinline)) void fn_009d6c05(X86 *RECOMP_CTX c) {
    wr32(0xb4cb10u, (uint32_t)(c->r[0]));  /* 009d6c05 MOV dword ptr [0xb4cb10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6c0a RET */
}
__attribute__((noinline)) void fn_009d6c10(X86 *RECOMP_CTX c) {
    {   /* 009d6c10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6c15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d6c10u; recomp_jump(c, 0x9d6c15u); return;
}
__attribute__((noinline)) void fn_009d6c15(X86 *RECOMP_CTX c) {
    wr32(0xb4cb0cu, (uint32_t)(c->r[0]));  /* 009d6c15 MOV dword ptr [0xb4cb0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6c1a RET */
}
__attribute__((noinline)) void fn_009d6c20(X86 *RECOMP_CTX c) {
    {   /* 009d6c20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6c25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d6c20u; recomp_jump(c, 0x9d6c25u); return;
}
__attribute__((noinline)) void fn_009d6c25(X86 *RECOMP_CTX c) {
    wr32(0xb4cb14u, (uint32_t)(c->r[0]));  /* 009d6c25 MOV dword ptr [0xb4cb14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6c2a RET */
}
__attribute__((noinline)) void fn_009d6c30(X86 *RECOMP_CTX c) {
    {   /* 009d6c30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6c35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d6c30u; recomp_jump(c, 0x9d6c35u); return;
}
__attribute__((noinline)) void fn_009d6c35(X86 *RECOMP_CTX c) {
    wr32(0xb4cb08u, (uint32_t)(c->r[0]));  /* 009d6c35 MOV dword ptr [0xb4cb08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6c3a RET */
}
__attribute__((noinline)) void fn_009d6c40(X86 *RECOMP_CTX c) {
    {   /* 009d6c40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6c45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6c40u; recomp_jump(c, 0x9d6c45u); return;
}
__attribute__((noinline)) void fn_009d6c45(X86 *RECOMP_CTX c) {
    wr32(0xb4caf4u, (uint32_t)(c->r[0]));  /* 009d6c45 MOV dword ptr [0xb4caf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6c4a RET */
}
__attribute__((noinline)) void fn_009d6c50(X86 *RECOMP_CTX c) {
    {   /* 009d6c50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6c55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d6c50u; recomp_jump(c, 0x9d6c55u); return;
}
__attribute__((noinline)) void fn_009d6c55(X86 *RECOMP_CTX c) {
    wr32(0xb4cb1cu, (uint32_t)(c->r[0]));  /* 009d6c55 MOV dword ptr [0xb4cb1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6c5a RET */
}
__attribute__((noinline)) void fn_009d6c60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cb2cu;  /* 009d6c60 MOV ECX,0xb4cb2c */
    c->eip = 0x9d6c65u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6c65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d6c70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cad8u;  /* 009d6c70 MOV ECX,0xb4cad8 */
    c->eip = 0x9d6c75u; recomp_jump(c, 0x721d00u); return;  /* 009d6c75 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6c80(X86 *RECOMP_CTX c) {
    {   /* 009d6c80 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6c85 PUSH 0xa3d6e8 */
        uint32_t v_ = 0xa3d6e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cb20u;  /* 009d6c8a MOV ECX,0xb4cb20 */
    {   /* 009d6c8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6c94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d6c8fu; recomp_jump(c, 0x9d6c94u); return;
}
__attribute__((noinline)) void fn_009d6c94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6c94 RET */
}
__attribute__((noinline)) void fn_009d6ca0(X86 *RECOMP_CTX c) {
    {   /* 009d6ca0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ca5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d6ca0u; recomp_jump(c, 0x9d6ca5u); return;
}
__attribute__((noinline)) void fn_009d6ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb60u, (uint32_t)(c->r[0]));  /* 009d6ca5 MOV dword ptr [0xb4cb60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6caa RET */
}
__attribute__((noinline)) void fn_009d6cb0(X86 *RECOMP_CTX c) {
    {   /* 009d6cb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6cb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6cb0u; recomp_jump(c, 0x9d6cb5u); return;
}
__attribute__((noinline)) void fn_009d6cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb44u, (uint32_t)(c->r[0]));  /* 009d6cb5 MOV dword ptr [0xb4cb44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6cba RET */
}
__attribute__((noinline)) void fn_009d6cc0(X86 *RECOMP_CTX c) {
    {   /* 009d6cc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6cc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d6cc0u; recomp_jump(c, 0x9d6cc5u); return;
}
__attribute__((noinline)) void fn_009d6cc5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb5cu, (uint32_t)(c->r[0]));  /* 009d6cc5 MOV dword ptr [0xb4cb5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6cca RET */
}
__attribute__((noinline)) void fn_009d6cd0(X86 *RECOMP_CTX c) {
    {   /* 009d6cd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6cd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6cd0u; recomp_jump(c, 0x9d6cd5u); return;
}
__attribute__((noinline)) void fn_009d6cd5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb8cu, (uint32_t)(c->r[0]));  /* 009d6cd5 MOV dword ptr [0xb4cb8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6cda RET */
}
__attribute__((noinline)) void fn_009d6ce0(X86 *RECOMP_CTX c) {
    {   /* 009d6ce0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ce5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d6ce0u; recomp_jump(c, 0x9d6ce5u); return;
}
__attribute__((noinline)) void fn_009d6ce5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb68u, (uint32_t)(c->r[0]));  /* 009d6ce5 MOV dword ptr [0xb4cb68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6cea RET */
}
__attribute__((noinline)) void fn_009d6cf0(X86 *RECOMP_CTX c) {
    {   /* 009d6cf0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6cf5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d6cf0u; recomp_jump(c, 0x9d6cf5u); return;
}
__attribute__((noinline)) void fn_009d6cf5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb40u, (uint32_t)(c->r[0]));  /* 009d6cf5 MOV dword ptr [0xb4cb40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6cfa RET */
}
__attribute__((noinline)) void fn_009d6d00(X86 *RECOMP_CTX c) {
    {   /* 009d6d00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d6d00u; recomp_jump(c, 0x9d6d05u); return;
}
__attribute__((noinline)) void fn_009d6d05(X86 *RECOMP_CTX c) {
    wr32(0xb4cb98u, (uint32_t)(c->r[0]));  /* 009d6d05 MOV dword ptr [0xb4cb98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d0a RET */
}
__attribute__((noinline)) void fn_009d6d10(X86 *RECOMP_CTX c) {
    {   /* 009d6d10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d6d10u; recomp_jump(c, 0x9d6d15u); return;
}
__attribute__((noinline)) void fn_009d6d15(X86 *RECOMP_CTX c) {
    wr32(0xb4cb4cu, (uint32_t)(c->r[0]));  /* 009d6d15 MOV dword ptr [0xb4cb4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d1a RET */
}
__attribute__((noinline)) void fn_009d6d20(X86 *RECOMP_CTX c) {
    {   /* 009d6d20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d6d20u; recomp_jump(c, 0x9d6d25u); return;
}
__attribute__((noinline)) void fn_009d6d25(X86 *RECOMP_CTX c) {
    wr32(0xb4cb54u, (uint32_t)(c->r[0]));  /* 009d6d25 MOV dword ptr [0xb4cb54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d2a RET */
}
__attribute__((noinline)) void fn_009d6d30(X86 *RECOMP_CTX c) {
    {   /* 009d6d30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d6d30u; recomp_jump(c, 0x9d6d35u); return;
}
__attribute__((noinline)) void fn_009d6d35(X86 *RECOMP_CTX c) {
    wr32(0xb4cb9cu, (uint32_t)(c->r[0]));  /* 009d6d35 MOV dword ptr [0xb4cb9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d3a RET */
}
__attribute__((noinline)) void fn_009d6d40(X86 *RECOMP_CTX c) {
    {   /* 009d6d40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d6d40u; recomp_jump(c, 0x9d6d45u); return;
}
__attribute__((noinline)) void fn_009d6d45(X86 *RECOMP_CTX c) {
    wr32(0xb4cb7cu, (uint32_t)(c->r[0]));  /* 009d6d45 MOV dword ptr [0xb4cb7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d4a RET */
}
__attribute__((noinline)) void fn_009d6d50(X86 *RECOMP_CTX c) {
    {   /* 009d6d50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d6d50u; recomp_jump(c, 0x9d6d55u); return;
}
__attribute__((noinline)) void fn_009d6d55(X86 *RECOMP_CTX c) {
    wr32(0xb4cb50u, (uint32_t)(c->r[0]));  /* 009d6d55 MOV dword ptr [0xb4cb50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d5a RET */
}
__attribute__((noinline)) void fn_009d6d60(X86 *RECOMP_CTX c) {
    {   /* 009d6d60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d6d60u; recomp_jump(c, 0x9d6d65u); return;
}
__attribute__((noinline)) void fn_009d6d65(X86 *RECOMP_CTX c) {
    wr32(0xb4cb94u, (uint32_t)(c->r[0]));  /* 009d6d65 MOV dword ptr [0xb4cb94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d6a RET */
}
__attribute__((noinline)) void fn_009d6d70(X86 *RECOMP_CTX c) {
    {   /* 009d6d70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d6d70u; recomp_jump(c, 0x9d6d75u); return;
}
__attribute__((noinline)) void fn_009d6d75(X86 *RECOMP_CTX c) {
    wr32(0xb4cb48u, (uint32_t)(c->r[0]));  /* 009d6d75 MOV dword ptr [0xb4cb48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d7a RET */
}
__attribute__((noinline)) void fn_009d6d80(X86 *RECOMP_CTX c) {
    {   /* 009d6d80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d6d80u; recomp_jump(c, 0x9d6d85u); return;
}
__attribute__((noinline)) void fn_009d6d85(X86 *RECOMP_CTX c) {
    wr32(0xb4cb64u, (uint32_t)(c->r[0]));  /* 009d6d85 MOV dword ptr [0xb4cb64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d8a RET */
}
__attribute__((noinline)) void fn_009d6d90(X86 *RECOMP_CTX c) {
    {   /* 009d6d90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6d95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d6d90u; recomp_jump(c, 0x9d6d95u); return;
}
__attribute__((noinline)) void fn_009d6d95(X86 *RECOMP_CTX c) {
    wr32(0xb4cb74u, (uint32_t)(c->r[0]));  /* 009d6d95 MOV dword ptr [0xb4cb74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6d9a RET */
}
__attribute__((noinline)) void fn_009d6da0(X86 *RECOMP_CTX c) {
    {   /* 009d6da0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6da5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d6da0u; recomp_jump(c, 0x9d6da5u); return;
}
__attribute__((noinline)) void fn_009d6da5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb70u, (uint32_t)(c->r[0]));  /* 009d6da5 MOV dword ptr [0xb4cb70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6daa RET */
}
__attribute__((noinline)) void fn_009d6db0(X86 *RECOMP_CTX c) {
    {   /* 009d6db0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6db5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d6db0u; recomp_jump(c, 0x9d6db5u); return;
}
__attribute__((noinline)) void fn_009d6db5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb78u, (uint32_t)(c->r[0]));  /* 009d6db5 MOV dword ptr [0xb4cb78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6dba RET */
}
__attribute__((noinline)) void fn_009d6dc0(X86 *RECOMP_CTX c) {
    {   /* 009d6dc0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6dc5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d6dc0u; recomp_jump(c, 0x9d6dc5u); return;
}
__attribute__((noinline)) void fn_009d6dc5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb6cu, (uint32_t)(c->r[0]));  /* 009d6dc5 MOV dword ptr [0xb4cb6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6dca RET */
}
__attribute__((noinline)) void fn_009d6dd0(X86 *RECOMP_CTX c) {
    {   /* 009d6dd0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6dd5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6dd0u; recomp_jump(c, 0x9d6dd5u); return;
}
__attribute__((noinline)) void fn_009d6dd5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb58u, (uint32_t)(c->r[0]));  /* 009d6dd5 MOV dword ptr [0xb4cb58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6dda RET */
}
__attribute__((noinline)) void fn_009d6de0(X86 *RECOMP_CTX c) {
    {   /* 009d6de0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6de5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d6de0u; recomp_jump(c, 0x9d6de5u); return;
}
__attribute__((noinline)) void fn_009d6de5(X86 *RECOMP_CTX c) {
    wr32(0xb4cb80u, (uint32_t)(c->r[0]));  /* 009d6de5 MOV dword ptr [0xb4cb80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6dea RET */
}
__attribute__((noinline)) void fn_009d6df0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cb90u;  /* 009d6df0 MOV ECX,0xb4cb90 */
    c->eip = 0x9d6df5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6df5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d6e00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cb3cu;  /* 009d6e00 MOV ECX,0xb4cb3c */
    c->eip = 0x9d6e05u; recomp_jump(c, 0x721d00u); return;  /* 009d6e05 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6e10(X86 *RECOMP_CTX c) {
    {   /* 009d6e10 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6e15 PUSH 0xa3d700 */
        uint32_t v_ = 0xa3d700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cb84u;  /* 009d6e1a MOV ECX,0xb4cb84 */
    {   /* 009d6e1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6e24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d6e1fu; recomp_jump(c, 0x9d6e24u); return;
}
__attribute__((noinline)) void fn_009d6e24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6e24 RET */
}
__attribute__((noinline)) void fn_009d6e30(X86 *RECOMP_CTX c) {
    {   /* 009d6e30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6e35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d6e30u; recomp_jump(c, 0x9d6e35u); return;
}
__attribute__((noinline)) void fn_009d6e35(X86 *RECOMP_CTX c) {
    wr32(0xb4cbc4u, (uint32_t)(c->r[0]));  /* 009d6e35 MOV dword ptr [0xb4cbc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6e3a RET */
}
__attribute__((noinline)) void fn_009d6e40(X86 *RECOMP_CTX c) {
    {   /* 009d6e40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6e45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6e40u; recomp_jump(c, 0x9d6e45u); return;
}
__attribute__((noinline)) void fn_009d6e45(X86 *RECOMP_CTX c) {
    wr32(0xb4cba8u, (uint32_t)(c->r[0]));  /* 009d6e45 MOV dword ptr [0xb4cba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6e4a RET */
}
__attribute__((noinline)) void fn_009d6e50(X86 *RECOMP_CTX c) {
    {   /* 009d6e50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6e55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d6e50u; recomp_jump(c, 0x9d6e55u); return;
}
__attribute__((noinline)) void fn_009d6e55(X86 *RECOMP_CTX c) {
    wr32(0xb4cbc0u, (uint32_t)(c->r[0]));  /* 009d6e55 MOV dword ptr [0xb4cbc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6e5a RET */
}
__attribute__((noinline)) void fn_009d6e60(X86 *RECOMP_CTX c) {
    {   /* 009d6e60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6e65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6e60u; recomp_jump(c, 0x9d6e65u); return;
}
__attribute__((noinline)) void fn_009d6e65(X86 *RECOMP_CTX c) {
    wr32(0xb4cbf0u, (uint32_t)(c->r[0]));  /* 009d6e65 MOV dword ptr [0xb4cbf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6e6a RET */
}
__attribute__((noinline)) void fn_009d6e70(X86 *RECOMP_CTX c) {
    {   /* 009d6e70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6e75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d6e70u; recomp_jump(c, 0x9d6e75u); return;
}
__attribute__((noinline)) void fn_009d6e75(X86 *RECOMP_CTX c) {
    wr32(0xb4cbccu, (uint32_t)(c->r[0]));  /* 009d6e75 MOV dword ptr [0xb4cbcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6e7a RET */
}
__attribute__((noinline)) void fn_009d6e80(X86 *RECOMP_CTX c) {
    {   /* 009d6e80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6e85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d6e80u; recomp_jump(c, 0x9d6e85u); return;
}
__attribute__((noinline)) void fn_009d6e85(X86 *RECOMP_CTX c) {
    wr32(0xb4cba4u, (uint32_t)(c->r[0]));  /* 009d6e85 MOV dword ptr [0xb4cba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6e8a RET */
}
__attribute__((noinline)) void fn_009d6e90(X86 *RECOMP_CTX c) {
    {   /* 009d6e90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6e95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d6e90u; recomp_jump(c, 0x9d6e95u); return;
}
__attribute__((noinline)) void fn_009d6e95(X86 *RECOMP_CTX c) {
    wr32(0xb4cbfcu, (uint32_t)(c->r[0]));  /* 009d6e95 MOV dword ptr [0xb4cbfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6e9a RET */
}
__attribute__((noinline)) void fn_009d6ea0(X86 *RECOMP_CTX c) {
    {   /* 009d6ea0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ea5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d6ea0u; recomp_jump(c, 0x9d6ea5u); return;
}
__attribute__((noinline)) void fn_009d6ea5(X86 *RECOMP_CTX c) {
    wr32(0xb4cbb0u, (uint32_t)(c->r[0]));  /* 009d6ea5 MOV dword ptr [0xb4cbb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6eaa RET */
}
__attribute__((noinline)) void fn_009d6eb0(X86 *RECOMP_CTX c) {
    {   /* 009d6eb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6eb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d6eb0u; recomp_jump(c, 0x9d6eb5u); return;
}
__attribute__((noinline)) void fn_009d6eb5(X86 *RECOMP_CTX c) {
    wr32(0xb4cbb8u, (uint32_t)(c->r[0]));  /* 009d6eb5 MOV dword ptr [0xb4cbb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6eba RET */
}
__attribute__((noinline)) void fn_009d6ec0(X86 *RECOMP_CTX c) {
    {   /* 009d6ec0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ec5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d6ec0u; recomp_jump(c, 0x9d6ec5u); return;
}
__attribute__((noinline)) void fn_009d6ec5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc00u, (uint32_t)(c->r[0]));  /* 009d6ec5 MOV dword ptr [0xb4cc00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6eca RET */
}
__attribute__((noinline)) void fn_009d6ed0(X86 *RECOMP_CTX c) {
    {   /* 009d6ed0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ed5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d6ed0u; recomp_jump(c, 0x9d6ed5u); return;
}
__attribute__((noinline)) void fn_009d6ed5(X86 *RECOMP_CTX c) {
    wr32(0xb4cbe0u, (uint32_t)(c->r[0]));  /* 009d6ed5 MOV dword ptr [0xb4cbe0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6eda RET */
}
__attribute__((noinline)) void fn_009d6ee0(X86 *RECOMP_CTX c) {
    {   /* 009d6ee0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ee5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d6ee0u; recomp_jump(c, 0x9d6ee5u); return;
}
__attribute__((noinline)) void fn_009d6ee5(X86 *RECOMP_CTX c) {
    wr32(0xb4cbb4u, (uint32_t)(c->r[0]));  /* 009d6ee5 MOV dword ptr [0xb4cbb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6eea RET */
}
__attribute__((noinline)) void fn_009d6ef0(X86 *RECOMP_CTX c) {
    {   /* 009d6ef0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ef5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d6ef0u; recomp_jump(c, 0x9d6ef5u); return;
}
__attribute__((noinline)) void fn_009d6ef5(X86 *RECOMP_CTX c) {
    wr32(0xb4cbf8u, (uint32_t)(c->r[0]));  /* 009d6ef5 MOV dword ptr [0xb4cbf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6efa RET */
}
__attribute__((noinline)) void fn_009d6f00(X86 *RECOMP_CTX c) {
    {   /* 009d6f00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6f05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d6f00u; recomp_jump(c, 0x9d6f05u); return;
}
__attribute__((noinline)) void fn_009d6f05(X86 *RECOMP_CTX c) {
    wr32(0xb4cbacu, (uint32_t)(c->r[0]));  /* 009d6f05 MOV dword ptr [0xb4cbac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6f0a RET */
}
__attribute__((noinline)) void fn_009d6f10(X86 *RECOMP_CTX c) {
    {   /* 009d6f10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6f15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d6f10u; recomp_jump(c, 0x9d6f15u); return;
}
__attribute__((noinline)) void fn_009d6f15(X86 *RECOMP_CTX c) {
    wr32(0xb4cbc8u, (uint32_t)(c->r[0]));  /* 009d6f15 MOV dword ptr [0xb4cbc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6f1a RET */
}
__attribute__((noinline)) void fn_009d6f20(X86 *RECOMP_CTX c) {
    {   /* 009d6f20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6f25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d6f20u; recomp_jump(c, 0x9d6f25u); return;
}
__attribute__((noinline)) void fn_009d6f25(X86 *RECOMP_CTX c) {
    wr32(0xb4cbd8u, (uint32_t)(c->r[0]));  /* 009d6f25 MOV dword ptr [0xb4cbd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6f2a RET */
}
__attribute__((noinline)) void fn_009d6f30(X86 *RECOMP_CTX c) {
    {   /* 009d6f30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6f35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d6f30u; recomp_jump(c, 0x9d6f35u); return;
}
__attribute__((noinline)) void fn_009d6f35(X86 *RECOMP_CTX c) {
    wr32(0xb4cbd4u, (uint32_t)(c->r[0]));  /* 009d6f35 MOV dword ptr [0xb4cbd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6f3a RET */
}
__attribute__((noinline)) void fn_009d6f40(X86 *RECOMP_CTX c) {
    {   /* 009d6f40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6f45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d6f40u; recomp_jump(c, 0x9d6f45u); return;
}
__attribute__((noinline)) void fn_009d6f45(X86 *RECOMP_CTX c) {
    wr32(0xb4cbdcu, (uint32_t)(c->r[0]));  /* 009d6f45 MOV dword ptr [0xb4cbdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6f4a RET */
}
__attribute__((noinline)) void fn_009d6f50(X86 *RECOMP_CTX c) {
    {   /* 009d6f50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6f55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d6f50u; recomp_jump(c, 0x9d6f55u); return;
}
__attribute__((noinline)) void fn_009d6f55(X86 *RECOMP_CTX c) {
    wr32(0xb4cbd0u, (uint32_t)(c->r[0]));  /* 009d6f55 MOV dword ptr [0xb4cbd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6f5a RET */
}
__attribute__((noinline)) void fn_009d6f60(X86 *RECOMP_CTX c) {
    {   /* 009d6f60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6f65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d6f60u; recomp_jump(c, 0x9d6f65u); return;
}
__attribute__((noinline)) void fn_009d6f65(X86 *RECOMP_CTX c) {
    wr32(0xb4cbbcu, (uint32_t)(c->r[0]));  /* 009d6f65 MOV dword ptr [0xb4cbbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6f6a RET */
}
__attribute__((noinline)) void fn_009d6f70(X86 *RECOMP_CTX c) {
    {   /* 009d6f70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6f75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d6f70u; recomp_jump(c, 0x9d6f75u); return;
}
__attribute__((noinline)) void fn_009d6f75(X86 *RECOMP_CTX c) {
    wr32(0xb4cbe4u, (uint32_t)(c->r[0]));  /* 009d6f75 MOV dword ptr [0xb4cbe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6f7a RET */
}
__attribute__((noinline)) void fn_009d6f80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cbf4u;  /* 009d6f80 MOV ECX,0xb4cbf4 */
    c->eip = 0x9d6f85u; recomp_jump(c, 0x6f0c20u); return;  /* 009d6f85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d6f90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cba0u;  /* 009d6f90 MOV ECX,0xb4cba0 */
    c->eip = 0x9d6f95u; recomp_jump(c, 0x721d00u); return;  /* 009d6f95 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d6fa0(X86 *RECOMP_CTX c) {
    {   /* 009d6fa0 PUSH 0xb4d93c */
        uint32_t v_ = 0xb4d93cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d6fa5 PUSH 0xa3d71c */
        uint32_t v_ = 0xa3d71cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cbe8u;  /* 009d6faa MOV ECX,0xb4cbe8 */
    {   /* 009d6faf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6fb4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d6fafu; recomp_jump(c, 0x9d6fb4u); return;
}
__attribute__((noinline)) void fn_009d6fb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6fb4 RET */
}
__attribute__((noinline)) void fn_009d6fc0(X86 *RECOMP_CTX c) {
    {   /* 009d6fc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6fc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d6fc0u; recomp_jump(c, 0x9d6fc5u); return;
}
__attribute__((noinline)) void fn_009d6fc5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc28u, (uint32_t)(c->r[0]));  /* 009d6fc5 MOV dword ptr [0xb4cc28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6fca RET */
}
__attribute__((noinline)) void fn_009d6fd0(X86 *RECOMP_CTX c) {
    {   /* 009d6fd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6fd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d6fd0u; recomp_jump(c, 0x9d6fd5u); return;
}
__attribute__((noinline)) void fn_009d6fd5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc0cu, (uint32_t)(c->r[0]));  /* 009d6fd5 MOV dword ptr [0xb4cc0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6fda RET */
}
__attribute__((noinline)) void fn_009d6fe0(X86 *RECOMP_CTX c) {
    {   /* 009d6fe0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6fe5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d6fe0u; recomp_jump(c, 0x9d6fe5u); return;
}
__attribute__((noinline)) void fn_009d6fe5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc24u, (uint32_t)(c->r[0]));  /* 009d6fe5 MOV dword ptr [0xb4cc24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6fea RET */
}
__attribute__((noinline)) void fn_009d6ff0(X86 *RECOMP_CTX c) {
    {   /* 009d6ff0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d6ff5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d6ff0u; recomp_jump(c, 0x9d6ff5u); return;
}
__attribute__((noinline)) void fn_009d6ff5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc54u, (uint32_t)(c->r[0]));  /* 009d6ff5 MOV dword ptr [0xb4cc54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d6ffa RET */
}
__attribute__((noinline)) void fn_009d7000(X86 *RECOMP_CTX c) {
    {   /* 009d7000 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7005u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d7000u; recomp_jump(c, 0x9d7005u); return;
}
__attribute__((noinline)) void fn_009d7005(X86 *RECOMP_CTX c) {
    wr32(0xb4cc30u, (uint32_t)(c->r[0]));  /* 009d7005 MOV dword ptr [0xb4cc30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d700a RET */
}
__attribute__((noinline)) void fn_009d7010(X86 *RECOMP_CTX c) {
    {   /* 009d7010 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7015u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d7010u; recomp_jump(c, 0x9d7015u); return;
}
__attribute__((noinline)) void fn_009d7015(X86 *RECOMP_CTX c) {
    wr32(0xb4cc08u, (uint32_t)(c->r[0]));  /* 009d7015 MOV dword ptr [0xb4cc08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d701a RET */
}
__attribute__((noinline)) void fn_009d7020(X86 *RECOMP_CTX c) {
    {   /* 009d7020 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7025u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d7020u; recomp_jump(c, 0x9d7025u); return;
}
__attribute__((noinline)) void fn_009d7025(X86 *RECOMP_CTX c) {
    wr32(0xb4cc60u, (uint32_t)(c->r[0]));  /* 009d7025 MOV dword ptr [0xb4cc60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d702a RET */
}
__attribute__((noinline)) void fn_009d7030(X86 *RECOMP_CTX c) {
    {   /* 009d7030 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7035u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d7030u; recomp_jump(c, 0x9d7035u); return;
}
__attribute__((noinline)) void fn_009d7035(X86 *RECOMP_CTX c) {
    wr32(0xb4cc14u, (uint32_t)(c->r[0]));  /* 009d7035 MOV dword ptr [0xb4cc14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d703a RET */
}
__attribute__((noinline)) void fn_009d7040(X86 *RECOMP_CTX c) {
    {   /* 009d7040 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7045u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d7040u; recomp_jump(c, 0x9d7045u); return;
}
__attribute__((noinline)) void fn_009d7045(X86 *RECOMP_CTX c) {
    wr32(0xb4cc1cu, (uint32_t)(c->r[0]));  /* 009d7045 MOV dword ptr [0xb4cc1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d704a RET */
}
__attribute__((noinline)) void fn_009d7050(X86 *RECOMP_CTX c) {
    {   /* 009d7050 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7055u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d7050u; recomp_jump(c, 0x9d7055u); return;
}
__attribute__((noinline)) void fn_009d7055(X86 *RECOMP_CTX c) {
    wr32(0xb4cc64u, (uint32_t)(c->r[0]));  /* 009d7055 MOV dword ptr [0xb4cc64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d705a RET */
}
__attribute__((noinline)) void fn_009d7060(X86 *RECOMP_CTX c) {
    {   /* 009d7060 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7065u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d7060u; recomp_jump(c, 0x9d7065u); return;
}
__attribute__((noinline)) void fn_009d7065(X86 *RECOMP_CTX c) {
    wr32(0xb4cc44u, (uint32_t)(c->r[0]));  /* 009d7065 MOV dword ptr [0xb4cc44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d706a RET */
}
__attribute__((noinline)) void fn_009d7070(X86 *RECOMP_CTX c) {
    {   /* 009d7070 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7075u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d7070u; recomp_jump(c, 0x9d7075u); return;
}
__attribute__((noinline)) void fn_009d7075(X86 *RECOMP_CTX c) {
    wr32(0xb4cc18u, (uint32_t)(c->r[0]));  /* 009d7075 MOV dword ptr [0xb4cc18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d707a RET */
}
__attribute__((noinline)) void fn_009d7080(X86 *RECOMP_CTX c) {
    {   /* 009d7080 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7085u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d7080u; recomp_jump(c, 0x9d7085u); return;
}
__attribute__((noinline)) void fn_009d7085(X86 *RECOMP_CTX c) {
    wr32(0xb4cc5cu, (uint32_t)(c->r[0]));  /* 009d7085 MOV dword ptr [0xb4cc5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d708a RET */
}
__attribute__((noinline)) void fn_009d7090(X86 *RECOMP_CTX c) {
    {   /* 009d7090 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7095u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d7090u; recomp_jump(c, 0x9d7095u); return;
}
__attribute__((noinline)) void fn_009d7095(X86 *RECOMP_CTX c) {
    wr32(0xb4cc10u, (uint32_t)(c->r[0]));  /* 009d7095 MOV dword ptr [0xb4cc10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d709a RET */
}
__attribute__((noinline)) void fn_009d70a0(X86 *RECOMP_CTX c) {
    {   /* 009d70a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d70a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d70a0u; recomp_jump(c, 0x9d70a5u); return;
}
__attribute__((noinline)) void fn_009d70a5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc2cu, (uint32_t)(c->r[0]));  /* 009d70a5 MOV dword ptr [0xb4cc2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d70aa RET */
}
__attribute__((noinline)) void fn_009d70b0(X86 *RECOMP_CTX c) {
    {   /* 009d70b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d70b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d70b0u; recomp_jump(c, 0x9d70b5u); return;
}
__attribute__((noinline)) void fn_009d70b5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc3cu, (uint32_t)(c->r[0]));  /* 009d70b5 MOV dword ptr [0xb4cc3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d70ba RET */
}
__attribute__((noinline)) void fn_009d70c0(X86 *RECOMP_CTX c) {
    {   /* 009d70c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d70c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d70c0u; recomp_jump(c, 0x9d70c5u); return;
}
__attribute__((noinline)) void fn_009d70c5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc38u, (uint32_t)(c->r[0]));  /* 009d70c5 MOV dword ptr [0xb4cc38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d70ca RET */
}
__attribute__((noinline)) void fn_009d70d0(X86 *RECOMP_CTX c) {
    {   /* 009d70d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d70d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d70d0u; recomp_jump(c, 0x9d70d5u); return;
}
__attribute__((noinline)) void fn_009d70d5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc40u, (uint32_t)(c->r[0]));  /* 009d70d5 MOV dword ptr [0xb4cc40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d70da RET */
}
__attribute__((noinline)) void fn_009d70e0(X86 *RECOMP_CTX c) {
    {   /* 009d70e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d70e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d70e0u; recomp_jump(c, 0x9d70e5u); return;
}
__attribute__((noinline)) void fn_009d70e5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc34u, (uint32_t)(c->r[0]));  /* 009d70e5 MOV dword ptr [0xb4cc34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d70ea RET */
}
__attribute__((noinline)) void fn_009d70f0(X86 *RECOMP_CTX c) {
    {   /* 009d70f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d70f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d70f0u; recomp_jump(c, 0x9d70f5u); return;
}
__attribute__((noinline)) void fn_009d70f5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc20u, (uint32_t)(c->r[0]));  /* 009d70f5 MOV dword ptr [0xb4cc20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d70fa RET */
}
__attribute__((noinline)) void fn_009d7100(X86 *RECOMP_CTX c) {
    {   /* 009d7100 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7105u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d7100u; recomp_jump(c, 0x9d7105u); return;
}
__attribute__((noinline)) void fn_009d7105(X86 *RECOMP_CTX c) {
    wr32(0xb4cc48u, (uint32_t)(c->r[0]));  /* 009d7105 MOV dword ptr [0xb4cc48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d710a RET */
}
__attribute__((noinline)) void fn_009d7110(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cc58u;  /* 009d7110 MOV ECX,0xb4cc58 */
    c->eip = 0x9d7115u; recomp_jump(c, 0x6f0c20u); return;  /* 009d7115 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d7120(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cc04u;  /* 009d7120 MOV ECX,0xb4cc04 */
    c->eip = 0x9d7125u; recomp_jump(c, 0x721d00u); return;  /* 009d7125 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d7130(X86 *RECOMP_CTX c) {
    {   /* 009d7130 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7135 PUSH 0xa3d734 */
        uint32_t v_ = 0xa3d734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cc4cu;  /* 009d713a MOV ECX,0xb4cc4c */
    {   /* 009d713f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7144u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d713fu; recomp_jump(c, 0x9d7144u); return;
}
__attribute__((noinline)) void fn_009d7144(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7144 RET */
}
__attribute__((noinline)) void fn_009d7150(X86 *RECOMP_CTX c) {
    {   /* 009d7150 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7155u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d7150u; recomp_jump(c, 0x9d7155u); return;
}
__attribute__((noinline)) void fn_009d7155(X86 *RECOMP_CTX c) {
    wr32(0xb4cc8cu, (uint32_t)(c->r[0]));  /* 009d7155 MOV dword ptr [0xb4cc8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d715a RET */
}
__attribute__((noinline)) void fn_009d7160(X86 *RECOMP_CTX c) {
    {   /* 009d7160 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7165u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d7160u; recomp_jump(c, 0x9d7165u); return;
}
__attribute__((noinline)) void fn_009d7165(X86 *RECOMP_CTX c) {
    wr32(0xb4cc70u, (uint32_t)(c->r[0]));  /* 009d7165 MOV dword ptr [0xb4cc70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d716a RET */
}
__attribute__((noinline)) void fn_009d7170(X86 *RECOMP_CTX c) {
    {   /* 009d7170 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7175u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d7170u; recomp_jump(c, 0x9d7175u); return;
}
__attribute__((noinline)) void fn_009d7175(X86 *RECOMP_CTX c) {
    wr32(0xb4cc88u, (uint32_t)(c->r[0]));  /* 009d7175 MOV dword ptr [0xb4cc88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d717a RET */
}
__attribute__((noinline)) void fn_009d7180(X86 *RECOMP_CTX c) {
    {   /* 009d7180 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7185u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d7180u; recomp_jump(c, 0x9d7185u); return;
}
__attribute__((noinline)) void fn_009d7185(X86 *RECOMP_CTX c) {
    wr32(0xb4ccb8u, (uint32_t)(c->r[0]));  /* 009d7185 MOV dword ptr [0xb4ccb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d718a RET */
}
__attribute__((noinline)) void fn_009d7190(X86 *RECOMP_CTX c) {
    {   /* 009d7190 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7195u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d7190u; recomp_jump(c, 0x9d7195u); return;
}
__attribute__((noinline)) void fn_009d7195(X86 *RECOMP_CTX c) {
    wr32(0xb4cc94u, (uint32_t)(c->r[0]));  /* 009d7195 MOV dword ptr [0xb4cc94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d719a RET */
}
__attribute__((noinline)) void fn_009d71a0(X86 *RECOMP_CTX c) {
    {   /* 009d71a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d71a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d71a0u; recomp_jump(c, 0x9d71a5u); return;
}
__attribute__((noinline)) void fn_009d71a5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc6cu, (uint32_t)(c->r[0]));  /* 009d71a5 MOV dword ptr [0xb4cc6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d71aa RET */
}
__attribute__((noinline)) void fn_009d71b0(X86 *RECOMP_CTX c) {
    {   /* 009d71b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d71b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d71b0u; recomp_jump(c, 0x9d71b5u); return;
}
__attribute__((noinline)) void fn_009d71b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ccc4u, (uint32_t)(c->r[0]));  /* 009d71b5 MOV dword ptr [0xb4ccc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d71ba RET */
}
__attribute__((noinline)) void fn_009d71c0(X86 *RECOMP_CTX c) {
    {   /* 009d71c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d71c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d71c0u; recomp_jump(c, 0x9d71c5u); return;
}
__attribute__((noinline)) void fn_009d71c5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc78u, (uint32_t)(c->r[0]));  /* 009d71c5 MOV dword ptr [0xb4cc78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d71ca RET */
}
__attribute__((noinline)) void fn_009d71d0(X86 *RECOMP_CTX c) {
    {   /* 009d71d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d71d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d71d0u; recomp_jump(c, 0x9d71d5u); return;
}
__attribute__((noinline)) void fn_009d71d5(X86 *RECOMP_CTX c) {
    wr32(0xb4cc80u, (uint32_t)(c->r[0]));  /* 009d71d5 MOV dword ptr [0xb4cc80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d71da RET */
}
__attribute__((noinline)) void fn_009d71e0(X86 *RECOMP_CTX c) {
    {   /* 009d71e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d71e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d71e0u; recomp_jump(c, 0x9d71e5u); return;
}
__attribute__((noinline)) void fn_009d71e5(X86 *RECOMP_CTX c) {
    wr32(0xb4ccc8u, (uint32_t)(c->r[0]));  /* 009d71e5 MOV dword ptr [0xb4ccc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d71ea RET */
}
__attribute__((noinline)) void fn_009d71f0(X86 *RECOMP_CTX c) {
    {   /* 009d71f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d71f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d71f0u; recomp_jump(c, 0x9d71f5u); return;
}
__attribute__((noinline)) void fn_009d71f5(X86 *RECOMP_CTX c) {
    wr32(0xb4cca8u, (uint32_t)(c->r[0]));  /* 009d71f5 MOV dword ptr [0xb4cca8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d71fa RET */
}
__attribute__((noinline)) void fn_009d7200(X86 *RECOMP_CTX c) {
    {   /* 009d7200 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7205u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d7200u; recomp_jump(c, 0x9d7205u); return;
}
__attribute__((noinline)) void fn_009d7205(X86 *RECOMP_CTX c) {
    wr32(0xb4cc7cu, (uint32_t)(c->r[0]));  /* 009d7205 MOV dword ptr [0xb4cc7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d720a RET */
}
__attribute__((noinline)) void fn_009d7210(X86 *RECOMP_CTX c) {
    {   /* 009d7210 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7215u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d7210u; recomp_jump(c, 0x9d7215u); return;
}
__attribute__((noinline)) void fn_009d7215(X86 *RECOMP_CTX c) {
    wr32(0xb4ccc0u, (uint32_t)(c->r[0]));  /* 009d7215 MOV dword ptr [0xb4ccc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d721a RET */
}
__attribute__((noinline)) void fn_009d7220(X86 *RECOMP_CTX c) {
    {   /* 009d7220 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7225u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d7220u; recomp_jump(c, 0x9d7225u); return;
}
__attribute__((noinline)) void fn_009d7225(X86 *RECOMP_CTX c) {
    wr32(0xb4cc74u, (uint32_t)(c->r[0]));  /* 009d7225 MOV dword ptr [0xb4cc74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d722a RET */
}
__attribute__((noinline)) void fn_009d7230(X86 *RECOMP_CTX c) {
    {   /* 009d7230 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7235u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d7230u; recomp_jump(c, 0x9d7235u); return;
}
__attribute__((noinline)) void fn_009d7235(X86 *RECOMP_CTX c) {
    wr32(0xb4cc90u, (uint32_t)(c->r[0]));  /* 009d7235 MOV dword ptr [0xb4cc90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d723a RET */
}
__attribute__((noinline)) void fn_009d7240(X86 *RECOMP_CTX c) {
    {   /* 009d7240 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7245u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d7240u; recomp_jump(c, 0x9d7245u); return;
}
__attribute__((noinline)) void fn_009d7245(X86 *RECOMP_CTX c) {
    wr32(0xb4cca0u, (uint32_t)(c->r[0]));  /* 009d7245 MOV dword ptr [0xb4cca0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d724a RET */
}
__attribute__((noinline)) void fn_009d7250(X86 *RECOMP_CTX c) {
    {   /* 009d7250 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7255u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d7250u; recomp_jump(c, 0x9d7255u); return;
}
__attribute__((noinline)) void fn_009d7255(X86 *RECOMP_CTX c) {
    wr32(0xb4cc9cu, (uint32_t)(c->r[0]));  /* 009d7255 MOV dword ptr [0xb4cc9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d725a RET */
}
__attribute__((noinline)) void fn_009d7260(X86 *RECOMP_CTX c) {
    {   /* 009d7260 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7265u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d7260u; recomp_jump(c, 0x9d7265u); return;
}
__attribute__((noinline)) void fn_009d7265(X86 *RECOMP_CTX c) {
    wr32(0xb4cca4u, (uint32_t)(c->r[0]));  /* 009d7265 MOV dword ptr [0xb4cca4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d726a RET */
}
__attribute__((noinline)) void fn_009d7270(X86 *RECOMP_CTX c) {
    {   /* 009d7270 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7275u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d7270u; recomp_jump(c, 0x9d7275u); return;
}
__attribute__((noinline)) void fn_009d7275(X86 *RECOMP_CTX c) {
    wr32(0xb4cc98u, (uint32_t)(c->r[0]));  /* 009d7275 MOV dword ptr [0xb4cc98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d727a RET */
}
__attribute__((noinline)) void fn_009d7280(X86 *RECOMP_CTX c) {
    {   /* 009d7280 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7285u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d7280u; recomp_jump(c, 0x9d7285u); return;
}
__attribute__((noinline)) void fn_009d7285(X86 *RECOMP_CTX c) {
    wr32(0xb4cc84u, (uint32_t)(c->r[0]));  /* 009d7285 MOV dword ptr [0xb4cc84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d728a RET */
}
__attribute__((noinline)) void fn_009d7290(X86 *RECOMP_CTX c) {
    {   /* 009d7290 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7295u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d7290u; recomp_jump(c, 0x9d7295u); return;
}
__attribute__((noinline)) void fn_009d7295(X86 *RECOMP_CTX c) {
    wr32(0xb4ccacu, (uint32_t)(c->r[0]));  /* 009d7295 MOV dword ptr [0xb4ccac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d729a RET */
}
__attribute__((noinline)) void fn_009d72a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ccbcu;  /* 009d72a0 MOV ECX,0xb4ccbc */
    c->eip = 0x9d72a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d72a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d72b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cc68u;  /* 009d72b0 MOV ECX,0xb4cc68 */
    c->eip = 0x9d72b5u; recomp_jump(c, 0x721d00u); return;  /* 009d72b5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d72c0(X86 *RECOMP_CTX c) {
    {   /* 009d72c0 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d72c5 PUSH 0xa3d758 */
        uint32_t v_ = 0xa3d758u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ccb0u;  /* 009d72ca MOV ECX,0xb4ccb0 */
    {   /* 009d72cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d72d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d72cfu; recomp_jump(c, 0x9d72d4u); return;
}
__attribute__((noinline)) void fn_009d72d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d72d4 RET */
}
__attribute__((noinline)) void fn_009d72e0(X86 *RECOMP_CTX c) {
    {   /* 009d72e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d72e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d72e0u; recomp_jump(c, 0x9d72e5u); return;
}
__attribute__((noinline)) void fn_009d72e5(X86 *RECOMP_CTX c) {
    wr32(0xb4ccf0u, (uint32_t)(c->r[0]));  /* 009d72e5 MOV dword ptr [0xb4ccf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d72ea RET */
}
__attribute__((noinline)) void fn_009d72f0(X86 *RECOMP_CTX c) {
    {   /* 009d72f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d72f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d72f0u; recomp_jump(c, 0x9d72f5u); return;
}
__attribute__((noinline)) void fn_009d72f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ccd4u, (uint32_t)(c->r[0]));  /* 009d72f5 MOV dword ptr [0xb4ccd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d72fa RET */
}
__attribute__((noinline)) void fn_009d7300(X86 *RECOMP_CTX c) {
    {   /* 009d7300 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7305u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d7300u; recomp_jump(c, 0x9d7305u); return;
}
__attribute__((noinline)) void fn_009d7305(X86 *RECOMP_CTX c) {
    wr32(0xb4ccecu, (uint32_t)(c->r[0]));  /* 009d7305 MOV dword ptr [0xb4ccec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d730a RET */
}
__attribute__((noinline)) void fn_009d7310(X86 *RECOMP_CTX c) {
    {   /* 009d7310 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7315u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d7310u; recomp_jump(c, 0x9d7315u); return;
}
__attribute__((noinline)) void fn_009d7315(X86 *RECOMP_CTX c) {
    wr32(0xb4cd1cu, (uint32_t)(c->r[0]));  /* 009d7315 MOV dword ptr [0xb4cd1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d731a RET */
}
__attribute__((noinline)) void fn_009d7320(X86 *RECOMP_CTX c) {
    {   /* 009d7320 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7325u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d7320u; recomp_jump(c, 0x9d7325u); return;
}
__attribute__((noinline)) void fn_009d7325(X86 *RECOMP_CTX c) {
    wr32(0xb4ccf8u, (uint32_t)(c->r[0]));  /* 009d7325 MOV dword ptr [0xb4ccf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d732a RET */
}
__attribute__((noinline)) void fn_009d7330(X86 *RECOMP_CTX c) {
    {   /* 009d7330 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7335u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d7330u; recomp_jump(c, 0x9d7335u); return;
}
__attribute__((noinline)) void fn_009d7335(X86 *RECOMP_CTX c) {
    wr32(0xb4ccd0u, (uint32_t)(c->r[0]));  /* 009d7335 MOV dword ptr [0xb4ccd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d733a RET */
}
__attribute__((noinline)) void fn_009d7340(X86 *RECOMP_CTX c) {
    {   /* 009d7340 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7345u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d7340u; recomp_jump(c, 0x9d7345u); return;
}
__attribute__((noinline)) void fn_009d7345(X86 *RECOMP_CTX c) {
    wr32(0xb4cd28u, (uint32_t)(c->r[0]));  /* 009d7345 MOV dword ptr [0xb4cd28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d734a RET */
}
__attribute__((noinline)) void fn_009d7350(X86 *RECOMP_CTX c) {
    {   /* 009d7350 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7355u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d7350u; recomp_jump(c, 0x9d7355u); return;
}
__attribute__((noinline)) void fn_009d7355(X86 *RECOMP_CTX c) {
    wr32(0xb4ccdcu, (uint32_t)(c->r[0]));  /* 009d7355 MOV dword ptr [0xb4ccdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d735a RET */
}
__attribute__((noinline)) void fn_009d7360(X86 *RECOMP_CTX c) {
    {   /* 009d7360 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7365u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d7360u; recomp_jump(c, 0x9d7365u); return;
}
__attribute__((noinline)) void fn_009d7365(X86 *RECOMP_CTX c) {
    wr32(0xb4cce4u, (uint32_t)(c->r[0]));  /* 009d7365 MOV dword ptr [0xb4cce4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d736a RET */
}
__attribute__((noinline)) void fn_009d7370(X86 *RECOMP_CTX c) {
    {   /* 009d7370 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7375u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d7370u; recomp_jump(c, 0x9d7375u); return;
}
__attribute__((noinline)) void fn_009d7375(X86 *RECOMP_CTX c) {
    wr32(0xb4cd2cu, (uint32_t)(c->r[0]));  /* 009d7375 MOV dword ptr [0xb4cd2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d737a RET */
}
__attribute__((noinline)) void fn_009d7380(X86 *RECOMP_CTX c) {
    {   /* 009d7380 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7385u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d7380u; recomp_jump(c, 0x9d7385u); return;
}
__attribute__((noinline)) void fn_009d7385(X86 *RECOMP_CTX c) {
    wr32(0xb4cd0cu, (uint32_t)(c->r[0]));  /* 009d7385 MOV dword ptr [0xb4cd0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d738a RET */
}
__attribute__((noinline)) void fn_009d7390(X86 *RECOMP_CTX c) {
    {   /* 009d7390 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7395u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d7390u; recomp_jump(c, 0x9d7395u); return;
}
__attribute__((noinline)) void fn_009d7395(X86 *RECOMP_CTX c) {
    wr32(0xb4cce0u, (uint32_t)(c->r[0]));  /* 009d7395 MOV dword ptr [0xb4cce0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d739a RET */
}
__attribute__((noinline)) void fn_009d73a0(X86 *RECOMP_CTX c) {
    {   /* 009d73a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d73a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d73a0u; recomp_jump(c, 0x9d73a5u); return;
}
__attribute__((noinline)) void fn_009d73a5(X86 *RECOMP_CTX c) {
    wr32(0xb4cd24u, (uint32_t)(c->r[0]));  /* 009d73a5 MOV dword ptr [0xb4cd24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d73aa RET */
}
__attribute__((noinline)) void fn_009d73b0(X86 *RECOMP_CTX c) {
    {   /* 009d73b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d73b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d73b0u; recomp_jump(c, 0x9d73b5u); return;
}
__attribute__((noinline)) void fn_009d73b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ccd8u, (uint32_t)(c->r[0]));  /* 009d73b5 MOV dword ptr [0xb4ccd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d73ba RET */
}
__attribute__((noinline)) void fn_009d73c0(X86 *RECOMP_CTX c) {
    {   /* 009d73c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d73c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d73c0u; recomp_jump(c, 0x9d73c5u); return;
}
__attribute__((noinline)) void fn_009d73c5(X86 *RECOMP_CTX c) {
    wr32(0xb4ccf4u, (uint32_t)(c->r[0]));  /* 009d73c5 MOV dword ptr [0xb4ccf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d73ca RET */
}
__attribute__((noinline)) void fn_009d73d0(X86 *RECOMP_CTX c) {
    {   /* 009d73d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d73d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d73d0u; recomp_jump(c, 0x9d73d5u); return;
}
__attribute__((noinline)) void fn_009d73d5(X86 *RECOMP_CTX c) {
    wr32(0xb4cd04u, (uint32_t)(c->r[0]));  /* 009d73d5 MOV dword ptr [0xb4cd04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d73da RET */
}
__attribute__((noinline)) void fn_009d73e0(X86 *RECOMP_CTX c) {
    {   /* 009d73e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d73e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d73e0u; recomp_jump(c, 0x9d73e5u); return;
}
__attribute__((noinline)) void fn_009d73e5(X86 *RECOMP_CTX c) {
    wr32(0xb4cd00u, (uint32_t)(c->r[0]));  /* 009d73e5 MOV dword ptr [0xb4cd00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d73ea RET */
}
__attribute__((noinline)) void fn_009d73f0(X86 *RECOMP_CTX c) {
    {   /* 009d73f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d73f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d73f0u; recomp_jump(c, 0x9d73f5u); return;
}
__attribute__((noinline)) void fn_009d73f5(X86 *RECOMP_CTX c) {
    wr32(0xb4cd08u, (uint32_t)(c->r[0]));  /* 009d73f5 MOV dword ptr [0xb4cd08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d73fa RET */
}
__attribute__((noinline)) void fn_009d7400(X86 *RECOMP_CTX c) {
    {   /* 009d7400 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7405u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d7400u; recomp_jump(c, 0x9d7405u); return;
}
__attribute__((noinline)) void fn_009d7405(X86 *RECOMP_CTX c) {
    wr32(0xb4ccfcu, (uint32_t)(c->r[0]));  /* 009d7405 MOV dword ptr [0xb4ccfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d740a RET */
}
__attribute__((noinline)) void fn_009d7410(X86 *RECOMP_CTX c) {
    {   /* 009d7410 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7415u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d7410u; recomp_jump(c, 0x9d7415u); return;
}
__attribute__((noinline)) void fn_009d7415(X86 *RECOMP_CTX c) {
    wr32(0xb4cce8u, (uint32_t)(c->r[0]));  /* 009d7415 MOV dword ptr [0xb4cce8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d741a RET */
}
__attribute__((noinline)) void fn_009d7420(X86 *RECOMP_CTX c) {
    {   /* 009d7420 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7425u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d7420u; recomp_jump(c, 0x9d7425u); return;
}
__attribute__((noinline)) void fn_009d7425(X86 *RECOMP_CTX c) {
    wr32(0xb4cd10u, (uint32_t)(c->r[0]));  /* 009d7425 MOV dword ptr [0xb4cd10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d742a RET */
}
__attribute__((noinline)) void fn_009d7430(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cd20u;  /* 009d7430 MOV ECX,0xb4cd20 */
    c->eip = 0x9d7435u; recomp_jump(c, 0x6f0c20u); return;  /* 009d7435 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d7440(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ccccu;  /* 009d7440 MOV ECX,0xb4cccc */
    c->eip = 0x9d7445u; recomp_jump(c, 0x721d00u); return;  /* 009d7445 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d7450(X86 *RECOMP_CTX c) {
    {   /* 009d7450 PUSH 0xb4c92c */
        uint32_t v_ = 0xb4c92cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7455 PUSH 0xa3d78c */
        uint32_t v_ = 0xa3d78cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cd14u;  /* 009d745a MOV ECX,0xb4cd14 */
    {   /* 009d745f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7464u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d745fu; recomp_jump(c, 0x9d7464u); return;
}
__attribute__((noinline)) void fn_009d7464(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7464 RET */
}
__attribute__((noinline)) void fn_009d7470(X86 *RECOMP_CTX c) {
    {   /* 009d7470 PUSH 0xb49504 */
        uint32_t v_ = 0xb49504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7475 PUSH 0xa442d4 */
        uint32_t v_ = 0xa442d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cd30u;  /* 009d747a MOV ECX,0xb4cd30 */
    {   /* 009d747f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7484u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d747fu; recomp_jump(c, 0x9d7484u); return;
}
__attribute__((noinline)) void fn_009d7484(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7484 RET */
}
__attribute__((noinline)) void fn_009d7490(X86 *RECOMP_CTX c) {
    {   /* 009d7490 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7495u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d7490u; recomp_jump(c, 0x9d7495u); return;
}
__attribute__((noinline)) void fn_009d7495(X86 *RECOMP_CTX c) {
    wr32(0xb4cdb8u, (uint32_t)(c->r[0]));  /* 009d7495 MOV dword ptr [0xb4cdb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d749a RET */
}
__attribute__((noinline)) void fn_009d74a0(X86 *RECOMP_CTX c) {
    {   /* 009d74a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d74a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d74a0u; recomp_jump(c, 0x9d74a5u); return;
}
__attribute__((noinline)) void fn_009d74a5(X86 *RECOMP_CTX c) {
    wr32(0xb4cd84u, (uint32_t)(c->r[0]));  /* 009d74a5 MOV dword ptr [0xb4cd84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d74aa RET */
}
__attribute__((noinline)) void fn_009d74b0(X86 *RECOMP_CTX c) {
    {   /* 009d74b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d74b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d74b0u; recomp_jump(c, 0x9d74b5u); return;
}
__attribute__((noinline)) void fn_009d74b5(X86 *RECOMP_CTX c) {
    wr32(0xb4cd9cu, (uint32_t)(c->r[0]));  /* 009d74b5 MOV dword ptr [0xb4cd9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d74ba RET */
}
__attribute__((noinline)) void fn_009d74c0(X86 *RECOMP_CTX c) {
    {   /* 009d74c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d74c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d74c0u; recomp_jump(c, 0x9d74c5u); return;
}
__attribute__((noinline)) void fn_009d74c5(X86 *RECOMP_CTX c) {
    wr32(0xb4cde4u, (uint32_t)(c->r[0]));  /* 009d74c5 MOV dword ptr [0xb4cde4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d74ca RET */
}
__attribute__((noinline)) void fn_009d74d0(X86 *RECOMP_CTX c) {
    {   /* 009d74d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d74d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d74d0u; recomp_jump(c, 0x9d74d5u); return;
}
__attribute__((noinline)) void fn_009d74d5(X86 *RECOMP_CTX c) {
    wr32(0xb4cdc0u, (uint32_t)(c->r[0]));  /* 009d74d5 MOV dword ptr [0xb4cdc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d74da RET */
}
__attribute__((noinline)) void fn_009d74e0(X86 *RECOMP_CTX c) {
    {   /* 009d74e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d74e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d74e0u; recomp_jump(c, 0x9d74e5u); return;
}
__attribute__((noinline)) void fn_009d74e5(X86 *RECOMP_CTX c) {
    wr32(0xb4cd80u, (uint32_t)(c->r[0]));  /* 009d74e5 MOV dword ptr [0xb4cd80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d74ea RET */
}
__attribute__((noinline)) void fn_009d74f0(X86 *RECOMP_CTX c) {
    {   /* 009d74f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d74f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d74f0u; recomp_jump(c, 0x9d74f5u); return;
}
__attribute__((noinline)) void fn_009d74f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ce84u, (uint32_t)(c->r[0]));  /* 009d74f5 MOV dword ptr [0xb4ce84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d74fa RET */
}
__attribute__((noinline)) void fn_009d7500(X86 *RECOMP_CTX c) {
    {   /* 009d7500 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7505u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d7500u; recomp_jump(c, 0x9d7505u); return;
}
__attribute__((noinline)) void fn_009d7505(X86 *RECOMP_CTX c) {
    wr32(0xb4cd8cu, (uint32_t)(c->r[0]));  /* 009d7505 MOV dword ptr [0xb4cd8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d750a RET */
}
__attribute__((noinline)) void fn_009d7510(X86 *RECOMP_CTX c) {
    {   /* 009d7510 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7515u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d7510u; recomp_jump(c, 0x9d7515u); return;
}
__attribute__((noinline)) void fn_009d7515(X86 *RECOMP_CTX c) {
    wr32(0xb4cd94u, (uint32_t)(c->r[0]));  /* 009d7515 MOV dword ptr [0xb4cd94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d751a RET */
}
__attribute__((noinline)) void fn_009d7520(X86 *RECOMP_CTX c) {
    {   /* 009d7520 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7525u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d7520u; recomp_jump(c, 0x9d7525u); return;
}
__attribute__((noinline)) void fn_009d7525(X86 *RECOMP_CTX c) {
    wr32(0xb4ce88u, (uint32_t)(c->r[0]));  /* 009d7525 MOV dword ptr [0xb4ce88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d752a RET */
}
__attribute__((noinline)) void fn_009d7530(X86 *RECOMP_CTX c) {
    {   /* 009d7530 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7535u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d7530u; recomp_jump(c, 0x9d7535u); return;
}
__attribute__((noinline)) void fn_009d7535(X86 *RECOMP_CTX c) {
    wr32(0xb4cddcu, (uint32_t)(c->r[0]));  /* 009d7535 MOV dword ptr [0xb4cddc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d753a RET */
}
__attribute__((noinline)) void fn_009d7540(X86 *RECOMP_CTX c) {
    {   /* 009d7540 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7545u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d7540u; recomp_jump(c, 0x9d7545u); return;
}
__attribute__((noinline)) void fn_009d7545(X86 *RECOMP_CTX c) {
    wr32(0xb4cd90u, (uint32_t)(c->r[0]));  /* 009d7545 MOV dword ptr [0xb4cd90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d754a RET */
}
__attribute__((noinline)) void fn_009d7550(X86 *RECOMP_CTX c) {
    {   /* 009d7550 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7555u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d7550u; recomp_jump(c, 0x9d7555u); return;
}
__attribute__((noinline)) void fn_009d7555(X86 *RECOMP_CTX c) {
    wr32(0xb4ce80u, (uint32_t)(c->r[0]));  /* 009d7555 MOV dword ptr [0xb4ce80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d755a RET */
}
__attribute__((noinline)) void fn_009d7560(X86 *RECOMP_CTX c) {
    {   /* 009d7560 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7565u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d7560u; recomp_jump(c, 0x9d7565u); return;
}
__attribute__((noinline)) void fn_009d7565(X86 *RECOMP_CTX c) {
    wr32(0xb4cd88u, (uint32_t)(c->r[0]));  /* 009d7565 MOV dword ptr [0xb4cd88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d756a RET */
}
__attribute__((noinline)) void fn_009d7570(X86 *RECOMP_CTX c) {
    {   /* 009d7570 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7575u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d7570u; recomp_jump(c, 0x9d7575u); return;
}
__attribute__((noinline)) void fn_009d7575(X86 *RECOMP_CTX c) {
    wr32(0xb4cdbcu, (uint32_t)(c->r[0]));  /* 009d7575 MOV dword ptr [0xb4cdbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d757a RET */
}
__attribute__((noinline)) void fn_009d7580(X86 *RECOMP_CTX c) {
    {   /* 009d7580 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7585u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d7580u; recomp_jump(c, 0x9d7585u); return;
}
__attribute__((noinline)) void fn_009d7585(X86 *RECOMP_CTX c) {
    wr32(0xb4cdccu, (uint32_t)(c->r[0]));  /* 009d7585 MOV dword ptr [0xb4cdcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d758a RET */
}
__attribute__((noinline)) void fn_009d7590(X86 *RECOMP_CTX c) {
    {   /* 009d7590 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7595u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d7590u; recomp_jump(c, 0x9d7595u); return;
}
__attribute__((noinline)) void fn_009d7595(X86 *RECOMP_CTX c) {
    wr32(0xb4cdc8u, (uint32_t)(c->r[0]));  /* 009d7595 MOV dword ptr [0xb4cdc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d759a RET */
}
__attribute__((noinline)) void fn_009d75a0(X86 *RECOMP_CTX c) {
    {   /* 009d75a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d75a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d75a0u; recomp_jump(c, 0x9d75a5u); return;
}
__attribute__((noinline)) void fn_009d75a5(X86 *RECOMP_CTX c) {
    wr32(0xb4cdd8u, (uint32_t)(c->r[0]));  /* 009d75a5 MOV dword ptr [0xb4cdd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d75aa RET */
}
__attribute__((noinline)) void fn_009d75b0(X86 *RECOMP_CTX c) {
    {   /* 009d75b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d75b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d75b0u; recomp_jump(c, 0x9d75b5u); return;
}
__attribute__((noinline)) void fn_009d75b5(X86 *RECOMP_CTX c) {
    wr32(0xb4cdc4u, (uint32_t)(c->r[0]));  /* 009d75b5 MOV dword ptr [0xb4cdc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d75ba RET */
}
__attribute__((noinline)) void fn_009d75c0(X86 *RECOMP_CTX c) {
    {   /* 009d75c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d75c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d75c0u; recomp_jump(c, 0x9d75c5u); return;
}
__attribute__((noinline)) void fn_009d75c5(X86 *RECOMP_CTX c) {
    wr32(0xb4cd98u, (uint32_t)(c->r[0]));  /* 009d75c5 MOV dword ptr [0xb4cd98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d75ca RET */
}
__attribute__((noinline)) void fn_009d75d0(X86 *RECOMP_CTX c) {
    {   /* 009d75d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d75d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d75d0u; recomp_jump(c, 0x9d75d5u); return;
}
__attribute__((noinline)) void fn_009d75d5(X86 *RECOMP_CTX c) {
    wr32(0xb4cde0u, (uint32_t)(c->r[0]));  /* 009d75d5 MOV dword ptr [0xb4cde0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d75da RET */
}
__attribute__((noinline)) void fn_009d75e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cde8u;  /* 009d75e0 MOV ECX,0xb4cde8 */
    c->eip = 0x9d75e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d75e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d75f0(X86 *RECOMP_CTX c) {
    {   /* 009d75f0 PUSH 0xb49cdc */
        uint32_t v_ = 0xb49cdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d75f5 PUSH 0xa4a990 */
        uint32_t v_ = 0xa4a990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cdd0u;  /* 009d75fa MOV ECX,0xb4cdd0 */
    {   /* 009d75ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7604u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d75ffu; recomp_jump(c, 0x9d7604u); return;
}
__attribute__((noinline)) void fn_009d7604(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7604 RET */
}
__attribute__((noinline)) void fn_009d7610(X86 *RECOMP_CTX c) {
    {   /* 009d7610 PUSH 0xb4ce00 */
        uint32_t v_ = 0xb4ce00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7615 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9d761bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9d7615u; recomp_jump(c, 0x9d761bu); return;
}
__attribute__((noinline)) void fn_009d761b(X86 *RECOMP_CTX c) {
    {   /* 009d761b PUSH 0x9e9330 */
        uint32_t v_ = 0x9e9330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7620 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7625u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d7620u; recomp_jump(c, 0x9d7625u); return;
}
__attribute__((noinline)) void fn_009d7625(X86 *RECOMP_CTX c) {
    {   /* 009d7625 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7626 RET */
}
__attribute__((noinline)) void fn_009d7630(X86 *RECOMP_CTX c) {
    {   /* 009d7630 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4cda0u;  /* 009d7632 MOV ECX,0xb4cda0 */
    {   /* 009d7637 CALL 0x55f530 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d763cu);
        recomp_call(c, 0x55f530u);
    }
    c->eip = 0x9d7637u; recomp_jump(c, 0x9d763cu); return;
}
__attribute__((noinline)) void fn_009d763c(X86 *RECOMP_CTX c) {
    {   /* 009d763c PUSH 0x9e9340 */
        uint32_t v_ = 0x9e9340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7641 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7646u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d7641u; recomp_jump(c, 0x9d7646u); return;
}
__attribute__((noinline)) void fn_009d7646(X86 *RECOMP_CTX c) {
    {   /* 009d7646 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7647 RET */
}
__attribute__((noinline)) void fn_009d7650(X86 *RECOMP_CTX c) {
    {   /* 009d7650 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7655u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d7650u; recomp_jump(c, 0x9d7655u); return;
}
__attribute__((noinline)) void fn_009d7655(X86 *RECOMP_CTX c) {
    wr32(0xb4cf24u, (uint32_t)(c->r[0]));  /* 009d7655 MOV dword ptr [0xb4cf24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d765a RET */
}
__attribute__((noinline)) void fn_009d7660(X86 *RECOMP_CTX c) {
    {   /* 009d7660 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7665u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d7660u; recomp_jump(c, 0x9d7665u); return;
}
__attribute__((noinline)) void fn_009d7665(X86 *RECOMP_CTX c) {
    wr32(0xb4cf08u, (uint32_t)(c->r[0]));  /* 009d7665 MOV dword ptr [0xb4cf08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d766a RET */
}
__attribute__((noinline)) void fn_009d7670(X86 *RECOMP_CTX c) {
    {   /* 009d7670 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7675u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d7670u; recomp_jump(c, 0x9d7675u); return;
}
__attribute__((noinline)) void fn_009d7675(X86 *RECOMP_CTX c) {
    wr32(0xb4cf20u, (uint32_t)(c->r[0]));  /* 009d7675 MOV dword ptr [0xb4cf20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d767a RET */
}
__attribute__((noinline)) void fn_009d7680(X86 *RECOMP_CTX c) {
    {   /* 009d7680 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7685u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d7680u; recomp_jump(c, 0x9d7685u); return;
}
__attribute__((noinline)) void fn_009d7685(X86 *RECOMP_CTX c) {
    wr32(0xb4d014u, (uint32_t)(c->r[0]));  /* 009d7685 MOV dword ptr [0xb4d014],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d768a RET */
}
__attribute__((noinline)) void fn_009d7690(X86 *RECOMP_CTX c) {
    {   /* 009d7690 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7695u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d7690u; recomp_jump(c, 0x9d7695u); return;
}
__attribute__((noinline)) void fn_009d7695(X86 *RECOMP_CTX c) {
    wr32(0xb4cf2cu, (uint32_t)(c->r[0]));  /* 009d7695 MOV dword ptr [0xb4cf2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d769a RET */
}
__attribute__((noinline)) void fn_009d76a0(X86 *RECOMP_CTX c) {
    {   /* 009d76a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d76a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d76a0u; recomp_jump(c, 0x9d76a5u); return;
}
__attribute__((noinline)) void fn_009d76a5(X86 *RECOMP_CTX c) {
    wr32(0xb4cf04u, (uint32_t)(c->r[0]));  /* 009d76a5 MOV dword ptr [0xb4cf04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d76aa RET */
}
__attribute__((noinline)) void fn_009d76b0(X86 *RECOMP_CTX c) {
    {   /* 009d76b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d76b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d76b0u; recomp_jump(c, 0x9d76b5u); return;
}
__attribute__((noinline)) void fn_009d76b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d020u, (uint32_t)(c->r[0]));  /* 009d76b5 MOV dword ptr [0xb4d020],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d76ba RET */
}
__attribute__((noinline)) void fn_009d76c0(X86 *RECOMP_CTX c) {
    {   /* 009d76c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d76c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d76c0u; recomp_jump(c, 0x9d76c5u); return;
}
__attribute__((noinline)) void fn_009d76c5(X86 *RECOMP_CTX c) {
    wr32(0xb4cf10u, (uint32_t)(c->r[0]));  /* 009d76c5 MOV dword ptr [0xb4cf10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d76ca RET */
}
__attribute__((noinline)) void fn_009d76d0(X86 *RECOMP_CTX c) {
    {   /* 009d76d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d76d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d76d0u; recomp_jump(c, 0x9d76d5u); return;
}
__attribute__((noinline)) void fn_009d76d5(X86 *RECOMP_CTX c) {
    wr32(0xb4cf18u, (uint32_t)(c->r[0]));  /* 009d76d5 MOV dword ptr [0xb4cf18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d76da RET */
}
__attribute__((noinline)) void fn_009d76e0(X86 *RECOMP_CTX c) {
    {   /* 009d76e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d76e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d76e0u; recomp_jump(c, 0x9d76e5u); return;
}
__attribute__((noinline)) void fn_009d76e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d024u, (uint32_t)(c->r[0]));  /* 009d76e5 MOV dword ptr [0xb4d024],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d76ea RET */
}
__attribute__((noinline)) void fn_009d76f0(X86 *RECOMP_CTX c) {
    {   /* 009d76f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d76f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d76f0u; recomp_jump(c, 0x9d76f5u); return;
}
__attribute__((noinline)) void fn_009d76f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d004u, (uint32_t)(c->r[0]));  /* 009d76f5 MOV dword ptr [0xb4d004],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d76fa RET */
}
__attribute__((noinline)) void fn_009d7700(X86 *RECOMP_CTX c) {
    {   /* 009d7700 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7705u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d7700u; recomp_jump(c, 0x9d7705u); return;
}
__attribute__((noinline)) void fn_009d7705(X86 *RECOMP_CTX c) {
    wr32(0xb4cf14u, (uint32_t)(c->r[0]));  /* 009d7705 MOV dword ptr [0xb4cf14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d770a RET */
}
__attribute__((noinline)) void fn_009d7710(X86 *RECOMP_CTX c) {
    {   /* 009d7710 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7715u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d7710u; recomp_jump(c, 0x9d7715u); return;
}
__attribute__((noinline)) void fn_009d7715(X86 *RECOMP_CTX c) {
    wr32(0xb4d01cu, (uint32_t)(c->r[0]));  /* 009d7715 MOV dword ptr [0xb4d01c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d771a RET */
}
__attribute__((noinline)) void fn_009d7720(X86 *RECOMP_CTX c) {
    {   /* 009d7720 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7725u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d7720u; recomp_jump(c, 0x9d7725u); return;
}
__attribute__((noinline)) void fn_009d7725(X86 *RECOMP_CTX c) {
    wr32(0xb4cf0cu, (uint32_t)(c->r[0]));  /* 009d7725 MOV dword ptr [0xb4cf0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d772a RET */
}
__attribute__((noinline)) void fn_009d7730(X86 *RECOMP_CTX c) {
    {   /* 009d7730 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7735u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d7730u; recomp_jump(c, 0x9d7735u); return;
}
__attribute__((noinline)) void fn_009d7735(X86 *RECOMP_CTX c) {
    wr32(0xb4cf28u, (uint32_t)(c->r[0]));  /* 009d7735 MOV dword ptr [0xb4cf28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d773a RET */
}
__attribute__((noinline)) void fn_009d7740(X86 *RECOMP_CTX c) {
    {   /* 009d7740 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7745u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d7740u; recomp_jump(c, 0x9d7745u); return;
}
__attribute__((noinline)) void fn_009d7745(X86 *RECOMP_CTX c) {
    wr32(0xb4cf38u, (uint32_t)(c->r[0]));  /* 009d7745 MOV dword ptr [0xb4cf38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d774a RET */
}
__attribute__((noinline)) void fn_009d7750(X86 *RECOMP_CTX c) {
    {   /* 009d7750 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7755u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d7750u; recomp_jump(c, 0x9d7755u); return;
}
__attribute__((noinline)) void fn_009d7755(X86 *RECOMP_CTX c) {
    wr32(0xb4cf34u, (uint32_t)(c->r[0]));  /* 009d7755 MOV dword ptr [0xb4cf34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d775a RET */
}
__attribute__((noinline)) void fn_009d7760(X86 *RECOMP_CTX c) {
    {   /* 009d7760 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7765u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d7760u; recomp_jump(c, 0x9d7765u); return;
}
__attribute__((noinline)) void fn_009d7765(X86 *RECOMP_CTX c) {
    wr32(0xb4d000u, (uint32_t)(c->r[0]));  /* 009d7765 MOV dword ptr [0xb4d000],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d776a RET */
}
__attribute__((noinline)) void fn_009d7770(X86 *RECOMP_CTX c) {
    {   /* 009d7770 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7775u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d7770u; recomp_jump(c, 0x9d7775u); return;
}
__attribute__((noinline)) void fn_009d7775(X86 *RECOMP_CTX c) {
    wr32(0xb4cf30u, (uint32_t)(c->r[0]));  /* 009d7775 MOV dword ptr [0xb4cf30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d777a RET */
}
__attribute__((noinline)) void fn_009d7780(X86 *RECOMP_CTX c) {
    {   /* 009d7780 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7785u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d7780u; recomp_jump(c, 0x9d7785u); return;
}
__attribute__((noinline)) void fn_009d7785(X86 *RECOMP_CTX c) {
    wr32(0xb4cf1cu, (uint32_t)(c->r[0]));  /* 009d7785 MOV dword ptr [0xb4cf1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d778a RET */
}
__attribute__((noinline)) void fn_009d7790(X86 *RECOMP_CTX c) {
    {   /* 009d7790 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7795u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d7790u; recomp_jump(c, 0x9d7795u); return;
}
__attribute__((noinline)) void fn_009d7795(X86 *RECOMP_CTX c) {
    wr32(0xb4d008u, (uint32_t)(c->r[0]));  /* 009d7795 MOV dword ptr [0xb4d008],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d779a RET */
}
__attribute__((noinline)) void fn_009d77a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d018u;  /* 009d77a0 MOV ECX,0xb4d018 */
    c->eip = 0x9d77a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d77a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d77b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4cf00u;  /* 009d77b0 MOV ECX,0xb4cf00 */
    c->eip = 0x9d77b5u; recomp_jump(c, 0x721d00u); return;  /* 009d77b5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d77c0(X86 *RECOMP_CTX c) {
    {   /* 009d77c0 PUSH 0xb49cdc */
        uint32_t v_ = 0xb49cdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d77c5 PUSH 0xa4aa00 */
        uint32_t v_ = 0xa4aa00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d00cu;  /* 009d77ca MOV ECX,0xb4d00c */
    {   /* 009d77cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d77d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d77cfu; recomp_jump(c, 0x9d77d4u); return;
}
__attribute__((noinline)) void fn_009d77d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d77d4 RET */
}
__attribute__((noinline)) void fn_009d77e0(X86 *RECOMP_CTX c) {
    {   /* 009d77e0 PUSH 0xb4cf80 */
        uint32_t v_ = 0xb4cf80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d77e5 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9d77ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9d77e5u; recomp_jump(c, 0x9d77ebu); return;
}
__attribute__((noinline)) void fn_009d77eb(X86 *RECOMP_CTX c) {
    {   /* 009d77eb PUSH 0x9e9350 */
        uint32_t v_ = 0x9e9350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d77f0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d77f5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d77f0u; recomp_jump(c, 0x9d77f5u); return;
}
__attribute__((noinline)) void fn_009d77f5(X86 *RECOMP_CTX c) {
    {   /* 009d77f5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d77f6 RET */
}
__attribute__((noinline)) void fn_009d7800(X86 *RECOMP_CTX c) {
    {   /* 009d7800 PUSH 0x9e9360 */
        uint32_t v_ = 0x9e9360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7805 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d780au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d7805u; recomp_jump(c, 0x9d780au); return;
}
__attribute__((noinline)) void fn_009d780a(X86 *RECOMP_CTX c) {
    {   /* 009d780a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d780b RET */
}
__attribute__((noinline)) void fn_009d7810(X86 *RECOMP_CTX c) {
    {   /* 009d7810 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7815u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d7810u; recomp_jump(c, 0x9d7815u); return;
}
__attribute__((noinline)) void fn_009d7815(X86 *RECOMP_CTX c) {
    wr32(0xb4d04cu, (uint32_t)(c->r[0]));  /* 009d7815 MOV dword ptr [0xb4d04c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d781a RET */
}
__attribute__((noinline)) void fn_009d7820(X86 *RECOMP_CTX c) {
    {   /* 009d7820 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7825u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d7820u; recomp_jump(c, 0x9d7825u); return;
}
__attribute__((noinline)) void fn_009d7825(X86 *RECOMP_CTX c) {
    wr32(0xb4d030u, (uint32_t)(c->r[0]));  /* 009d7825 MOV dword ptr [0xb4d030],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d782a RET */
}
__attribute__((noinline)) void fn_009d7830(X86 *RECOMP_CTX c) {
    {   /* 009d7830 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7835u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d7830u; recomp_jump(c, 0x9d7835u); return;
}
__attribute__((noinline)) void fn_009d7835(X86 *RECOMP_CTX c) {
    wr32(0xb4d048u, (uint32_t)(c->r[0]));  /* 009d7835 MOV dword ptr [0xb4d048],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d783a RET */
}
__attribute__((noinline)) void fn_009d7840(X86 *RECOMP_CTX c) {
    {   /* 009d7840 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7845u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d7840u; recomp_jump(c, 0x9d7845u); return;
}
__attribute__((noinline)) void fn_009d7845(X86 *RECOMP_CTX c) {
    wr32(0xb4d078u, (uint32_t)(c->r[0]));  /* 009d7845 MOV dword ptr [0xb4d078],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d784a RET */
}
__attribute__((noinline)) void fn_009d7850(X86 *RECOMP_CTX c) {
    {   /* 009d7850 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7855u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d7850u; recomp_jump(c, 0x9d7855u); return;
}
__attribute__((noinline)) void fn_009d7855(X86 *RECOMP_CTX c) {
    wr32(0xb4d054u, (uint32_t)(c->r[0]));  /* 009d7855 MOV dword ptr [0xb4d054],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d785a RET */
}
__attribute__((noinline)) void fn_009d7860(X86 *RECOMP_CTX c) {
    {   /* 009d7860 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7865u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d7860u; recomp_jump(c, 0x9d7865u); return;
}
__attribute__((noinline)) void fn_009d7865(X86 *RECOMP_CTX c) {
    wr32(0xb4d02cu, (uint32_t)(c->r[0]));  /* 009d7865 MOV dword ptr [0xb4d02c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d786a RET */
}
__attribute__((noinline)) void fn_009d7870(X86 *RECOMP_CTX c) {
    {   /* 009d7870 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7875u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d7870u; recomp_jump(c, 0x9d7875u); return;
}
__attribute__((noinline)) void fn_009d7875(X86 *RECOMP_CTX c) {
    wr32(0xb4d084u, (uint32_t)(c->r[0]));  /* 009d7875 MOV dword ptr [0xb4d084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d787a RET */
}
__attribute__((noinline)) void fn_009d7880(X86 *RECOMP_CTX c) {
    {   /* 009d7880 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7885u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d7880u; recomp_jump(c, 0x9d7885u); return;
}
__attribute__((noinline)) void fn_009d7885(X86 *RECOMP_CTX c) {
    wr32(0xb4d038u, (uint32_t)(c->r[0]));  /* 009d7885 MOV dword ptr [0xb4d038],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d788a RET */
}
__attribute__((noinline)) void fn_009d7890(X86 *RECOMP_CTX c) {
    {   /* 009d7890 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7895u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d7890u; recomp_jump(c, 0x9d7895u); return;
}
__attribute__((noinline)) void fn_009d7895(X86 *RECOMP_CTX c) {
    wr32(0xb4d040u, (uint32_t)(c->r[0]));  /* 009d7895 MOV dword ptr [0xb4d040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d789a RET */
}
__attribute__((noinline)) void fn_009d78a0(X86 *RECOMP_CTX c) {
    {   /* 009d78a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d78a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d78a0u; recomp_jump(c, 0x9d78a5u); return;
}
__attribute__((noinline)) void fn_009d78a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d088u, (uint32_t)(c->r[0]));  /* 009d78a5 MOV dword ptr [0xb4d088],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d78aa RET */
}
__attribute__((noinline)) void fn_009d78b0(X86 *RECOMP_CTX c) {
    {   /* 009d78b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d78b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d78b0u; recomp_jump(c, 0x9d78b5u); return;
}
__attribute__((noinline)) void fn_009d78b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d068u, (uint32_t)(c->r[0]));  /* 009d78b5 MOV dword ptr [0xb4d068],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d78ba RET */
}
__attribute__((noinline)) void fn_009d78c0(X86 *RECOMP_CTX c) {
    {   /* 009d78c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d78c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d78c0u; recomp_jump(c, 0x9d78c5u); return;
}
__attribute__((noinline)) void fn_009d78c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d03cu, (uint32_t)(c->r[0]));  /* 009d78c5 MOV dword ptr [0xb4d03c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d78ca RET */
}
__attribute__((noinline)) void fn_009d78d0(X86 *RECOMP_CTX c) {
    {   /* 009d78d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d78d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d78d0u; recomp_jump(c, 0x9d78d5u); return;
}
__attribute__((noinline)) void fn_009d78d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d080u, (uint32_t)(c->r[0]));  /* 009d78d5 MOV dword ptr [0xb4d080],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d78da RET */
}
__attribute__((noinline)) void fn_009d78e0(X86 *RECOMP_CTX c) {
    {   /* 009d78e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d78e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d78e0u; recomp_jump(c, 0x9d78e5u); return;
}
__attribute__((noinline)) void fn_009d78e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d034u, (uint32_t)(c->r[0]));  /* 009d78e5 MOV dword ptr [0xb4d034],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d78ea RET */
}
__attribute__((noinline)) void fn_009d78f0(X86 *RECOMP_CTX c) {
    {   /* 009d78f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d78f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d78f0u; recomp_jump(c, 0x9d78f5u); return;
}
__attribute__((noinline)) void fn_009d78f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d050u, (uint32_t)(c->r[0]));  /* 009d78f5 MOV dword ptr [0xb4d050],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d78fa RET */
}
__attribute__((noinline)) void fn_009d7900(X86 *RECOMP_CTX c) {
    {   /* 009d7900 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7905u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d7900u; recomp_jump(c, 0x9d7905u); return;
}
__attribute__((noinline)) void fn_009d7905(X86 *RECOMP_CTX c) {
    wr32(0xb4d060u, (uint32_t)(c->r[0]));  /* 009d7905 MOV dword ptr [0xb4d060],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d790a RET */
}
__attribute__((noinline)) void fn_009d7910(X86 *RECOMP_CTX c) {
    {   /* 009d7910 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7915u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d7910u; recomp_jump(c, 0x9d7915u); return;
}
__attribute__((noinline)) void fn_009d7915(X86 *RECOMP_CTX c) {
    wr32(0xb4d05cu, (uint32_t)(c->r[0]));  /* 009d7915 MOV dword ptr [0xb4d05c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d791a RET */
}
__attribute__((noinline)) void fn_009d7920(X86 *RECOMP_CTX c) {
    {   /* 009d7920 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7925u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d7920u; recomp_jump(c, 0x9d7925u); return;
}
__attribute__((noinline)) void fn_009d7925(X86 *RECOMP_CTX c) {
    wr32(0xb4d064u, (uint32_t)(c->r[0]));  /* 009d7925 MOV dword ptr [0xb4d064],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d792a RET */
}
__attribute__((noinline)) void fn_009d7930(X86 *RECOMP_CTX c) {
    {   /* 009d7930 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7935u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d7930u; recomp_jump(c, 0x9d7935u); return;
}
__attribute__((noinline)) void fn_009d7935(X86 *RECOMP_CTX c) {
    wr32(0xb4d058u, (uint32_t)(c->r[0]));  /* 009d7935 MOV dword ptr [0xb4d058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d793a RET */
}
__attribute__((noinline)) void fn_009d7940(X86 *RECOMP_CTX c) {
    {   /* 009d7940 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7945u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d7940u; recomp_jump(c, 0x9d7945u); return;
}
__attribute__((noinline)) void fn_009d7945(X86 *RECOMP_CTX c) {
    wr32(0xb4d044u, (uint32_t)(c->r[0]));  /* 009d7945 MOV dword ptr [0xb4d044],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d794a RET */
}
__attribute__((noinline)) void fn_009d7950(X86 *RECOMP_CTX c) {
    {   /* 009d7950 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7955u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d7950u; recomp_jump(c, 0x9d7955u); return;
}
__attribute__((noinline)) void fn_009d7955(X86 *RECOMP_CTX c) {
    wr32(0xb4d06cu, (uint32_t)(c->r[0]));  /* 009d7955 MOV dword ptr [0xb4d06c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d795a RET */
}
__attribute__((noinline)) void fn_009d7960(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d07cu;  /* 009d7960 MOV ECX,0xb4d07c */
    c->eip = 0x9d7965u; recomp_jump(c, 0x6f0c20u); return;  /* 009d7965 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d7970(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d028u;  /* 009d7970 MOV ECX,0xb4d028 */
    c->eip = 0x9d7975u; recomp_jump(c, 0x721d00u); return;  /* 009d7975 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d7980(X86 *RECOMP_CTX c) {
    {   /* 009d7980 PUSH 0xb48a94 */
        uint32_t v_ = 0xb48a94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7985 PUSH 0xa4aad4 */
        uint32_t v_ = 0xa4aad4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d070u;  /* 009d798a MOV ECX,0xb4d070 */
    {   /* 009d798f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7994u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d798fu; recomp_jump(c, 0x9d7994u); return;
}
__attribute__((noinline)) void fn_009d7994(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7994 RET */
}
__attribute__((noinline)) void fn_009d79a0(X86 *RECOMP_CTX c) {
    {   /* 009d79a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d79a1 MOV EBP,ESP */
    {   /* 009d79a3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d79a6 SUB ESP,0x50 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d79a9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 009d79ae MOV dword ptr [ESP + 0x4c],EAX */
    c->r[0] = 0xa4ac08u;  /* 009d79b2 MOV EAX,0xa4ac08 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d79b7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d79bb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d79bf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d79c3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d79c7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d79ca SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d79cd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 009d79d1 MOV ECX,dword ptr [ESP + 0x4c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d79d5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d79d9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad15b4u, (uint32_t)(c->r[2]));  /* 009d79dd MOV dword ptr [0xad15b4],EDX */
    {   /* 009d79e3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d79e8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d79e3u; recomp_jump(c, 0x9d79e8u); return;
}
__attribute__((noinline)) void fn_009d79e8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d79e8 MOV ESP,EBP */
    {   /* 009d79ea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d79eb RET */
}
__attribute__((noinline)) void fn_009d79f0(X86 *RECOMP_CTX c) {
    {   /* 009d79f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d79f1 MOV EBP,ESP */
    {   /* 009d79f3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d79f6 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d79f9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d79fe MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa4b04cu;  /* 009d7a02 MOV EAX,0xa4b04c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7a07 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7a0b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7a0f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7a13 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7a17 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7a1a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7a1d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d7a21 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7a25 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7a29 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad15c0u, (uint32_t)(c->r[2]));  /* 009d7a2d MOV dword ptr [0xad15c0],EDX */
    {   /* 009d7a33 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7a38u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7a33u; recomp_jump(c, 0x9d7a38u); return;
}
__attribute__((noinline)) void fn_009d7a38(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7a38 MOV ESP,EBP */
    {   /* 009d7a3a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7a3b RET */
}
__attribute__((noinline)) void fn_009d7a40(X86 *RECOMP_CTX c) {
    {   /* 009d7a40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7a41 MOV EBP,ESP */
    {   /* 009d7a43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7a46 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7a49 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d7a4e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa4b0acu;  /* 009d7a52 MOV EAX,0xa4b0ac */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7a57 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7a5b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7a5f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7a63 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7a67 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7a6a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7a6d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d7a71 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7a75 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7a79 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad15ccu, (uint32_t)(c->r[2]));  /* 009d7a7d MOV dword ptr [0xad15cc],EDX */
    {   /* 009d7a83 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7a88u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7a83u; recomp_jump(c, 0x9d7a88u); return;
}
__attribute__((noinline)) void fn_009d7a88(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7a88 MOV ESP,EBP */
    {   /* 009d7a8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7a8b RET */
}
__attribute__((noinline)) void fn_009d7a90(X86 *RECOMP_CTX c) {
    {   /* 009d7a90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7a91 MOV EBP,ESP */
    {   /* 009d7a93 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7a96 SUB ESP,0x80 */
        uint32_t a_ = c->r[4], b_ = 0x80u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7a9c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 009d7aa1 MOV dword ptr [ESP + 0x7c],EAX */
    c->r[0] = 0xa4b138u;  /* 009d7aa5 MOV EAX,0xa4b138 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7aaa MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7aae MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7ab2 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7ab6 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7aba SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7abd SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7ac0 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 009d7ac4 MOV ECX,dword ptr [ESP + 0x7c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7ac8 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7acc MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad15d8u, (uint32_t)(c->r[2]));  /* 009d7ad0 MOV dword ptr [0xad15d8],EDX */
    {   /* 009d7ad6 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7adbu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7ad6u; recomp_jump(c, 0x9d7adbu); return;
}
__attribute__((noinline)) void fn_009d7adb(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7adb MOV ESP,EBP */
    {   /* 009d7add POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7ade RET */
}
__attribute__((noinline)) void fn_009d7ae0(X86 *RECOMP_CTX c) {
    {   /* 009d7ae0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7ae1 MOV EBP,ESP */
    {   /* 009d7ae3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7ae6 SUB ESP,0x90 */
        uint32_t a_ = c->r[4], b_ = 0x90u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7aec MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[0]));  /* 009d7af1 MOV dword ptr [ESP + 0x8c],EAX */
    c->r[0] = 0xa4b17cu;  /* 009d7af8 MOV EAX,0xa4b17c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7afd MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7b01 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7b05 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7b09 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7b0d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7b10 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7b13 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x8cu));  /* 009d7b17 MOV ECX,dword ptr [ESP + 0x8c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7b1e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7b22 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad15f4u, (uint32_t)(c->r[2]));  /* 009d7b26 MOV dword ptr [0xad15f4],EDX */
    {   /* 009d7b2c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7b31u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7b2cu; recomp_jump(c, 0x9d7b31u); return;
}
__attribute__((noinline)) void fn_009d7b31(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7b31 MOV ESP,EBP */
    {   /* 009d7b33 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7b34 RET */
}
__attribute__((noinline)) void fn_009d7b40(X86 *RECOMP_CTX c) {
    {   /* 009d7b40 PUSH 0xb4d094 */
        uint32_t v_ = 0xb4d094u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7b45 PUSH 0xa4b288 */
        uint32_t v_ = 0xa4b288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d08cu;  /* 009d7b4a MOV ECX,0xb4d08c */
    {   /* 009d7b4f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7b54u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d7b4fu; recomp_jump(c, 0x9d7b54u); return;
}
__attribute__((noinline)) void fn_009d7b54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7b54 RET */
}
__attribute__((noinline)) void fn_009d7b60(X86 *RECOMP_CTX c) {
    {   /* 009d7b60 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7b65 PUSH 0xa4b2a4 */
        uint32_t v_ = 0xa4b2a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d094u;  /* 009d7b6a MOV ECX,0xb4d094 */
    {   /* 009d7b6f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7b74u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d7b6fu; recomp_jump(c, 0x9d7b74u); return;
}
__attribute__((noinline)) void fn_009d7b74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7b74 RET */
}
__attribute__((noinline)) void fn_009d7b80(X86 *RECOMP_CTX c) {
    {   /* 009d7b80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7b85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d7b80u; recomp_jump(c, 0x9d7b85u); return;
}
__attribute__((noinline)) void fn_009d7b85(X86 *RECOMP_CTX c) {
    wr32(0xb4d0c4u, (uint32_t)(c->r[0]));  /* 009d7b85 MOV dword ptr [0xb4d0c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7b8a RET */
}
__attribute__((noinline)) void fn_009d7b90(X86 *RECOMP_CTX c) {
    {   /* 009d7b90 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7b95u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d7b90u; recomp_jump(c, 0x9d7b95u); return;
}
__attribute__((noinline)) void fn_009d7b95(X86 *RECOMP_CTX c) {
    wr32(0xb4d0a0u, (uint32_t)(c->r[0]));  /* 009d7b95 MOV dword ptr [0xb4d0a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7b9a RET */
}
__attribute__((noinline)) void fn_009d7ba0(X86 *RECOMP_CTX c) {
    {   /* 009d7ba0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7ba5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d7ba0u; recomp_jump(c, 0x9d7ba5u); return;
}
__attribute__((noinline)) void fn_009d7ba5(X86 *RECOMP_CTX c) {
    wr32(0xb4d0b8u, (uint32_t)(c->r[0]));  /* 009d7ba5 MOV dword ptr [0xb4d0b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7baa RET */
}
__attribute__((noinline)) void fn_009d7bb0(X86 *RECOMP_CTX c) {
    {   /* 009d7bb0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7bb5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d7bb0u; recomp_jump(c, 0x9d7bb5u); return;
}
__attribute__((noinline)) void fn_009d7bb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d0e8u, (uint32_t)(c->r[0]));  /* 009d7bb5 MOV dword ptr [0xb4d0e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7bba RET */
}
__attribute__((noinline)) void fn_009d7bc0(X86 *RECOMP_CTX c) {
    {   /* 009d7bc0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7bc5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d7bc0u; recomp_jump(c, 0x9d7bc5u); return;
}
__attribute__((noinline)) void fn_009d7bc5(X86 *RECOMP_CTX c) {
    wr32(0xb4d0ccu, (uint32_t)(c->r[0]));  /* 009d7bc5 MOV dword ptr [0xb4d0cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7bca RET */
}
__attribute__((noinline)) void fn_009d7bd0(X86 *RECOMP_CTX c) {
    {   /* 009d7bd0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7bd5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d7bd0u; recomp_jump(c, 0x9d7bd5u); return;
}
__attribute__((noinline)) void fn_009d7bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4d09cu, (uint32_t)(c->r[0]));  /* 009d7bd5 MOV dword ptr [0xb4d09c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7bda RET */
}
__attribute__((noinline)) void fn_009d7be0(X86 *RECOMP_CTX c) {
    {   /* 009d7be0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7be5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d7be0u; recomp_jump(c, 0x9d7be5u); return;
}
__attribute__((noinline)) void fn_009d7be5(X86 *RECOMP_CTX c) {
    wr32(0xb4d0f4u, (uint32_t)(c->r[0]));  /* 009d7be5 MOV dword ptr [0xb4d0f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7bea RET */
}
__attribute__((noinline)) void fn_009d7bf0(X86 *RECOMP_CTX c) {
    {   /* 009d7bf0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7bf5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d7bf0u; recomp_jump(c, 0x9d7bf5u); return;
}
__attribute__((noinline)) void fn_009d7bf5(X86 *RECOMP_CTX c) {
    wr32(0xb4d0a8u, (uint32_t)(c->r[0]));  /* 009d7bf5 MOV dword ptr [0xb4d0a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7bfa RET */
}
__attribute__((noinline)) void fn_009d7c00(X86 *RECOMP_CTX c) {
    {   /* 009d7c00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d7c00u; recomp_jump(c, 0x9d7c05u); return;
}
__attribute__((noinline)) void fn_009d7c05(X86 *RECOMP_CTX c) {
    wr32(0xb4d0b0u, (uint32_t)(c->r[0]));  /* 009d7c05 MOV dword ptr [0xb4d0b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c0a RET */
}
__attribute__((noinline)) void fn_009d7c10(X86 *RECOMP_CTX c) {
    {   /* 009d7c10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d7c10u; recomp_jump(c, 0x9d7c15u); return;
}
__attribute__((noinline)) void fn_009d7c15(X86 *RECOMP_CTX c) {
    wr32(0xb4d0f8u, (uint32_t)(c->r[0]));  /* 009d7c15 MOV dword ptr [0xb4d0f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c1a RET */
}
__attribute__((noinline)) void fn_009d7c20(X86 *RECOMP_CTX c) {
    {   /* 009d7c20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d7c20u; recomp_jump(c, 0x9d7c25u); return;
}
__attribute__((noinline)) void fn_009d7c25(X86 *RECOMP_CTX c) {
    wr32(0xb4d0e0u, (uint32_t)(c->r[0]));  /* 009d7c25 MOV dword ptr [0xb4d0e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c2a RET */
}
__attribute__((noinline)) void fn_009d7c30(X86 *RECOMP_CTX c) {
    {   /* 009d7c30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d7c30u; recomp_jump(c, 0x9d7c35u); return;
}
__attribute__((noinline)) void fn_009d7c35(X86 *RECOMP_CTX c) {
    wr32(0xb4d0acu, (uint32_t)(c->r[0]));  /* 009d7c35 MOV dword ptr [0xb4d0ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c3a RET */
}
__attribute__((noinline)) void fn_009d7c40(X86 *RECOMP_CTX c) {
    {   /* 009d7c40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d7c40u; recomp_jump(c, 0x9d7c45u); return;
}
__attribute__((noinline)) void fn_009d7c45(X86 *RECOMP_CTX c) {
    wr32(0xb4d0f0u, (uint32_t)(c->r[0]));  /* 009d7c45 MOV dword ptr [0xb4d0f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c4a RET */
}
__attribute__((noinline)) void fn_009d7c50(X86 *RECOMP_CTX c) {
    {   /* 009d7c50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d7c50u; recomp_jump(c, 0x9d7c55u); return;
}
__attribute__((noinline)) void fn_009d7c55(X86 *RECOMP_CTX c) {
    wr32(0xb4d0a4u, (uint32_t)(c->r[0]));  /* 009d7c55 MOV dword ptr [0xb4d0a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c5a RET */
}
__attribute__((noinline)) void fn_009d7c60(X86 *RECOMP_CTX c) {
    {   /* 009d7c60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d7c60u; recomp_jump(c, 0x9d7c65u); return;
}
__attribute__((noinline)) void fn_009d7c65(X86 *RECOMP_CTX c) {
    wr32(0xb4d0c8u, (uint32_t)(c->r[0]));  /* 009d7c65 MOV dword ptr [0xb4d0c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c6a RET */
}
__attribute__((noinline)) void fn_009d7c70(X86 *RECOMP_CTX c) {
    {   /* 009d7c70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d7c70u; recomp_jump(c, 0x9d7c75u); return;
}
__attribute__((noinline)) void fn_009d7c75(X86 *RECOMP_CTX c) {
    wr32(0xb4d0d8u, (uint32_t)(c->r[0]));  /* 009d7c75 MOV dword ptr [0xb4d0d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c7a RET */
}
__attribute__((noinline)) void fn_009d7c80(X86 *RECOMP_CTX c) {
    {   /* 009d7c80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d7c80u; recomp_jump(c, 0x9d7c85u); return;
}
__attribute__((noinline)) void fn_009d7c85(X86 *RECOMP_CTX c) {
    wr32(0xb4d0d4u, (uint32_t)(c->r[0]));  /* 009d7c85 MOV dword ptr [0xb4d0d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c8a RET */
}
__attribute__((noinline)) void fn_009d7c90(X86 *RECOMP_CTX c) {
    {   /* 009d7c90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7c95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d7c90u; recomp_jump(c, 0x9d7c95u); return;
}
__attribute__((noinline)) void fn_009d7c95(X86 *RECOMP_CTX c) {
    wr32(0xb4d0dcu, (uint32_t)(c->r[0]));  /* 009d7c95 MOV dword ptr [0xb4d0dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7c9a RET */
}
__attribute__((noinline)) void fn_009d7ca0(X86 *RECOMP_CTX c) {
    {   /* 009d7ca0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7ca5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d7ca0u; recomp_jump(c, 0x9d7ca5u); return;
}
__attribute__((noinline)) void fn_009d7ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4d0d0u, (uint32_t)(c->r[0]));  /* 009d7ca5 MOV dword ptr [0xb4d0d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7caa RET */
}
__attribute__((noinline)) void fn_009d7cb0(X86 *RECOMP_CTX c) {
    {   /* 009d7cb0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7cb5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d7cb0u; recomp_jump(c, 0x9d7cb5u); return;
}
__attribute__((noinline)) void fn_009d7cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d0b4u, (uint32_t)(c->r[0]));  /* 009d7cb5 MOV dword ptr [0xb4d0b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7cba RET */
}
__attribute__((noinline)) void fn_009d7cc0(X86 *RECOMP_CTX c) {
    {   /* 009d7cc0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7cc5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d7cc0u; recomp_jump(c, 0x9d7cc5u); return;
}
__attribute__((noinline)) void fn_009d7cc5(X86 *RECOMP_CTX c) {
    wr32(0xb4d0e4u, (uint32_t)(c->r[0]));  /* 009d7cc5 MOV dword ptr [0xb4d0e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7cca RET */
}
__attribute__((noinline)) void fn_009d7cd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d0ecu;  /* 009d7cd0 MOV ECX,0xb4d0ec */
    c->eip = 0x9d7cd5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d7cd5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d7ce0(X86 *RECOMP_CTX c) {
    {   /* 009d7ce0 PUSH 0xb48a94 */
        uint32_t v_ = 0xb48a94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7ce5 PUSH 0xa4b3f4 */
        uint32_t v_ = 0xa4b3f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d0bcu;  /* 009d7cea MOV ECX,0xb4d0bc */
    {   /* 009d7cef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7cf4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d7cefu; recomp_jump(c, 0x9d7cf4u); return;
}
__attribute__((noinline)) void fn_009d7cf4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7cf4 RET */
}
__attribute__((noinline)) void fn_009d7d00(X86 *RECOMP_CTX c) {
    {   /* 009d7d00 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7d01 MOV EBP,ESP */
    {   /* 009d7d03 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7d06 SUB ESP,0x60 */
        uint32_t a_ = c->r[4], b_ = 0x60u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7d09 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 009d7d0e MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = 0xa4b65cu;  /* 009d7d12 MOV EAX,0xa4b65c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7d17 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7d1b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7d1f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7d23 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7d27 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7d2a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7d2d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 009d7d31 MOV ECX,dword ptr [ESP + 0x5c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7d35 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7d39 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1600u, (uint32_t)(c->r[2]));  /* 009d7d3d MOV dword ptr [0xad1600],EDX */
    {   /* 009d7d43 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7d48u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7d43u; recomp_jump(c, 0x9d7d48u); return;
}
__attribute__((noinline)) void fn_009d7d48(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7d48 MOV ESP,EBP */
    {   /* 009d7d4a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7d4b RET */
}
__attribute__((noinline)) void fn_009d7d50(X86 *RECOMP_CTX c) {
    {   /* 009d7d50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7d51 MOV EBP,ESP */
    {   /* 009d7d53 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7d56 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7d59 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d7d5e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa4035cu;  /* 009d7d62 MOV EAX,0xa4035c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7d67 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7d6b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7d6f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7d73 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7d77 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7d7a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7d7d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d7d81 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7d85 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7d89 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad160cu, (uint32_t)(c->r[2]));  /* 009d7d8d MOV dword ptr [0xad160c],EDX */
    {   /* 009d7d93 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7d98u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7d93u; recomp_jump(c, 0x9d7d98u); return;
}
__attribute__((noinline)) void fn_009d7d98(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7d98 MOV ESP,EBP */
    {   /* 009d7d9a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7d9b RET */
}
__attribute__((noinline)) void fn_009d7da0(X86 *RECOMP_CTX c) {
    {   /* 009d7da0 PUSH 0x9e9370 */
        uint32_t v_ = 0x9e9370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7da5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7daau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d7da5u; recomp_jump(c, 0x9d7daau); return;
}
__attribute__((noinline)) void fn_009d7daa(X86 *RECOMP_CTX c) {
    {   /* 009d7daa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7dab RET */
}
__attribute__((noinline)) void fn_009d7db0(X86 *RECOMP_CTX c) {
    {   /* 009d7db0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7db1 MOV EBP,ESP */
    {   /* 009d7db3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7db6 SUB ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7dbc MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x10cu), (uint32_t)(c->r[0]));  /* 009d7dc1 MOV dword ptr [ESP + 0x10c],EAX */
    c->r[0] = 0xa406b0u;  /* 009d7dc8 MOV EAX,0xa406b0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7dcd MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7dd1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7dd5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7dd9 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7ddd SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7de0 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7de3 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 009d7de7 MOV ECX,dword ptr [ESP + 0x10c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7dee MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7df2 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1664u, (uint32_t)(c->r[2]));  /* 009d7df6 MOV dword ptr [0xad1664],EDX */
    {   /* 009d7dfc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7e01u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7dfcu; recomp_jump(c, 0x9d7e01u); return;
}
__attribute__((noinline)) void fn_009d7e01(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7e01 MOV ESP,EBP */
    {   /* 009d7e03 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7e04 RET */
}
__attribute__((noinline)) void fn_009d7e10(X86 *RECOMP_CTX c) {
    {   /* 009d7e10 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7e11 MOV EBP,ESP */
    {   /* 009d7e13 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7e16 SUB ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7e1c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x10cu), (uint32_t)(c->r[0]));  /* 009d7e21 MOV dword ptr [ESP + 0x10c],EAX */
    c->r[0] = 0xa40728u;  /* 009d7e28 MOV EAX,0xa40728 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7e2d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7e31 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7e35 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7e39 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7e3d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7e40 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7e43 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 009d7e47 MOV ECX,dword ptr [ESP + 0x10c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7e4e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7e52 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1670u, (uint32_t)(c->r[2]));  /* 009d7e56 MOV dword ptr [0xad1670],EDX */
    {   /* 009d7e5c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7e61u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7e5cu; recomp_jump(c, 0x9d7e61u); return;
}
__attribute__((noinline)) void fn_009d7e61(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7e61 MOV ESP,EBP */
    {   /* 009d7e63 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7e64 RET */
}
__attribute__((noinline)) void fn_009d7e70(X86 *RECOMP_CTX c) {
    {   /* 009d7e70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7e71 MOV EBP,ESP */
    {   /* 009d7e73 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7e76 SUB ESP,0x30 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d7e79 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 009d7e7e MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = 0xa4bb50u;  /* 009d7e82 MOV EAX,0xa4bb50 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7e87 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7e8b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7e8f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7e93 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7e97 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7e9a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7e9d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 009d7ea1 MOV ECX,dword ptr [ESP + 0x2c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7ea5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7ea9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad167cu, (uint32_t)(c->r[2]));  /* 009d7ead MOV dword ptr [0xad167c],EDX */
    {   /* 009d7eb3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7eb8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7eb3u; recomp_jump(c, 0x9d7eb8u); return;
}
__attribute__((noinline)) void fn_009d7eb8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7eb8 MOV ESP,EBP */
    {   /* 009d7eba POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7ebb RET */
}
__attribute__((noinline)) void fn_009d7ec0(X86 *RECOMP_CTX c) {
    {   /* 009d7ec0 PUSH 0x9e9380 */
        uint32_t v_ = 0x9e9380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d7ec5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7ecau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d7ec5u; recomp_jump(c, 0x9d7ecau); return;
}
__attribute__((noinline)) void fn_009d7eca(X86 *RECOMP_CTX c) {
    {   /* 009d7eca POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7ecb RET */
}
__attribute__((noinline)) void fn_009d7ed0(X86 *RECOMP_CTX c) {
    {   /* 009d7ed0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7ed1 MOV EBP,ESP */
    {   /* 009d7ed3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7ed6 SUB ESP,0x120 */
        uint32_t a_ = c->r[4], b_ = 0x120u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7edc MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 009d7ee1 MOV dword ptr [ESP + 0x11c],EAX */
    c->r[0] = 0xa4bb80u;  /* 009d7ee8 MOV EAX,0xa4bb80 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7eed MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7ef1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7ef5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7ef9 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7efd SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7f00 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7f03 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 009d7f07 MOV ECX,dword ptr [ESP + 0x11c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7f0e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7f12 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1690u, (uint32_t)(c->r[2]));  /* 009d7f16 MOV dword ptr [0xad1690],EDX */
    {   /* 009d7f1c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7f21u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7f1cu; recomp_jump(c, 0x9d7f21u); return;
}
__attribute__((noinline)) void fn_009d7f21(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7f21 MOV ESP,EBP */
    {   /* 009d7f23 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7f24 RET */
}
__attribute__((noinline)) void fn_009d7f30(X86 *RECOMP_CTX c) {
    {   /* 009d7f30 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7f31 MOV EBP,ESP */
    {   /* 009d7f33 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7f36 SUB ESP,0x120 */
        uint32_t a_ = c->r[4], b_ = 0x120u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7f3c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 009d7f41 MOV dword ptr [ESP + 0x11c],EAX */
    c->r[0] = 0xa4bc00u;  /* 009d7f48 MOV EAX,0xa4bc00 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7f4d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7f51 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7f55 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7f59 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7f5d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7f60 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7f63 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 009d7f67 MOV ECX,dword ptr [ESP + 0x11c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7f6e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7f72 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad169cu, (uint32_t)(c->r[2]));  /* 009d7f76 MOV dword ptr [0xad169c],EDX */
    {   /* 009d7f7c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7f81u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7f7cu; recomp_jump(c, 0x9d7f81u); return;
}
__attribute__((noinline)) void fn_009d7f81(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7f81 MOV ESP,EBP */
    {   /* 009d7f83 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7f84 RET */
}
__attribute__((noinline)) void fn_009d7f90(X86 *RECOMP_CTX c) {
    {   /* 009d7f90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7f91 MOV EBP,ESP */
    {   /* 009d7f93 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7f96 SUB ESP,0x120 */
        uint32_t a_ = c->r[4], b_ = 0x120u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7f9c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 009d7fa1 MOV dword ptr [ESP + 0x11c],EAX */
    c->r[0] = 0xa4bcb0u;  /* 009d7fa8 MOV EAX,0xa4bcb0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d7fad MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d7fb1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7fb5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d7fb9 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d7fbd SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d7fc0 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d7fc3 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 009d7fc7 MOV ECX,dword ptr [ESP + 0x11c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d7fce MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d7fd2 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad16a8u, (uint32_t)(c->r[2]));  /* 009d7fd6 MOV dword ptr [0xad16a8],EDX */
    {   /* 009d7fdc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d7fe1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d7fdcu; recomp_jump(c, 0x9d7fe1u); return;
}
__attribute__((noinline)) void fn_009d7fe1(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d7fe1 MOV ESP,EBP */
    {   /* 009d7fe3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d7fe4 RET */
}
__attribute__((noinline)) void fn_009d7ff0(X86 *RECOMP_CTX c) {
    {   /* 009d7ff0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d7ff1 MOV EBP,ESP */
    {   /* 009d7ff3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d7ff6 SUB ESP,0x120 */
        uint32_t a_ = c->r[4], b_ = 0x120u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d7ffc MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 009d8001 MOV dword ptr [ESP + 0x11c],EAX */
    c->r[0] = 0xa4bd28u;  /* 009d8008 MOV EAX,0xa4bd28 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d800d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d8011 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d8015 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d8019 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d801d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d8020 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d8023 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 009d8027 MOV ECX,dword ptr [ESP + 0x11c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d802e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d8032 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad16b4u, (uint32_t)(c->r[2]));  /* 009d8036 MOV dword ptr [0xad16b4],EDX */
    {   /* 009d803c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8041u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d803cu; recomp_jump(c, 0x9d8041u); return;
}
__attribute__((noinline)) void fn_009d8041(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d8041 MOV ESP,EBP */
    {   /* 009d8043 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8044 RET */
}
__attribute__((noinline)) void fn_009d8050(X86 *RECOMP_CTX c) {
    {   /* 009d8050 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d8051 MOV EBP,ESP */
    {   /* 009d8053 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d8056 SUB ESP,0x150 */
        uint32_t a_ = c->r[4], b_ = 0x150u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d805c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x14cu), (uint32_t)(c->r[0]));  /* 009d8061 MOV dword ptr [ESP + 0x14c],EAX */
    c->r[0] = 0xa4bdd8u;  /* 009d8068 MOV EAX,0xa4bdd8 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d806d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d8071 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d8075 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d8079 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d807d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d8080 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d8083 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x14cu));  /* 009d8087 MOV ECX,dword ptr [ESP + 0x14c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d808e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d8092 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad16c0u, (uint32_t)(c->r[2]));  /* 009d8096 MOV dword ptr [0xad16c0],EDX */
    {   /* 009d809c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d80a1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d809cu; recomp_jump(c, 0x9d80a1u); return;
}
__attribute__((noinline)) void fn_009d80a1(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d80a1 MOV ESP,EBP */
    {   /* 009d80a3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d80a4 RET */
}
__attribute__((noinline)) void fn_009d80b0(X86 *RECOMP_CTX c) {
    {   /* 009d80b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d80b1 MOV EBP,ESP */
    {   /* 009d80b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d80b6 SUB ESP,0x30 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d80b9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 009d80be MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = 0xa4be54u;  /* 009d80c2 MOV EAX,0xa4be54 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d80c7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d80cb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d80cf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d80d3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d80d7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d80da SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d80dd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 009d80e1 MOV ECX,dword ptr [ESP + 0x2c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d80e5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d80e9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad16ccu, (uint32_t)(c->r[2]));  /* 009d80ed MOV dword ptr [0xad16cc],EDX */
    {   /* 009d80f3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d80f8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d80f3u; recomp_jump(c, 0x9d80f8u); return;
}
__attribute__((noinline)) void fn_009d80f8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d80f8 MOV ESP,EBP */
    {   /* 009d80fa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d80fb RET */
}
__attribute__((noinline)) void fn_009d8100(X86 *RECOMP_CTX c) {
    {   /* 009d8100 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d8101 MOV EBP,ESP */
    {   /* 009d8103 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d8106 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d8109 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d810e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa4bf34u;  /* 009d8112 MOV EAX,0xa4bf34 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d8117 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d811b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d811f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d8123 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d8127 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d812a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d812d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d8131 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d8135 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d8139 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad16d8u, (uint32_t)(c->r[2]));  /* 009d813d MOV dword ptr [0xad16d8],EDX */
    {   /* 009d8143 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8148u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d8143u; recomp_jump(c, 0x9d8148u); return;
}
__attribute__((noinline)) void fn_009d8148(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d8148 MOV ESP,EBP */
    {   /* 009d814a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d814b RET */
}
__attribute__((noinline)) void fn_009d8150(X86 *RECOMP_CTX c) {
    {   /* 009d8150 CALL 0x7d75d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8155u);
        recomp_call(c, 0x7d75d0u);
    }
    c->eip = 0x9d8150u; recomp_jump(c, 0x9d8155u); return;
}
__attribute__((noinline)) void fn_009d8155(X86 *RECOMP_CTX c) {
    wr32(0xb4d108u, (uint32_t)(0xa4bfb4u));  /* 009d8155 MOV dword ptr [0xb4d108],0xa4bfb4 */
    wr32(0xb4d10cu, (uint32_t)(0x7d75b0u));  /* 009d815f MOV dword ptr [0xb4d10c],0x7d75b0 */
    wr32(0xb4d110u, (uint32_t)(c->r[0]));  /* 009d8169 MOV dword ptr [0xb4d110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d816e RET */
}
__attribute__((noinline)) void fn_009d8170(X86 *RECOMP_CTX c) {
    {   /* 009d8170 CALL 0x7d9bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8175u);
        recomp_call(c, 0x7d9bc0u);
    }
    c->eip = 0x9d8170u; recomp_jump(c, 0x9d8175u); return;
}
__attribute__((noinline)) void fn_009d8175(X86 *RECOMP_CTX c) {
    wr32(0xb4d114u, (uint32_t)(0xa4c060u));  /* 009d8175 MOV dword ptr [0xb4d114],0xa4c060 */
    wr32(0xb4d118u, (uint32_t)(0x7d9b80u));  /* 009d817f MOV dword ptr [0xb4d118],0x7d9b80 */
    wr32(0xb4d11cu, (uint32_t)(c->r[0]));  /* 009d8189 MOV dword ptr [0xb4d11c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d818e RET */
}
__attribute__((noinline)) void fn_009d8190(X86 *RECOMP_CTX c) {
    {   /* 009d8190 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d8191 MOV EBP,ESP */
    {   /* 009d8193 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d8196 SUB ESP,0x50 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d8199 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 009d819e MOV dword ptr [ESP + 0x4c],EAX */
    c->r[0] = 0xa4c088u;  /* 009d81a2 MOV EAX,0xa4c088 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d81a7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d81ab MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d81af MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d81b3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d81b7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d81ba SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d81bd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 009d81c1 MOV ECX,dword ptr [ESP + 0x4c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d81c5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d81c9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad16f0u, (uint32_t)(c->r[2]));  /* 009d81cd MOV dword ptr [0xad16f0],EDX */
    {   /* 009d81d3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d81d8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d81d3u; recomp_jump(c, 0x9d81d8u); return;
}
__attribute__((noinline)) void fn_009d81d8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d81d8 MOV ESP,EBP */
    {   /* 009d81da POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d81db RET */
}
__attribute__((noinline)) void fn_009d81e0(X86 *RECOMP_CTX c) {
    {   /* 009d81e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d81e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d81e0u; recomp_jump(c, 0x9d81e5u); return;
}
__attribute__((noinline)) void fn_009d81e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d148u, (uint32_t)(c->r[0]));  /* 009d81e5 MOV dword ptr [0xb4d148],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d81ea RET */
}
__attribute__((noinline)) void fn_009d81f0(X86 *RECOMP_CTX c) {
    {   /* 009d81f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d81f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d81f0u; recomp_jump(c, 0x9d81f5u); return;
}
__attribute__((noinline)) void fn_009d81f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d124u, (uint32_t)(c->r[0]));  /* 009d81f5 MOV dword ptr [0xb4d124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d81fa RET */
}
__attribute__((noinline)) void fn_009d8200(X86 *RECOMP_CTX c) {
    {   /* 009d8200 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8205u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d8200u; recomp_jump(c, 0x9d8205u); return;
}
__attribute__((noinline)) void fn_009d8205(X86 *RECOMP_CTX c) {
    wr32(0xb4d13cu, (uint32_t)(c->r[0]));  /* 009d8205 MOV dword ptr [0xb4d13c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d820a RET */
}
__attribute__((noinline)) void fn_009d8210(X86 *RECOMP_CTX c) {
    {   /* 009d8210 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8215u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d8210u; recomp_jump(c, 0x9d8215u); return;
}
__attribute__((noinline)) void fn_009d8215(X86 *RECOMP_CTX c) {
    wr32(0xb4d16cu, (uint32_t)(c->r[0]));  /* 009d8215 MOV dword ptr [0xb4d16c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d821a RET */
}
__attribute__((noinline)) void fn_009d8220(X86 *RECOMP_CTX c) {
    {   /* 009d8220 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8225u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d8220u; recomp_jump(c, 0x9d8225u); return;
}
__attribute__((noinline)) void fn_009d8225(X86 *RECOMP_CTX c) {
    wr32(0xb4d150u, (uint32_t)(c->r[0]));  /* 009d8225 MOV dword ptr [0xb4d150],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d822a RET */
}
__attribute__((noinline)) void fn_009d8230(X86 *RECOMP_CTX c) {
    {   /* 009d8230 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8235u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d8230u; recomp_jump(c, 0x9d8235u); return;
}
__attribute__((noinline)) void fn_009d8235(X86 *RECOMP_CTX c) {
    wr32(0xb4d120u, (uint32_t)(c->r[0]));  /* 009d8235 MOV dword ptr [0xb4d120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d823a RET */
}
__attribute__((noinline)) void fn_009d8240(X86 *RECOMP_CTX c) {
    {   /* 009d8240 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8245u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d8240u; recomp_jump(c, 0x9d8245u); return;
}
__attribute__((noinline)) void fn_009d8245(X86 *RECOMP_CTX c) {
    wr32(0xb4d178u, (uint32_t)(c->r[0]));  /* 009d8245 MOV dword ptr [0xb4d178],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d824a RET */
}
__attribute__((noinline)) void fn_009d8250(X86 *RECOMP_CTX c) {
    {   /* 009d8250 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8255u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d8250u; recomp_jump(c, 0x9d8255u); return;
}
__attribute__((noinline)) void fn_009d8255(X86 *RECOMP_CTX c) {
    wr32(0xb4d12cu, (uint32_t)(c->r[0]));  /* 009d8255 MOV dword ptr [0xb4d12c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d825a RET */
}
__attribute__((noinline)) void fn_009d8260(X86 *RECOMP_CTX c) {
    {   /* 009d8260 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8265u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d8260u; recomp_jump(c, 0x9d8265u); return;
}
__attribute__((noinline)) void fn_009d8265(X86 *RECOMP_CTX c) {
    wr32(0xb4d134u, (uint32_t)(c->r[0]));  /* 009d8265 MOV dword ptr [0xb4d134],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d826a RET */
}
__attribute__((noinline)) void fn_009d8270(X86 *RECOMP_CTX c) {
    {   /* 009d8270 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8275u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d8270u; recomp_jump(c, 0x9d8275u); return;
}
__attribute__((noinline)) void fn_009d8275(X86 *RECOMP_CTX c) {
    wr32(0xb4d17cu, (uint32_t)(c->r[0]));  /* 009d8275 MOV dword ptr [0xb4d17c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d827a RET */
}
__attribute__((noinline)) void fn_009d8280(X86 *RECOMP_CTX c) {
    {   /* 009d8280 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8285u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d8280u; recomp_jump(c, 0x9d8285u); return;
}
__attribute__((noinline)) void fn_009d8285(X86 *RECOMP_CTX c) {
    wr32(0xb4d164u, (uint32_t)(c->r[0]));  /* 009d8285 MOV dword ptr [0xb4d164],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d828a RET */
}
__attribute__((noinline)) void fn_009d8290(X86 *RECOMP_CTX c) {
    {   /* 009d8290 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8295u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8290u; recomp_jump(c, 0x9d8295u); return;
}
__attribute__((noinline)) void fn_009d8295(X86 *RECOMP_CTX c) {
    wr32(0xb4d130u, (uint32_t)(c->r[0]));  /* 009d8295 MOV dword ptr [0xb4d130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d829a RET */
}
__attribute__((noinline)) void fn_009d82a0(X86 *RECOMP_CTX c) {
    {   /* 009d82a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d82a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d82a0u; recomp_jump(c, 0x9d82a5u); return;
}
__attribute__((noinline)) void fn_009d82a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d174u, (uint32_t)(c->r[0]));  /* 009d82a5 MOV dword ptr [0xb4d174],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d82aa RET */
}
__attribute__((noinline)) void fn_009d82b0(X86 *RECOMP_CTX c) {
    {   /* 009d82b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d82b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d82b0u; recomp_jump(c, 0x9d82b5u); return;
}
__attribute__((noinline)) void fn_009d82b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d128u, (uint32_t)(c->r[0]));  /* 009d82b5 MOV dword ptr [0xb4d128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d82ba RET */
}
__attribute__((noinline)) void fn_009d82c0(X86 *RECOMP_CTX c) {
    {   /* 009d82c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d82c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d82c0u; recomp_jump(c, 0x9d82c5u); return;
}
__attribute__((noinline)) void fn_009d82c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d14cu, (uint32_t)(c->r[0]));  /* 009d82c5 MOV dword ptr [0xb4d14c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d82ca RET */
}
__attribute__((noinline)) void fn_009d82d0(X86 *RECOMP_CTX c) {
    {   /* 009d82d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d82d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d82d0u; recomp_jump(c, 0x9d82d5u); return;
}
__attribute__((noinline)) void fn_009d82d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d15cu, (uint32_t)(c->r[0]));  /* 009d82d5 MOV dword ptr [0xb4d15c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d82da RET */
}
__attribute__((noinline)) void fn_009d82e0(X86 *RECOMP_CTX c) {
    {   /* 009d82e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d82e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d82e0u; recomp_jump(c, 0x9d82e5u); return;
}
__attribute__((noinline)) void fn_009d82e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d158u, (uint32_t)(c->r[0]));  /* 009d82e5 MOV dword ptr [0xb4d158],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d82ea RET */
}
__attribute__((noinline)) void fn_009d82f0(X86 *RECOMP_CTX c) {
    {   /* 009d82f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d82f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d82f0u; recomp_jump(c, 0x9d82f5u); return;
}
__attribute__((noinline)) void fn_009d82f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d160u, (uint32_t)(c->r[0]));  /* 009d82f5 MOV dword ptr [0xb4d160],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d82fa RET */
}
__attribute__((noinline)) void fn_009d8300(X86 *RECOMP_CTX c) {
    {   /* 009d8300 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8305u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d8300u; recomp_jump(c, 0x9d8305u); return;
}
__attribute__((noinline)) void fn_009d8305(X86 *RECOMP_CTX c) {
    wr32(0xb4d154u, (uint32_t)(c->r[0]));  /* 009d8305 MOV dword ptr [0xb4d154],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d830a RET */
}
__attribute__((noinline)) void fn_009d8310(X86 *RECOMP_CTX c) {
    {   /* 009d8310 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8315u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d8310u; recomp_jump(c, 0x9d8315u); return;
}
__attribute__((noinline)) void fn_009d8315(X86 *RECOMP_CTX c) {
    wr32(0xb4d138u, (uint32_t)(c->r[0]));  /* 009d8315 MOV dword ptr [0xb4d138],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d831a RET */
}
__attribute__((noinline)) void fn_009d8320(X86 *RECOMP_CTX c) {
    {   /* 009d8320 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8325u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d8320u; recomp_jump(c, 0x9d8325u); return;
}
__attribute__((noinline)) void fn_009d8325(X86 *RECOMP_CTX c) {
    wr32(0xb4d168u, (uint32_t)(c->r[0]));  /* 009d8325 MOV dword ptr [0xb4d168],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d832a RET */
}
__attribute__((noinline)) void fn_009d8330(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d170u;  /* 009d8330 MOV ECX,0xb4d170 */
    c->eip = 0x9d8335u; recomp_jump(c, 0x6f0c20u); return;  /* 009d8335 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d8340(X86 *RECOMP_CTX c) {
    {   /* 009d8340 PUSH 0xb4bb20 */
        uint32_t v_ = 0xb4bb20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8345 PUSH 0xa4c1b4 */
        uint32_t v_ = 0xa4c1b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d140u;  /* 009d834a MOV ECX,0xb4d140 */
    {   /* 009d834f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8354u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d834fu; recomp_jump(c, 0x9d8354u); return;
}
__attribute__((noinline)) void fn_009d8354(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8354 RET */
}
__attribute__((noinline)) void fn_009d8360(X86 *RECOMP_CTX c) {
    {   /* 009d8360 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8365u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d8360u; recomp_jump(c, 0x9d8365u); return;
}
__attribute__((noinline)) void fn_009d8365(X86 *RECOMP_CTX c) {
    wr32(0xb4d1a4u, (uint32_t)(c->r[0]));  /* 009d8365 MOV dword ptr [0xb4d1a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d836a RET */
}
__attribute__((noinline)) void fn_009d8370(X86 *RECOMP_CTX c) {
    {   /* 009d8370 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8375u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d8370u; recomp_jump(c, 0x9d8375u); return;
}
__attribute__((noinline)) void fn_009d8375(X86 *RECOMP_CTX c) {
    wr32(0xb4d188u, (uint32_t)(c->r[0]));  /* 009d8375 MOV dword ptr [0xb4d188],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d837a RET */
}
__attribute__((noinline)) void fn_009d8380(X86 *RECOMP_CTX c) {
    {   /* 009d8380 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8385u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d8380u; recomp_jump(c, 0x9d8385u); return;
}
__attribute__((noinline)) void fn_009d8385(X86 *RECOMP_CTX c) {
    wr32(0xb4d1a0u, (uint32_t)(c->r[0]));  /* 009d8385 MOV dword ptr [0xb4d1a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d838a RET */
}
__attribute__((noinline)) void fn_009d8390(X86 *RECOMP_CTX c) {
    {   /* 009d8390 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8395u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d8390u; recomp_jump(c, 0x9d8395u); return;
}
__attribute__((noinline)) void fn_009d8395(X86 *RECOMP_CTX c) {
    wr32(0xb4d1c8u, (uint32_t)(c->r[0]));  /* 009d8395 MOV dword ptr [0xb4d1c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d839a RET */
}
__attribute__((noinline)) void fn_009d83a0(X86 *RECOMP_CTX c) {
    {   /* 009d83a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d83a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d83a0u; recomp_jump(c, 0x9d83a5u); return;
}
__attribute__((noinline)) void fn_009d83a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d1acu, (uint32_t)(c->r[0]));  /* 009d83a5 MOV dword ptr [0xb4d1ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d83aa RET */
}
__attribute__((noinline)) void fn_009d83b0(X86 *RECOMP_CTX c) {
    {   /* 009d83b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d83b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d83b0u; recomp_jump(c, 0x9d83b5u); return;
}
__attribute__((noinline)) void fn_009d83b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d184u, (uint32_t)(c->r[0]));  /* 009d83b5 MOV dword ptr [0xb4d184],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d83ba RET */
}
__attribute__((noinline)) void fn_009d83c0(X86 *RECOMP_CTX c) {
    {   /* 009d83c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d83c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d83c0u; recomp_jump(c, 0x9d83c5u); return;
}
__attribute__((noinline)) void fn_009d83c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d1dcu, (uint32_t)(c->r[0]));  /* 009d83c5 MOV dword ptr [0xb4d1dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d83ca RET */
}
__attribute__((noinline)) void fn_009d83d0(X86 *RECOMP_CTX c) {
    {   /* 009d83d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d83d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d83d0u; recomp_jump(c, 0x9d83d5u); return;
}
__attribute__((noinline)) void fn_009d83d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d190u, (uint32_t)(c->r[0]));  /* 009d83d5 MOV dword ptr [0xb4d190],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d83da RET */
}
__attribute__((noinline)) void fn_009d83e0(X86 *RECOMP_CTX c) {
    {   /* 009d83e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d83e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d83e0u; recomp_jump(c, 0x9d83e5u); return;
}
__attribute__((noinline)) void fn_009d83e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d198u, (uint32_t)(c->r[0]));  /* 009d83e5 MOV dword ptr [0xb4d198],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d83ea RET */
}
__attribute__((noinline)) void fn_009d83f0(X86 *RECOMP_CTX c) {
    {   /* 009d83f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d83f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d83f0u; recomp_jump(c, 0x9d83f5u); return;
}
__attribute__((noinline)) void fn_009d83f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d1e0u, (uint32_t)(c->r[0]));  /* 009d83f5 MOV dword ptr [0xb4d1e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d83fa RET */
}
__attribute__((noinline)) void fn_009d8400(X86 *RECOMP_CTX c) {
    {   /* 009d8400 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8405u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d8400u; recomp_jump(c, 0x9d8405u); return;
}
__attribute__((noinline)) void fn_009d8405(X86 *RECOMP_CTX c) {
    wr32(0xb4d1c0u, (uint32_t)(c->r[0]));  /* 009d8405 MOV dword ptr [0xb4d1c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d840a RET */
}
__attribute__((noinline)) void fn_009d8410(X86 *RECOMP_CTX c) {
    {   /* 009d8410 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8415u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8410u; recomp_jump(c, 0x9d8415u); return;
}
__attribute__((noinline)) void fn_009d8415(X86 *RECOMP_CTX c) {
    wr32(0xb4d194u, (uint32_t)(c->r[0]));  /* 009d8415 MOV dword ptr [0xb4d194],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d841a RET */
}
__attribute__((noinline)) void fn_009d8420(X86 *RECOMP_CTX c) {
    {   /* 009d8420 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8425u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d8420u; recomp_jump(c, 0x9d8425u); return;
}
__attribute__((noinline)) void fn_009d8425(X86 *RECOMP_CTX c) {
    wr32(0xb4d1d8u, (uint32_t)(c->r[0]));  /* 009d8425 MOV dword ptr [0xb4d1d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d842a RET */
}
__attribute__((noinline)) void fn_009d8430(X86 *RECOMP_CTX c) {
    {   /* 009d8430 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8435u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d8430u; recomp_jump(c, 0x9d8435u); return;
}
__attribute__((noinline)) void fn_009d8435(X86 *RECOMP_CTX c) {
    wr32(0xb4d18cu, (uint32_t)(c->r[0]));  /* 009d8435 MOV dword ptr [0xb4d18c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d843a RET */
}
__attribute__((noinline)) void fn_009d8440(X86 *RECOMP_CTX c) {
    {   /* 009d8440 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8445u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d8440u; recomp_jump(c, 0x9d8445u); return;
}
__attribute__((noinline)) void fn_009d8445(X86 *RECOMP_CTX c) {
    wr32(0xb4d1a8u, (uint32_t)(c->r[0]));  /* 009d8445 MOV dword ptr [0xb4d1a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d844a RET */
}
__attribute__((noinline)) void fn_009d8450(X86 *RECOMP_CTX c) {
    {   /* 009d8450 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8455u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d8450u; recomp_jump(c, 0x9d8455u); return;
}
__attribute__((noinline)) void fn_009d8455(X86 *RECOMP_CTX c) {
    wr32(0xb4d1b8u, (uint32_t)(c->r[0]));  /* 009d8455 MOV dword ptr [0xb4d1b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d845a RET */
}
__attribute__((noinline)) void fn_009d8460(X86 *RECOMP_CTX c) {
    {   /* 009d8460 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8465u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d8460u; recomp_jump(c, 0x9d8465u); return;
}
__attribute__((noinline)) void fn_009d8465(X86 *RECOMP_CTX c) {
    wr32(0xb4d1b4u, (uint32_t)(c->r[0]));  /* 009d8465 MOV dword ptr [0xb4d1b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d846a RET */
}
__attribute__((noinline)) void fn_009d8470(X86 *RECOMP_CTX c) {
    {   /* 009d8470 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8475u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d8470u; recomp_jump(c, 0x9d8475u); return;
}
__attribute__((noinline)) void fn_009d8475(X86 *RECOMP_CTX c) {
    wr32(0xb4d1bcu, (uint32_t)(c->r[0]));  /* 009d8475 MOV dword ptr [0xb4d1bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d847a RET */
}
__attribute__((noinline)) void fn_009d8480(X86 *RECOMP_CTX c) {
    {   /* 009d8480 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8485u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d8480u; recomp_jump(c, 0x9d8485u); return;
}
__attribute__((noinline)) void fn_009d8485(X86 *RECOMP_CTX c) {
    wr32(0xb4d1b0u, (uint32_t)(c->r[0]));  /* 009d8485 MOV dword ptr [0xb4d1b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d848a RET */
}
__attribute__((noinline)) void fn_009d8490(X86 *RECOMP_CTX c) {
    {   /* 009d8490 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8495u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d8490u; recomp_jump(c, 0x9d8495u); return;
}
__attribute__((noinline)) void fn_009d8495(X86 *RECOMP_CTX c) {
    wr32(0xb4d19cu, (uint32_t)(c->r[0]));  /* 009d8495 MOV dword ptr [0xb4d19c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d849a RET */
}
__attribute__((noinline)) void fn_009d84a0(X86 *RECOMP_CTX c) {
    {   /* 009d84a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d84a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d84a0u; recomp_jump(c, 0x9d84a5u); return;
}
__attribute__((noinline)) void fn_009d84a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d1c4u, (uint32_t)(c->r[0]));  /* 009d84a5 MOV dword ptr [0xb4d1c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d84aa RET */
}
__attribute__((noinline)) void fn_009d84b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d1d4u;  /* 009d84b0 MOV ECX,0xb4d1d4 */
    c->eip = 0x9d84b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d84b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d84c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d180u;  /* 009d84c0 MOV ECX,0xb4d180 */
    c->eip = 0x9d84c5u; recomp_jump(c, 0x721d00u); return;  /* 009d84c5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d84d0(X86 *RECOMP_CTX c) {
    {   /* 009d84d0 PUSH 0xb49c34 */
        uint32_t v_ = 0xb49c34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d84d5 PUSH 0xa4c23c */
        uint32_t v_ = 0xa4c23cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d1ccu;  /* 009d84da MOV ECX,0xb4d1cc */
    {   /* 009d84df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d84e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d84dfu; recomp_jump(c, 0x9d84e4u); return;
}
__attribute__((noinline)) void fn_009d84e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d84e4 RET */
}
__attribute__((noinline)) void fn_009d84f0(X86 *RECOMP_CTX c) {
    {   /* 009d84f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d84f1 MOV EBP,ESP */
    {   /* 009d84f3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d84f6 SUB ESP,0xb0 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d84fc MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[0]));  /* 009d8501 MOV dword ptr [ESP + 0xac],EAX */
    c->r[0] = 0xa4c264u;  /* 009d8508 MOV EAX,0xa4c264 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d850d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d8511 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d8515 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d8519 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d851d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d8520 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d8523 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xacu));  /* 009d8527 MOV ECX,dword ptr [ESP + 0xac] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d852e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d8532 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad16fcu, (uint32_t)(c->r[2]));  /* 009d8536 MOV dword ptr [0xad16fc],EDX */
    {   /* 009d853c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8541u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d853cu; recomp_jump(c, 0x9d8541u); return;
}
__attribute__((noinline)) void fn_009d8541(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d8541 MOV ESP,EBP */
    {   /* 009d8543 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8544 RET */
}
__attribute__((noinline)) void fn_009d8550(X86 *RECOMP_CTX c) {
    {   /* 009d8550 PUSH 0xb49504 */
        uint32_t v_ = 0xb49504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8555 PUSH 0xa4428c */
        uint32_t v_ = 0xa4428cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d1e4u;  /* 009d855a MOV ECX,0xb4d1e4 */
    {   /* 009d855f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8564u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d855fu; recomp_jump(c, 0x9d8564u); return;
}
__attribute__((noinline)) void fn_009d8564(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8564 RET */
}
__attribute__((noinline)) void fn_009d8570(X86 *RECOMP_CTX c) {
    {   /* 009d8570 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8575 PUSH 0xa44270 */
        uint32_t v_ = 0xa44270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d1ecu;  /* 009d857a MOV ECX,0xb4d1ec */
    {   /* 009d857f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8584u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d857fu; recomp_jump(c, 0x9d8584u); return;
}
__attribute__((noinline)) void fn_009d8584(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8584 RET */
}
__attribute__((noinline)) void fn_009d8590(X86 *RECOMP_CTX c) {
    {   /* 009d8590 PUSH 0x9e9390 */
        uint32_t v_ = 0x9e9390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8595 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d859au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d8595u; recomp_jump(c, 0x9d859au); return;
}
__attribute__((noinline)) void fn_009d859a(X86 *RECOMP_CTX c) {
    {   /* 009d859a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d859b RET */
}
__attribute__((noinline)) void fn_009d85a0(X86 *RECOMP_CTX c) {
    {   /* 009d85a0 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d85a5 PUSH 0xa44214 */
        uint32_t v_ = 0xa44214u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d1f8u;  /* 009d85aa MOV ECX,0xb4d1f8 */
    {   /* 009d85af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d85b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d85afu; recomp_jump(c, 0x9d85b4u); return;
}
__attribute__((noinline)) void fn_009d85b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d85b4 RET */
}
__attribute__((noinline)) void fn_009d85c0(X86 *RECOMP_CTX c) {
    {   /* 009d85c0 PUSH 0x9e93c0 */
        uint32_t v_ = 0x9e93c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d85c5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d85cau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d85c5u; recomp_jump(c, 0x9d85cau); return;
}
__attribute__((noinline)) void fn_009d85ca(X86 *RECOMP_CTX c) {
    {   /* 009d85ca POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d85cb RET */
}
__attribute__((noinline)) void fn_009d85d0(X86 *RECOMP_CTX c) {
    {   /* 009d85d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d85d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d85d0u; recomp_jump(c, 0x9d85d5u); return;
}
__attribute__((noinline)) void fn_009d85d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d22cu, (uint32_t)(c->r[0]));  /* 009d85d5 MOV dword ptr [0xb4d22c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d85da RET */
}
__attribute__((noinline)) void fn_009d85e0(X86 *RECOMP_CTX c) {
    {   /* 009d85e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d85e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d85e0u; recomp_jump(c, 0x9d85e5u); return;
}
__attribute__((noinline)) void fn_009d85e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d210u, (uint32_t)(c->r[0]));  /* 009d85e5 MOV dword ptr [0xb4d210],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d85ea RET */
}
__attribute__((noinline)) void fn_009d85f0(X86 *RECOMP_CTX c) {
    {   /* 009d85f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d85f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d85f0u; recomp_jump(c, 0x9d85f5u); return;
}
__attribute__((noinline)) void fn_009d85f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d228u, (uint32_t)(c->r[0]));  /* 009d85f5 MOV dword ptr [0xb4d228],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d85fa RET */
}
__attribute__((noinline)) void fn_009d8600(X86 *RECOMP_CTX c) {
    {   /* 009d8600 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8605u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d8600u; recomp_jump(c, 0x9d8605u); return;
}
__attribute__((noinline)) void fn_009d8605(X86 *RECOMP_CTX c) {
    wr32(0xb4d250u, (uint32_t)(c->r[0]));  /* 009d8605 MOV dword ptr [0xb4d250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d860a RET */
}
__attribute__((noinline)) void fn_009d8610(X86 *RECOMP_CTX c) {
    {   /* 009d8610 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8615u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d8610u; recomp_jump(c, 0x9d8615u); return;
}
__attribute__((noinline)) void fn_009d8615(X86 *RECOMP_CTX c) {
    wr32(0xb4d234u, (uint32_t)(c->r[0]));  /* 009d8615 MOV dword ptr [0xb4d234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d861a RET */
}
__attribute__((noinline)) void fn_009d8620(X86 *RECOMP_CTX c) {
    {   /* 009d8620 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8625u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d8620u; recomp_jump(c, 0x9d8625u); return;
}
__attribute__((noinline)) void fn_009d8625(X86 *RECOMP_CTX c) {
    wr32(0xb4d20cu, (uint32_t)(c->r[0]));  /* 009d8625 MOV dword ptr [0xb4d20c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d862a RET */
}
__attribute__((noinline)) void fn_009d8630(X86 *RECOMP_CTX c) {
    {   /* 009d8630 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8635u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d8630u; recomp_jump(c, 0x9d8635u); return;
}
__attribute__((noinline)) void fn_009d8635(X86 *RECOMP_CTX c) {
    wr32(0xb4d25cu, (uint32_t)(c->r[0]));  /* 009d8635 MOV dword ptr [0xb4d25c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d863a RET */
}
__attribute__((noinline)) void fn_009d8640(X86 *RECOMP_CTX c) {
    {   /* 009d8640 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8645u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d8640u; recomp_jump(c, 0x9d8645u); return;
}
__attribute__((noinline)) void fn_009d8645(X86 *RECOMP_CTX c) {
    wr32(0xb4d218u, (uint32_t)(c->r[0]));  /* 009d8645 MOV dword ptr [0xb4d218],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d864a RET */
}
__attribute__((noinline)) void fn_009d8650(X86 *RECOMP_CTX c) {
    {   /* 009d8650 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8655u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d8650u; recomp_jump(c, 0x9d8655u); return;
}
__attribute__((noinline)) void fn_009d8655(X86 *RECOMP_CTX c) {
    wr32(0xb4d220u, (uint32_t)(c->r[0]));  /* 009d8655 MOV dword ptr [0xb4d220],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d865a RET */
}
__attribute__((noinline)) void fn_009d8660(X86 *RECOMP_CTX c) {
    {   /* 009d8660 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8665u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d8660u; recomp_jump(c, 0x9d8665u); return;
}
__attribute__((noinline)) void fn_009d8665(X86 *RECOMP_CTX c) {
    wr32(0xb4d260u, (uint32_t)(c->r[0]));  /* 009d8665 MOV dword ptr [0xb4d260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d866a RET */
}
__attribute__((noinline)) void fn_009d8670(X86 *RECOMP_CTX c) {
    {   /* 009d8670 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8675u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d8670u; recomp_jump(c, 0x9d8675u); return;
}
__attribute__((noinline)) void fn_009d8675(X86 *RECOMP_CTX c) {
    wr32(0xb4d248u, (uint32_t)(c->r[0]));  /* 009d8675 MOV dword ptr [0xb4d248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d867a RET */
}
__attribute__((noinline)) void fn_009d8680(X86 *RECOMP_CTX c) {
    {   /* 009d8680 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8685u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8680u; recomp_jump(c, 0x9d8685u); return;
}
__attribute__((noinline)) void fn_009d8685(X86 *RECOMP_CTX c) {
    wr32(0xb4d21cu, (uint32_t)(c->r[0]));  /* 009d8685 MOV dword ptr [0xb4d21c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d868a RET */
}
__attribute__((noinline)) void fn_009d8690(X86 *RECOMP_CTX c) {
    {   /* 009d8690 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8695u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d8690u; recomp_jump(c, 0x9d8695u); return;
}
__attribute__((noinline)) void fn_009d8695(X86 *RECOMP_CTX c) {
    wr32(0xb4d258u, (uint32_t)(c->r[0]));  /* 009d8695 MOV dword ptr [0xb4d258],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d869a RET */
}
__attribute__((noinline)) void fn_009d86a0(X86 *RECOMP_CTX c) {
    {   /* 009d86a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d86a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d86a0u; recomp_jump(c, 0x9d86a5u); return;
}
__attribute__((noinline)) void fn_009d86a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d214u, (uint32_t)(c->r[0]));  /* 009d86a5 MOV dword ptr [0xb4d214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d86aa RET */
}
__attribute__((noinline)) void fn_009d86b0(X86 *RECOMP_CTX c) {
    {   /* 009d86b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d86b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d86b0u; recomp_jump(c, 0x9d86b5u); return;
}
__attribute__((noinline)) void fn_009d86b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d230u, (uint32_t)(c->r[0]));  /* 009d86b5 MOV dword ptr [0xb4d230],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d86ba RET */
}
__attribute__((noinline)) void fn_009d86c0(X86 *RECOMP_CTX c) {
    {   /* 009d86c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d86c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d86c0u; recomp_jump(c, 0x9d86c5u); return;
}
__attribute__((noinline)) void fn_009d86c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d240u, (uint32_t)(c->r[0]));  /* 009d86c5 MOV dword ptr [0xb4d240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d86ca RET */
}
__attribute__((noinline)) void fn_009d86d0(X86 *RECOMP_CTX c) {
    {   /* 009d86d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d86d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d86d0u; recomp_jump(c, 0x9d86d5u); return;
}
__attribute__((noinline)) void fn_009d86d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d23cu, (uint32_t)(c->r[0]));  /* 009d86d5 MOV dword ptr [0xb4d23c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d86da RET */
}
__attribute__((noinline)) void fn_009d86e0(X86 *RECOMP_CTX c) {
    {   /* 009d86e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d86e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d86e0u; recomp_jump(c, 0x9d86e5u); return;
}
__attribute__((noinline)) void fn_009d86e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d244u, (uint32_t)(c->r[0]));  /* 009d86e5 MOV dword ptr [0xb4d244],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d86ea RET */
}
__attribute__((noinline)) void fn_009d86f0(X86 *RECOMP_CTX c) {
    {   /* 009d86f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d86f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d86f0u; recomp_jump(c, 0x9d86f5u); return;
}
__attribute__((noinline)) void fn_009d86f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d238u, (uint32_t)(c->r[0]));  /* 009d86f5 MOV dword ptr [0xb4d238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d86fa RET */
}
__attribute__((noinline)) void fn_009d8700(X86 *RECOMP_CTX c) {
    {   /* 009d8700 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8705u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d8700u; recomp_jump(c, 0x9d8705u); return;
}
__attribute__((noinline)) void fn_009d8705(X86 *RECOMP_CTX c) {
    wr32(0xb4d224u, (uint32_t)(c->r[0]));  /* 009d8705 MOV dword ptr [0xb4d224],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d870a RET */
}
__attribute__((noinline)) void fn_009d8710(X86 *RECOMP_CTX c) {
    {   /* 009d8710 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8715u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d8710u; recomp_jump(c, 0x9d8715u); return;
}
__attribute__((noinline)) void fn_009d8715(X86 *RECOMP_CTX c) {
    wr32(0xb4d24cu, (uint32_t)(c->r[0]));  /* 009d8715 MOV dword ptr [0xb4d24c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d871a RET */
}
__attribute__((noinline)) void fn_009d8720(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d254u;  /* 009d8720 MOV ECX,0xb4d254 */
    c->eip = 0x9d8725u; recomp_jump(c, 0x6f0c20u); return;  /* 009d8725 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d8730(X86 *RECOMP_CTX c) {
    {   /* 009d8730 PUSH 0xb48a94 */
        uint32_t v_ = 0xb48a94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8735 PUSH 0xa4c4ec */
        uint32_t v_ = 0xa4c4ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d204u;  /* 009d873a MOV ECX,0xb4d204 */
    {   /* 009d873f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8744u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d873fu; recomp_jump(c, 0x9d8744u); return;
}
__attribute__((noinline)) void fn_009d8744(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8744 RET */
}
__attribute__((noinline)) void fn_009d8750(X86 *RECOMP_CTX c) {
    {   /* 009d8750 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8755u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d8750u; recomp_jump(c, 0x9d8755u); return;
}
__attribute__((noinline)) void fn_009d8755(X86 *RECOMP_CTX c) {
    wr32(0xb4d284u, (uint32_t)(c->r[0]));  /* 009d8755 MOV dword ptr [0xb4d284],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d875a RET */
}
__attribute__((noinline)) void fn_009d8760(X86 *RECOMP_CTX c) {
    {   /* 009d8760 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8765u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d8760u; recomp_jump(c, 0x9d8765u); return;
}
__attribute__((noinline)) void fn_009d8765(X86 *RECOMP_CTX c) {
    wr32(0xb4d268u, (uint32_t)(c->r[0]));  /* 009d8765 MOV dword ptr [0xb4d268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d876a RET */
}
__attribute__((noinline)) void fn_009d8770(X86 *RECOMP_CTX c) {
    {   /* 009d8770 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8775u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d8770u; recomp_jump(c, 0x9d8775u); return;
}
__attribute__((noinline)) void fn_009d8775(X86 *RECOMP_CTX c) {
    wr32(0xb4d280u, (uint32_t)(c->r[0]));  /* 009d8775 MOV dword ptr [0xb4d280],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d877a RET */
}
__attribute__((noinline)) void fn_009d8780(X86 *RECOMP_CTX c) {
    {   /* 009d8780 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8785u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d8780u; recomp_jump(c, 0x9d8785u); return;
}
__attribute__((noinline)) void fn_009d8785(X86 *RECOMP_CTX c) {
    wr32(0xb4d2a8u, (uint32_t)(c->r[0]));  /* 009d8785 MOV dword ptr [0xb4d2a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d878a RET */
}
__attribute__((noinline)) void fn_009d8790(X86 *RECOMP_CTX c) {
    {   /* 009d8790 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8795u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d8790u; recomp_jump(c, 0x9d8795u); return;
}
__attribute__((noinline)) void fn_009d8795(X86 *RECOMP_CTX c) {
    wr32(0xb4d28cu, (uint32_t)(c->r[0]));  /* 009d8795 MOV dword ptr [0xb4d28c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d879a RET */
}
__attribute__((noinline)) void fn_009d87a0(X86 *RECOMP_CTX c) {
    {   /* 009d87a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d87a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d87a0u; recomp_jump(c, 0x9d87a5u); return;
}
__attribute__((noinline)) void fn_009d87a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d264u, (uint32_t)(c->r[0]));  /* 009d87a5 MOV dword ptr [0xb4d264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d87aa RET */
}
__attribute__((noinline)) void fn_009d87b0(X86 *RECOMP_CTX c) {
    {   /* 009d87b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d87b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d87b0u; recomp_jump(c, 0x9d87b5u); return;
}
__attribute__((noinline)) void fn_009d87b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2b4u, (uint32_t)(c->r[0]));  /* 009d87b5 MOV dword ptr [0xb4d2b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d87ba RET */
}
__attribute__((noinline)) void fn_009d87c0(X86 *RECOMP_CTX c) {
    {   /* 009d87c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d87c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d87c0u; recomp_jump(c, 0x9d87c5u); return;
}
__attribute__((noinline)) void fn_009d87c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d270u, (uint32_t)(c->r[0]));  /* 009d87c5 MOV dword ptr [0xb4d270],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d87ca RET */
}
__attribute__((noinline)) void fn_009d87d0(X86 *RECOMP_CTX c) {
    {   /* 009d87d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d87d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d87d0u; recomp_jump(c, 0x9d87d5u); return;
}
__attribute__((noinline)) void fn_009d87d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d278u, (uint32_t)(c->r[0]));  /* 009d87d5 MOV dword ptr [0xb4d278],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d87da RET */
}
__attribute__((noinline)) void fn_009d87e0(X86 *RECOMP_CTX c) {
    {   /* 009d87e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d87e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d87e0u; recomp_jump(c, 0x9d87e5u); return;
}
__attribute__((noinline)) void fn_009d87e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2b8u, (uint32_t)(c->r[0]));  /* 009d87e5 MOV dword ptr [0xb4d2b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d87ea RET */
}
__attribute__((noinline)) void fn_009d87f0(X86 *RECOMP_CTX c) {
    {   /* 009d87f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d87f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d87f0u; recomp_jump(c, 0x9d87f5u); return;
}
__attribute__((noinline)) void fn_009d87f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2a0u, (uint32_t)(c->r[0]));  /* 009d87f5 MOV dword ptr [0xb4d2a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d87fa RET */
}
__attribute__((noinline)) void fn_009d8800(X86 *RECOMP_CTX c) {
    {   /* 009d8800 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8805u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8800u; recomp_jump(c, 0x9d8805u); return;
}
__attribute__((noinline)) void fn_009d8805(X86 *RECOMP_CTX c) {
    wr32(0xb4d274u, (uint32_t)(c->r[0]));  /* 009d8805 MOV dword ptr [0xb4d274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d880a RET */
}
__attribute__((noinline)) void fn_009d8810(X86 *RECOMP_CTX c) {
    {   /* 009d8810 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8815u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d8810u; recomp_jump(c, 0x9d8815u); return;
}
__attribute__((noinline)) void fn_009d8815(X86 *RECOMP_CTX c) {
    wr32(0xb4d2b0u, (uint32_t)(c->r[0]));  /* 009d8815 MOV dword ptr [0xb4d2b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d881a RET */
}
__attribute__((noinline)) void fn_009d8820(X86 *RECOMP_CTX c) {
    {   /* 009d8820 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8825u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d8820u; recomp_jump(c, 0x9d8825u); return;
}
__attribute__((noinline)) void fn_009d8825(X86 *RECOMP_CTX c) {
    wr32(0xb4d26cu, (uint32_t)(c->r[0]));  /* 009d8825 MOV dword ptr [0xb4d26c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d882a RET */
}
__attribute__((noinline)) void fn_009d8830(X86 *RECOMP_CTX c) {
    {   /* 009d8830 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8835u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d8830u; recomp_jump(c, 0x9d8835u); return;
}
__attribute__((noinline)) void fn_009d8835(X86 *RECOMP_CTX c) {
    wr32(0xb4d288u, (uint32_t)(c->r[0]));  /* 009d8835 MOV dword ptr [0xb4d288],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d883a RET */
}
__attribute__((noinline)) void fn_009d8840(X86 *RECOMP_CTX c) {
    {   /* 009d8840 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8845u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d8840u; recomp_jump(c, 0x9d8845u); return;
}
__attribute__((noinline)) void fn_009d8845(X86 *RECOMP_CTX c) {
    wr32(0xb4d298u, (uint32_t)(c->r[0]));  /* 009d8845 MOV dword ptr [0xb4d298],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d884a RET */
}
__attribute__((noinline)) void fn_009d8850(X86 *RECOMP_CTX c) {
    {   /* 009d8850 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8855u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d8850u; recomp_jump(c, 0x9d8855u); return;
}
__attribute__((noinline)) void fn_009d8855(X86 *RECOMP_CTX c) {
    wr32(0xb4d294u, (uint32_t)(c->r[0]));  /* 009d8855 MOV dword ptr [0xb4d294],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d885a RET */
}
__attribute__((noinline)) void fn_009d8860(X86 *RECOMP_CTX c) {
    {   /* 009d8860 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8865u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d8860u; recomp_jump(c, 0x9d8865u); return;
}
__attribute__((noinline)) void fn_009d8865(X86 *RECOMP_CTX c) {
    wr32(0xb4d29cu, (uint32_t)(c->r[0]));  /* 009d8865 MOV dword ptr [0xb4d29c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d886a RET */
}
__attribute__((noinline)) void fn_009d8870(X86 *RECOMP_CTX c) {
    {   /* 009d8870 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8875u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d8870u; recomp_jump(c, 0x9d8875u); return;
}
__attribute__((noinline)) void fn_009d8875(X86 *RECOMP_CTX c) {
    wr32(0xb4d290u, (uint32_t)(c->r[0]));  /* 009d8875 MOV dword ptr [0xb4d290],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d887a RET */
}
__attribute__((noinline)) void fn_009d8880(X86 *RECOMP_CTX c) {
    {   /* 009d8880 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8885u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d8880u; recomp_jump(c, 0x9d8885u); return;
}
__attribute__((noinline)) void fn_009d8885(X86 *RECOMP_CTX c) {
    wr32(0xb4d27cu, (uint32_t)(c->r[0]));  /* 009d8885 MOV dword ptr [0xb4d27c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d888a RET */
}
__attribute__((noinline)) void fn_009d8890(X86 *RECOMP_CTX c) {
    {   /* 009d8890 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8895u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d8890u; recomp_jump(c, 0x9d8895u); return;
}
__attribute__((noinline)) void fn_009d8895(X86 *RECOMP_CTX c) {
    wr32(0xb4d2a4u, (uint32_t)(c->r[0]));  /* 009d8895 MOV dword ptr [0xb4d2a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d889a RET */
}
__attribute__((noinline)) void fn_009d88a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d2acu;  /* 009d88a0 MOV ECX,0xb4d2ac */
    c->eip = 0x9d88a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d88a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d88b0(X86 *RECOMP_CTX c) {
    {   /* 009d88b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d88b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d88b0u; recomp_jump(c, 0x9d88b5u); return;
}
__attribute__((noinline)) void fn_009d88b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2dcu, (uint32_t)(c->r[0]));  /* 009d88b5 MOV dword ptr [0xb4d2dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d88ba RET */
}
__attribute__((noinline)) void fn_009d88c0(X86 *RECOMP_CTX c) {
    {   /* 009d88c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d88c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d88c0u; recomp_jump(c, 0x9d88c5u); return;
}
__attribute__((noinline)) void fn_009d88c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2c0u, (uint32_t)(c->r[0]));  /* 009d88c5 MOV dword ptr [0xb4d2c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d88ca RET */
}
__attribute__((noinline)) void fn_009d88d0(X86 *RECOMP_CTX c) {
    {   /* 009d88d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d88d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d88d0u; recomp_jump(c, 0x9d88d5u); return;
}
__attribute__((noinline)) void fn_009d88d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2d8u, (uint32_t)(c->r[0]));  /* 009d88d5 MOV dword ptr [0xb4d2d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d88da RET */
}
__attribute__((noinline)) void fn_009d88e0(X86 *RECOMP_CTX c) {
    {   /* 009d88e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d88e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d88e0u; recomp_jump(c, 0x9d88e5u); return;
}
__attribute__((noinline)) void fn_009d88e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d308u, (uint32_t)(c->r[0]));  /* 009d88e5 MOV dword ptr [0xb4d308],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d88ea RET */
}
__attribute__((noinline)) void fn_009d88f0(X86 *RECOMP_CTX c) {
    {   /* 009d88f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d88f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d88f0u; recomp_jump(c, 0x9d88f5u); return;
}
__attribute__((noinline)) void fn_009d88f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2e4u, (uint32_t)(c->r[0]));  /* 009d88f5 MOV dword ptr [0xb4d2e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d88fa RET */
}
__attribute__((noinline)) void fn_009d8900(X86 *RECOMP_CTX c) {
    {   /* 009d8900 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8905u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d8900u; recomp_jump(c, 0x9d8905u); return;
}
__attribute__((noinline)) void fn_009d8905(X86 *RECOMP_CTX c) {
    wr32(0xb4d2bcu, (uint32_t)(c->r[0]));  /* 009d8905 MOV dword ptr [0xb4d2bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d890a RET */
}
__attribute__((noinline)) void fn_009d8910(X86 *RECOMP_CTX c) {
    {   /* 009d8910 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8915u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d8910u; recomp_jump(c, 0x9d8915u); return;
}
__attribute__((noinline)) void fn_009d8915(X86 *RECOMP_CTX c) {
    wr32(0xb4d314u, (uint32_t)(c->r[0]));  /* 009d8915 MOV dword ptr [0xb4d314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d891a RET */
}
__attribute__((noinline)) void fn_009d8920(X86 *RECOMP_CTX c) {
    {   /* 009d8920 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8925u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d8920u; recomp_jump(c, 0x9d8925u); return;
}
__attribute__((noinline)) void fn_009d8925(X86 *RECOMP_CTX c) {
    wr32(0xb4d2c8u, (uint32_t)(c->r[0]));  /* 009d8925 MOV dword ptr [0xb4d2c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d892a RET */
}
__attribute__((noinline)) void fn_009d8930(X86 *RECOMP_CTX c) {
    {   /* 009d8930 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8935u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d8930u; recomp_jump(c, 0x9d8935u); return;
}
__attribute__((noinline)) void fn_009d8935(X86 *RECOMP_CTX c) {
    wr32(0xb4d2d0u, (uint32_t)(c->r[0]));  /* 009d8935 MOV dword ptr [0xb4d2d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d893a RET */
}
__attribute__((noinline)) void fn_009d8940(X86 *RECOMP_CTX c) {
    {   /* 009d8940 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8945u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d8940u; recomp_jump(c, 0x9d8945u); return;
}
__attribute__((noinline)) void fn_009d8945(X86 *RECOMP_CTX c) {
    wr32(0xb4d318u, (uint32_t)(c->r[0]));  /* 009d8945 MOV dword ptr [0xb4d318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d894a RET */
}
__attribute__((noinline)) void fn_009d8950(X86 *RECOMP_CTX c) {
    {   /* 009d8950 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8955u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d8950u; recomp_jump(c, 0x9d8955u); return;
}
__attribute__((noinline)) void fn_009d8955(X86 *RECOMP_CTX c) {
    wr32(0xb4d300u, (uint32_t)(c->r[0]));  /* 009d8955 MOV dword ptr [0xb4d300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d895a RET */
}
__attribute__((noinline)) void fn_009d8960(X86 *RECOMP_CTX c) {
    {   /* 009d8960 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8965u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8960u; recomp_jump(c, 0x9d8965u); return;
}
__attribute__((noinline)) void fn_009d8965(X86 *RECOMP_CTX c) {
    wr32(0xb4d2ccu, (uint32_t)(c->r[0]));  /* 009d8965 MOV dword ptr [0xb4d2cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d896a RET */
}
__attribute__((noinline)) void fn_009d8970(X86 *RECOMP_CTX c) {
    {   /* 009d8970 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8975u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d8970u; recomp_jump(c, 0x9d8975u); return;
}
__attribute__((noinline)) void fn_009d8975(X86 *RECOMP_CTX c) {
    wr32(0xb4d310u, (uint32_t)(c->r[0]));  /* 009d8975 MOV dword ptr [0xb4d310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d897a RET */
}
__attribute__((noinline)) void fn_009d8980(X86 *RECOMP_CTX c) {
    {   /* 009d8980 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8985u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d8980u; recomp_jump(c, 0x9d8985u); return;
}
__attribute__((noinline)) void fn_009d8985(X86 *RECOMP_CTX c) {
    wr32(0xb4d2c4u, (uint32_t)(c->r[0]));  /* 009d8985 MOV dword ptr [0xb4d2c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d898a RET */
}
__attribute__((noinline)) void fn_009d8990(X86 *RECOMP_CTX c) {
    {   /* 009d8990 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8995u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d8990u; recomp_jump(c, 0x9d8995u); return;
}
__attribute__((noinline)) void fn_009d8995(X86 *RECOMP_CTX c) {
    wr32(0xb4d2e0u, (uint32_t)(c->r[0]));  /* 009d8995 MOV dword ptr [0xb4d2e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d899a RET */
}
__attribute__((noinline)) void fn_009d89a0(X86 *RECOMP_CTX c) {
    {   /* 009d89a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d89a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d89a0u; recomp_jump(c, 0x9d89a5u); return;
}
__attribute__((noinline)) void fn_009d89a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2f0u, (uint32_t)(c->r[0]));  /* 009d89a5 MOV dword ptr [0xb4d2f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d89aa RET */
}
__attribute__((noinline)) void fn_009d89b0(X86 *RECOMP_CTX c) {
    {   /* 009d89b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d89b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d89b0u; recomp_jump(c, 0x9d89b5u); return;
}
__attribute__((noinline)) void fn_009d89b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2ecu, (uint32_t)(c->r[0]));  /* 009d89b5 MOV dword ptr [0xb4d2ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d89ba RET */
}
__attribute__((noinline)) void fn_009d89c0(X86 *RECOMP_CTX c) {
    {   /* 009d89c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d89c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d89c0u; recomp_jump(c, 0x9d89c5u); return;
}
__attribute__((noinline)) void fn_009d89c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2fcu, (uint32_t)(c->r[0]));  /* 009d89c5 MOV dword ptr [0xb4d2fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d89ca RET */
}
__attribute__((noinline)) void fn_009d89d0(X86 *RECOMP_CTX c) {
    {   /* 009d89d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d89d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d89d0u; recomp_jump(c, 0x9d89d5u); return;
}
__attribute__((noinline)) void fn_009d89d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2e8u, (uint32_t)(c->r[0]));  /* 009d89d5 MOV dword ptr [0xb4d2e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d89da RET */
}
__attribute__((noinline)) void fn_009d89e0(X86 *RECOMP_CTX c) {
    {   /* 009d89e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d89e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d89e0u; recomp_jump(c, 0x9d89e5u); return;
}
__attribute__((noinline)) void fn_009d89e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d2d4u, (uint32_t)(c->r[0]));  /* 009d89e5 MOV dword ptr [0xb4d2d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d89ea RET */
}
__attribute__((noinline)) void fn_009d89f0(X86 *RECOMP_CTX c) {
    {   /* 009d89f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d89f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d89f0u; recomp_jump(c, 0x9d89f5u); return;
}
__attribute__((noinline)) void fn_009d89f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d304u, (uint32_t)(c->r[0]));  /* 009d89f5 MOV dword ptr [0xb4d304],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d89fa RET */
}
__attribute__((noinline)) void fn_009d8a00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d30cu;  /* 009d8a00 MOV ECX,0xb4d30c */
    c->eip = 0x9d8a05u; recomp_jump(c, 0x6f0c20u); return;  /* 009d8a05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d8a10(X86 *RECOMP_CTX c) {
    {   /* 009d8a10 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8a15 PUSH 0xa4c504 */
        uint32_t v_ = 0xa4c504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d2f4u;  /* 009d8a1a MOV ECX,0xb4d2f4 */
    {   /* 009d8a1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8a24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d8a1fu; recomp_jump(c, 0x9d8a24u); return;
}
__attribute__((noinline)) void fn_009d8a24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8a24 RET */
}
__attribute__((noinline)) void fn_009d8a30(X86 *RECOMP_CTX c) {
    {   /* 009d8a30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8a35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d8a30u; recomp_jump(c, 0x9d8a35u); return;
}
__attribute__((noinline)) void fn_009d8a35(X86 *RECOMP_CTX c) {
    wr32(0xb4d344u, (uint32_t)(c->r[0]));  /* 009d8a35 MOV dword ptr [0xb4d344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8a3a RET */
}
__attribute__((noinline)) void fn_009d8a40(X86 *RECOMP_CTX c) {
    {   /* 009d8a40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8a45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d8a40u; recomp_jump(c, 0x9d8a45u); return;
}
__attribute__((noinline)) void fn_009d8a45(X86 *RECOMP_CTX c) {
    wr32(0xb4d328u, (uint32_t)(c->r[0]));  /* 009d8a45 MOV dword ptr [0xb4d328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8a4a RET */
}
__attribute__((noinline)) void fn_009d8a50(X86 *RECOMP_CTX c) {
    {   /* 009d8a50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8a55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d8a50u; recomp_jump(c, 0x9d8a55u); return;
}
__attribute__((noinline)) void fn_009d8a55(X86 *RECOMP_CTX c) {
    wr32(0xb4d340u, (uint32_t)(c->r[0]));  /* 009d8a55 MOV dword ptr [0xb4d340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8a5a RET */
}
__attribute__((noinline)) void fn_009d8a60(X86 *RECOMP_CTX c) {
    {   /* 009d8a60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8a65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d8a60u; recomp_jump(c, 0x9d8a65u); return;
}
__attribute__((noinline)) void fn_009d8a65(X86 *RECOMP_CTX c) {
    wr32(0xb4d368u, (uint32_t)(c->r[0]));  /* 009d8a65 MOV dword ptr [0xb4d368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8a6a RET */
}
__attribute__((noinline)) void fn_009d8a70(X86 *RECOMP_CTX c) {
    {   /* 009d8a70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8a75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d8a70u; recomp_jump(c, 0x9d8a75u); return;
}
__attribute__((noinline)) void fn_009d8a75(X86 *RECOMP_CTX c) {
    wr32(0xb4d34cu, (uint32_t)(c->r[0]));  /* 009d8a75 MOV dword ptr [0xb4d34c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8a7a RET */
}
__attribute__((noinline)) void fn_009d8a80(X86 *RECOMP_CTX c) {
    {   /* 009d8a80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8a85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d8a80u; recomp_jump(c, 0x9d8a85u); return;
}
__attribute__((noinline)) void fn_009d8a85(X86 *RECOMP_CTX c) {
    wr32(0xb4d324u, (uint32_t)(c->r[0]));  /* 009d8a85 MOV dword ptr [0xb4d324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8a8a RET */
}
__attribute__((noinline)) void fn_009d8a90(X86 *RECOMP_CTX c) {
    {   /* 009d8a90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8a95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d8a90u; recomp_jump(c, 0x9d8a95u); return;
}
__attribute__((noinline)) void fn_009d8a95(X86 *RECOMP_CTX c) {
    wr32(0xb4d374u, (uint32_t)(c->r[0]));  /* 009d8a95 MOV dword ptr [0xb4d374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8a9a RET */
}
__attribute__((noinline)) void fn_009d8aa0(X86 *RECOMP_CTX c) {
    {   /* 009d8aa0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8aa5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d8aa0u; recomp_jump(c, 0x9d8aa5u); return;
}
__attribute__((noinline)) void fn_009d8aa5(X86 *RECOMP_CTX c) {
    wr32(0xb4d330u, (uint32_t)(c->r[0]));  /* 009d8aa5 MOV dword ptr [0xb4d330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8aaa RET */
}
__attribute__((noinline)) void fn_009d8ab0(X86 *RECOMP_CTX c) {
    {   /* 009d8ab0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ab5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d8ab0u; recomp_jump(c, 0x9d8ab5u); return;
}
__attribute__((noinline)) void fn_009d8ab5(X86 *RECOMP_CTX c) {
    wr32(0xb4d338u, (uint32_t)(c->r[0]));  /* 009d8ab5 MOV dword ptr [0xb4d338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8aba RET */
}
__attribute__((noinline)) void fn_009d8ac0(X86 *RECOMP_CTX c) {
    {   /* 009d8ac0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ac5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d8ac0u; recomp_jump(c, 0x9d8ac5u); return;
}
__attribute__((noinline)) void fn_009d8ac5(X86 *RECOMP_CTX c) {
    wr32(0xb4d378u, (uint32_t)(c->r[0]));  /* 009d8ac5 MOV dword ptr [0xb4d378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8aca RET */
}
__attribute__((noinline)) void fn_009d8ad0(X86 *RECOMP_CTX c) {
    {   /* 009d8ad0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ad5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d8ad0u; recomp_jump(c, 0x9d8ad5u); return;
}
__attribute__((noinline)) void fn_009d8ad5(X86 *RECOMP_CTX c) {
    wr32(0xb4d360u, (uint32_t)(c->r[0]));  /* 009d8ad5 MOV dword ptr [0xb4d360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8ada RET */
}
__attribute__((noinline)) void fn_009d8ae0(X86 *RECOMP_CTX c) {
    {   /* 009d8ae0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ae5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8ae0u; recomp_jump(c, 0x9d8ae5u); return;
}
__attribute__((noinline)) void fn_009d8ae5(X86 *RECOMP_CTX c) {
    wr32(0xb4d334u, (uint32_t)(c->r[0]));  /* 009d8ae5 MOV dword ptr [0xb4d334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8aea RET */
}
__attribute__((noinline)) void fn_009d8af0(X86 *RECOMP_CTX c) {
    {   /* 009d8af0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8af5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d8af0u; recomp_jump(c, 0x9d8af5u); return;
}
__attribute__((noinline)) void fn_009d8af5(X86 *RECOMP_CTX c) {
    wr32(0xb4d370u, (uint32_t)(c->r[0]));  /* 009d8af5 MOV dword ptr [0xb4d370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8afa RET */
}
__attribute__((noinline)) void fn_009d8b00(X86 *RECOMP_CTX c) {
    {   /* 009d8b00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8b05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d8b00u; recomp_jump(c, 0x9d8b05u); return;
}
__attribute__((noinline)) void fn_009d8b05(X86 *RECOMP_CTX c) {
    wr32(0xb4d32cu, (uint32_t)(c->r[0]));  /* 009d8b05 MOV dword ptr [0xb4d32c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8b0a RET */
}
__attribute__((noinline)) void fn_009d8b10(X86 *RECOMP_CTX c) {
    {   /* 009d8b10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8b15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d8b10u; recomp_jump(c, 0x9d8b15u); return;
}
__attribute__((noinline)) void fn_009d8b15(X86 *RECOMP_CTX c) {
    wr32(0xb4d348u, (uint32_t)(c->r[0]));  /* 009d8b15 MOV dword ptr [0xb4d348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8b1a RET */
}
__attribute__((noinline)) void fn_009d8b20(X86 *RECOMP_CTX c) {
    {   /* 009d8b20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8b25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d8b20u; recomp_jump(c, 0x9d8b25u); return;
}
__attribute__((noinline)) void fn_009d8b25(X86 *RECOMP_CTX c) {
    wr32(0xb4d358u, (uint32_t)(c->r[0]));  /* 009d8b25 MOV dword ptr [0xb4d358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8b2a RET */
}
__attribute__((noinline)) void fn_009d8b30(X86 *RECOMP_CTX c) {
    {   /* 009d8b30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8b35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d8b30u; recomp_jump(c, 0x9d8b35u); return;
}
__attribute__((noinline)) void fn_009d8b35(X86 *RECOMP_CTX c) {
    wr32(0xb4d354u, (uint32_t)(c->r[0]));  /* 009d8b35 MOV dword ptr [0xb4d354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8b3a RET */
}
__attribute__((noinline)) void fn_009d8b40(X86 *RECOMP_CTX c) {
    {   /* 009d8b40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8b45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d8b40u; recomp_jump(c, 0x9d8b45u); return;
}
__attribute__((noinline)) void fn_009d8b45(X86 *RECOMP_CTX c) {
    wr32(0xb4d35cu, (uint32_t)(c->r[0]));  /* 009d8b45 MOV dword ptr [0xb4d35c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8b4a RET */
}
__attribute__((noinline)) void fn_009d8b50(X86 *RECOMP_CTX c) {
    {   /* 009d8b50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8b55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d8b50u; recomp_jump(c, 0x9d8b55u); return;
}
__attribute__((noinline)) void fn_009d8b55(X86 *RECOMP_CTX c) {
    wr32(0xb4d350u, (uint32_t)(c->r[0]));  /* 009d8b55 MOV dword ptr [0xb4d350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8b5a RET */
}
__attribute__((noinline)) void fn_009d8b60(X86 *RECOMP_CTX c) {
    {   /* 009d8b60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8b65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d8b60u; recomp_jump(c, 0x9d8b65u); return;
}
__attribute__((noinline)) void fn_009d8b65(X86 *RECOMP_CTX c) {
    wr32(0xb4d33cu, (uint32_t)(c->r[0]));  /* 009d8b65 MOV dword ptr [0xb4d33c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8b6a RET */
}
__attribute__((noinline)) void fn_009d8b70(X86 *RECOMP_CTX c) {
    {   /* 009d8b70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8b75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d8b70u; recomp_jump(c, 0x9d8b75u); return;
}
__attribute__((noinline)) void fn_009d8b75(X86 *RECOMP_CTX c) {
    wr32(0xb4d364u, (uint32_t)(c->r[0]));  /* 009d8b75 MOV dword ptr [0xb4d364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8b7a RET */
}
__attribute__((noinline)) void fn_009d8b80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d36cu;  /* 009d8b80 MOV ECX,0xb4d36c */
    c->eip = 0x9d8b85u; recomp_jump(c, 0x6f0c20u); return;  /* 009d8b85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d8b90(X86 *RECOMP_CTX c) {
    {   /* 009d8b90 PUSH 0xb48a94 */
        uint32_t v_ = 0xb48a94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8b95 PUSH 0xa4c5c4 */
        uint32_t v_ = 0xa4c5c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d31cu;  /* 009d8b9a MOV ECX,0xb4d31c */
    {   /* 009d8b9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ba4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d8b9fu; recomp_jump(c, 0x9d8ba4u); return;
}
__attribute__((noinline)) void fn_009d8ba4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8ba4 RET */
}
__attribute__((noinline)) void fn_009d8bb0(X86 *RECOMP_CTX c) {
    {   /* 009d8bb0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8bb5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d8bb0u; recomp_jump(c, 0x9d8bb5u); return;
}
__attribute__((noinline)) void fn_009d8bb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3a4u, (uint32_t)(c->r[0]));  /* 009d8bb5 MOV dword ptr [0xb4d3a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8bba RET */
}
__attribute__((noinline)) void fn_009d8bc0(X86 *RECOMP_CTX c) {
    {   /* 009d8bc0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8bc5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d8bc0u; recomp_jump(c, 0x9d8bc5u); return;
}
__attribute__((noinline)) void fn_009d8bc5(X86 *RECOMP_CTX c) {
    wr32(0xb4d388u, (uint32_t)(c->r[0]));  /* 009d8bc5 MOV dword ptr [0xb4d388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8bca RET */
}
__attribute__((noinline)) void fn_009d8bd0(X86 *RECOMP_CTX c) {
    {   /* 009d8bd0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8bd5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d8bd0u; recomp_jump(c, 0x9d8bd5u); return;
}
__attribute__((noinline)) void fn_009d8bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3a0u, (uint32_t)(c->r[0]));  /* 009d8bd5 MOV dword ptr [0xb4d3a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8bda RET */
}
__attribute__((noinline)) void fn_009d8be0(X86 *RECOMP_CTX c) {
    {   /* 009d8be0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8be5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d8be0u; recomp_jump(c, 0x9d8be5u); return;
}
__attribute__((noinline)) void fn_009d8be5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3c8u, (uint32_t)(c->r[0]));  /* 009d8be5 MOV dword ptr [0xb4d3c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8bea RET */
}
__attribute__((noinline)) void fn_009d8bf0(X86 *RECOMP_CTX c) {
    {   /* 009d8bf0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8bf5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d8bf0u; recomp_jump(c, 0x9d8bf5u); return;
}
__attribute__((noinline)) void fn_009d8bf5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3acu, (uint32_t)(c->r[0]));  /* 009d8bf5 MOV dword ptr [0xb4d3ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8bfa RET */
}
__attribute__((noinline)) void fn_009d8c00(X86 *RECOMP_CTX c) {
    {   /* 009d8c00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d8c00u; recomp_jump(c, 0x9d8c05u); return;
}
__attribute__((noinline)) void fn_009d8c05(X86 *RECOMP_CTX c) {
    wr32(0xb4d384u, (uint32_t)(c->r[0]));  /* 009d8c05 MOV dword ptr [0xb4d384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c0a RET */
}
__attribute__((noinline)) void fn_009d8c10(X86 *RECOMP_CTX c) {
    {   /* 009d8c10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d8c10u; recomp_jump(c, 0x9d8c15u); return;
}
__attribute__((noinline)) void fn_009d8c15(X86 *RECOMP_CTX c) {
    wr32(0xb4d3d4u, (uint32_t)(c->r[0]));  /* 009d8c15 MOV dword ptr [0xb4d3d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c1a RET */
}
__attribute__((noinline)) void fn_009d8c20(X86 *RECOMP_CTX c) {
    {   /* 009d8c20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d8c20u; recomp_jump(c, 0x9d8c25u); return;
}
__attribute__((noinline)) void fn_009d8c25(X86 *RECOMP_CTX c) {
    wr32(0xb4d390u, (uint32_t)(c->r[0]));  /* 009d8c25 MOV dword ptr [0xb4d390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c2a RET */
}
__attribute__((noinline)) void fn_009d8c30(X86 *RECOMP_CTX c) {
    {   /* 009d8c30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d8c30u; recomp_jump(c, 0x9d8c35u); return;
}
__attribute__((noinline)) void fn_009d8c35(X86 *RECOMP_CTX c) {
    wr32(0xb4d398u, (uint32_t)(c->r[0]));  /* 009d8c35 MOV dword ptr [0xb4d398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c3a RET */
}
__attribute__((noinline)) void fn_009d8c40(X86 *RECOMP_CTX c) {
    {   /* 009d8c40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d8c40u; recomp_jump(c, 0x9d8c45u); return;
}
__attribute__((noinline)) void fn_009d8c45(X86 *RECOMP_CTX c) {
    wr32(0xb4d3d8u, (uint32_t)(c->r[0]));  /* 009d8c45 MOV dword ptr [0xb4d3d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c4a RET */
}
__attribute__((noinline)) void fn_009d8c50(X86 *RECOMP_CTX c) {
    {   /* 009d8c50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d8c50u; recomp_jump(c, 0x9d8c55u); return;
}
__attribute__((noinline)) void fn_009d8c55(X86 *RECOMP_CTX c) {
    wr32(0xb4d3c0u, (uint32_t)(c->r[0]));  /* 009d8c55 MOV dword ptr [0xb4d3c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c5a RET */
}
__attribute__((noinline)) void fn_009d8c60(X86 *RECOMP_CTX c) {
    {   /* 009d8c60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8c60u; recomp_jump(c, 0x9d8c65u); return;
}
__attribute__((noinline)) void fn_009d8c65(X86 *RECOMP_CTX c) {
    wr32(0xb4d394u, (uint32_t)(c->r[0]));  /* 009d8c65 MOV dword ptr [0xb4d394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c6a RET */
}
__attribute__((noinline)) void fn_009d8c70(X86 *RECOMP_CTX c) {
    {   /* 009d8c70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d8c70u; recomp_jump(c, 0x9d8c75u); return;
}
__attribute__((noinline)) void fn_009d8c75(X86 *RECOMP_CTX c) {
    wr32(0xb4d3d0u, (uint32_t)(c->r[0]));  /* 009d8c75 MOV dword ptr [0xb4d3d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c7a RET */
}
__attribute__((noinline)) void fn_009d8c80(X86 *RECOMP_CTX c) {
    {   /* 009d8c80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d8c80u; recomp_jump(c, 0x9d8c85u); return;
}
__attribute__((noinline)) void fn_009d8c85(X86 *RECOMP_CTX c) {
    wr32(0xb4d38cu, (uint32_t)(c->r[0]));  /* 009d8c85 MOV dword ptr [0xb4d38c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c8a RET */
}
__attribute__((noinline)) void fn_009d8c90(X86 *RECOMP_CTX c) {
    {   /* 009d8c90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8c95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d8c90u; recomp_jump(c, 0x9d8c95u); return;
}
__attribute__((noinline)) void fn_009d8c95(X86 *RECOMP_CTX c) {
    wr32(0xb4d3a8u, (uint32_t)(c->r[0]));  /* 009d8c95 MOV dword ptr [0xb4d3a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8c9a RET */
}
__attribute__((noinline)) void fn_009d8ca0(X86 *RECOMP_CTX c) {
    {   /* 009d8ca0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ca5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d8ca0u; recomp_jump(c, 0x9d8ca5u); return;
}
__attribute__((noinline)) void fn_009d8ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3b8u, (uint32_t)(c->r[0]));  /* 009d8ca5 MOV dword ptr [0xb4d3b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8caa RET */
}
__attribute__((noinline)) void fn_009d8cb0(X86 *RECOMP_CTX c) {
    {   /* 009d8cb0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8cb5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d8cb0u; recomp_jump(c, 0x9d8cb5u); return;
}
__attribute__((noinline)) void fn_009d8cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3b4u, (uint32_t)(c->r[0]));  /* 009d8cb5 MOV dword ptr [0xb4d3b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8cba RET */
}
__attribute__((noinline)) void fn_009d8cc0(X86 *RECOMP_CTX c) {
    {   /* 009d8cc0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8cc5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d8cc0u; recomp_jump(c, 0x9d8cc5u); return;
}
__attribute__((noinline)) void fn_009d8cc5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3bcu, (uint32_t)(c->r[0]));  /* 009d8cc5 MOV dword ptr [0xb4d3bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8cca RET */
}
__attribute__((noinline)) void fn_009d8cd0(X86 *RECOMP_CTX c) {
    {   /* 009d8cd0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8cd5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d8cd0u; recomp_jump(c, 0x9d8cd5u); return;
}
__attribute__((noinline)) void fn_009d8cd5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3b0u, (uint32_t)(c->r[0]));  /* 009d8cd5 MOV dword ptr [0xb4d3b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8cda RET */
}
__attribute__((noinline)) void fn_009d8ce0(X86 *RECOMP_CTX c) {
    {   /* 009d8ce0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ce5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d8ce0u; recomp_jump(c, 0x9d8ce5u); return;
}
__attribute__((noinline)) void fn_009d8ce5(X86 *RECOMP_CTX c) {
    wr32(0xb4d39cu, (uint32_t)(c->r[0]));  /* 009d8ce5 MOV dword ptr [0xb4d39c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8cea RET */
}
__attribute__((noinline)) void fn_009d8cf0(X86 *RECOMP_CTX c) {
    {   /* 009d8cf0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8cf5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d8cf0u; recomp_jump(c, 0x9d8cf5u); return;
}
__attribute__((noinline)) void fn_009d8cf5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3c4u, (uint32_t)(c->r[0]));  /* 009d8cf5 MOV dword ptr [0xb4d3c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8cfa RET */
}
__attribute__((noinline)) void fn_009d8d00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d3ccu;  /* 009d8d00 MOV ECX,0xb4d3cc */
    c->eip = 0x9d8d05u; recomp_jump(c, 0x6f0c20u); return;  /* 009d8d05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d8d10(X86 *RECOMP_CTX c) {
    {   /* 009d8d10 PUSH 0xb48a94 */
        uint32_t v_ = 0xb48a94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8d15 PUSH 0xa4c698 */
        uint32_t v_ = 0xa4c698u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d37cu;  /* 009d8d1a MOV ECX,0xb4d37c */
    {   /* 009d8d1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8d24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d8d1fu; recomp_jump(c, 0x9d8d24u); return;
}
__attribute__((noinline)) void fn_009d8d24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8d24 RET */
}
__attribute__((noinline)) void fn_009d8d30(X86 *RECOMP_CTX c) {
    {   /* 009d8d30 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8d35 PUSH 0xa44318 */
        uint32_t v_ = 0xa44318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d3dcu;  /* 009d8d3a MOV ECX,0xb4d3dc */
    {   /* 009d8d3f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8d44u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d8d3fu; recomp_jump(c, 0x9d8d44u); return;
}
__attribute__((noinline)) void fn_009d8d44(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8d44 RET */
}
__attribute__((noinline)) void fn_009d8d50(X86 *RECOMP_CTX c) {
    {   /* 009d8d50 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8d55 PUSH 0xa44340 */
        uint32_t v_ = 0xa44340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d3e4u;  /* 009d8d5a MOV ECX,0xb4d3e4 */
    {   /* 009d8d5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8d64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d8d5fu; recomp_jump(c, 0x9d8d64u); return;
}
__attribute__((noinline)) void fn_009d8d64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8d64 RET */
}
__attribute__((noinline)) void fn_009d8d70(X86 *RECOMP_CTX c) {
    {   /* 009d8d70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8d75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d8d70u; recomp_jump(c, 0x9d8d75u); return;
}
__attribute__((noinline)) void fn_009d8d75(X86 *RECOMP_CTX c) {
    wr32(0xb4d414u, (uint32_t)(c->r[0]));  /* 009d8d75 MOV dword ptr [0xb4d414],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8d7a RET */
}
__attribute__((noinline)) void fn_009d8d80(X86 *RECOMP_CTX c) {
    {   /* 009d8d80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8d85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d8d80u; recomp_jump(c, 0x9d8d85u); return;
}
__attribute__((noinline)) void fn_009d8d85(X86 *RECOMP_CTX c) {
    wr32(0xb4d3f8u, (uint32_t)(c->r[0]));  /* 009d8d85 MOV dword ptr [0xb4d3f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8d8a RET */
}
__attribute__((noinline)) void fn_009d8d90(X86 *RECOMP_CTX c) {
    {   /* 009d8d90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8d95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d8d90u; recomp_jump(c, 0x9d8d95u); return;
}
__attribute__((noinline)) void fn_009d8d95(X86 *RECOMP_CTX c) {
    wr32(0xb4d410u, (uint32_t)(c->r[0]));  /* 009d8d95 MOV dword ptr [0xb4d410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8d9a RET */
}
__attribute__((noinline)) void fn_009d8da0(X86 *RECOMP_CTX c) {
    {   /* 009d8da0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8da5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d8da0u; recomp_jump(c, 0x9d8da5u); return;
}
__attribute__((noinline)) void fn_009d8da5(X86 *RECOMP_CTX c) {
    wr32(0xb4d438u, (uint32_t)(c->r[0]));  /* 009d8da5 MOV dword ptr [0xb4d438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8daa RET */
}
__attribute__((noinline)) void fn_009d8db0(X86 *RECOMP_CTX c) {
    {   /* 009d8db0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8db5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d8db0u; recomp_jump(c, 0x9d8db5u); return;
}
__attribute__((noinline)) void fn_009d8db5(X86 *RECOMP_CTX c) {
    wr32(0xb4d41cu, (uint32_t)(c->r[0]));  /* 009d8db5 MOV dword ptr [0xb4d41c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8dba RET */
}
__attribute__((noinline)) void fn_009d8dc0(X86 *RECOMP_CTX c) {
    {   /* 009d8dc0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8dc5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d8dc0u; recomp_jump(c, 0x9d8dc5u); return;
}
__attribute__((noinline)) void fn_009d8dc5(X86 *RECOMP_CTX c) {
    wr32(0xb4d3f4u, (uint32_t)(c->r[0]));  /* 009d8dc5 MOV dword ptr [0xb4d3f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8dca RET */
}
__attribute__((noinline)) void fn_009d8dd0(X86 *RECOMP_CTX c) {
    {   /* 009d8dd0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8dd5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d8dd0u; recomp_jump(c, 0x9d8dd5u); return;
}
__attribute__((noinline)) void fn_009d8dd5(X86 *RECOMP_CTX c) {
    wr32(0xb4d444u, (uint32_t)(c->r[0]));  /* 009d8dd5 MOV dword ptr [0xb4d444],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8dda RET */
}
__attribute__((noinline)) void fn_009d8de0(X86 *RECOMP_CTX c) {
    {   /* 009d8de0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8de5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d8de0u; recomp_jump(c, 0x9d8de5u); return;
}
__attribute__((noinline)) void fn_009d8de5(X86 *RECOMP_CTX c) {
    wr32(0xb4d400u, (uint32_t)(c->r[0]));  /* 009d8de5 MOV dword ptr [0xb4d400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8dea RET */
}
__attribute__((noinline)) void fn_009d8df0(X86 *RECOMP_CTX c) {
    {   /* 009d8df0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8df5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d8df0u; recomp_jump(c, 0x9d8df5u); return;
}
__attribute__((noinline)) void fn_009d8df5(X86 *RECOMP_CTX c) {
    wr32(0xb4d408u, (uint32_t)(c->r[0]));  /* 009d8df5 MOV dword ptr [0xb4d408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8dfa RET */
}
__attribute__((noinline)) void fn_009d8e00(X86 *RECOMP_CTX c) {
    {   /* 009d8e00 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e05u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d8e00u; recomp_jump(c, 0x9d8e05u); return;
}
__attribute__((noinline)) void fn_009d8e05(X86 *RECOMP_CTX c) {
    wr32(0xb4d448u, (uint32_t)(c->r[0]));  /* 009d8e05 MOV dword ptr [0xb4d448],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e0a RET */
}
__attribute__((noinline)) void fn_009d8e10(X86 *RECOMP_CTX c) {
    {   /* 009d8e10 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e15u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d8e10u; recomp_jump(c, 0x9d8e15u); return;
}
__attribute__((noinline)) void fn_009d8e15(X86 *RECOMP_CTX c) {
    wr32(0xb4d430u, (uint32_t)(c->r[0]));  /* 009d8e15 MOV dword ptr [0xb4d430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e1a RET */
}
__attribute__((noinline)) void fn_009d8e20(X86 *RECOMP_CTX c) {
    {   /* 009d8e20 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e25u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8e20u; recomp_jump(c, 0x9d8e25u); return;
}
__attribute__((noinline)) void fn_009d8e25(X86 *RECOMP_CTX c) {
    wr32(0xb4d404u, (uint32_t)(c->r[0]));  /* 009d8e25 MOV dword ptr [0xb4d404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e2a RET */
}
__attribute__((noinline)) void fn_009d8e30(X86 *RECOMP_CTX c) {
    {   /* 009d8e30 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e35u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d8e30u; recomp_jump(c, 0x9d8e35u); return;
}
__attribute__((noinline)) void fn_009d8e35(X86 *RECOMP_CTX c) {
    wr32(0xb4d440u, (uint32_t)(c->r[0]));  /* 009d8e35 MOV dword ptr [0xb4d440],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e3a RET */
}
__attribute__((noinline)) void fn_009d8e40(X86 *RECOMP_CTX c) {
    {   /* 009d8e40 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e45u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d8e40u; recomp_jump(c, 0x9d8e45u); return;
}
__attribute__((noinline)) void fn_009d8e45(X86 *RECOMP_CTX c) {
    wr32(0xb4d3fcu, (uint32_t)(c->r[0]));  /* 009d8e45 MOV dword ptr [0xb4d3fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e4a RET */
}
__attribute__((noinline)) void fn_009d8e50(X86 *RECOMP_CTX c) {
    {   /* 009d8e50 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e55u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d8e50u; recomp_jump(c, 0x9d8e55u); return;
}
__attribute__((noinline)) void fn_009d8e55(X86 *RECOMP_CTX c) {
    wr32(0xb4d418u, (uint32_t)(c->r[0]));  /* 009d8e55 MOV dword ptr [0xb4d418],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e5a RET */
}
__attribute__((noinline)) void fn_009d8e60(X86 *RECOMP_CTX c) {
    {   /* 009d8e60 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e65u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d8e60u; recomp_jump(c, 0x9d8e65u); return;
}
__attribute__((noinline)) void fn_009d8e65(X86 *RECOMP_CTX c) {
    wr32(0xb4d428u, (uint32_t)(c->r[0]));  /* 009d8e65 MOV dword ptr [0xb4d428],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e6a RET */
}
__attribute__((noinline)) void fn_009d8e70(X86 *RECOMP_CTX c) {
    {   /* 009d8e70 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e75u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d8e70u; recomp_jump(c, 0x9d8e75u); return;
}
__attribute__((noinline)) void fn_009d8e75(X86 *RECOMP_CTX c) {
    wr32(0xb4d424u, (uint32_t)(c->r[0]));  /* 009d8e75 MOV dword ptr [0xb4d424],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e7a RET */
}
__attribute__((noinline)) void fn_009d8e80(X86 *RECOMP_CTX c) {
    {   /* 009d8e80 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e85u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d8e80u; recomp_jump(c, 0x9d8e85u); return;
}
__attribute__((noinline)) void fn_009d8e85(X86 *RECOMP_CTX c) {
    wr32(0xb4d42cu, (uint32_t)(c->r[0]));  /* 009d8e85 MOV dword ptr [0xb4d42c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e8a RET */
}
__attribute__((noinline)) void fn_009d8e90(X86 *RECOMP_CTX c) {
    {   /* 009d8e90 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8e95u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d8e90u; recomp_jump(c, 0x9d8e95u); return;
}
__attribute__((noinline)) void fn_009d8e95(X86 *RECOMP_CTX c) {
    wr32(0xb4d420u, (uint32_t)(c->r[0]));  /* 009d8e95 MOV dword ptr [0xb4d420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8e9a RET */
}
__attribute__((noinline)) void fn_009d8ea0(X86 *RECOMP_CTX c) {
    {   /* 009d8ea0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ea5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d8ea0u; recomp_jump(c, 0x9d8ea5u); return;
}
__attribute__((noinline)) void fn_009d8ea5(X86 *RECOMP_CTX c) {
    wr32(0xb4d40cu, (uint32_t)(c->r[0]));  /* 009d8ea5 MOV dword ptr [0xb4d40c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8eaa RET */
}
__attribute__((noinline)) void fn_009d8eb0(X86 *RECOMP_CTX c) {
    {   /* 009d8eb0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8eb5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d8eb0u; recomp_jump(c, 0x9d8eb5u); return;
}
__attribute__((noinline)) void fn_009d8eb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d434u, (uint32_t)(c->r[0]));  /* 009d8eb5 MOV dword ptr [0xb4d434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8eba RET */
}
__attribute__((noinline)) void fn_009d8ec0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d43cu;  /* 009d8ec0 MOV ECX,0xb4d43c */
    c->eip = 0x9d8ec5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d8ec5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d8ed0(X86 *RECOMP_CTX c) {
    {   /* 009d8ed0 PUSH 0xb4bb20 */
        uint32_t v_ = 0xb4bb20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d8ed5 PUSH 0xa4c840 */
        uint32_t v_ = 0xa4c840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d3ecu;  /* 009d8eda MOV ECX,0xb4d3ec */
    {   /* 009d8edf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ee4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d8edfu; recomp_jump(c, 0x9d8ee4u); return;
}
__attribute__((noinline)) void fn_009d8ee4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8ee4 RET */
}
__attribute__((noinline)) void fn_009d8ef0(X86 *RECOMP_CTX c) {
    {   /* 009d8ef0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ef5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d8ef0u; recomp_jump(c, 0x9d8ef5u); return;
}
__attribute__((noinline)) void fn_009d8ef5(X86 *RECOMP_CTX c) {
    wr32(0xb4d46cu, (uint32_t)(c->r[0]));  /* 009d8ef5 MOV dword ptr [0xb4d46c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8efa RET */
}
__attribute__((noinline)) void fn_009d8f00(X86 *RECOMP_CTX c) {
    {   /* 009d8f00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d8f00u; recomp_jump(c, 0x9d8f05u); return;
}
__attribute__((noinline)) void fn_009d8f05(X86 *RECOMP_CTX c) {
    wr32(0xb4d450u, (uint32_t)(c->r[0]));  /* 009d8f05 MOV dword ptr [0xb4d450],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f0a RET */
}
__attribute__((noinline)) void fn_009d8f10(X86 *RECOMP_CTX c) {
    {   /* 009d8f10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d8f10u; recomp_jump(c, 0x9d8f15u); return;
}
__attribute__((noinline)) void fn_009d8f15(X86 *RECOMP_CTX c) {
    wr32(0xb4d468u, (uint32_t)(c->r[0]));  /* 009d8f15 MOV dword ptr [0xb4d468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f1a RET */
}
__attribute__((noinline)) void fn_009d8f20(X86 *RECOMP_CTX c) {
    {   /* 009d8f20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d8f20u; recomp_jump(c, 0x9d8f25u); return;
}
__attribute__((noinline)) void fn_009d8f25(X86 *RECOMP_CTX c) {
    wr32(0xb4d490u, (uint32_t)(c->r[0]));  /* 009d8f25 MOV dword ptr [0xb4d490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f2a RET */
}
__attribute__((noinline)) void fn_009d8f30(X86 *RECOMP_CTX c) {
    {   /* 009d8f30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d8f30u; recomp_jump(c, 0x9d8f35u); return;
}
__attribute__((noinline)) void fn_009d8f35(X86 *RECOMP_CTX c) {
    wr32(0xb4d474u, (uint32_t)(c->r[0]));  /* 009d8f35 MOV dword ptr [0xb4d474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f3a RET */
}
__attribute__((noinline)) void fn_009d8f40(X86 *RECOMP_CTX c) {
    {   /* 009d8f40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d8f40u; recomp_jump(c, 0x9d8f45u); return;
}
__attribute__((noinline)) void fn_009d8f45(X86 *RECOMP_CTX c) {
    wr32(0xb4d44cu, (uint32_t)(c->r[0]));  /* 009d8f45 MOV dword ptr [0xb4d44c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f4a RET */
}
__attribute__((noinline)) void fn_009d8f50(X86 *RECOMP_CTX c) {
    {   /* 009d8f50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d8f50u; recomp_jump(c, 0x9d8f55u); return;
}
bool unit_009d45e5(X86* c, uint32_t va) {
    switch (va) {
    case 0x9d45e5: fn_009d45e5(c); return true;
    case 0x9d45f0: fn_009d45f0(c); return true;
    case 0x9d45f5: fn_009d45f5(c); return true;
    case 0x9d4600: fn_009d4600(c); return true;
    case 0x9d4605: fn_009d4605(c); return true;
    case 0x9d4610: fn_009d4610(c); return true;
    case 0x9d4615: fn_009d4615(c); return true;
    case 0x9d4620: fn_009d4620(c); return true;
    case 0x9d4625: fn_009d4625(c); return true;
    case 0x9d4630: fn_009d4630(c); return true;
    case 0x9d4635: fn_009d4635(c); return true;
    case 0x9d4640: fn_009d4640(c); return true;
    case 0x9d4645: fn_009d4645(c); return true;
    case 0x9d4650: fn_009d4650(c); return true;
    case 0x9d4655: fn_009d4655(c); return true;
    case 0x9d4660: fn_009d4660(c); return true;
    case 0x9d4665: fn_009d4665(c); return true;
    case 0x9d4670: fn_009d4670(c); return true;
    case 0x9d4675: fn_009d4675(c); return true;
    case 0x9d4680: fn_009d4680(c); return true;
    case 0x9d4685: fn_009d4685(c); return true;
    case 0x9d4690: fn_009d4690(c); return true;
    case 0x9d4695: fn_009d4695(c); return true;
    case 0x9d46a0: fn_009d46a0(c); return true;
    case 0x9d46a5: fn_009d46a5(c); return true;
    case 0x9d46b0: fn_009d46b0(c); return true;
    case 0x9d46b5: fn_009d46b5(c); return true;
    case 0x9d46c0: fn_009d46c0(c); return true;
    case 0x9d46c5: fn_009d46c5(c); return true;
    case 0x9d46d0: fn_009d46d0(c); return true;
    case 0x9d46d5: fn_009d46d5(c); return true;
    case 0x9d46e0: fn_009d46e0(c); return true;
    case 0x9d46f0: fn_009d46f0(c); return true;
    case 0x9d4700: fn_009d4700(c); return true;
    case 0x9d4714: fn_009d4714(c); return true;
    case 0x9d4720: fn_009d4720(c); return true;
    case 0x9d4725: fn_009d4725(c); return true;
    case 0x9d4730: fn_009d4730(c); return true;
    case 0x9d4735: fn_009d4735(c); return true;
    case 0x9d4740: fn_009d4740(c); return true;
    case 0x9d4745: fn_009d4745(c); return true;
    case 0x9d4750: fn_009d4750(c); return true;
    case 0x9d4755: fn_009d4755(c); return true;
    case 0x9d4760: fn_009d4760(c); return true;
    case 0x9d4765: fn_009d4765(c); return true;
    case 0x9d4770: fn_009d4770(c); return true;
    case 0x9d4775: fn_009d4775(c); return true;
    case 0x9d4780: fn_009d4780(c); return true;
    case 0x9d4785: fn_009d4785(c); return true;
    case 0x9d4790: fn_009d4790(c); return true;
    case 0x9d4795: fn_009d4795(c); return true;
    case 0x9d47a0: fn_009d47a0(c); return true;
    case 0x9d47a5: fn_009d47a5(c); return true;
    case 0x9d47b0: fn_009d47b0(c); return true;
    case 0x9d47b5: fn_009d47b5(c); return true;
    case 0x9d47c0: fn_009d47c0(c); return true;
    case 0x9d47c5: fn_009d47c5(c); return true;
    case 0x9d47d0: fn_009d47d0(c); return true;
    case 0x9d47d5: fn_009d47d5(c); return true;
    case 0x9d47e0: fn_009d47e0(c); return true;
    case 0x9d47e5: fn_009d47e5(c); return true;
    case 0x9d47f0: fn_009d47f0(c); return true;
    case 0x9d47f5: fn_009d47f5(c); return true;
    case 0x9d4800: fn_009d4800(c); return true;
    case 0x9d4805: fn_009d4805(c); return true;
    case 0x9d4810: fn_009d4810(c); return true;
    case 0x9d4815: fn_009d4815(c); return true;
    case 0x9d4820: fn_009d4820(c); return true;
    case 0x9d4825: fn_009d4825(c); return true;
    case 0x9d4830: fn_009d4830(c); return true;
    case 0x9d4835: fn_009d4835(c); return true;
    case 0x9d4840: fn_009d4840(c); return true;
    case 0x9d4845: fn_009d4845(c); return true;
    case 0x9d4850: fn_009d4850(c); return true;
    case 0x9d4855: fn_009d4855(c); return true;
    case 0x9d4860: fn_009d4860(c); return true;
    case 0x9d4865: fn_009d4865(c); return true;
    case 0x9d4870: fn_009d4870(c); return true;
    case 0x9d4880: fn_009d4880(c); return true;
    case 0x9d4890: fn_009d4890(c); return true;
    case 0x9d48a4: fn_009d48a4(c); return true;
    case 0x9d48b0: fn_009d48b0(c); return true;
    case 0x9d48b5: fn_009d48b5(c); return true;
    case 0x9d48c0: fn_009d48c0(c); return true;
    case 0x9d48c5: fn_009d48c5(c); return true;
    case 0x9d48d0: fn_009d48d0(c); return true;
    case 0x9d48d5: fn_009d48d5(c); return true;
    case 0x9d48e0: fn_009d48e0(c); return true;
    case 0x9d48e5: fn_009d48e5(c); return true;
    case 0x9d48f0: fn_009d48f0(c); return true;
    case 0x9d48f5: fn_009d48f5(c); return true;
    case 0x9d4900: fn_009d4900(c); return true;
    case 0x9d4905: fn_009d4905(c); return true;
    case 0x9d4910: fn_009d4910(c); return true;
    case 0x9d4915: fn_009d4915(c); return true;
    case 0x9d4920: fn_009d4920(c); return true;
    case 0x9d4925: fn_009d4925(c); return true;
    case 0x9d4930: fn_009d4930(c); return true;
    case 0x9d4935: fn_009d4935(c); return true;
    case 0x9d4940: fn_009d4940(c); return true;
    case 0x9d4945: fn_009d4945(c); return true;
    case 0x9d4950: fn_009d4950(c); return true;
    case 0x9d4955: fn_009d4955(c); return true;
    case 0x9d4960: fn_009d4960(c); return true;
    case 0x9d4965: fn_009d4965(c); return true;
    case 0x9d4970: fn_009d4970(c); return true;
    case 0x9d4975: fn_009d4975(c); return true;
    case 0x9d4980: fn_009d4980(c); return true;
    case 0x9d4985: fn_009d4985(c); return true;
    case 0x9d4990: fn_009d4990(c); return true;
    case 0x9d4995: fn_009d4995(c); return true;
    case 0x9d49a0: fn_009d49a0(c); return true;
    case 0x9d49a5: fn_009d49a5(c); return true;
    case 0x9d49b0: fn_009d49b0(c); return true;
    case 0x9d49b5: fn_009d49b5(c); return true;
    case 0x9d49c0: fn_009d49c0(c); return true;
    case 0x9d49c5: fn_009d49c5(c); return true;
    case 0x9d49d0: fn_009d49d0(c); return true;
    case 0x9d49d5: fn_009d49d5(c); return true;
    case 0x9d49e0: fn_009d49e0(c); return true;
    case 0x9d49e5: fn_009d49e5(c); return true;
    case 0x9d49f0: fn_009d49f0(c); return true;
    case 0x9d49f5: fn_009d49f5(c); return true;
    case 0x9d4a00: fn_009d4a00(c); return true;
    case 0x9d4a10: fn_009d4a10(c); return true;
    case 0x9d4a20: fn_009d4a20(c); return true;
    case 0x9d4a34: fn_009d4a34(c); return true;
    case 0x9d4a40: fn_009d4a40(c); return true;
    case 0x9d4a45: fn_009d4a45(c); return true;
    case 0x9d4a50: fn_009d4a50(c); return true;
    case 0x9d4a55: fn_009d4a55(c); return true;
    case 0x9d4a60: fn_009d4a60(c); return true;
    case 0x9d4a65: fn_009d4a65(c); return true;
    case 0x9d4a70: fn_009d4a70(c); return true;
    case 0x9d4a75: fn_009d4a75(c); return true;
    case 0x9d4a80: fn_009d4a80(c); return true;
    case 0x9d4a85: fn_009d4a85(c); return true;
    case 0x9d4a90: fn_009d4a90(c); return true;
    case 0x9d4a95: fn_009d4a95(c); return true;
    case 0x9d4aa0: fn_009d4aa0(c); return true;
    case 0x9d4aa5: fn_009d4aa5(c); return true;
    case 0x9d4ab0: fn_009d4ab0(c); return true;
    case 0x9d4ab5: fn_009d4ab5(c); return true;
    case 0x9d4ac0: fn_009d4ac0(c); return true;
    case 0x9d4ac5: fn_009d4ac5(c); return true;
    case 0x9d4ad0: fn_009d4ad0(c); return true;
    case 0x9d4ad5: fn_009d4ad5(c); return true;
    case 0x9d4ae0: fn_009d4ae0(c); return true;
    case 0x9d4ae5: fn_009d4ae5(c); return true;
    case 0x9d4af0: fn_009d4af0(c); return true;
    case 0x9d4af5: fn_009d4af5(c); return true;
    case 0x9d4b00: fn_009d4b00(c); return true;
    case 0x9d4b05: fn_009d4b05(c); return true;
    case 0x9d4b10: fn_009d4b10(c); return true;
    case 0x9d4b15: fn_009d4b15(c); return true;
    case 0x9d4b20: fn_009d4b20(c); return true;
    case 0x9d4b25: fn_009d4b25(c); return true;
    case 0x9d4b30: fn_009d4b30(c); return true;
    case 0x9d4b35: fn_009d4b35(c); return true;
    case 0x9d4b40: fn_009d4b40(c); return true;
    case 0x9d4b45: fn_009d4b45(c); return true;
    case 0x9d4b50: fn_009d4b50(c); return true;
    case 0x9d4b55: fn_009d4b55(c); return true;
    case 0x9d4b60: fn_009d4b60(c); return true;
    case 0x9d4b65: fn_009d4b65(c); return true;
    case 0x9d4b70: fn_009d4b70(c); return true;
    case 0x9d4b75: fn_009d4b75(c); return true;
    case 0x9d4b80: fn_009d4b80(c); return true;
    case 0x9d4b85: fn_009d4b85(c); return true;
    case 0x9d4b90: fn_009d4b90(c); return true;
    case 0x9d4ba0: fn_009d4ba0(c); return true;
    case 0x9d4bb0: fn_009d4bb0(c); return true;
    case 0x9d4bc4: fn_009d4bc4(c); return true;
    case 0x9d4bd0: fn_009d4bd0(c); return true;
    case 0x9d4bd5: fn_009d4bd5(c); return true;
    case 0x9d4be0: fn_009d4be0(c); return true;
    case 0x9d4be5: fn_009d4be5(c); return true;
    case 0x9d4bf0: fn_009d4bf0(c); return true;
    case 0x9d4bf5: fn_009d4bf5(c); return true;
    case 0x9d4c00: fn_009d4c00(c); return true;
    case 0x9d4c05: fn_009d4c05(c); return true;
    case 0x9d4c10: fn_009d4c10(c); return true;
    case 0x9d4c15: fn_009d4c15(c); return true;
    case 0x9d4c20: fn_009d4c20(c); return true;
    case 0x9d4c25: fn_009d4c25(c); return true;
    case 0x9d4c30: fn_009d4c30(c); return true;
    case 0x9d4c35: fn_009d4c35(c); return true;
    case 0x9d4c40: fn_009d4c40(c); return true;
    case 0x9d4c45: fn_009d4c45(c); return true;
    case 0x9d4c50: fn_009d4c50(c); return true;
    case 0x9d4c55: fn_009d4c55(c); return true;
    case 0x9d4c60: fn_009d4c60(c); return true;
    case 0x9d4c65: fn_009d4c65(c); return true;
    case 0x9d4c70: fn_009d4c70(c); return true;
    case 0x9d4c75: fn_009d4c75(c); return true;
    case 0x9d4c80: fn_009d4c80(c); return true;
    case 0x9d4c85: fn_009d4c85(c); return true;
    case 0x9d4c90: fn_009d4c90(c); return true;
    case 0x9d4c95: fn_009d4c95(c); return true;
    case 0x9d4ca0: fn_009d4ca0(c); return true;
    case 0x9d4ca5: fn_009d4ca5(c); return true;
    case 0x9d4cb0: fn_009d4cb0(c); return true;
    case 0x9d4cb5: fn_009d4cb5(c); return true;
    case 0x9d4cc0: fn_009d4cc0(c); return true;
    case 0x9d4cc5: fn_009d4cc5(c); return true;
    case 0x9d4cd0: fn_009d4cd0(c); return true;
    case 0x9d4cd5: fn_009d4cd5(c); return true;
    case 0x9d4ce0: fn_009d4ce0(c); return true;
    case 0x9d4ce5: fn_009d4ce5(c); return true;
    case 0x9d4cf0: fn_009d4cf0(c); return true;
    case 0x9d4cf5: fn_009d4cf5(c); return true;
    case 0x9d4d00: fn_009d4d00(c); return true;
    case 0x9d4d05: fn_009d4d05(c); return true;
    case 0x9d4d10: fn_009d4d10(c); return true;
    case 0x9d4d15: fn_009d4d15(c); return true;
    case 0x9d4d20: fn_009d4d20(c); return true;
    case 0x9d4d30: fn_009d4d30(c); return true;
    case 0x9d4d40: fn_009d4d40(c); return true;
    case 0x9d4d54: fn_009d4d54(c); return true;
    case 0x9d4d60: fn_009d4d60(c); return true;
    case 0x9d4d65: fn_009d4d65(c); return true;
    case 0x9d4d70: fn_009d4d70(c); return true;
    case 0x9d4d75: fn_009d4d75(c); return true;
    case 0x9d4d80: fn_009d4d80(c); return true;
    case 0x9d4d85: fn_009d4d85(c); return true;
    case 0x9d4d90: fn_009d4d90(c); return true;
    case 0x9d4d95: fn_009d4d95(c); return true;
    case 0x9d4da0: fn_009d4da0(c); return true;
    case 0x9d4da5: fn_009d4da5(c); return true;
    case 0x9d4db0: fn_009d4db0(c); return true;
    case 0x9d4db5: fn_009d4db5(c); return true;
    case 0x9d4dc0: fn_009d4dc0(c); return true;
    case 0x9d4dc5: fn_009d4dc5(c); return true;
    case 0x9d4dd0: fn_009d4dd0(c); return true;
    case 0x9d4dd5: fn_009d4dd5(c); return true;
    case 0x9d4de0: fn_009d4de0(c); return true;
    case 0x9d4de5: fn_009d4de5(c); return true;
    case 0x9d4df0: fn_009d4df0(c); return true;
    case 0x9d4df5: fn_009d4df5(c); return true;
    case 0x9d4e00: fn_009d4e00(c); return true;
    case 0x9d4e05: fn_009d4e05(c); return true;
    case 0x9d4e10: fn_009d4e10(c); return true;
    case 0x9d4e15: fn_009d4e15(c); return true;
    case 0x9d4e20: fn_009d4e20(c); return true;
    case 0x9d4e25: fn_009d4e25(c); return true;
    case 0x9d4e30: fn_009d4e30(c); return true;
    case 0x9d4e35: fn_009d4e35(c); return true;
    case 0x9d4e40: fn_009d4e40(c); return true;
    case 0x9d4e45: fn_009d4e45(c); return true;
    case 0x9d4e50: fn_009d4e50(c); return true;
    case 0x9d4e55: fn_009d4e55(c); return true;
    case 0x9d4e60: fn_009d4e60(c); return true;
    case 0x9d4e65: fn_009d4e65(c); return true;
    case 0x9d4e70: fn_009d4e70(c); return true;
    case 0x9d4e75: fn_009d4e75(c); return true;
    case 0x9d4e80: fn_009d4e80(c); return true;
    case 0x9d4e85: fn_009d4e85(c); return true;
    case 0x9d4e90: fn_009d4e90(c); return true;
    case 0x9d4e95: fn_009d4e95(c); return true;
    case 0x9d4ea0: fn_009d4ea0(c); return true;
    case 0x9d4ea5: fn_009d4ea5(c); return true;
    case 0x9d4eb0: fn_009d4eb0(c); return true;
    case 0x9d4ec0: fn_009d4ec0(c); return true;
    case 0x9d4ed0: fn_009d4ed0(c); return true;
    case 0x9d4ee4: fn_009d4ee4(c); return true;
    case 0x9d4ef0: fn_009d4ef0(c); return true;
    case 0x9d4ef5: fn_009d4ef5(c); return true;
    case 0x9d4f00: fn_009d4f00(c); return true;
    case 0x9d4f05: fn_009d4f05(c); return true;
    case 0x9d4f10: fn_009d4f10(c); return true;
    case 0x9d4f15: fn_009d4f15(c); return true;
    case 0x9d4f20: fn_009d4f20(c); return true;
    case 0x9d4f25: fn_009d4f25(c); return true;
    case 0x9d4f30: fn_009d4f30(c); return true;
    case 0x9d4f35: fn_009d4f35(c); return true;
    case 0x9d4f40: fn_009d4f40(c); return true;
    case 0x9d4f45: fn_009d4f45(c); return true;
    case 0x9d4f50: fn_009d4f50(c); return true;
    case 0x9d4f55: fn_009d4f55(c); return true;
    case 0x9d4f60: fn_009d4f60(c); return true;
    case 0x9d4f65: fn_009d4f65(c); return true;
    case 0x9d4f70: fn_009d4f70(c); return true;
    case 0x9d4f75: fn_009d4f75(c); return true;
    case 0x9d4f80: fn_009d4f80(c); return true;
    case 0x9d4f85: fn_009d4f85(c); return true;
    case 0x9d4f90: fn_009d4f90(c); return true;
    case 0x9d4f95: fn_009d4f95(c); return true;
    case 0x9d4fa0: fn_009d4fa0(c); return true;
    case 0x9d4fa5: fn_009d4fa5(c); return true;
    case 0x9d4fb0: fn_009d4fb0(c); return true;
    case 0x9d4fb5: fn_009d4fb5(c); return true;
    case 0x9d4fc0: fn_009d4fc0(c); return true;
    case 0x9d4fc5: fn_009d4fc5(c); return true;
    case 0x9d4fd0: fn_009d4fd0(c); return true;
    case 0x9d4fd5: fn_009d4fd5(c); return true;
    case 0x9d4fe0: fn_009d4fe0(c); return true;
    case 0x9d4fe5: fn_009d4fe5(c); return true;
    case 0x9d4ff0: fn_009d4ff0(c); return true;
    case 0x9d4ff5: fn_009d4ff5(c); return true;
    case 0x9d5000: fn_009d5000(c); return true;
    case 0x9d5005: fn_009d5005(c); return true;
    case 0x9d5010: fn_009d5010(c); return true;
    case 0x9d5015: fn_009d5015(c); return true;
    case 0x9d5020: fn_009d5020(c); return true;
    case 0x9d5025: fn_009d5025(c); return true;
    case 0x9d5030: fn_009d5030(c); return true;
    case 0x9d5035: fn_009d5035(c); return true;
    case 0x9d5040: fn_009d5040(c); return true;
    case 0x9d5050: fn_009d5050(c); return true;
    case 0x9d5060: fn_009d5060(c); return true;
    case 0x9d5074: fn_009d5074(c); return true;
    case 0x9d5080: fn_009d5080(c); return true;
    case 0x9d5085: fn_009d5085(c); return true;
    case 0x9d5090: fn_009d5090(c); return true;
    case 0x9d5095: fn_009d5095(c); return true;
    case 0x9d50a0: fn_009d50a0(c); return true;
    case 0x9d50a5: fn_009d50a5(c); return true;
    case 0x9d50b0: fn_009d50b0(c); return true;
    case 0x9d50b5: fn_009d50b5(c); return true;
    case 0x9d50c0: fn_009d50c0(c); return true;
    case 0x9d50c5: fn_009d50c5(c); return true;
    case 0x9d50d0: fn_009d50d0(c); return true;
    case 0x9d50d5: fn_009d50d5(c); return true;
    case 0x9d50e0: fn_009d50e0(c); return true;
    case 0x9d50e5: fn_009d50e5(c); return true;
    case 0x9d50f0: fn_009d50f0(c); return true;
    case 0x9d50f5: fn_009d50f5(c); return true;
    case 0x9d5100: fn_009d5100(c); return true;
    case 0x9d5105: fn_009d5105(c); return true;
    case 0x9d5110: fn_009d5110(c); return true;
    case 0x9d5115: fn_009d5115(c); return true;
    case 0x9d5120: fn_009d5120(c); return true;
    case 0x9d5125: fn_009d5125(c); return true;
    case 0x9d5130: fn_009d5130(c); return true;
    case 0x9d5135: fn_009d5135(c); return true;
    case 0x9d5140: fn_009d5140(c); return true;
    case 0x9d5145: fn_009d5145(c); return true;
    case 0x9d5150: fn_009d5150(c); return true;
    case 0x9d5155: fn_009d5155(c); return true;
    case 0x9d5160: fn_009d5160(c); return true;
    case 0x9d5165: fn_009d5165(c); return true;
    case 0x9d5170: fn_009d5170(c); return true;
    case 0x9d5175: fn_009d5175(c); return true;
    case 0x9d5180: fn_009d5180(c); return true;
    case 0x9d5185: fn_009d5185(c); return true;
    case 0x9d5190: fn_009d5190(c); return true;
    case 0x9d5195: fn_009d5195(c); return true;
    case 0x9d51a0: fn_009d51a0(c); return true;
    case 0x9d51a5: fn_009d51a5(c); return true;
    case 0x9d51b0: fn_009d51b0(c); return true;
    case 0x9d51b5: fn_009d51b5(c); return true;
    case 0x9d51c0: fn_009d51c0(c); return true;
    case 0x9d51c5: fn_009d51c5(c); return true;
    case 0x9d51d0: fn_009d51d0(c); return true;
    case 0x9d51e0: fn_009d51e0(c); return true;
    case 0x9d51f0: fn_009d51f0(c); return true;
    case 0x9d5204: fn_009d5204(c); return true;
    case 0x9d5210: fn_009d5210(c); return true;
    case 0x9d5215: fn_009d5215(c); return true;
    case 0x9d5220: fn_009d5220(c); return true;
    case 0x9d5225: fn_009d5225(c); return true;
    case 0x9d5230: fn_009d5230(c); return true;
    case 0x9d5235: fn_009d5235(c); return true;
    case 0x9d5240: fn_009d5240(c); return true;
    case 0x9d5245: fn_009d5245(c); return true;
    case 0x9d5250: fn_009d5250(c); return true;
    case 0x9d5255: fn_009d5255(c); return true;
    case 0x9d5260: fn_009d5260(c); return true;
    case 0x9d5265: fn_009d5265(c); return true;
    case 0x9d5270: fn_009d5270(c); return true;
    case 0x9d5275: fn_009d5275(c); return true;
    case 0x9d5280: fn_009d5280(c); return true;
    case 0x9d5285: fn_009d5285(c); return true;
    case 0x9d5290: fn_009d5290(c); return true;
    case 0x9d5295: fn_009d5295(c); return true;
    case 0x9d52a0: fn_009d52a0(c); return true;
    case 0x9d52a5: fn_009d52a5(c); return true;
    case 0x9d52b0: fn_009d52b0(c); return true;
    case 0x9d52b5: fn_009d52b5(c); return true;
    case 0x9d52c0: fn_009d52c0(c); return true;
    case 0x9d52c5: fn_009d52c5(c); return true;
    case 0x9d52d0: fn_009d52d0(c); return true;
    case 0x9d52d5: fn_009d52d5(c); return true;
    case 0x9d52e0: fn_009d52e0(c); return true;
    case 0x9d52e5: fn_009d52e5(c); return true;
    case 0x9d52f0: fn_009d52f0(c); return true;
    case 0x9d52f5: fn_009d52f5(c); return true;
    case 0x9d5300: fn_009d5300(c); return true;
    case 0x9d5305: fn_009d5305(c); return true;
    case 0x9d5310: fn_009d5310(c); return true;
    case 0x9d5315: fn_009d5315(c); return true;
    case 0x9d5320: fn_009d5320(c); return true;
    case 0x9d5325: fn_009d5325(c); return true;
    case 0x9d5330: fn_009d5330(c); return true;
    case 0x9d5335: fn_009d5335(c); return true;
    case 0x9d5340: fn_009d5340(c); return true;
    case 0x9d5345: fn_009d5345(c); return true;
    case 0x9d5350: fn_009d5350(c); return true;
    case 0x9d5355: fn_009d5355(c); return true;
    case 0x9d5360: fn_009d5360(c); return true;
    case 0x9d5370: fn_009d5370(c); return true;
    case 0x9d5380: fn_009d5380(c); return true;
    case 0x9d5394: fn_009d5394(c); return true;
    case 0x9d53a0: fn_009d53a0(c); return true;
    case 0x9d53a5: fn_009d53a5(c); return true;
    case 0x9d53b0: fn_009d53b0(c); return true;
    case 0x9d53b5: fn_009d53b5(c); return true;
    case 0x9d53c0: fn_009d53c0(c); return true;
    case 0x9d53c5: fn_009d53c5(c); return true;
    case 0x9d53d0: fn_009d53d0(c); return true;
    case 0x9d53d5: fn_009d53d5(c); return true;
    case 0x9d53e0: fn_009d53e0(c); return true;
    case 0x9d53e5: fn_009d53e5(c); return true;
    case 0x9d53f0: fn_009d53f0(c); return true;
    case 0x9d53f5: fn_009d53f5(c); return true;
    case 0x9d5400: fn_009d5400(c); return true;
    case 0x9d5405: fn_009d5405(c); return true;
    case 0x9d5410: fn_009d5410(c); return true;
    case 0x9d5415: fn_009d5415(c); return true;
    case 0x9d5420: fn_009d5420(c); return true;
    case 0x9d5425: fn_009d5425(c); return true;
    case 0x9d5430: fn_009d5430(c); return true;
    case 0x9d5435: fn_009d5435(c); return true;
    case 0x9d5440: fn_009d5440(c); return true;
    case 0x9d5445: fn_009d5445(c); return true;
    case 0x9d5450: fn_009d5450(c); return true;
    case 0x9d5455: fn_009d5455(c); return true;
    case 0x9d5460: fn_009d5460(c); return true;
    case 0x9d5465: fn_009d5465(c); return true;
    case 0x9d5470: fn_009d5470(c); return true;
    case 0x9d5475: fn_009d5475(c); return true;
    case 0x9d5480: fn_009d5480(c); return true;
    case 0x9d5485: fn_009d5485(c); return true;
    case 0x9d5490: fn_009d5490(c); return true;
    case 0x9d5495: fn_009d5495(c); return true;
    case 0x9d54a0: fn_009d54a0(c); return true;
    case 0x9d54a5: fn_009d54a5(c); return true;
    case 0x9d54b0: fn_009d54b0(c); return true;
    case 0x9d54b5: fn_009d54b5(c); return true;
    case 0x9d54c0: fn_009d54c0(c); return true;
    case 0x9d54c5: fn_009d54c5(c); return true;
    case 0x9d54d0: fn_009d54d0(c); return true;
    case 0x9d54d5: fn_009d54d5(c); return true;
    case 0x9d54e0: fn_009d54e0(c); return true;
    case 0x9d54e5: fn_009d54e5(c); return true;
    case 0x9d54f0: fn_009d54f0(c); return true;
    case 0x9d5500: fn_009d5500(c); return true;
    case 0x9d5510: fn_009d5510(c); return true;
    case 0x9d5524: fn_009d5524(c); return true;
    case 0x9d5530: fn_009d5530(c); return true;
    case 0x9d5535: fn_009d5535(c); return true;
    case 0x9d5540: fn_009d5540(c); return true;
    case 0x9d5545: fn_009d5545(c); return true;
    case 0x9d5550: fn_009d5550(c); return true;
    case 0x9d5555: fn_009d5555(c); return true;
    case 0x9d5560: fn_009d5560(c); return true;
    case 0x9d5565: fn_009d5565(c); return true;
    case 0x9d5570: fn_009d5570(c); return true;
    case 0x9d5575: fn_009d5575(c); return true;
    case 0x9d5580: fn_009d5580(c); return true;
    case 0x9d5585: fn_009d5585(c); return true;
    case 0x9d5590: fn_009d5590(c); return true;
    case 0x9d5595: fn_009d5595(c); return true;
    case 0x9d55a0: fn_009d55a0(c); return true;
    case 0x9d55a5: fn_009d55a5(c); return true;
    case 0x9d55b0: fn_009d55b0(c); return true;
    case 0x9d55b5: fn_009d55b5(c); return true;
    case 0x9d55c0: fn_009d55c0(c); return true;
    case 0x9d55c5: fn_009d55c5(c); return true;
    case 0x9d55d0: fn_009d55d0(c); return true;
    case 0x9d55d5: fn_009d55d5(c); return true;
    case 0x9d55e0: fn_009d55e0(c); return true;
    case 0x9d55e5: fn_009d55e5(c); return true;
    case 0x9d55f0: fn_009d55f0(c); return true;
    case 0x9d55f5: fn_009d55f5(c); return true;
    case 0x9d5600: fn_009d5600(c); return true;
    case 0x9d5605: fn_009d5605(c); return true;
    case 0x9d5610: fn_009d5610(c); return true;
    case 0x9d5615: fn_009d5615(c); return true;
    case 0x9d5620: fn_009d5620(c); return true;
    case 0x9d5625: fn_009d5625(c); return true;
    case 0x9d5630: fn_009d5630(c); return true;
    case 0x9d5635: fn_009d5635(c); return true;
    case 0x9d5640: fn_009d5640(c); return true;
    case 0x9d5645: fn_009d5645(c); return true;
    case 0x9d5650: fn_009d5650(c); return true;
    case 0x9d5655: fn_009d5655(c); return true;
    case 0x9d5660: fn_009d5660(c); return true;
    case 0x9d5665: fn_009d5665(c); return true;
    case 0x9d5670: fn_009d5670(c); return true;
    case 0x9d5675: fn_009d5675(c); return true;
    case 0x9d5680: fn_009d5680(c); return true;
    case 0x9d5690: fn_009d5690(c); return true;
    case 0x9d56a0: fn_009d56a0(c); return true;
    case 0x9d56b4: fn_009d56b4(c); return true;
    case 0x9d56c0: fn_009d56c0(c); return true;
    case 0x9d56c5: fn_009d56c5(c); return true;
    case 0x9d56d0: fn_009d56d0(c); return true;
    case 0x9d56d5: fn_009d56d5(c); return true;
    case 0x9d56e0: fn_009d56e0(c); return true;
    case 0x9d56e5: fn_009d56e5(c); return true;
    case 0x9d56f0: fn_009d56f0(c); return true;
    case 0x9d56f5: fn_009d56f5(c); return true;
    case 0x9d5700: fn_009d5700(c); return true;
    case 0x9d5705: fn_009d5705(c); return true;
    case 0x9d5710: fn_009d5710(c); return true;
    case 0x9d5715: fn_009d5715(c); return true;
    case 0x9d5720: fn_009d5720(c); return true;
    case 0x9d5725: fn_009d5725(c); return true;
    case 0x9d5730: fn_009d5730(c); return true;
    case 0x9d5735: fn_009d5735(c); return true;
    case 0x9d5740: fn_009d5740(c); return true;
    case 0x9d5745: fn_009d5745(c); return true;
    case 0x9d5750: fn_009d5750(c); return true;
    case 0x9d5755: fn_009d5755(c); return true;
    case 0x9d5760: fn_009d5760(c); return true;
    case 0x9d5765: fn_009d5765(c); return true;
    case 0x9d5770: fn_009d5770(c); return true;
    case 0x9d5775: fn_009d5775(c); return true;
    case 0x9d5780: fn_009d5780(c); return true;
    case 0x9d5785: fn_009d5785(c); return true;
    case 0x9d5790: fn_009d5790(c); return true;
    case 0x9d5795: fn_009d5795(c); return true;
    case 0x9d57a0: fn_009d57a0(c); return true;
    case 0x9d57a5: fn_009d57a5(c); return true;
    case 0x9d57b0: fn_009d57b0(c); return true;
    case 0x9d57b5: fn_009d57b5(c); return true;
    case 0x9d57c0: fn_009d57c0(c); return true;
    case 0x9d57c5: fn_009d57c5(c); return true;
    case 0x9d57d0: fn_009d57d0(c); return true;
    case 0x9d57d5: fn_009d57d5(c); return true;
    case 0x9d57e0: fn_009d57e0(c); return true;
    case 0x9d57e5: fn_009d57e5(c); return true;
    case 0x9d57f0: fn_009d57f0(c); return true;
    case 0x9d57f5: fn_009d57f5(c); return true;
    case 0x9d5800: fn_009d5800(c); return true;
    case 0x9d5805: fn_009d5805(c); return true;
    case 0x9d5810: fn_009d5810(c); return true;
    case 0x9d5820: fn_009d5820(c); return true;
    case 0x9d5830: fn_009d5830(c); return true;
    case 0x9d5844: fn_009d5844(c); return true;
    case 0x9d5850: fn_009d5850(c); return true;
    case 0x9d5855: fn_009d5855(c); return true;
    case 0x9d5860: fn_009d5860(c); return true;
    case 0x9d5865: fn_009d5865(c); return true;
    case 0x9d5870: fn_009d5870(c); return true;
    case 0x9d5875: fn_009d5875(c); return true;
    case 0x9d5880: fn_009d5880(c); return true;
    case 0x9d5885: fn_009d5885(c); return true;
    case 0x9d5890: fn_009d5890(c); return true;
    case 0x9d5895: fn_009d5895(c); return true;
    case 0x9d58a0: fn_009d58a0(c); return true;
    case 0x9d58a5: fn_009d58a5(c); return true;
    case 0x9d58b0: fn_009d58b0(c); return true;
    case 0x9d58b5: fn_009d58b5(c); return true;
    case 0x9d58c0: fn_009d58c0(c); return true;
    case 0x9d58c5: fn_009d58c5(c); return true;
    case 0x9d58d0: fn_009d58d0(c); return true;
    case 0x9d58d5: fn_009d58d5(c); return true;
    case 0x9d58e0: fn_009d58e0(c); return true;
    case 0x9d58e5: fn_009d58e5(c); return true;
    case 0x9d58f0: fn_009d58f0(c); return true;
    case 0x9d58f5: fn_009d58f5(c); return true;
    case 0x9d5900: fn_009d5900(c); return true;
    case 0x9d5905: fn_009d5905(c); return true;
    case 0x9d5910: fn_009d5910(c); return true;
    case 0x9d5915: fn_009d5915(c); return true;
    case 0x9d5920: fn_009d5920(c); return true;
    case 0x9d5925: fn_009d5925(c); return true;
    case 0x9d5930: fn_009d5930(c); return true;
    case 0x9d5935: fn_009d5935(c); return true;
    case 0x9d5940: fn_009d5940(c); return true;
    case 0x9d5945: fn_009d5945(c); return true;
    case 0x9d5950: fn_009d5950(c); return true;
    case 0x9d5955: fn_009d5955(c); return true;
    case 0x9d5960: fn_009d5960(c); return true;
    case 0x9d5965: fn_009d5965(c); return true;
    case 0x9d5970: fn_009d5970(c); return true;
    case 0x9d5975: fn_009d5975(c); return true;
    case 0x9d5980: fn_009d5980(c); return true;
    case 0x9d5985: fn_009d5985(c); return true;
    case 0x9d5990: fn_009d5990(c); return true;
    case 0x9d5995: fn_009d5995(c); return true;
    case 0x9d59a0: fn_009d59a0(c); return true;
    case 0x9d59b0: fn_009d59b0(c); return true;
    case 0x9d59c0: fn_009d59c0(c); return true;
    case 0x9d59d4: fn_009d59d4(c); return true;
    case 0x9d59e0: fn_009d59e0(c); return true;
    case 0x9d59e5: fn_009d59e5(c); return true;
    case 0x9d59f0: fn_009d59f0(c); return true;
    case 0x9d59f5: fn_009d59f5(c); return true;
    case 0x9d5a00: fn_009d5a00(c); return true;
    case 0x9d5a05: fn_009d5a05(c); return true;
    case 0x9d5a10: fn_009d5a10(c); return true;
    case 0x9d5a15: fn_009d5a15(c); return true;
    case 0x9d5a20: fn_009d5a20(c); return true;
    case 0x9d5a25: fn_009d5a25(c); return true;
    case 0x9d5a30: fn_009d5a30(c); return true;
    case 0x9d5a35: fn_009d5a35(c); return true;
    case 0x9d5a40: fn_009d5a40(c); return true;
    case 0x9d5a45: fn_009d5a45(c); return true;
    case 0x9d5a50: fn_009d5a50(c); return true;
    case 0x9d5a55: fn_009d5a55(c); return true;
    case 0x9d5a60: fn_009d5a60(c); return true;
    case 0x9d5a65: fn_009d5a65(c); return true;
    case 0x9d5a70: fn_009d5a70(c); return true;
    case 0x9d5a75: fn_009d5a75(c); return true;
    case 0x9d5a80: fn_009d5a80(c); return true;
    case 0x9d5a85: fn_009d5a85(c); return true;
    case 0x9d5a90: fn_009d5a90(c); return true;
    case 0x9d5a95: fn_009d5a95(c); return true;
    case 0x9d5aa0: fn_009d5aa0(c); return true;
    case 0x9d5aa5: fn_009d5aa5(c); return true;
    case 0x9d5ab0: fn_009d5ab0(c); return true;
    case 0x9d5ab5: fn_009d5ab5(c); return true;
    case 0x9d5ac0: fn_009d5ac0(c); return true;
    case 0x9d5ac5: fn_009d5ac5(c); return true;
    case 0x9d5ad0: fn_009d5ad0(c); return true;
    case 0x9d5ad5: fn_009d5ad5(c); return true;
    case 0x9d5ae0: fn_009d5ae0(c); return true;
    case 0x9d5ae5: fn_009d5ae5(c); return true;
    case 0x9d5af0: fn_009d5af0(c); return true;
    case 0x9d5af5: fn_009d5af5(c); return true;
    case 0x9d5b00: fn_009d5b00(c); return true;
    case 0x9d5b05: fn_009d5b05(c); return true;
    case 0x9d5b10: fn_009d5b10(c); return true;
    case 0x9d5b15: fn_009d5b15(c); return true;
    case 0x9d5b20: fn_009d5b20(c); return true;
    case 0x9d5b25: fn_009d5b25(c); return true;
    case 0x9d5b30: fn_009d5b30(c); return true;
    case 0x9d5b40: fn_009d5b40(c); return true;
    case 0x9d5b50: fn_009d5b50(c); return true;
    case 0x9d5b64: fn_009d5b64(c); return true;
    case 0x9d5b70: fn_009d5b70(c); return true;
    case 0x9d5b75: fn_009d5b75(c); return true;
    case 0x9d5b80: fn_009d5b80(c); return true;
    case 0x9d5b85: fn_009d5b85(c); return true;
    case 0x9d5b90: fn_009d5b90(c); return true;
    case 0x9d5b95: fn_009d5b95(c); return true;
    case 0x9d5ba0: fn_009d5ba0(c); return true;
    case 0x9d5ba5: fn_009d5ba5(c); return true;
    case 0x9d5bb0: fn_009d5bb0(c); return true;
    case 0x9d5bb5: fn_009d5bb5(c); return true;
    case 0x9d5bc0: fn_009d5bc0(c); return true;
    case 0x9d5bc5: fn_009d5bc5(c); return true;
    case 0x9d5bd0: fn_009d5bd0(c); return true;
    case 0x9d5bd5: fn_009d5bd5(c); return true;
    case 0x9d5be0: fn_009d5be0(c); return true;
    case 0x9d5be5: fn_009d5be5(c); return true;
    case 0x9d5bf0: fn_009d5bf0(c); return true;
    case 0x9d5bf5: fn_009d5bf5(c); return true;
    case 0x9d5c00: fn_009d5c00(c); return true;
    case 0x9d5c05: fn_009d5c05(c); return true;
    case 0x9d5c10: fn_009d5c10(c); return true;
    case 0x9d5c15: fn_009d5c15(c); return true;
    case 0x9d5c20: fn_009d5c20(c); return true;
    case 0x9d5c25: fn_009d5c25(c); return true;
    case 0x9d5c30: fn_009d5c30(c); return true;
    case 0x9d5c35: fn_009d5c35(c); return true;
    case 0x9d5c40: fn_009d5c40(c); return true;
    case 0x9d5c45: fn_009d5c45(c); return true;
    case 0x9d5c50: fn_009d5c50(c); return true;
    case 0x9d5c55: fn_009d5c55(c); return true;
    case 0x9d5c60: fn_009d5c60(c); return true;
    case 0x9d5c65: fn_009d5c65(c); return true;
    case 0x9d5c70: fn_009d5c70(c); return true;
    case 0x9d5c75: fn_009d5c75(c); return true;
    case 0x9d5c80: fn_009d5c80(c); return true;
    case 0x9d5c85: fn_009d5c85(c); return true;
    case 0x9d5c90: fn_009d5c90(c); return true;
    case 0x9d5c95: fn_009d5c95(c); return true;
    case 0x9d5ca0: fn_009d5ca0(c); return true;
    case 0x9d5ca5: fn_009d5ca5(c); return true;
    case 0x9d5cb0: fn_009d5cb0(c); return true;
    case 0x9d5cb5: fn_009d5cb5(c); return true;
    case 0x9d5cc0: fn_009d5cc0(c); return true;
    case 0x9d5cd0: fn_009d5cd0(c); return true;
    case 0x9d5ce0: fn_009d5ce0(c); return true;
    case 0x9d5cf4: fn_009d5cf4(c); return true;
    case 0x9d5d00: fn_009d5d00(c); return true;
    case 0x9d5d05: fn_009d5d05(c); return true;
    case 0x9d5d10: fn_009d5d10(c); return true;
    case 0x9d5d15: fn_009d5d15(c); return true;
    case 0x9d5d20: fn_009d5d20(c); return true;
    case 0x9d5d25: fn_009d5d25(c); return true;
    case 0x9d5d30: fn_009d5d30(c); return true;
    case 0x9d5d35: fn_009d5d35(c); return true;
    case 0x9d5d40: fn_009d5d40(c); return true;
    case 0x9d5d45: fn_009d5d45(c); return true;
    case 0x9d5d50: fn_009d5d50(c); return true;
    case 0x9d5d55: fn_009d5d55(c); return true;
    case 0x9d5d60: fn_009d5d60(c); return true;
    case 0x9d5d65: fn_009d5d65(c); return true;
    case 0x9d5d70: fn_009d5d70(c); return true;
    case 0x9d5d75: fn_009d5d75(c); return true;
    case 0x9d5d80: fn_009d5d80(c); return true;
    case 0x9d5d85: fn_009d5d85(c); return true;
    case 0x9d5d90: fn_009d5d90(c); return true;
    case 0x9d5d95: fn_009d5d95(c); return true;
    case 0x9d5da0: fn_009d5da0(c); return true;
    case 0x9d5da5: fn_009d5da5(c); return true;
    case 0x9d5db0: fn_009d5db0(c); return true;
    case 0x9d5db5: fn_009d5db5(c); return true;
    case 0x9d5dc0: fn_009d5dc0(c); return true;
    case 0x9d5dc5: fn_009d5dc5(c); return true;
    case 0x9d5dd0: fn_009d5dd0(c); return true;
    case 0x9d5dd5: fn_009d5dd5(c); return true;
    case 0x9d5de0: fn_009d5de0(c); return true;
    case 0x9d5de5: fn_009d5de5(c); return true;
    case 0x9d5df0: fn_009d5df0(c); return true;
    case 0x9d5df5: fn_009d5df5(c); return true;
    case 0x9d5e00: fn_009d5e00(c); return true;
    case 0x9d5e05: fn_009d5e05(c); return true;
    case 0x9d5e10: fn_009d5e10(c); return true;
    case 0x9d5e15: fn_009d5e15(c); return true;
    case 0x9d5e20: fn_009d5e20(c); return true;
    case 0x9d5e25: fn_009d5e25(c); return true;
    case 0x9d5e30: fn_009d5e30(c); return true;
    case 0x9d5e35: fn_009d5e35(c); return true;
    case 0x9d5e40: fn_009d5e40(c); return true;
    case 0x9d5e45: fn_009d5e45(c); return true;
    case 0x9d5e50: fn_009d5e50(c); return true;
    case 0x9d5e60: fn_009d5e60(c); return true;
    case 0x9d5e70: fn_009d5e70(c); return true;
    case 0x9d5e84: fn_009d5e84(c); return true;
    case 0x9d5e90: fn_009d5e90(c); return true;
    case 0x9d5e95: fn_009d5e95(c); return true;
    case 0x9d5ea0: fn_009d5ea0(c); return true;
    case 0x9d5ea5: fn_009d5ea5(c); return true;
    case 0x9d5eb0: fn_009d5eb0(c); return true;
    case 0x9d5eb5: fn_009d5eb5(c); return true;
    case 0x9d5ec0: fn_009d5ec0(c); return true;
    case 0x9d5ec5: fn_009d5ec5(c); return true;
    case 0x9d5ed0: fn_009d5ed0(c); return true;
    case 0x9d5ed5: fn_009d5ed5(c); return true;
    case 0x9d5ee0: fn_009d5ee0(c); return true;
    case 0x9d5ee5: fn_009d5ee5(c); return true;
    case 0x9d5ef0: fn_009d5ef0(c); return true;
    case 0x9d5ef5: fn_009d5ef5(c); return true;
    case 0x9d5f00: fn_009d5f00(c); return true;
    case 0x9d5f05: fn_009d5f05(c); return true;
    case 0x9d5f10: fn_009d5f10(c); return true;
    case 0x9d5f15: fn_009d5f15(c); return true;
    case 0x9d5f20: fn_009d5f20(c); return true;
    case 0x9d5f25: fn_009d5f25(c); return true;
    case 0x9d5f30: fn_009d5f30(c); return true;
    case 0x9d5f35: fn_009d5f35(c); return true;
    case 0x9d5f40: fn_009d5f40(c); return true;
    case 0x9d5f45: fn_009d5f45(c); return true;
    case 0x9d5f50: fn_009d5f50(c); return true;
    case 0x9d5f55: fn_009d5f55(c); return true;
    case 0x9d5f60: fn_009d5f60(c); return true;
    case 0x9d5f65: fn_009d5f65(c); return true;
    case 0x9d5f70: fn_009d5f70(c); return true;
    case 0x9d5f75: fn_009d5f75(c); return true;
    case 0x9d5f80: fn_009d5f80(c); return true;
    case 0x9d5f85: fn_009d5f85(c); return true;
    case 0x9d5f90: fn_009d5f90(c); return true;
    case 0x9d5f95: fn_009d5f95(c); return true;
    case 0x9d5fa0: fn_009d5fa0(c); return true;
    case 0x9d5fa5: fn_009d5fa5(c); return true;
    case 0x9d5fb0: fn_009d5fb0(c); return true;
    case 0x9d5fb5: fn_009d5fb5(c); return true;
    case 0x9d5fc0: fn_009d5fc0(c); return true;
    case 0x9d5fc5: fn_009d5fc5(c); return true;
    case 0x9d5fd0: fn_009d5fd0(c); return true;
    case 0x9d5fd5: fn_009d5fd5(c); return true;
    case 0x9d5fe0: fn_009d5fe0(c); return true;
    case 0x9d5ff0: fn_009d5ff0(c); return true;
    case 0x9d6000: fn_009d6000(c); return true;
    case 0x9d6014: fn_009d6014(c); return true;
    case 0x9d6020: fn_009d6020(c); return true;
    case 0x9d6025: fn_009d6025(c); return true;
    case 0x9d6030: fn_009d6030(c); return true;
    case 0x9d6035: fn_009d6035(c); return true;
    case 0x9d6040: fn_009d6040(c); return true;
    case 0x9d6045: fn_009d6045(c); return true;
    case 0x9d6050: fn_009d6050(c); return true;
    case 0x9d6055: fn_009d6055(c); return true;
    case 0x9d6060: fn_009d6060(c); return true;
    case 0x9d6065: fn_009d6065(c); return true;
    case 0x9d6070: fn_009d6070(c); return true;
    case 0x9d6075: fn_009d6075(c); return true;
    case 0x9d6080: fn_009d6080(c); return true;
    case 0x9d6085: fn_009d6085(c); return true;
    case 0x9d6090: fn_009d6090(c); return true;
    case 0x9d6095: fn_009d6095(c); return true;
    case 0x9d60a0: fn_009d60a0(c); return true;
    case 0x9d60a5: fn_009d60a5(c); return true;
    case 0x9d60b0: fn_009d60b0(c); return true;
    case 0x9d60b5: fn_009d60b5(c); return true;
    case 0x9d60c0: fn_009d60c0(c); return true;
    case 0x9d60c5: fn_009d60c5(c); return true;
    case 0x9d60d0: fn_009d60d0(c); return true;
    case 0x9d60d5: fn_009d60d5(c); return true;
    case 0x9d60e0: fn_009d60e0(c); return true;
    case 0x9d60e5: fn_009d60e5(c); return true;
    case 0x9d60f0: fn_009d60f0(c); return true;
    case 0x9d60f5: fn_009d60f5(c); return true;
    case 0x9d6100: fn_009d6100(c); return true;
    case 0x9d6105: fn_009d6105(c); return true;
    case 0x9d6110: fn_009d6110(c); return true;
    case 0x9d6115: fn_009d6115(c); return true;
    case 0x9d6120: fn_009d6120(c); return true;
    case 0x9d6125: fn_009d6125(c); return true;
    case 0x9d6130: fn_009d6130(c); return true;
    case 0x9d6135: fn_009d6135(c); return true;
    case 0x9d6140: fn_009d6140(c); return true;
    case 0x9d6145: fn_009d6145(c); return true;
    case 0x9d6150: fn_009d6150(c); return true;
    case 0x9d6155: fn_009d6155(c); return true;
    case 0x9d6160: fn_009d6160(c); return true;
    case 0x9d6165: fn_009d6165(c); return true;
    case 0x9d6170: fn_009d6170(c); return true;
    case 0x9d6180: fn_009d6180(c); return true;
    case 0x9d6190: fn_009d6190(c); return true;
    case 0x9d61a4: fn_009d61a4(c); return true;
    case 0x9d61b0: fn_009d61b0(c); return true;
    case 0x9d61b5: fn_009d61b5(c); return true;
    case 0x9d61c0: fn_009d61c0(c); return true;
    case 0x9d61c5: fn_009d61c5(c); return true;
    case 0x9d61d0: fn_009d61d0(c); return true;
    case 0x9d61d5: fn_009d61d5(c); return true;
    case 0x9d61e0: fn_009d61e0(c); return true;
    case 0x9d61e5: fn_009d61e5(c); return true;
    case 0x9d61f0: fn_009d61f0(c); return true;
    case 0x9d61f5: fn_009d61f5(c); return true;
    case 0x9d6200: fn_009d6200(c); return true;
    case 0x9d6205: fn_009d6205(c); return true;
    case 0x9d6210: fn_009d6210(c); return true;
    case 0x9d6215: fn_009d6215(c); return true;
    case 0x9d6220: fn_009d6220(c); return true;
    case 0x9d6225: fn_009d6225(c); return true;
    case 0x9d6230: fn_009d6230(c); return true;
    case 0x9d6235: fn_009d6235(c); return true;
    case 0x9d6240: fn_009d6240(c); return true;
    case 0x9d6245: fn_009d6245(c); return true;
    case 0x9d6250: fn_009d6250(c); return true;
    case 0x9d6255: fn_009d6255(c); return true;
    case 0x9d6260: fn_009d6260(c); return true;
    case 0x9d6265: fn_009d6265(c); return true;
    case 0x9d6270: fn_009d6270(c); return true;
    case 0x9d6275: fn_009d6275(c); return true;
    case 0x9d6280: fn_009d6280(c); return true;
    case 0x9d6285: fn_009d6285(c); return true;
    case 0x9d6290: fn_009d6290(c); return true;
    case 0x9d6295: fn_009d6295(c); return true;
    case 0x9d62a0: fn_009d62a0(c); return true;
    case 0x9d62a5: fn_009d62a5(c); return true;
    case 0x9d62b0: fn_009d62b0(c); return true;
    case 0x9d62b5: fn_009d62b5(c); return true;
    case 0x9d62c0: fn_009d62c0(c); return true;
    case 0x9d62c5: fn_009d62c5(c); return true;
    case 0x9d62d0: fn_009d62d0(c); return true;
    case 0x9d62d5: fn_009d62d5(c); return true;
    case 0x9d62e0: fn_009d62e0(c); return true;
    case 0x9d62e5: fn_009d62e5(c); return true;
    case 0x9d62f0: fn_009d62f0(c); return true;
    case 0x9d62f5: fn_009d62f5(c); return true;
    case 0x9d6300: fn_009d6300(c); return true;
    case 0x9d6310: fn_009d6310(c); return true;
    case 0x9d6320: fn_009d6320(c); return true;
    case 0x9d6334: fn_009d6334(c); return true;
    case 0x9d6340: fn_009d6340(c); return true;
    case 0x9d6345: fn_009d6345(c); return true;
    case 0x9d6350: fn_009d6350(c); return true;
    case 0x9d6355: fn_009d6355(c); return true;
    case 0x9d6360: fn_009d6360(c); return true;
    case 0x9d6365: fn_009d6365(c); return true;
    case 0x9d6370: fn_009d6370(c); return true;
    case 0x9d6375: fn_009d6375(c); return true;
    case 0x9d6380: fn_009d6380(c); return true;
    case 0x9d6385: fn_009d6385(c); return true;
    case 0x9d6390: fn_009d6390(c); return true;
    case 0x9d6395: fn_009d6395(c); return true;
    case 0x9d63a0: fn_009d63a0(c); return true;
    case 0x9d63a5: fn_009d63a5(c); return true;
    case 0x9d63b0: fn_009d63b0(c); return true;
    case 0x9d63b5: fn_009d63b5(c); return true;
    case 0x9d63c0: fn_009d63c0(c); return true;
    case 0x9d63c5: fn_009d63c5(c); return true;
    case 0x9d63d0: fn_009d63d0(c); return true;
    case 0x9d63d5: fn_009d63d5(c); return true;
    case 0x9d63e0: fn_009d63e0(c); return true;
    case 0x9d63e5: fn_009d63e5(c); return true;
    case 0x9d63f0: fn_009d63f0(c); return true;
    case 0x9d63f5: fn_009d63f5(c); return true;
    case 0x9d6400: fn_009d6400(c); return true;
    case 0x9d6405: fn_009d6405(c); return true;
    case 0x9d6410: fn_009d6410(c); return true;
    case 0x9d6415: fn_009d6415(c); return true;
    case 0x9d6420: fn_009d6420(c); return true;
    case 0x9d6425: fn_009d6425(c); return true;
    case 0x9d6430: fn_009d6430(c); return true;
    case 0x9d6435: fn_009d6435(c); return true;
    case 0x9d6440: fn_009d6440(c); return true;
    case 0x9d6445: fn_009d6445(c); return true;
    case 0x9d6450: fn_009d6450(c); return true;
    case 0x9d6455: fn_009d6455(c); return true;
    case 0x9d6460: fn_009d6460(c); return true;
    case 0x9d6465: fn_009d6465(c); return true;
    case 0x9d6470: fn_009d6470(c); return true;
    case 0x9d6475: fn_009d6475(c); return true;
    case 0x9d6480: fn_009d6480(c); return true;
    case 0x9d6485: fn_009d6485(c); return true;
    case 0x9d6490: fn_009d6490(c); return true;
    case 0x9d64a0: fn_009d64a0(c); return true;
    case 0x9d64b0: fn_009d64b0(c); return true;
    case 0x9d64c4: fn_009d64c4(c); return true;
    case 0x9d64d0: fn_009d64d0(c); return true;
    case 0x9d64d5: fn_009d64d5(c); return true;
    case 0x9d64e0: fn_009d64e0(c); return true;
    case 0x9d64e5: fn_009d64e5(c); return true;
    case 0x9d64f0: fn_009d64f0(c); return true;
    case 0x9d64f5: fn_009d64f5(c); return true;
    case 0x9d6500: fn_009d6500(c); return true;
    case 0x9d6505: fn_009d6505(c); return true;
    case 0x9d6510: fn_009d6510(c); return true;
    case 0x9d6515: fn_009d6515(c); return true;
    case 0x9d6520: fn_009d6520(c); return true;
    case 0x9d6525: fn_009d6525(c); return true;
    case 0x9d6530: fn_009d6530(c); return true;
    case 0x9d6535: fn_009d6535(c); return true;
    case 0x9d6540: fn_009d6540(c); return true;
    case 0x9d6545: fn_009d6545(c); return true;
    case 0x9d6550: fn_009d6550(c); return true;
    case 0x9d6555: fn_009d6555(c); return true;
    case 0x9d6560: fn_009d6560(c); return true;
    case 0x9d6565: fn_009d6565(c); return true;
    case 0x9d6570: fn_009d6570(c); return true;
    case 0x9d6575: fn_009d6575(c); return true;
    case 0x9d6580: fn_009d6580(c); return true;
    case 0x9d6585: fn_009d6585(c); return true;
    case 0x9d6590: fn_009d6590(c); return true;
    case 0x9d6595: fn_009d6595(c); return true;
    case 0x9d65a0: fn_009d65a0(c); return true;
    case 0x9d65a5: fn_009d65a5(c); return true;
    case 0x9d65b0: fn_009d65b0(c); return true;
    case 0x9d65b5: fn_009d65b5(c); return true;
    case 0x9d65c0: fn_009d65c0(c); return true;
    case 0x9d65c5: fn_009d65c5(c); return true;
    case 0x9d65d0: fn_009d65d0(c); return true;
    case 0x9d65d5: fn_009d65d5(c); return true;
    case 0x9d65e0: fn_009d65e0(c); return true;
    case 0x9d65e5: fn_009d65e5(c); return true;
    case 0x9d65f0: fn_009d65f0(c); return true;
    case 0x9d65f5: fn_009d65f5(c); return true;
    case 0x9d6600: fn_009d6600(c); return true;
    case 0x9d6605: fn_009d6605(c); return true;
    case 0x9d6610: fn_009d6610(c); return true;
    case 0x9d6615: fn_009d6615(c); return true;
    case 0x9d6620: fn_009d6620(c); return true;
    case 0x9d6630: fn_009d6630(c); return true;
    case 0x9d6640: fn_009d6640(c); return true;
    case 0x9d6654: fn_009d6654(c); return true;
    case 0x9d6660: fn_009d6660(c); return true;
    case 0x9d6665: fn_009d6665(c); return true;
    case 0x9d6670: fn_009d6670(c); return true;
    case 0x9d6675: fn_009d6675(c); return true;
    case 0x9d6680: fn_009d6680(c); return true;
    case 0x9d6685: fn_009d6685(c); return true;
    case 0x9d6690: fn_009d6690(c); return true;
    case 0x9d6695: fn_009d6695(c); return true;
    case 0x9d66a0: fn_009d66a0(c); return true;
    case 0x9d66a5: fn_009d66a5(c); return true;
    case 0x9d66b0: fn_009d66b0(c); return true;
    case 0x9d66b5: fn_009d66b5(c); return true;
    case 0x9d66c0: fn_009d66c0(c); return true;
    case 0x9d66c5: fn_009d66c5(c); return true;
    case 0x9d66d0: fn_009d66d0(c); return true;
    case 0x9d66d5: fn_009d66d5(c); return true;
    case 0x9d66e0: fn_009d66e0(c); return true;
    case 0x9d66e5: fn_009d66e5(c); return true;
    case 0x9d66f0: fn_009d66f0(c); return true;
    case 0x9d66f5: fn_009d66f5(c); return true;
    case 0x9d6700: fn_009d6700(c); return true;
    case 0x9d6705: fn_009d6705(c); return true;
    case 0x9d6710: fn_009d6710(c); return true;
    case 0x9d6715: fn_009d6715(c); return true;
    case 0x9d6720: fn_009d6720(c); return true;
    case 0x9d6725: fn_009d6725(c); return true;
    case 0x9d6730: fn_009d6730(c); return true;
    case 0x9d6735: fn_009d6735(c); return true;
    case 0x9d6740: fn_009d6740(c); return true;
    case 0x9d6745: fn_009d6745(c); return true;
    case 0x9d6750: fn_009d6750(c); return true;
    case 0x9d6755: fn_009d6755(c); return true;
    case 0x9d6760: fn_009d6760(c); return true;
    case 0x9d6765: fn_009d6765(c); return true;
    case 0x9d6770: fn_009d6770(c); return true;
    case 0x9d6775: fn_009d6775(c); return true;
    case 0x9d6780: fn_009d6780(c); return true;
    case 0x9d6785: fn_009d6785(c); return true;
    case 0x9d6790: fn_009d6790(c); return true;
    case 0x9d6795: fn_009d6795(c); return true;
    case 0x9d67a0: fn_009d67a0(c); return true;
    case 0x9d67a5: fn_009d67a5(c); return true;
    case 0x9d67b0: fn_009d67b0(c); return true;
    case 0x9d67c0: fn_009d67c0(c); return true;
    case 0x9d67d0: fn_009d67d0(c); return true;
    case 0x9d67e4: fn_009d67e4(c); return true;
    case 0x9d67f0: fn_009d67f0(c); return true;
    case 0x9d67f5: fn_009d67f5(c); return true;
    case 0x9d6800: fn_009d6800(c); return true;
    case 0x9d6805: fn_009d6805(c); return true;
    case 0x9d6810: fn_009d6810(c); return true;
    case 0x9d6815: fn_009d6815(c); return true;
    case 0x9d6820: fn_009d6820(c); return true;
    case 0x9d6825: fn_009d6825(c); return true;
    case 0x9d6830: fn_009d6830(c); return true;
    case 0x9d6835: fn_009d6835(c); return true;
    case 0x9d6840: fn_009d6840(c); return true;
    case 0x9d6845: fn_009d6845(c); return true;
    case 0x9d6850: fn_009d6850(c); return true;
    case 0x9d6855: fn_009d6855(c); return true;
    case 0x9d6860: fn_009d6860(c); return true;
    case 0x9d6865: fn_009d6865(c); return true;
    case 0x9d6870: fn_009d6870(c); return true;
    case 0x9d6875: fn_009d6875(c); return true;
    case 0x9d6880: fn_009d6880(c); return true;
    case 0x9d6885: fn_009d6885(c); return true;
    case 0x9d6890: fn_009d6890(c); return true;
    case 0x9d6895: fn_009d6895(c); return true;
    case 0x9d68a0: fn_009d68a0(c); return true;
    case 0x9d68a5: fn_009d68a5(c); return true;
    case 0x9d68b0: fn_009d68b0(c); return true;
    case 0x9d68b5: fn_009d68b5(c); return true;
    case 0x9d68c0: fn_009d68c0(c); return true;
    case 0x9d68c5: fn_009d68c5(c); return true;
    case 0x9d68d0: fn_009d68d0(c); return true;
    case 0x9d68d5: fn_009d68d5(c); return true;
    case 0x9d68e0: fn_009d68e0(c); return true;
    case 0x9d68e5: fn_009d68e5(c); return true;
    case 0x9d68f0: fn_009d68f0(c); return true;
    case 0x9d68f5: fn_009d68f5(c); return true;
    case 0x9d6900: fn_009d6900(c); return true;
    case 0x9d6905: fn_009d6905(c); return true;
    case 0x9d6910: fn_009d6910(c); return true;
    case 0x9d6915: fn_009d6915(c); return true;
    case 0x9d6920: fn_009d6920(c); return true;
    case 0x9d6925: fn_009d6925(c); return true;
    case 0x9d6930: fn_009d6930(c); return true;
    case 0x9d6935: fn_009d6935(c); return true;
    case 0x9d6940: fn_009d6940(c); return true;
    case 0x9d6950: fn_009d6950(c); return true;
    case 0x9d6960: fn_009d6960(c); return true;
    case 0x9d6974: fn_009d6974(c); return true;
    case 0x9d6980: fn_009d6980(c); return true;
    case 0x9d6985: fn_009d6985(c); return true;
    case 0x9d6990: fn_009d6990(c); return true;
    case 0x9d6995: fn_009d6995(c); return true;
    case 0x9d69a0: fn_009d69a0(c); return true;
    case 0x9d69a5: fn_009d69a5(c); return true;
    case 0x9d69b0: fn_009d69b0(c); return true;
    case 0x9d69b5: fn_009d69b5(c); return true;
    case 0x9d69c0: fn_009d69c0(c); return true;
    case 0x9d69c5: fn_009d69c5(c); return true;
    case 0x9d69d0: fn_009d69d0(c); return true;
    case 0x9d69d5: fn_009d69d5(c); return true;
    case 0x9d69e0: fn_009d69e0(c); return true;
    case 0x9d69e5: fn_009d69e5(c); return true;
    case 0x9d69f0: fn_009d69f0(c); return true;
    case 0x9d69f5: fn_009d69f5(c); return true;
    case 0x9d6a00: fn_009d6a00(c); return true;
    case 0x9d6a05: fn_009d6a05(c); return true;
    case 0x9d6a10: fn_009d6a10(c); return true;
    case 0x9d6a15: fn_009d6a15(c); return true;
    case 0x9d6a20: fn_009d6a20(c); return true;
    case 0x9d6a25: fn_009d6a25(c); return true;
    case 0x9d6a30: fn_009d6a30(c); return true;
    case 0x9d6a35: fn_009d6a35(c); return true;
    case 0x9d6a40: fn_009d6a40(c); return true;
    case 0x9d6a45: fn_009d6a45(c); return true;
    case 0x9d6a50: fn_009d6a50(c); return true;
    case 0x9d6a55: fn_009d6a55(c); return true;
    case 0x9d6a60: fn_009d6a60(c); return true;
    case 0x9d6a65: fn_009d6a65(c); return true;
    case 0x9d6a70: fn_009d6a70(c); return true;
    case 0x9d6a75: fn_009d6a75(c); return true;
    case 0x9d6a80: fn_009d6a80(c); return true;
    case 0x9d6a85: fn_009d6a85(c); return true;
    case 0x9d6a90: fn_009d6a90(c); return true;
    case 0x9d6a95: fn_009d6a95(c); return true;
    case 0x9d6aa0: fn_009d6aa0(c); return true;
    case 0x9d6aa5: fn_009d6aa5(c); return true;
    case 0x9d6ab0: fn_009d6ab0(c); return true;
    case 0x9d6ab5: fn_009d6ab5(c); return true;
    case 0x9d6ac0: fn_009d6ac0(c); return true;
    case 0x9d6ac5: fn_009d6ac5(c); return true;
    case 0x9d6ad0: fn_009d6ad0(c); return true;
    case 0x9d6ae0: fn_009d6ae0(c); return true;
    case 0x9d6af0: fn_009d6af0(c); return true;
    case 0x9d6b04: fn_009d6b04(c); return true;
    case 0x9d6b10: fn_009d6b10(c); return true;
    case 0x9d6b15: fn_009d6b15(c); return true;
    case 0x9d6b20: fn_009d6b20(c); return true;
    case 0x9d6b25: fn_009d6b25(c); return true;
    case 0x9d6b30: fn_009d6b30(c); return true;
    case 0x9d6b35: fn_009d6b35(c); return true;
    case 0x9d6b40: fn_009d6b40(c); return true;
    case 0x9d6b45: fn_009d6b45(c); return true;
    case 0x9d6b50: fn_009d6b50(c); return true;
    case 0x9d6b55: fn_009d6b55(c); return true;
    case 0x9d6b60: fn_009d6b60(c); return true;
    case 0x9d6b65: fn_009d6b65(c); return true;
    case 0x9d6b70: fn_009d6b70(c); return true;
    case 0x9d6b75: fn_009d6b75(c); return true;
    case 0x9d6b80: fn_009d6b80(c); return true;
    case 0x9d6b85: fn_009d6b85(c); return true;
    case 0x9d6b90: fn_009d6b90(c); return true;
    case 0x9d6b95: fn_009d6b95(c); return true;
    case 0x9d6ba0: fn_009d6ba0(c); return true;
    case 0x9d6ba5: fn_009d6ba5(c); return true;
    case 0x9d6bb0: fn_009d6bb0(c); return true;
    case 0x9d6bb5: fn_009d6bb5(c); return true;
    case 0x9d6bc0: fn_009d6bc0(c); return true;
    case 0x9d6bc5: fn_009d6bc5(c); return true;
    case 0x9d6bd0: fn_009d6bd0(c); return true;
    case 0x9d6bd5: fn_009d6bd5(c); return true;
    case 0x9d6be0: fn_009d6be0(c); return true;
    case 0x9d6be5: fn_009d6be5(c); return true;
    case 0x9d6bf0: fn_009d6bf0(c); return true;
    case 0x9d6bf5: fn_009d6bf5(c); return true;
    case 0x9d6c00: fn_009d6c00(c); return true;
    case 0x9d6c05: fn_009d6c05(c); return true;
    case 0x9d6c10: fn_009d6c10(c); return true;
    case 0x9d6c15: fn_009d6c15(c); return true;
    case 0x9d6c20: fn_009d6c20(c); return true;
    case 0x9d6c25: fn_009d6c25(c); return true;
    case 0x9d6c30: fn_009d6c30(c); return true;
    case 0x9d6c35: fn_009d6c35(c); return true;
    case 0x9d6c40: fn_009d6c40(c); return true;
    case 0x9d6c45: fn_009d6c45(c); return true;
    case 0x9d6c50: fn_009d6c50(c); return true;
    case 0x9d6c55: fn_009d6c55(c); return true;
    case 0x9d6c60: fn_009d6c60(c); return true;
    case 0x9d6c70: fn_009d6c70(c); return true;
    case 0x9d6c80: fn_009d6c80(c); return true;
    case 0x9d6c94: fn_009d6c94(c); return true;
    case 0x9d6ca0: fn_009d6ca0(c); return true;
    case 0x9d6ca5: fn_009d6ca5(c); return true;
    case 0x9d6cb0: fn_009d6cb0(c); return true;
    case 0x9d6cb5: fn_009d6cb5(c); return true;
    case 0x9d6cc0: fn_009d6cc0(c); return true;
    case 0x9d6cc5: fn_009d6cc5(c); return true;
    case 0x9d6cd0: fn_009d6cd0(c); return true;
    case 0x9d6cd5: fn_009d6cd5(c); return true;
    case 0x9d6ce0: fn_009d6ce0(c); return true;
    case 0x9d6ce5: fn_009d6ce5(c); return true;
    case 0x9d6cf0: fn_009d6cf0(c); return true;
    case 0x9d6cf5: fn_009d6cf5(c); return true;
    case 0x9d6d00: fn_009d6d00(c); return true;
    case 0x9d6d05: fn_009d6d05(c); return true;
    case 0x9d6d10: fn_009d6d10(c); return true;
    case 0x9d6d15: fn_009d6d15(c); return true;
    case 0x9d6d20: fn_009d6d20(c); return true;
    case 0x9d6d25: fn_009d6d25(c); return true;
    case 0x9d6d30: fn_009d6d30(c); return true;
    case 0x9d6d35: fn_009d6d35(c); return true;
    case 0x9d6d40: fn_009d6d40(c); return true;
    case 0x9d6d45: fn_009d6d45(c); return true;
    case 0x9d6d50: fn_009d6d50(c); return true;
    case 0x9d6d55: fn_009d6d55(c); return true;
    case 0x9d6d60: fn_009d6d60(c); return true;
    case 0x9d6d65: fn_009d6d65(c); return true;
    case 0x9d6d70: fn_009d6d70(c); return true;
    case 0x9d6d75: fn_009d6d75(c); return true;
    case 0x9d6d80: fn_009d6d80(c); return true;
    case 0x9d6d85: fn_009d6d85(c); return true;
    case 0x9d6d90: fn_009d6d90(c); return true;
    case 0x9d6d95: fn_009d6d95(c); return true;
    case 0x9d6da0: fn_009d6da0(c); return true;
    case 0x9d6da5: fn_009d6da5(c); return true;
    case 0x9d6db0: fn_009d6db0(c); return true;
    case 0x9d6db5: fn_009d6db5(c); return true;
    case 0x9d6dc0: fn_009d6dc0(c); return true;
    case 0x9d6dc5: fn_009d6dc5(c); return true;
    case 0x9d6dd0: fn_009d6dd0(c); return true;
    case 0x9d6dd5: fn_009d6dd5(c); return true;
    case 0x9d6de0: fn_009d6de0(c); return true;
    case 0x9d6de5: fn_009d6de5(c); return true;
    case 0x9d6df0: fn_009d6df0(c); return true;
    case 0x9d6e00: fn_009d6e00(c); return true;
    case 0x9d6e10: fn_009d6e10(c); return true;
    case 0x9d6e24: fn_009d6e24(c); return true;
    case 0x9d6e30: fn_009d6e30(c); return true;
    case 0x9d6e35: fn_009d6e35(c); return true;
    case 0x9d6e40: fn_009d6e40(c); return true;
    case 0x9d6e45: fn_009d6e45(c); return true;
    case 0x9d6e50: fn_009d6e50(c); return true;
    case 0x9d6e55: fn_009d6e55(c); return true;
    case 0x9d6e60: fn_009d6e60(c); return true;
    case 0x9d6e65: fn_009d6e65(c); return true;
    case 0x9d6e70: fn_009d6e70(c); return true;
    case 0x9d6e75: fn_009d6e75(c); return true;
    case 0x9d6e80: fn_009d6e80(c); return true;
    case 0x9d6e85: fn_009d6e85(c); return true;
    case 0x9d6e90: fn_009d6e90(c); return true;
    case 0x9d6e95: fn_009d6e95(c); return true;
    case 0x9d6ea0: fn_009d6ea0(c); return true;
    case 0x9d6ea5: fn_009d6ea5(c); return true;
    case 0x9d6eb0: fn_009d6eb0(c); return true;
    case 0x9d6eb5: fn_009d6eb5(c); return true;
    case 0x9d6ec0: fn_009d6ec0(c); return true;
    case 0x9d6ec5: fn_009d6ec5(c); return true;
    case 0x9d6ed0: fn_009d6ed0(c); return true;
    case 0x9d6ed5: fn_009d6ed5(c); return true;
    case 0x9d6ee0: fn_009d6ee0(c); return true;
    case 0x9d6ee5: fn_009d6ee5(c); return true;
    case 0x9d6ef0: fn_009d6ef0(c); return true;
    case 0x9d6ef5: fn_009d6ef5(c); return true;
    case 0x9d6f00: fn_009d6f00(c); return true;
    case 0x9d6f05: fn_009d6f05(c); return true;
    case 0x9d6f10: fn_009d6f10(c); return true;
    case 0x9d6f15: fn_009d6f15(c); return true;
    case 0x9d6f20: fn_009d6f20(c); return true;
    case 0x9d6f25: fn_009d6f25(c); return true;
    case 0x9d6f30: fn_009d6f30(c); return true;
    case 0x9d6f35: fn_009d6f35(c); return true;
    case 0x9d6f40: fn_009d6f40(c); return true;
    case 0x9d6f45: fn_009d6f45(c); return true;
    case 0x9d6f50: fn_009d6f50(c); return true;
    case 0x9d6f55: fn_009d6f55(c); return true;
    case 0x9d6f60: fn_009d6f60(c); return true;
    case 0x9d6f65: fn_009d6f65(c); return true;
    case 0x9d6f70: fn_009d6f70(c); return true;
    case 0x9d6f75: fn_009d6f75(c); return true;
    case 0x9d6f80: fn_009d6f80(c); return true;
    case 0x9d6f90: fn_009d6f90(c); return true;
    case 0x9d6fa0: fn_009d6fa0(c); return true;
    case 0x9d6fb4: fn_009d6fb4(c); return true;
    case 0x9d6fc0: fn_009d6fc0(c); return true;
    case 0x9d6fc5: fn_009d6fc5(c); return true;
    case 0x9d6fd0: fn_009d6fd0(c); return true;
    case 0x9d6fd5: fn_009d6fd5(c); return true;
    case 0x9d6fe0: fn_009d6fe0(c); return true;
    case 0x9d6fe5: fn_009d6fe5(c); return true;
    case 0x9d6ff0: fn_009d6ff0(c); return true;
    case 0x9d6ff5: fn_009d6ff5(c); return true;
    case 0x9d7000: fn_009d7000(c); return true;
    case 0x9d7005: fn_009d7005(c); return true;
    case 0x9d7010: fn_009d7010(c); return true;
    case 0x9d7015: fn_009d7015(c); return true;
    case 0x9d7020: fn_009d7020(c); return true;
    case 0x9d7025: fn_009d7025(c); return true;
    case 0x9d7030: fn_009d7030(c); return true;
    case 0x9d7035: fn_009d7035(c); return true;
    case 0x9d7040: fn_009d7040(c); return true;
    case 0x9d7045: fn_009d7045(c); return true;
    case 0x9d7050: fn_009d7050(c); return true;
    case 0x9d7055: fn_009d7055(c); return true;
    case 0x9d7060: fn_009d7060(c); return true;
    case 0x9d7065: fn_009d7065(c); return true;
    case 0x9d7070: fn_009d7070(c); return true;
    case 0x9d7075: fn_009d7075(c); return true;
    case 0x9d7080: fn_009d7080(c); return true;
    case 0x9d7085: fn_009d7085(c); return true;
    case 0x9d7090: fn_009d7090(c); return true;
    case 0x9d7095: fn_009d7095(c); return true;
    case 0x9d70a0: fn_009d70a0(c); return true;
    case 0x9d70a5: fn_009d70a5(c); return true;
    case 0x9d70b0: fn_009d70b0(c); return true;
    case 0x9d70b5: fn_009d70b5(c); return true;
    case 0x9d70c0: fn_009d70c0(c); return true;
    case 0x9d70c5: fn_009d70c5(c); return true;
    case 0x9d70d0: fn_009d70d0(c); return true;
    case 0x9d70d5: fn_009d70d5(c); return true;
    case 0x9d70e0: fn_009d70e0(c); return true;
    case 0x9d70e5: fn_009d70e5(c); return true;
    case 0x9d70f0: fn_009d70f0(c); return true;
    case 0x9d70f5: fn_009d70f5(c); return true;
    case 0x9d7100: fn_009d7100(c); return true;
    case 0x9d7105: fn_009d7105(c); return true;
    case 0x9d7110: fn_009d7110(c); return true;
    case 0x9d7120: fn_009d7120(c); return true;
    case 0x9d7130: fn_009d7130(c); return true;
    case 0x9d7144: fn_009d7144(c); return true;
    case 0x9d7150: fn_009d7150(c); return true;
    case 0x9d7155: fn_009d7155(c); return true;
    case 0x9d7160: fn_009d7160(c); return true;
    case 0x9d7165: fn_009d7165(c); return true;
    case 0x9d7170: fn_009d7170(c); return true;
    case 0x9d7175: fn_009d7175(c); return true;
    case 0x9d7180: fn_009d7180(c); return true;
    case 0x9d7185: fn_009d7185(c); return true;
    case 0x9d7190: fn_009d7190(c); return true;
    case 0x9d7195: fn_009d7195(c); return true;
    case 0x9d71a0: fn_009d71a0(c); return true;
    case 0x9d71a5: fn_009d71a5(c); return true;
    case 0x9d71b0: fn_009d71b0(c); return true;
    case 0x9d71b5: fn_009d71b5(c); return true;
    case 0x9d71c0: fn_009d71c0(c); return true;
    case 0x9d71c5: fn_009d71c5(c); return true;
    case 0x9d71d0: fn_009d71d0(c); return true;
    case 0x9d71d5: fn_009d71d5(c); return true;
    case 0x9d71e0: fn_009d71e0(c); return true;
    case 0x9d71e5: fn_009d71e5(c); return true;
    case 0x9d71f0: fn_009d71f0(c); return true;
    case 0x9d71f5: fn_009d71f5(c); return true;
    case 0x9d7200: fn_009d7200(c); return true;
    case 0x9d7205: fn_009d7205(c); return true;
    case 0x9d7210: fn_009d7210(c); return true;
    case 0x9d7215: fn_009d7215(c); return true;
    case 0x9d7220: fn_009d7220(c); return true;
    case 0x9d7225: fn_009d7225(c); return true;
    case 0x9d7230: fn_009d7230(c); return true;
    case 0x9d7235: fn_009d7235(c); return true;
    case 0x9d7240: fn_009d7240(c); return true;
    case 0x9d7245: fn_009d7245(c); return true;
    case 0x9d7250: fn_009d7250(c); return true;
    case 0x9d7255: fn_009d7255(c); return true;
    case 0x9d7260: fn_009d7260(c); return true;
    case 0x9d7265: fn_009d7265(c); return true;
    case 0x9d7270: fn_009d7270(c); return true;
    case 0x9d7275: fn_009d7275(c); return true;
    case 0x9d7280: fn_009d7280(c); return true;
    case 0x9d7285: fn_009d7285(c); return true;
    case 0x9d7290: fn_009d7290(c); return true;
    case 0x9d7295: fn_009d7295(c); return true;
    case 0x9d72a0: fn_009d72a0(c); return true;
    case 0x9d72b0: fn_009d72b0(c); return true;
    case 0x9d72c0: fn_009d72c0(c); return true;
    case 0x9d72d4: fn_009d72d4(c); return true;
    case 0x9d72e0: fn_009d72e0(c); return true;
    case 0x9d72e5: fn_009d72e5(c); return true;
    case 0x9d72f0: fn_009d72f0(c); return true;
    case 0x9d72f5: fn_009d72f5(c); return true;
    case 0x9d7300: fn_009d7300(c); return true;
    case 0x9d7305: fn_009d7305(c); return true;
    case 0x9d7310: fn_009d7310(c); return true;
    case 0x9d7315: fn_009d7315(c); return true;
    case 0x9d7320: fn_009d7320(c); return true;
    case 0x9d7325: fn_009d7325(c); return true;
    case 0x9d7330: fn_009d7330(c); return true;
    case 0x9d7335: fn_009d7335(c); return true;
    case 0x9d7340: fn_009d7340(c); return true;
    case 0x9d7345: fn_009d7345(c); return true;
    case 0x9d7350: fn_009d7350(c); return true;
    case 0x9d7355: fn_009d7355(c); return true;
    case 0x9d7360: fn_009d7360(c); return true;
    case 0x9d7365: fn_009d7365(c); return true;
    case 0x9d7370: fn_009d7370(c); return true;
    case 0x9d7375: fn_009d7375(c); return true;
    case 0x9d7380: fn_009d7380(c); return true;
    case 0x9d7385: fn_009d7385(c); return true;
    case 0x9d7390: fn_009d7390(c); return true;
    case 0x9d7395: fn_009d7395(c); return true;
    case 0x9d73a0: fn_009d73a0(c); return true;
    case 0x9d73a5: fn_009d73a5(c); return true;
    case 0x9d73b0: fn_009d73b0(c); return true;
    case 0x9d73b5: fn_009d73b5(c); return true;
    case 0x9d73c0: fn_009d73c0(c); return true;
    case 0x9d73c5: fn_009d73c5(c); return true;
    case 0x9d73d0: fn_009d73d0(c); return true;
    case 0x9d73d5: fn_009d73d5(c); return true;
    case 0x9d73e0: fn_009d73e0(c); return true;
    case 0x9d73e5: fn_009d73e5(c); return true;
    case 0x9d73f0: fn_009d73f0(c); return true;
    case 0x9d73f5: fn_009d73f5(c); return true;
    case 0x9d7400: fn_009d7400(c); return true;
    case 0x9d7405: fn_009d7405(c); return true;
    case 0x9d7410: fn_009d7410(c); return true;
    case 0x9d7415: fn_009d7415(c); return true;
    case 0x9d7420: fn_009d7420(c); return true;
    case 0x9d7425: fn_009d7425(c); return true;
    case 0x9d7430: fn_009d7430(c); return true;
    case 0x9d7440: fn_009d7440(c); return true;
    case 0x9d7450: fn_009d7450(c); return true;
    case 0x9d7464: fn_009d7464(c); return true;
    case 0x9d7470: fn_009d7470(c); return true;
    case 0x9d7484: fn_009d7484(c); return true;
    case 0x9d7490: fn_009d7490(c); return true;
    case 0x9d7495: fn_009d7495(c); return true;
    case 0x9d74a0: fn_009d74a0(c); return true;
    case 0x9d74a5: fn_009d74a5(c); return true;
    case 0x9d74b0: fn_009d74b0(c); return true;
    case 0x9d74b5: fn_009d74b5(c); return true;
    case 0x9d74c0: fn_009d74c0(c); return true;
    case 0x9d74c5: fn_009d74c5(c); return true;
    case 0x9d74d0: fn_009d74d0(c); return true;
    case 0x9d74d5: fn_009d74d5(c); return true;
    case 0x9d74e0: fn_009d74e0(c); return true;
    case 0x9d74e5: fn_009d74e5(c); return true;
    case 0x9d74f0: fn_009d74f0(c); return true;
    case 0x9d74f5: fn_009d74f5(c); return true;
    case 0x9d7500: fn_009d7500(c); return true;
    case 0x9d7505: fn_009d7505(c); return true;
    case 0x9d7510: fn_009d7510(c); return true;
    case 0x9d7515: fn_009d7515(c); return true;
    case 0x9d7520: fn_009d7520(c); return true;
    case 0x9d7525: fn_009d7525(c); return true;
    case 0x9d7530: fn_009d7530(c); return true;
    case 0x9d7535: fn_009d7535(c); return true;
    case 0x9d7540: fn_009d7540(c); return true;
    case 0x9d7545: fn_009d7545(c); return true;
    case 0x9d7550: fn_009d7550(c); return true;
    case 0x9d7555: fn_009d7555(c); return true;
    case 0x9d7560: fn_009d7560(c); return true;
    case 0x9d7565: fn_009d7565(c); return true;
    case 0x9d7570: fn_009d7570(c); return true;
    case 0x9d7575: fn_009d7575(c); return true;
    case 0x9d7580: fn_009d7580(c); return true;
    case 0x9d7585: fn_009d7585(c); return true;
    case 0x9d7590: fn_009d7590(c); return true;
    case 0x9d7595: fn_009d7595(c); return true;
    case 0x9d75a0: fn_009d75a0(c); return true;
    case 0x9d75a5: fn_009d75a5(c); return true;
    case 0x9d75b0: fn_009d75b0(c); return true;
    case 0x9d75b5: fn_009d75b5(c); return true;
    case 0x9d75c0: fn_009d75c0(c); return true;
    case 0x9d75c5: fn_009d75c5(c); return true;
    case 0x9d75d0: fn_009d75d0(c); return true;
    case 0x9d75d5: fn_009d75d5(c); return true;
    case 0x9d75e0: fn_009d75e0(c); return true;
    case 0x9d75f0: fn_009d75f0(c); return true;
    case 0x9d7604: fn_009d7604(c); return true;
    case 0x9d7610: fn_009d7610(c); return true;
    case 0x9d761b: fn_009d761b(c); return true;
    case 0x9d7625: fn_009d7625(c); return true;
    case 0x9d7630: fn_009d7630(c); return true;
    case 0x9d763c: fn_009d763c(c); return true;
    case 0x9d7646: fn_009d7646(c); return true;
    case 0x9d7650: fn_009d7650(c); return true;
    case 0x9d7655: fn_009d7655(c); return true;
    case 0x9d7660: fn_009d7660(c); return true;
    case 0x9d7665: fn_009d7665(c); return true;
    case 0x9d7670: fn_009d7670(c); return true;
    case 0x9d7675: fn_009d7675(c); return true;
    case 0x9d7680: fn_009d7680(c); return true;
    case 0x9d7685: fn_009d7685(c); return true;
    case 0x9d7690: fn_009d7690(c); return true;
    case 0x9d7695: fn_009d7695(c); return true;
    case 0x9d76a0: fn_009d76a0(c); return true;
    case 0x9d76a5: fn_009d76a5(c); return true;
    case 0x9d76b0: fn_009d76b0(c); return true;
    case 0x9d76b5: fn_009d76b5(c); return true;
    case 0x9d76c0: fn_009d76c0(c); return true;
    case 0x9d76c5: fn_009d76c5(c); return true;
    case 0x9d76d0: fn_009d76d0(c); return true;
    case 0x9d76d5: fn_009d76d5(c); return true;
    case 0x9d76e0: fn_009d76e0(c); return true;
    case 0x9d76e5: fn_009d76e5(c); return true;
    case 0x9d76f0: fn_009d76f0(c); return true;
    case 0x9d76f5: fn_009d76f5(c); return true;
    case 0x9d7700: fn_009d7700(c); return true;
    case 0x9d7705: fn_009d7705(c); return true;
    case 0x9d7710: fn_009d7710(c); return true;
    case 0x9d7715: fn_009d7715(c); return true;
    case 0x9d7720: fn_009d7720(c); return true;
    case 0x9d7725: fn_009d7725(c); return true;
    case 0x9d7730: fn_009d7730(c); return true;
    case 0x9d7735: fn_009d7735(c); return true;
    case 0x9d7740: fn_009d7740(c); return true;
    case 0x9d7745: fn_009d7745(c); return true;
    case 0x9d7750: fn_009d7750(c); return true;
    case 0x9d7755: fn_009d7755(c); return true;
    case 0x9d7760: fn_009d7760(c); return true;
    case 0x9d7765: fn_009d7765(c); return true;
    case 0x9d7770: fn_009d7770(c); return true;
    case 0x9d7775: fn_009d7775(c); return true;
    case 0x9d7780: fn_009d7780(c); return true;
    case 0x9d7785: fn_009d7785(c); return true;
    case 0x9d7790: fn_009d7790(c); return true;
    case 0x9d7795: fn_009d7795(c); return true;
    case 0x9d77a0: fn_009d77a0(c); return true;
    case 0x9d77b0: fn_009d77b0(c); return true;
    case 0x9d77c0: fn_009d77c0(c); return true;
    case 0x9d77d4: fn_009d77d4(c); return true;
    case 0x9d77e0: fn_009d77e0(c); return true;
    case 0x9d77eb: fn_009d77eb(c); return true;
    case 0x9d77f5: fn_009d77f5(c); return true;
    case 0x9d7800: fn_009d7800(c); return true;
    case 0x9d780a: fn_009d780a(c); return true;
    case 0x9d7810: fn_009d7810(c); return true;
    case 0x9d7815: fn_009d7815(c); return true;
    case 0x9d7820: fn_009d7820(c); return true;
    case 0x9d7825: fn_009d7825(c); return true;
    case 0x9d7830: fn_009d7830(c); return true;
    case 0x9d7835: fn_009d7835(c); return true;
    case 0x9d7840: fn_009d7840(c); return true;
    case 0x9d7845: fn_009d7845(c); return true;
    case 0x9d7850: fn_009d7850(c); return true;
    case 0x9d7855: fn_009d7855(c); return true;
    case 0x9d7860: fn_009d7860(c); return true;
    case 0x9d7865: fn_009d7865(c); return true;
    case 0x9d7870: fn_009d7870(c); return true;
    case 0x9d7875: fn_009d7875(c); return true;
    case 0x9d7880: fn_009d7880(c); return true;
    case 0x9d7885: fn_009d7885(c); return true;
    case 0x9d7890: fn_009d7890(c); return true;
    case 0x9d7895: fn_009d7895(c); return true;
    case 0x9d78a0: fn_009d78a0(c); return true;
    case 0x9d78a5: fn_009d78a5(c); return true;
    case 0x9d78b0: fn_009d78b0(c); return true;
    case 0x9d78b5: fn_009d78b5(c); return true;
    case 0x9d78c0: fn_009d78c0(c); return true;
    case 0x9d78c5: fn_009d78c5(c); return true;
    case 0x9d78d0: fn_009d78d0(c); return true;
    case 0x9d78d5: fn_009d78d5(c); return true;
    case 0x9d78e0: fn_009d78e0(c); return true;
    case 0x9d78e5: fn_009d78e5(c); return true;
    case 0x9d78f0: fn_009d78f0(c); return true;
    case 0x9d78f5: fn_009d78f5(c); return true;
    case 0x9d7900: fn_009d7900(c); return true;
    case 0x9d7905: fn_009d7905(c); return true;
    case 0x9d7910: fn_009d7910(c); return true;
    case 0x9d7915: fn_009d7915(c); return true;
    case 0x9d7920: fn_009d7920(c); return true;
    case 0x9d7925: fn_009d7925(c); return true;
    case 0x9d7930: fn_009d7930(c); return true;
    case 0x9d7935: fn_009d7935(c); return true;
    case 0x9d7940: fn_009d7940(c); return true;
    case 0x9d7945: fn_009d7945(c); return true;
    case 0x9d7950: fn_009d7950(c); return true;
    case 0x9d7955: fn_009d7955(c); return true;
    case 0x9d7960: fn_009d7960(c); return true;
    case 0x9d7970: fn_009d7970(c); return true;
    case 0x9d7980: fn_009d7980(c); return true;
    case 0x9d7994: fn_009d7994(c); return true;
    case 0x9d79a0: fn_009d79a0(c); return true;
    case 0x9d79e8: fn_009d79e8(c); return true;
    case 0x9d79f0: fn_009d79f0(c); return true;
    case 0x9d7a38: fn_009d7a38(c); return true;
    case 0x9d7a40: fn_009d7a40(c); return true;
    case 0x9d7a88: fn_009d7a88(c); return true;
    case 0x9d7a90: fn_009d7a90(c); return true;
    case 0x9d7adb: fn_009d7adb(c); return true;
    case 0x9d7ae0: fn_009d7ae0(c); return true;
    case 0x9d7b31: fn_009d7b31(c); return true;
    case 0x9d7b40: fn_009d7b40(c); return true;
    case 0x9d7b54: fn_009d7b54(c); return true;
    case 0x9d7b60: fn_009d7b60(c); return true;
    case 0x9d7b74: fn_009d7b74(c); return true;
    case 0x9d7b80: fn_009d7b80(c); return true;
    case 0x9d7b85: fn_009d7b85(c); return true;
    case 0x9d7b90: fn_009d7b90(c); return true;
    case 0x9d7b95: fn_009d7b95(c); return true;
    case 0x9d7ba0: fn_009d7ba0(c); return true;
    case 0x9d7ba5: fn_009d7ba5(c); return true;
    case 0x9d7bb0: fn_009d7bb0(c); return true;
    case 0x9d7bb5: fn_009d7bb5(c); return true;
    case 0x9d7bc0: fn_009d7bc0(c); return true;
    case 0x9d7bc5: fn_009d7bc5(c); return true;
    case 0x9d7bd0: fn_009d7bd0(c); return true;
    case 0x9d7bd5: fn_009d7bd5(c); return true;
    case 0x9d7be0: fn_009d7be0(c); return true;
    case 0x9d7be5: fn_009d7be5(c); return true;
    case 0x9d7bf0: fn_009d7bf0(c); return true;
    case 0x9d7bf5: fn_009d7bf5(c); return true;
    case 0x9d7c00: fn_009d7c00(c); return true;
    case 0x9d7c05: fn_009d7c05(c); return true;
    case 0x9d7c10: fn_009d7c10(c); return true;
    case 0x9d7c15: fn_009d7c15(c); return true;
    case 0x9d7c20: fn_009d7c20(c); return true;
    case 0x9d7c25: fn_009d7c25(c); return true;
    case 0x9d7c30: fn_009d7c30(c); return true;
    case 0x9d7c35: fn_009d7c35(c); return true;
    case 0x9d7c40: fn_009d7c40(c); return true;
    case 0x9d7c45: fn_009d7c45(c); return true;
    case 0x9d7c50: fn_009d7c50(c); return true;
    case 0x9d7c55: fn_009d7c55(c); return true;
    case 0x9d7c60: fn_009d7c60(c); return true;
    case 0x9d7c65: fn_009d7c65(c); return true;
    case 0x9d7c70: fn_009d7c70(c); return true;
    case 0x9d7c75: fn_009d7c75(c); return true;
    case 0x9d7c80: fn_009d7c80(c); return true;
    case 0x9d7c85: fn_009d7c85(c); return true;
    case 0x9d7c90: fn_009d7c90(c); return true;
    case 0x9d7c95: fn_009d7c95(c); return true;
    case 0x9d7ca0: fn_009d7ca0(c); return true;
    case 0x9d7ca5: fn_009d7ca5(c); return true;
    case 0x9d7cb0: fn_009d7cb0(c); return true;
    case 0x9d7cb5: fn_009d7cb5(c); return true;
    case 0x9d7cc0: fn_009d7cc0(c); return true;
    case 0x9d7cc5: fn_009d7cc5(c); return true;
    case 0x9d7cd0: fn_009d7cd0(c); return true;
    case 0x9d7ce0: fn_009d7ce0(c); return true;
    case 0x9d7cf4: fn_009d7cf4(c); return true;
    case 0x9d7d00: fn_009d7d00(c); return true;
    case 0x9d7d48: fn_009d7d48(c); return true;
    case 0x9d7d50: fn_009d7d50(c); return true;
    case 0x9d7d98: fn_009d7d98(c); return true;
    case 0x9d7da0: fn_009d7da0(c); return true;
    case 0x9d7daa: fn_009d7daa(c); return true;
    case 0x9d7db0: fn_009d7db0(c); return true;
    case 0x9d7e01: fn_009d7e01(c); return true;
    case 0x9d7e10: fn_009d7e10(c); return true;
    case 0x9d7e61: fn_009d7e61(c); return true;
    case 0x9d7e70: fn_009d7e70(c); return true;
    case 0x9d7eb8: fn_009d7eb8(c); return true;
    case 0x9d7ec0: fn_009d7ec0(c); return true;
    case 0x9d7eca: fn_009d7eca(c); return true;
    case 0x9d7ed0: fn_009d7ed0(c); return true;
    case 0x9d7f21: fn_009d7f21(c); return true;
    case 0x9d7f30: fn_009d7f30(c); return true;
    case 0x9d7f81: fn_009d7f81(c); return true;
    case 0x9d7f90: fn_009d7f90(c); return true;
    case 0x9d7fe1: fn_009d7fe1(c); return true;
    case 0x9d7ff0: fn_009d7ff0(c); return true;
    case 0x9d8041: fn_009d8041(c); return true;
    case 0x9d8050: fn_009d8050(c); return true;
    case 0x9d80a1: fn_009d80a1(c); return true;
    case 0x9d80b0: fn_009d80b0(c); return true;
    case 0x9d80f8: fn_009d80f8(c); return true;
    case 0x9d8100: fn_009d8100(c); return true;
    case 0x9d8148: fn_009d8148(c); return true;
    case 0x9d8150: fn_009d8150(c); return true;
    case 0x9d8155: fn_009d8155(c); return true;
    case 0x9d8170: fn_009d8170(c); return true;
    case 0x9d8175: fn_009d8175(c); return true;
    case 0x9d8190: fn_009d8190(c); return true;
    case 0x9d81d8: fn_009d81d8(c); return true;
    case 0x9d81e0: fn_009d81e0(c); return true;
    case 0x9d81e5: fn_009d81e5(c); return true;
    case 0x9d81f0: fn_009d81f0(c); return true;
    case 0x9d81f5: fn_009d81f5(c); return true;
    case 0x9d8200: fn_009d8200(c); return true;
    case 0x9d8205: fn_009d8205(c); return true;
    case 0x9d8210: fn_009d8210(c); return true;
    case 0x9d8215: fn_009d8215(c); return true;
    case 0x9d8220: fn_009d8220(c); return true;
    case 0x9d8225: fn_009d8225(c); return true;
    case 0x9d8230: fn_009d8230(c); return true;
    case 0x9d8235: fn_009d8235(c); return true;
    case 0x9d8240: fn_009d8240(c); return true;
    case 0x9d8245: fn_009d8245(c); return true;
    case 0x9d8250: fn_009d8250(c); return true;
    case 0x9d8255: fn_009d8255(c); return true;
    case 0x9d8260: fn_009d8260(c); return true;
    case 0x9d8265: fn_009d8265(c); return true;
    case 0x9d8270: fn_009d8270(c); return true;
    case 0x9d8275: fn_009d8275(c); return true;
    case 0x9d8280: fn_009d8280(c); return true;
    case 0x9d8285: fn_009d8285(c); return true;
    case 0x9d8290: fn_009d8290(c); return true;
    case 0x9d8295: fn_009d8295(c); return true;
    case 0x9d82a0: fn_009d82a0(c); return true;
    case 0x9d82a5: fn_009d82a5(c); return true;
    case 0x9d82b0: fn_009d82b0(c); return true;
    case 0x9d82b5: fn_009d82b5(c); return true;
    case 0x9d82c0: fn_009d82c0(c); return true;
    case 0x9d82c5: fn_009d82c5(c); return true;
    case 0x9d82d0: fn_009d82d0(c); return true;
    case 0x9d82d5: fn_009d82d5(c); return true;
    case 0x9d82e0: fn_009d82e0(c); return true;
    case 0x9d82e5: fn_009d82e5(c); return true;
    case 0x9d82f0: fn_009d82f0(c); return true;
    case 0x9d82f5: fn_009d82f5(c); return true;
    case 0x9d8300: fn_009d8300(c); return true;
    case 0x9d8305: fn_009d8305(c); return true;
    case 0x9d8310: fn_009d8310(c); return true;
    case 0x9d8315: fn_009d8315(c); return true;
    case 0x9d8320: fn_009d8320(c); return true;
    case 0x9d8325: fn_009d8325(c); return true;
    case 0x9d8330: fn_009d8330(c); return true;
    case 0x9d8340: fn_009d8340(c); return true;
    case 0x9d8354: fn_009d8354(c); return true;
    case 0x9d8360: fn_009d8360(c); return true;
    case 0x9d8365: fn_009d8365(c); return true;
    case 0x9d8370: fn_009d8370(c); return true;
    case 0x9d8375: fn_009d8375(c); return true;
    case 0x9d8380: fn_009d8380(c); return true;
    case 0x9d8385: fn_009d8385(c); return true;
    case 0x9d8390: fn_009d8390(c); return true;
    case 0x9d8395: fn_009d8395(c); return true;
    case 0x9d83a0: fn_009d83a0(c); return true;
    case 0x9d83a5: fn_009d83a5(c); return true;
    case 0x9d83b0: fn_009d83b0(c); return true;
    case 0x9d83b5: fn_009d83b5(c); return true;
    case 0x9d83c0: fn_009d83c0(c); return true;
    case 0x9d83c5: fn_009d83c5(c); return true;
    case 0x9d83d0: fn_009d83d0(c); return true;
    case 0x9d83d5: fn_009d83d5(c); return true;
    case 0x9d83e0: fn_009d83e0(c); return true;
    case 0x9d83e5: fn_009d83e5(c); return true;
    case 0x9d83f0: fn_009d83f0(c); return true;
    case 0x9d83f5: fn_009d83f5(c); return true;
    case 0x9d8400: fn_009d8400(c); return true;
    case 0x9d8405: fn_009d8405(c); return true;
    case 0x9d8410: fn_009d8410(c); return true;
    case 0x9d8415: fn_009d8415(c); return true;
    case 0x9d8420: fn_009d8420(c); return true;
    case 0x9d8425: fn_009d8425(c); return true;
    case 0x9d8430: fn_009d8430(c); return true;
    case 0x9d8435: fn_009d8435(c); return true;
    case 0x9d8440: fn_009d8440(c); return true;
    case 0x9d8445: fn_009d8445(c); return true;
    case 0x9d8450: fn_009d8450(c); return true;
    case 0x9d8455: fn_009d8455(c); return true;
    case 0x9d8460: fn_009d8460(c); return true;
    case 0x9d8465: fn_009d8465(c); return true;
    case 0x9d8470: fn_009d8470(c); return true;
    case 0x9d8475: fn_009d8475(c); return true;
    case 0x9d8480: fn_009d8480(c); return true;
    case 0x9d8485: fn_009d8485(c); return true;
    case 0x9d8490: fn_009d8490(c); return true;
    case 0x9d8495: fn_009d8495(c); return true;
    case 0x9d84a0: fn_009d84a0(c); return true;
    case 0x9d84a5: fn_009d84a5(c); return true;
    case 0x9d84b0: fn_009d84b0(c); return true;
    case 0x9d84c0: fn_009d84c0(c); return true;
    case 0x9d84d0: fn_009d84d0(c); return true;
    case 0x9d84e4: fn_009d84e4(c); return true;
    case 0x9d84f0: fn_009d84f0(c); return true;
    case 0x9d8541: fn_009d8541(c); return true;
    case 0x9d8550: fn_009d8550(c); return true;
    case 0x9d8564: fn_009d8564(c); return true;
    case 0x9d8570: fn_009d8570(c); return true;
    case 0x9d8584: fn_009d8584(c); return true;
    case 0x9d8590: fn_009d8590(c); return true;
    case 0x9d859a: fn_009d859a(c); return true;
    case 0x9d85a0: fn_009d85a0(c); return true;
    case 0x9d85b4: fn_009d85b4(c); return true;
    case 0x9d85c0: fn_009d85c0(c); return true;
    case 0x9d85ca: fn_009d85ca(c); return true;
    case 0x9d85d0: fn_009d85d0(c); return true;
    case 0x9d85d5: fn_009d85d5(c); return true;
    case 0x9d85e0: fn_009d85e0(c); return true;
    case 0x9d85e5: fn_009d85e5(c); return true;
    case 0x9d85f0: fn_009d85f0(c); return true;
    case 0x9d85f5: fn_009d85f5(c); return true;
    case 0x9d8600: fn_009d8600(c); return true;
    case 0x9d8605: fn_009d8605(c); return true;
    case 0x9d8610: fn_009d8610(c); return true;
    case 0x9d8615: fn_009d8615(c); return true;
    case 0x9d8620: fn_009d8620(c); return true;
    case 0x9d8625: fn_009d8625(c); return true;
    case 0x9d8630: fn_009d8630(c); return true;
    case 0x9d8635: fn_009d8635(c); return true;
    case 0x9d8640: fn_009d8640(c); return true;
    case 0x9d8645: fn_009d8645(c); return true;
    case 0x9d8650: fn_009d8650(c); return true;
    case 0x9d8655: fn_009d8655(c); return true;
    case 0x9d8660: fn_009d8660(c); return true;
    case 0x9d8665: fn_009d8665(c); return true;
    case 0x9d8670: fn_009d8670(c); return true;
    case 0x9d8675: fn_009d8675(c); return true;
    case 0x9d8680: fn_009d8680(c); return true;
    case 0x9d8685: fn_009d8685(c); return true;
    case 0x9d8690: fn_009d8690(c); return true;
    case 0x9d8695: fn_009d8695(c); return true;
    case 0x9d86a0: fn_009d86a0(c); return true;
    case 0x9d86a5: fn_009d86a5(c); return true;
    case 0x9d86b0: fn_009d86b0(c); return true;
    case 0x9d86b5: fn_009d86b5(c); return true;
    case 0x9d86c0: fn_009d86c0(c); return true;
    case 0x9d86c5: fn_009d86c5(c); return true;
    case 0x9d86d0: fn_009d86d0(c); return true;
    case 0x9d86d5: fn_009d86d5(c); return true;
    case 0x9d86e0: fn_009d86e0(c); return true;
    case 0x9d86e5: fn_009d86e5(c); return true;
    case 0x9d86f0: fn_009d86f0(c); return true;
    case 0x9d86f5: fn_009d86f5(c); return true;
    case 0x9d8700: fn_009d8700(c); return true;
    case 0x9d8705: fn_009d8705(c); return true;
    case 0x9d8710: fn_009d8710(c); return true;
    case 0x9d8715: fn_009d8715(c); return true;
    case 0x9d8720: fn_009d8720(c); return true;
    case 0x9d8730: fn_009d8730(c); return true;
    case 0x9d8744: fn_009d8744(c); return true;
    case 0x9d8750: fn_009d8750(c); return true;
    case 0x9d8755: fn_009d8755(c); return true;
    case 0x9d8760: fn_009d8760(c); return true;
    case 0x9d8765: fn_009d8765(c); return true;
    case 0x9d8770: fn_009d8770(c); return true;
    case 0x9d8775: fn_009d8775(c); return true;
    case 0x9d8780: fn_009d8780(c); return true;
    case 0x9d8785: fn_009d8785(c); return true;
    case 0x9d8790: fn_009d8790(c); return true;
    case 0x9d8795: fn_009d8795(c); return true;
    case 0x9d87a0: fn_009d87a0(c); return true;
    case 0x9d87a5: fn_009d87a5(c); return true;
    case 0x9d87b0: fn_009d87b0(c); return true;
    case 0x9d87b5: fn_009d87b5(c); return true;
    case 0x9d87c0: fn_009d87c0(c); return true;
    case 0x9d87c5: fn_009d87c5(c); return true;
    case 0x9d87d0: fn_009d87d0(c); return true;
    case 0x9d87d5: fn_009d87d5(c); return true;
    case 0x9d87e0: fn_009d87e0(c); return true;
    case 0x9d87e5: fn_009d87e5(c); return true;
    case 0x9d87f0: fn_009d87f0(c); return true;
    case 0x9d87f5: fn_009d87f5(c); return true;
    case 0x9d8800: fn_009d8800(c); return true;
    case 0x9d8805: fn_009d8805(c); return true;
    case 0x9d8810: fn_009d8810(c); return true;
    case 0x9d8815: fn_009d8815(c); return true;
    case 0x9d8820: fn_009d8820(c); return true;
    case 0x9d8825: fn_009d8825(c); return true;
    case 0x9d8830: fn_009d8830(c); return true;
    case 0x9d8835: fn_009d8835(c); return true;
    case 0x9d8840: fn_009d8840(c); return true;
    case 0x9d8845: fn_009d8845(c); return true;
    case 0x9d8850: fn_009d8850(c); return true;
    case 0x9d8855: fn_009d8855(c); return true;
    case 0x9d8860: fn_009d8860(c); return true;
    case 0x9d8865: fn_009d8865(c); return true;
    case 0x9d8870: fn_009d8870(c); return true;
    case 0x9d8875: fn_009d8875(c); return true;
    case 0x9d8880: fn_009d8880(c); return true;
    case 0x9d8885: fn_009d8885(c); return true;
    case 0x9d8890: fn_009d8890(c); return true;
    case 0x9d8895: fn_009d8895(c); return true;
    case 0x9d88a0: fn_009d88a0(c); return true;
    case 0x9d88b0: fn_009d88b0(c); return true;
    case 0x9d88b5: fn_009d88b5(c); return true;
    case 0x9d88c0: fn_009d88c0(c); return true;
    case 0x9d88c5: fn_009d88c5(c); return true;
    case 0x9d88d0: fn_009d88d0(c); return true;
    case 0x9d88d5: fn_009d88d5(c); return true;
    case 0x9d88e0: fn_009d88e0(c); return true;
    case 0x9d88e5: fn_009d88e5(c); return true;
    case 0x9d88f0: fn_009d88f0(c); return true;
    case 0x9d88f5: fn_009d88f5(c); return true;
    case 0x9d8900: fn_009d8900(c); return true;
    case 0x9d8905: fn_009d8905(c); return true;
    case 0x9d8910: fn_009d8910(c); return true;
    case 0x9d8915: fn_009d8915(c); return true;
    case 0x9d8920: fn_009d8920(c); return true;
    case 0x9d8925: fn_009d8925(c); return true;
    case 0x9d8930: fn_009d8930(c); return true;
    case 0x9d8935: fn_009d8935(c); return true;
    case 0x9d8940: fn_009d8940(c); return true;
    case 0x9d8945: fn_009d8945(c); return true;
    case 0x9d8950: fn_009d8950(c); return true;
    case 0x9d8955: fn_009d8955(c); return true;
    case 0x9d8960: fn_009d8960(c); return true;
    case 0x9d8965: fn_009d8965(c); return true;
    case 0x9d8970: fn_009d8970(c); return true;
    case 0x9d8975: fn_009d8975(c); return true;
    case 0x9d8980: fn_009d8980(c); return true;
    case 0x9d8985: fn_009d8985(c); return true;
    case 0x9d8990: fn_009d8990(c); return true;
    case 0x9d8995: fn_009d8995(c); return true;
    case 0x9d89a0: fn_009d89a0(c); return true;
    case 0x9d89a5: fn_009d89a5(c); return true;
    case 0x9d89b0: fn_009d89b0(c); return true;
    case 0x9d89b5: fn_009d89b5(c); return true;
    case 0x9d89c0: fn_009d89c0(c); return true;
    case 0x9d89c5: fn_009d89c5(c); return true;
    case 0x9d89d0: fn_009d89d0(c); return true;
    case 0x9d89d5: fn_009d89d5(c); return true;
    case 0x9d89e0: fn_009d89e0(c); return true;
    case 0x9d89e5: fn_009d89e5(c); return true;
    case 0x9d89f0: fn_009d89f0(c); return true;
    case 0x9d89f5: fn_009d89f5(c); return true;
    case 0x9d8a00: fn_009d8a00(c); return true;
    case 0x9d8a10: fn_009d8a10(c); return true;
    case 0x9d8a24: fn_009d8a24(c); return true;
    case 0x9d8a30: fn_009d8a30(c); return true;
    case 0x9d8a35: fn_009d8a35(c); return true;
    case 0x9d8a40: fn_009d8a40(c); return true;
    case 0x9d8a45: fn_009d8a45(c); return true;
    case 0x9d8a50: fn_009d8a50(c); return true;
    case 0x9d8a55: fn_009d8a55(c); return true;
    case 0x9d8a60: fn_009d8a60(c); return true;
    case 0x9d8a65: fn_009d8a65(c); return true;
    case 0x9d8a70: fn_009d8a70(c); return true;
    case 0x9d8a75: fn_009d8a75(c); return true;
    case 0x9d8a80: fn_009d8a80(c); return true;
    case 0x9d8a85: fn_009d8a85(c); return true;
    case 0x9d8a90: fn_009d8a90(c); return true;
    case 0x9d8a95: fn_009d8a95(c); return true;
    case 0x9d8aa0: fn_009d8aa0(c); return true;
    case 0x9d8aa5: fn_009d8aa5(c); return true;
    case 0x9d8ab0: fn_009d8ab0(c); return true;
    case 0x9d8ab5: fn_009d8ab5(c); return true;
    case 0x9d8ac0: fn_009d8ac0(c); return true;
    case 0x9d8ac5: fn_009d8ac5(c); return true;
    case 0x9d8ad0: fn_009d8ad0(c); return true;
    case 0x9d8ad5: fn_009d8ad5(c); return true;
    case 0x9d8ae0: fn_009d8ae0(c); return true;
    case 0x9d8ae5: fn_009d8ae5(c); return true;
    case 0x9d8af0: fn_009d8af0(c); return true;
    case 0x9d8af5: fn_009d8af5(c); return true;
    case 0x9d8b00: fn_009d8b00(c); return true;
    case 0x9d8b05: fn_009d8b05(c); return true;
    case 0x9d8b10: fn_009d8b10(c); return true;
    case 0x9d8b15: fn_009d8b15(c); return true;
    case 0x9d8b20: fn_009d8b20(c); return true;
    case 0x9d8b25: fn_009d8b25(c); return true;
    case 0x9d8b30: fn_009d8b30(c); return true;
    case 0x9d8b35: fn_009d8b35(c); return true;
    case 0x9d8b40: fn_009d8b40(c); return true;
    case 0x9d8b45: fn_009d8b45(c); return true;
    case 0x9d8b50: fn_009d8b50(c); return true;
    case 0x9d8b55: fn_009d8b55(c); return true;
    case 0x9d8b60: fn_009d8b60(c); return true;
    case 0x9d8b65: fn_009d8b65(c); return true;
    case 0x9d8b70: fn_009d8b70(c); return true;
    case 0x9d8b75: fn_009d8b75(c); return true;
    case 0x9d8b80: fn_009d8b80(c); return true;
    case 0x9d8b90: fn_009d8b90(c); return true;
    case 0x9d8ba4: fn_009d8ba4(c); return true;
    case 0x9d8bb0: fn_009d8bb0(c); return true;
    case 0x9d8bb5: fn_009d8bb5(c); return true;
    case 0x9d8bc0: fn_009d8bc0(c); return true;
    case 0x9d8bc5: fn_009d8bc5(c); return true;
    case 0x9d8bd0: fn_009d8bd0(c); return true;
    case 0x9d8bd5: fn_009d8bd5(c); return true;
    case 0x9d8be0: fn_009d8be0(c); return true;
    case 0x9d8be5: fn_009d8be5(c); return true;
    case 0x9d8bf0: fn_009d8bf0(c); return true;
    case 0x9d8bf5: fn_009d8bf5(c); return true;
    case 0x9d8c00: fn_009d8c00(c); return true;
    case 0x9d8c05: fn_009d8c05(c); return true;
    case 0x9d8c10: fn_009d8c10(c); return true;
    case 0x9d8c15: fn_009d8c15(c); return true;
    case 0x9d8c20: fn_009d8c20(c); return true;
    case 0x9d8c25: fn_009d8c25(c); return true;
    case 0x9d8c30: fn_009d8c30(c); return true;
    case 0x9d8c35: fn_009d8c35(c); return true;
    case 0x9d8c40: fn_009d8c40(c); return true;
    case 0x9d8c45: fn_009d8c45(c); return true;
    case 0x9d8c50: fn_009d8c50(c); return true;
    case 0x9d8c55: fn_009d8c55(c); return true;
    case 0x9d8c60: fn_009d8c60(c); return true;
    case 0x9d8c65: fn_009d8c65(c); return true;
    case 0x9d8c70: fn_009d8c70(c); return true;
    case 0x9d8c75: fn_009d8c75(c); return true;
    case 0x9d8c80: fn_009d8c80(c); return true;
    case 0x9d8c85: fn_009d8c85(c); return true;
    case 0x9d8c90: fn_009d8c90(c); return true;
    case 0x9d8c95: fn_009d8c95(c); return true;
    case 0x9d8ca0: fn_009d8ca0(c); return true;
    case 0x9d8ca5: fn_009d8ca5(c); return true;
    case 0x9d8cb0: fn_009d8cb0(c); return true;
    case 0x9d8cb5: fn_009d8cb5(c); return true;
    case 0x9d8cc0: fn_009d8cc0(c); return true;
    case 0x9d8cc5: fn_009d8cc5(c); return true;
    case 0x9d8cd0: fn_009d8cd0(c); return true;
    case 0x9d8cd5: fn_009d8cd5(c); return true;
    case 0x9d8ce0: fn_009d8ce0(c); return true;
    case 0x9d8ce5: fn_009d8ce5(c); return true;
    case 0x9d8cf0: fn_009d8cf0(c); return true;
    case 0x9d8cf5: fn_009d8cf5(c); return true;
    case 0x9d8d00: fn_009d8d00(c); return true;
    case 0x9d8d10: fn_009d8d10(c); return true;
    case 0x9d8d24: fn_009d8d24(c); return true;
    case 0x9d8d30: fn_009d8d30(c); return true;
    case 0x9d8d44: fn_009d8d44(c); return true;
    case 0x9d8d50: fn_009d8d50(c); return true;
    case 0x9d8d64: fn_009d8d64(c); return true;
    case 0x9d8d70: fn_009d8d70(c); return true;
    case 0x9d8d75: fn_009d8d75(c); return true;
    case 0x9d8d80: fn_009d8d80(c); return true;
    case 0x9d8d85: fn_009d8d85(c); return true;
    case 0x9d8d90: fn_009d8d90(c); return true;
    case 0x9d8d95: fn_009d8d95(c); return true;
    case 0x9d8da0: fn_009d8da0(c); return true;
    case 0x9d8da5: fn_009d8da5(c); return true;
    case 0x9d8db0: fn_009d8db0(c); return true;
    case 0x9d8db5: fn_009d8db5(c); return true;
    case 0x9d8dc0: fn_009d8dc0(c); return true;
    case 0x9d8dc5: fn_009d8dc5(c); return true;
    case 0x9d8dd0: fn_009d8dd0(c); return true;
    case 0x9d8dd5: fn_009d8dd5(c); return true;
    case 0x9d8de0: fn_009d8de0(c); return true;
    case 0x9d8de5: fn_009d8de5(c); return true;
    case 0x9d8df0: fn_009d8df0(c); return true;
    case 0x9d8df5: fn_009d8df5(c); return true;
    case 0x9d8e00: fn_009d8e00(c); return true;
    case 0x9d8e05: fn_009d8e05(c); return true;
    case 0x9d8e10: fn_009d8e10(c); return true;
    case 0x9d8e15: fn_009d8e15(c); return true;
    case 0x9d8e20: fn_009d8e20(c); return true;
    case 0x9d8e25: fn_009d8e25(c); return true;
    case 0x9d8e30: fn_009d8e30(c); return true;
    case 0x9d8e35: fn_009d8e35(c); return true;
    case 0x9d8e40: fn_009d8e40(c); return true;
    case 0x9d8e45: fn_009d8e45(c); return true;
    case 0x9d8e50: fn_009d8e50(c); return true;
    case 0x9d8e55: fn_009d8e55(c); return true;
    case 0x9d8e60: fn_009d8e60(c); return true;
    case 0x9d8e65: fn_009d8e65(c); return true;
    case 0x9d8e70: fn_009d8e70(c); return true;
    case 0x9d8e75: fn_009d8e75(c); return true;
    case 0x9d8e80: fn_009d8e80(c); return true;
    case 0x9d8e85: fn_009d8e85(c); return true;
    case 0x9d8e90: fn_009d8e90(c); return true;
    case 0x9d8e95: fn_009d8e95(c); return true;
    case 0x9d8ea0: fn_009d8ea0(c); return true;
    case 0x9d8ea5: fn_009d8ea5(c); return true;
    case 0x9d8eb0: fn_009d8eb0(c); return true;
    case 0x9d8eb5: fn_009d8eb5(c); return true;
    case 0x9d8ec0: fn_009d8ec0(c); return true;
    case 0x9d8ed0: fn_009d8ed0(c); return true;
    case 0x9d8ee4: fn_009d8ee4(c); return true;
    case 0x9d8ef0: fn_009d8ef0(c); return true;
    case 0x9d8ef5: fn_009d8ef5(c); return true;
    case 0x9d8f00: fn_009d8f00(c); return true;
    case 0x9d8f05: fn_009d8f05(c); return true;
    case 0x9d8f10: fn_009d8f10(c); return true;
    case 0x9d8f15: fn_009d8f15(c); return true;
    case 0x9d8f20: fn_009d8f20(c); return true;
    case 0x9d8f25: fn_009d8f25(c); return true;
    case 0x9d8f30: fn_009d8f30(c); return true;
    case 0x9d8f35: fn_009d8f35(c); return true;
    case 0x9d8f40: fn_009d8f40(c); return true;
    case 0x9d8f45: fn_009d8f45(c); return true;
    case 0x9d8f50: fn_009d8f50(c); return true;
    default: return false;
    }
}
